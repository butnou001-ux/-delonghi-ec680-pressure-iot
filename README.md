# Real-Time Brew Pressure Monitoring and Manual Pump Control
### De'Longhi Dedica EC 680.M

An embedded-systems project that adds real-time brew-pressure monitoring and manual pump-output adjustment to a De'Longhi Dedica EC 680.M espresso machine.

A 5 V analog pressure transducer measures pressure in the cold-water line. An Arduino UNO R4 WiFi reads the sensor, converts its voltage into bar, and hosts a local web interface that can be opened from a phone or computer on the same Wi-Fi network. A separate AC dimmer is used for manual pump adjustment. An analog pressure gauge on the hot-water side provides an additional pressure indication.

> **Important distinction:** In the supplied Arduino sketch, the pump dimmer is not electronically controlled by the microcontroller. Pump adjustment is manual using the dimmer's potentiometer; the Arduino handles pressure monitoring and web display.

---

## Features

- Digital pressure measurement using an analog 0.5–4.5 V pressure sensor.
- Pressure conversion and adjustable calibration factor in the Arduino sketch.
- Four-readings-per-sample averaging and a 20-sample moving average.
- Local HTTP server running on the Arduino UNO R4 WiFi.
- Mobile-friendly browser interface with live pressure readings.
- Browser polling of the `/data` endpoint approximately every 200 ms.
- Pressure graph with a rolling 60-second display window.
- Automatic shot timer start when pressure rises above 1 bar.
- Manual timer start, stop and reset controls.
- Pressure-zone colour indication.
- CSV export and PNG graph export.
- Separate analog pressure gauge on the hot-water line.
- Manual pump voltage adjustment using an AC SCR dimmer module.

## System overview

The project has three main parts:

1. **Hydraulic measurement:** a digital sensor on the cold-water line and an analog gauge on the hot-water line.
2. **Embedded monitoring:** the Arduino reads the digital sensor and calculates a pressure value.
3. **User interface and pump adjustment:** a local web page displays pressure and extraction data; pump output is adjusted manually with a separate dimmer.

```text
Cold-water line
      |
Digital pressure sensor (0.5–4.5 V)
      |
Arduino UNO R4 WiFi
      |
Local Wi-Fi HTTP server
      |
Phone / computer web browser
      |
Live pressure display and graph


Pump power circuit
      |
Manual AC dimmer
      |
Espresso machine pump

Hot-water line
      |
Analog pressure gauge
```

The diagram is a functional overview, not an electrical or hydraulic installation drawing.

---

## Hardware

### Espresso machine

- **Model:** De'Longhi Dedica EC 680.M

### Hydraulic system and pressure measurement

| Component | Specification / purpose |
|---|---|
| Digital pressure sensor | SEAFRONT stainless-steel pressure transducer |
| Sensor thread | G1/4" male |
| Sensor supply | 5 V |
| Sensor output | 0.5–4.5 V analog |
| Sensor range | 0–300 PSI (approximately 0–20.7 bar) |
| Analog pressure gauge | Y40 (CC11), 0–16 bar, with capillary tube and mounting bracket |
| Cold-side T-fitting | QUARKZMAN 3-way fitting, 4 mm OD push-to-connect, nickel-plated brass |
| Hot-side T-fitting | 304 stainless-steel PB fitting (`4-01`), two 4 mm push-in ports and G1/8" male thread |
| Sensor adapters | 4 mm push-in to G1/8" female adapter, plus G1/8" male to G1/4" female reducing adapter |
| Tubing | 4 mm OD tubing; 4 mm PTFE tubing is recommended for permanent use where suitable for the operating conditions |

### Electronics and pump adjustment

| Component | Specification / purpose |
|---|---|
| Microcontroller | Arduino UNO R4 WiFi |
| Pressure sensor input | Analog input A0 |
| Pump dimmer | AC 220 V, 2000 W SCR voltage regulator module (Javino), with external potentiometer |
| Sensor power | 5 V |

The dimmer is a separate manual pump-control component. The supplied Arduino sketch does not generate a dimmer-control signal.

---

## Hydraulic layout

The machine's internal water lines use 4 mm OD tubing. Pressure measurement is installed at two points.

### 1. Cold side — digital pressure sensor

The digital sensor is connected to the cold-water line between the pump and the thermoblock.

The sensor branch uses a 4 mm T-fitting. The documented adapter chain is:

```text
4 mm tubing
    |
4 mm push-in to G1/8" female adapter
    |
G1/8" male to G1/4" female reducing adapter
    |
SEAFRONT G1/4" pressure sensor
```

The sensor has a specified range of 0–300 PSI, corresponding to approximately 0–20.7 bar.

### 2. Hot side — analog pressure gauge

The analog gauge is connected to the hot-water line between the thermoblock and the brew head.

