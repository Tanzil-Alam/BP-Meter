# BP-Meter — reviewer-ready fix package (prepare-only)

Prepared: 2026-12-29. Status: **prepare-only — do not upload/push until Sir approves.**
No README or firmware wording was changed. No repo code was run or installed.
Schematic is hand-written SVG (source + export in one file); no native EDA format is faked.

**Important:** despite the repo name, this is an ESP8266 analog pulse-sensor
**heart-rate estimator**. It does **not** measure blood pressure and is not a medical device.
README itself states this; keep that disclaimer prominent in any reviewer submission.

## Source inspected
- Repo: https://github.com/Tanzil-Alam/BP-Meter (public, branch `main`)
- Commit observed: `4fe543d8657c9e6e75760bf8ee5ea72fb5df0a98`
- Root listing observed: `BOM.csv`, `README.md`, `heart_monitor.ino`, `index.html`
- Files read: `README.md`, `BOM.csv` (raw), `heart_monitor.ino`, `index.html`
- No `LICENSE` file was present in the root listing observed.

## Evidence / pin map (verified against firmware)
| Signal | Connection | Evidence |
|---|---|---|
| Pulse sensor analog output | ESP8266 A0 | Firmware `analogRead(A0)` in `loop()`; README Connections agree |
| Pulse sensor power | Board's "suitable supply pin" (voltage unspecified) | README only; firmware cannot show power wiring |
| Pulse sensor GND | GND (common ground) | README Connections |
| Wi-Fi / web UI | AP `HeartMon`, `http://192.168.4.1`, no password by default | Firmware `AP_SSID "HeartMon"`, `AP_PASS ""`, AP IP 192.168.4.1; README agrees |
| Power / upload | USB cable (connector depends on board) | README + BOM.csv |

Firmware includes ESP8266WiFi, ESP8266WebServer, DNSServer. The served page is embedded
in the sketch (`PAGE` PROGMEM); `index.html` is a separate copy of that page (README states
this, and the two were visually consistent in the parts read — not byte-compared).

## README / code / BOM mismatches and notes
1. **Name vs function:** repo/description say "BP-Meter / measures blood pressure", but
   README body and firmware only estimate heart rate (BPM). README already corrects this;
   any rename/rewording is Sir-only — none made here.
2. **Board: NodeMCU — Sir confirmed "Nodemcu". Exact sensor is unspecified** in README, BOM.csv, and firmware, and Sir said he is not sure of the sensor
   (BOM.csv: "Exact model is not specified in the project source"). Therefore the
   pulse sensor is **unconfirmed** and excluded from the prepared total; NodeMCU board family is confirmed but exact variant/USB and a verified AliExpress price are not, so its price is also excluded,
   with no buy link or price invented for them.
3. **Sensor supply voltage unspecified.** README warns A0 input limits differ between
   boards and the sensor output must not exceed the board limit. Schematic therefore
   labels power as "suitable supply pin — confirm voltage" rather than inventing 3V3/5V.
4. BOM.csv: jumper wires "3 or more", breadboard "Optional", USB "Connector type depends
   on the board". Breadboard and USB cable are unconfirmed/optional and excluded from total.
5. No PCB or CAD files; README: "no PCB or CAD files because it uses simple wired connections."

## Case determination
- **No case used.** README describes simple wired connections on a stable surface;
  no enclosure is mentioned and no CAD/STL exists in the listing.
- **CAD/STL: not applicable — reason "no case used". No STL folder created.**

## Proposed folder plan (for Sir to approve; nothing moved yet)
```
BP-Meter/
  README.md                  (unchanged wording; Sir-only edits)
  firmware/
    heart_monitor.ino        (moved from root, content unchanged)
    index.html               (separate copy of embedded page; keep with firmware or docs/)
  docs/
    schematic.svg            (this package)
    REVIEW.md                (this file, or keep at root if reviewer prefers)
  hardware/
    BOM-prepared.csv         (this package; replaces/supplements BOM.csv only with Sir approval)
  (no cad/ folder — no case used)
```
Note: Arduino IDE normally wants a sketch in a folder of the same name
(`heart_monitor/heart_monitor.ino`); if Sir approves restructuring, rename folder+file
together and retest. Content must not change without Sir approval.

## BOM summary
- File: `BOM-prepared.csv`. Store/currency: **AliExpress, USD**, price checked via web
  search on 2026-12-29. The buy link is the exact AliExpress wholesale listing-page URL
  returned by search (search did not return an individual item-page URL; link copied
  verbatim, never guessed). AliExpress search prices can include promotions and change
  at checkout — re-check before ordering.
- Confirmed total: **USD 1.09** — jumper wire pack only. This is deliberately partial:
  the two main parts (board, sensor) are unconfirmed, so a full build cost **cannot**
  be stated honestly until Sir confirms exact models.
- Unconfirmed price / excluded from total: NodeMCU ESP8266 board (Sir confirmed NodeMCU; exact variant/USB/price unverified),
  analog pulse sensor (exact model unknown), breadboard (optional),
  USB cable (connector depends on board).

## Upstream licences
- No licence file observed in this repo — Sir to decide whether to add one; do not assume.
- Firmware depends on the ESP8266 Arduino core libraries (ESP8266WiFi, ESP8266WebServer,
  DNSServer), which carry their own upstream licences; they are not vendored in this repo,
  so no licence text was copied here. Sir/reviewer to confirm attribution before publishing.

## Questions for Sir
1. ~~Board model?~~ Answered by Sir: NodeMCU. Remaining: exact NodeMCU variant/USB connector and its A0 voltage limit?
2. Exact pulse sensor model, its supply voltage, and output voltage range?
3. Which supply pin was actually used for the sensor (3V3 or 5V/VIN)?
4. USB connector type on the board used?
5. Was a breadboard actually used, or direct jumper wiring?
6. Keep the name "BP-Meter" with the existing disclaimer, or rename (Sir-only wording)?
7. Licence choice for the repo?

## Sir-only checklist (only Sir can do these)
- [ ] Confirm exact parts above (NodeMCU variant, sensor — Sir not sure, supply pin/voltage, USB connector, breadboard).
- [ ] Provide/confirm source files: firmware as built, photos/video if needed.
- [ ] Approve any README/firmware wording changes, including name/disclaimer (none made here).
- [ ] Retest on hardware after any file move: upload sketch, join `HeartMon` AP,
      open `http://192.168.4.1`, confirm BPM estimate responds to finger on sensor.
      Note the open (no-password) AP in any safety notes.
- [ ] **.epro recreation flag:** no PCB design or EasyEDA `.epro` file exists in the repo.
      `schematic.svg` is a wiring schematic only and is **not** a native EDA file.
      If a reviewer requires `.epro`, Sir must recreate/export it in EasyEDA from this
      pin map once exact board/sensor are confirmed; it cannot be generated honestly from the SVG.
- [ ] Final approval before any upload/push.

## Sir answers applied (2026-12-29 update)
- Sir: "Nodemcu, and IAM not sure sensor." NodeMCU confirmed; pulse sensor unconfirmed, excluded from totals, no model guessed.
- AliExpress USD pricing kept; NodeMCU price unverified/excluded. No case, CAD/STL N/A.
