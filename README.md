# BP-Meter

BP-Meter is a simple Wi-Fi heart rate monitor built with an ESP8266 board and an analog pulse sensor. The ESP8266 reads the sensor signal, estimates heart rate in beats per minute (BPM), and shows the result on a web page. The device creates its own Wi-Fi network, so it does not need a router or internet connection.

Despite the repository name, this project does not measure blood pressure. It only estimates heart rate and is for learning and demonstration, not for medical use.

## Files

`firmware/heart_monitor/heart_monitor.ino` contains the ESP8266 firmware, including the web server and heart rate calculation. `firmware/heart_monitor/index.html` is a separate copy of the page shown by the firmware; the ESP8266 serves the page embedded in the sketch. `BOM.csv` lists the parts used to assemble the project. This project has no PCB or CAD files because it uses simple wired connections.

## Parts

See [BOM.csv](BOM.csv) for the bill of materials. The sensor model and ESP8266 board are not specified in the source, so choose an analog pulse sensor and an ESP8266 development board that are compatible with the wiring below.

## Connections

Connect the pulse sensor's power pin to the board's suitable supply pin, its ground pin to GND, and its analog signal output to A0. Use jumper wires or a breadboard to make the connections. Check the voltage limits for the exact ESP8266 board and sensor before connecting the signal: A0 input limits differ between boards, and the sensor output must not exceed the board's limit.

## Assembly and use

Place the ESP8266 board and pulse sensor on a stable surface, then connect them as described above. Connect the board to a computer with a USB cable and upload `firmware/heart_monitor/heart_monitor.ino` using the Arduino IDE with ESP8266 board support installed. Power the board, connect a phone or computer to the Wi-Fi network named `HeartMon`, and open `http://192.168.4.1` in a browser. The network has no password by default. Place a finger gently on the pulse sensor and wait for a reading; movement or poor sensor contact can affect the result.

## How it works

The firmware samples the analog sensor signal, smooths changes, and looks for repeating pulse peaks. It calculates an estimated BPM from the time between detected beats and updates the web page. The page refreshes the displayed reading several times each second. Readings are estimates and should not be used to diagnose or monitor a health condition.

<img width="1263" height="591" alt="image" src="https://github.com/user-attachments/assets/fe9c10a8-a035-4a5a-84c1-73996825ac77" />



https://github.com/user-attachments/assets/c85c7159-59b2-4e90-bbae-e7cccbcc9604

