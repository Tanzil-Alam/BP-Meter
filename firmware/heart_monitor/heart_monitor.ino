#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>

const char* AP_SSID = "HeartMon";
const char* AP_PASS = "";

ESP8266WebServer server(80);
DNSServer dns;

const int BUF = 64;
int samples[BUF];
unsigned long sampleIdx = 0;

int bpm = 0;
unsigned long beats = 0;

float sm = 512, maxV = 0, minV = 1023;
bool pulse = false;
unsigned long lastBeatMs = 0;
int ibiBuf[8];
int ibiCount = 0, ibiPos = 0;
unsigned long lastSampleMs = 0, lastStoreMs = 0;

void resetBeats() {
  ibiCount = 0;
  ibiPos = 0;
  bpm = 0;
  lastBeatMs = 0;
  pulse = false;
}

int medianIBI() {
  int t[8];
  for (int i = 0; i < ibiCount; i++) t[i] = ibiBuf[i];
  for (int i = 1; i < ibiCount; i++) {
    int v = t[i], j = i - 1;
    while (j >= 0 && t[j] > v) {
      t[j + 1] = t[j];
      j--;
    }
    t[j + 1] = v;
  }
  return t[ibiCount / 2];
}

const unsigned long SAMPLE_MS = 4;
const float SMOOTH   = 0.35f;
const float DECAY    = 0.0015f;
const float MIN_AMP  = 10;
const float BEAT_UP  = 0.50f;
const float BEAT_RST = 0.35f;
const int   MIN_BPM  = 35, MAX_BPM = 200;

void processSample(int sig, unsigned long now) {
  sm += SMOOTH * (sig - sm);
  if (sm > maxV) maxV = sm; else maxV -= (maxV - sm) * DECAY;
  if (sm < minV) minV = sm; else minV += (sm - minV) * DECAY;
  float amp = maxV - minV;

  float hi = minV + amp * BEAT_UP;
  float lo = minV + amp * BEAT_RST;

  if (amp < MIN_AMP || (lastBeatMs && now - lastBeatMs > 3000)) {
    if (bpm || lastBeatMs) resetBeats();
    return;
  }

  if (pulse && sm < lo) pulse = false;

  unsigned long refractory = 60000UL / MAX_BPM;
  if (ibiCount >= 3) {
    unsigned long r = (medianIBI() * 3) / 5;
    if (r > refractory) refractory = r;
  }

  if (!pulse && sm > hi && now - lastBeatMs > refractory) {
    pulse = true;
    unsigned long ibi = now - lastBeatMs;
    if (lastBeatMs == 0 || ibi > 2000) {
      lastBeatMs = now;
      ibiCount = 0;
      ibiPos = 0;
      return;
    }
    lastBeatMs = now;
    ibiBuf[ibiPos] = ibi;
    ibiPos = (ibiPos + 1) % 8;
    if (ibiCount < 8) ibiCount++;
    if (ibiCount >= 3) {
      int b = 60000 / medianIBI();
      if (b >= MIN_BPM && b <= MAX_BPM) {
        bpm = b;
        beats++;
      }
    }
  }
}

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
	<meta name="viewport" content="width=device-width,initial-scale=1">
<style>
body{background:black;}
#box {background:#222;color:white;border:2px solid white;padding:15px;border-radius:15px;height:400px;width:300px;text-shadow: 0 0 15px white;}
h1 {
font-family:sans-serif-condenced, sans-serif;
font-weight:900;
font-size:34px;
letter-spacing:2px;
margin: 0 0 10px 0;
}

#bpm {
	font-family:sans-serif-condenced, sans-serif;
	font-weight:900;
	font-size:90px;
	line-height:1;
}
#list {
	font-family:sans-serif-medium;
	font-size:16px;
	font-color:#aaa;
	margin-top:105px;
	border-top:1px solid #444;
	padding-top:10px;
}
</style>
</head>

<body>
	<div id="box">
		<h1>HEARTRATE MONITOR</h1>
		Your Heart Rate Is:<div id="bpm">--</div>
		<div id="list">
			Low: Bellow 60<br>
			Normal: 60 to 100<br>
			High: 100+
		</div>
	</div>
<script>
async function tick() {
  try {
    let r = await fetch('/data');
    let d = await r.json();
    document.getElementById('bpm').innerText = d.bpm > 0 ? d.bpm : '--';
  } catch(e) {}
  setTimeout(tick, 200);
}
tick();
</script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send_P(200, "text/html", PAGE);
}

void handleData() {
  unsigned long from = server.arg("from").toInt();
  if (from > sampleIdx) from = sampleIdx;
  if (sampleIdx - from > BUF) from = sampleIdx - BUF;

  String j = "{\"i\":" + String(sampleIdx) + ",\"bpm\":" + String(bpm) +
             ",\"beats\":" + String(beats) + ",\"s\":[";
  for (unsigned long k = from; k < sampleIdx; k++) {
    if (k > from) j += ",";
    j += String(samples[k % BUF]);
  }
  j += "]}";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", j);
}

void handleRedirect() {
  server.sendHeader("Location", "http://192.168.4.1/", true);
  server.send(302, "text/plain", "");
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_AP);
  IPAddress apIP(192, 168, 4, 1);
  WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));
  if (strlen(AP_PASS) >= 8) WiFi.softAP(AP_SSID, AP_PASS, 6);
  else WiFi.softAP(AP_SSID, NULL, 6);
  dns.start(53, "*", WiFi.softAPIP());
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.onNotFound(handleRedirect);
  server.begin();
  Serial.print("Open http://");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  dns.processNextRequest();
  server.handleClient();

  unsigned long ms = millis();
  if (ms - lastSampleMs >= SAMPLE_MS) {
    lastSampleMs = ms;
    int sig = analogRead(A0);
    processSample(sig, ms);

    if (ms - lastStoreMs >= 20) {
      lastStoreMs = ms;
      samples[sampleIdx % BUF] = sig;
      sampleIdx++;
    }
  }
}