A 304 stainless-steel PB T-fitting (`4-01`) provides the branch connection. Its G1/8" male thread connects to the Y40 analog pressure gauge.

**Gauge range:** 0–16 bar.

---

## Pump adjustment — manual AC dimmer

A separate AC SCR voltage regulator module is used to manually adjust the pump's electrical supply. The potentiometer is operated by the user during extraction.

The project notes describe the dimmer as installed in series with the pump's phase conductor, between the machine control board and the pump. The module is documented as mounted inside the machine below the control board.

**The Arduino does not control the dimmer in the supplied software.** The Arduino measures pressure and displays it; pump adjustment is performed manually.

> **Electrical safety:** This is a mains-voltage modification. Disconnect the machine from the power outlet before opening it or working on any electrical parts. The dimmer and potentiometer may have live, non-isolated connections. This README is not an electrical wiring guide. The design, component suitability, enclosure, insulation, clearances, heat dissipation and installation must be assessed by a qualified person before the machine is operated.

---

## Pressure sensor and calibration

The SEAFRONT sensor provides an analog voltage signal to the Arduino UNO R4 WiFi.

### Sensor specifications

- Supply voltage: 5 V
- Output voltage: 0.5–4.5 V
- Pressure range: 0–300 PSI
- Approximate pressure range: 0–20.7 bar
- Arduino input: A0

### Voltage-to-pressure conversion

The sketch uses a linear conversion:

```cpp
float bar = (volt - nollVolt) * (maxBar / spann) * faktor;
```

The current settings are:

```cpp
const float maxBar = 20.7;
const float nollVolt = 0.5;
const float spann = 4.0;
float faktor = 1.0;
```

Where:

- `maxBar` is the pressure corresponding to the sensor's full-scale output.
- `nollVolt` is the configured sensor output at zero pressure.
- `spann` is the output-voltage span from 0.5 V to 4.5 V.
- `faktor` is an additional calibration multiplier.

The sketch clamps negative calculated pressure values to zero.

**Calibration note:** The values above are nominal settings, not proof of measurement accuracy. The zero-pressure voltage and the conversion should be checked against a suitable reference gauge. The `faktor` value can be adjusted to align the digital reading with a reference measurement.

The sketch converts ADC readings using:

```cpp
volt = (sum / 4.0) * (5.0 / 4095.0);
```

This assumes a 5 V ADC reference. Verify the actual reference and measured voltage on the target board if accurate pressure readings are required.

---

## Arduino firmware

### Board and libraries

- **Board:** Arduino UNO R4 WiFi
- **Wi-Fi library:** `WiFiS3.h`
- **Page source:** `page.h`

The sketch configures 12-bit analog readings with `analogReadResolution(12)` and reads the pressure sensor on A0.

### Sampling and filtering

The firmware performs the following operations:

1. The main loop schedules a sensor update every 5 ms.
2. Each update takes four consecutive `analogRead(A0)` readings and averages them.
3. The average ADC value is converted into voltage.
4. Voltage is converted into bar using the configured sensor range and calibration factor.
5. The calculated pressure is stored in a 20-entry buffer.
6. The buffer's moving average becomes the pressure value used by the web server.

At a nominal 5 ms update interval, the 20-entry moving-average window represents approximately 100 ms of samples. The four ADC reads are taken consecutively within each update.

The firmware also prints the calculated pressure and sensor voltage to the Serial Monitor every 500 ms to support calibration and troubleshooting.

### Wi-Fi and HTTP server

The sketch:

- Uses `WiFiS3.h`.
- Configures the static IP address `192.168.8.26`.
- Connects to the configured Wi-Fi network.
- Starts a `WiFiServer` on port 80.
- Serves the HTML page for a request to `/`.
- Returns the current pressure as plain text for a request to `/data`.

The Wi-Fi SSID and password are configured in the sketch. Do not publish real credentials in a public repository. Use placeholders or a separate, untracked secrets file if you adapt the project.

---

## Web interface

The web interface is defined in `page.h` and contains the HTML, CSS and JavaScript for the browser display.

### Live pressure display

The browser requests `/data` repeatedly and updates the pressure display without reloading the page. The polling interval is approximately 200 ms after each request completes.

The interface includes:

- Current pressure in bar.
- Extraction timer in seconds.
- Start/stop and reset controls.
- CSV export.
- PNG graph export.

### Pressure graph

The graph is drawn using HTML5 Canvas and JavaScript. No external graphing library is used.

| Graph setting | Value |
|---|---|
| Vertical axis | 0–16 bar |
| Visible time window | Rolling 60 seconds |
| Automatic timer trigger | Pressure rises above 1 bar |
| Green target zone | 8–10 bar |
| Orange curve | Below 8 bar |
| Green curve | 8–10 bar |
| Red curve | Above 10 bar |

The graph's 0–16 bar display range is separate from the digital sensor's nominal 0–20.7 bar measurement range. Readings above the graph's vertical range may not be visible correctly in the plot.

The timer can also be started and stopped manually. When the timer is running, the browser records pressure samples for the graph and CSV export. The graph discards old plotted points outside its rolling time window; the CSV log retains the samples recorded during the active measurement.

### Export

- **CSV:** Exports time and pressure values using semicolons as separators and decimal commas.
- **PNG:** Exports the canvas graph with a background colour.

---

## Repository structure

The Arduino sketch and web page are maintained as separate files:

```text
repository/
├── espresso_tryck_v5.ino   # Arduino firmware, sensor sampling and HTTP server
├── page.h                  # HTML, CSS and JavaScript web interface
└── README.md               # Project documentation
```

Keep `page.h` in the Arduino sketch folder so that it can be included by:

```cpp
#include "page.h"
```

---

## Setup

### Requirements

- Arduino IDE
- Arduino UNO R4 WiFi board support
- Arduino UNO R4 WiFi
- Digital pressure sensor and suitable 5 V wiring
- Wi-Fi network accessible to the board and viewing device
- The `WiFiS3` library provided for the UNO R4 WiFi

### Uploading the firmware

1. Place `espresso_tryck_v5.ino` and `page.h` in the same Arduino sketch folder.
2. Open `espresso_tryck_v5.ino` in the Arduino IDE.
3. Select **Arduino UNO R4 WiFi** as the board.
4. Set the Wi-Fi SSID and password in the sketch. Keep actual credentials private.
5. Confirm that the configured static IP address is suitable for the local network.
6. Compile and upload the sketch.
7. Open the Serial Monitor at **115200 baud**.
8. After the board connects, note the IP address printed in the Serial Monitor.
9. Open that IP address in a browser on a device connected to the same network.

The sketch currently configures `192.168.8.26` as its static IP. The address must be compatible with the router's subnet and must not conflict with another device.

---

## Calibration and testing

Before relying on the digital pressure display:

1. Check the sensor supply voltage.
2. Check the sensor output voltage at zero pressure, using a suitable and safe test setup.
3. Verify the ADC voltage conversion against a measured voltage.
4. Compare the digital pressure reading with a suitable reference gauge.
5. Adjust `nollVolt` and `faktor` as required.
6. Check the reading at more than one pressure point where possible.
7. Record the calibration method and results in this repository.

Also inspect hydraulic connections for leaks and verify that the sensor, tubing and fittings are rated for the actual pressure and temperature at their installation points.

---

## Project status

This README describes the supplied firmware and web interface, together with the documented hardware arrangement. The table below separates implemented software features from items that still need supporting evidence or additional documentation.

| Area | Status in this repository |
|---|---|
| Arduino pressure sampling | Implemented in supplied sketch |
| Voltage-to-bar conversion | Implemented; calibration should be verified |
| Moving-average filtering | Implemented |
| Wi-Fi HTTP server | Implemented |
| Browser pressure display | Implemented in `page.h` |
| Live graph and timer | Implemented in `page.h` |
| CSV and PNG export | Implemented in `page.h` |
| Manual pump adjustment | Separate dimmer hardware; not controlled by Arduino code |
| Analog hot-side pressure gauge | Included in documented hardware arrangement |
| Calibration results | Not yet documented |
| Wiring and hydraulic diagrams | Further diagrams and photos recommended |
| Electrical safety assessment | Not established by the supplied code or documentation |

## Possible future improvements

- Add photographs of the machine and installed components.
- Add a clear hydraulic schematic and a separately reviewed electrical diagram.
- Document the pressure sensor calibration procedure and results.
- Add Wi-Fi configuration that does not require editing credentials directly in the main sketch.
- Add a clear indication in the web interface when the board or sensor data is unavailable.
- Evaluate whether the graph's 0–16 bar range should be configurable.

---

## Safety

This project involves a modified espresso machine containing hot water, pressurised tubing and mains-voltage electrical components.

- Disconnect the machine from mains power before opening it or working on electrical parts.
- Have mains-voltage modifications assessed by a qualified person.
- Do not touch or expose live dimmer or potentiometer terminals.
- Confirm that the dimmer is suitable for the pump's electrical characteristics; its advertised wattage alone does not establish compatibility.
- Ensure suitable insulation, enclosure, electrical clearances, strain relief, heat dissipation and secure mounting.
- Use pressure- and temperature-rated tubing, fittings and adapters.
- Check every hydraulic connection for leaks before operation.
- Do not operate the machine if water can reach electrical components.

This documentation is not a substitute for the manufacturer's service information or a professional electrical safety assessment.

## Disclaimer

This is an independent hardware and embedded-systems project involving a modified De'Longhi espresso machine. De'Longhi is not affiliated with or responsible for this project. Modifications may introduce electrical, thermal and pressure-related hazards. Any modification and use are undertaken at the user's own risk.
