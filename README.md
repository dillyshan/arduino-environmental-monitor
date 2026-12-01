# Smart Environmental Monitoring System

An Arduino-based environmental monitoring system that measures temperature and humidity, displays live readings on an LCD, and activates visual and audible alarms when the temperature reaches a set threshold. Sensor data can also be recorded automatically using a Python serial logger and analyzed in Google Sheets.

This project was developed to gain hands-on experience in embedded systems, sensor interfacing, circuit prototyping, hardware–software integration, and environmental data acquisition.

## Project Overview

The system uses an **Arduino Uno R3** and a **DHT11** sensor to measure temperature and relative humidity approximately every two seconds. A **16×2 I²C LCD** shows the latest readings and the current system status. A momentary pushbutton switches the displayed temperature between **Celsius and Fahrenheit**.

When the measured temperature reaches or exceeds **26°C (78.8°F)**, the Arduino turns on a red warning LED and a **continuous buzzer alarm** driven through a 2N2222A NPN transistor. The warning threshold always uses Celsius, regardless of the unit selected on the LCD.

Measurements are also sent over USB serial communication in CSV format. A Python application can record the readings in timestamped CSV files for later analysis.

The project combines embedded C++, Python programming, electronic hardware, serial communication, circuit documentation, and data visualization.

## Features

- Temperature and relative-humidity monitoring with a DHT11 sensor
- Live readings and `NORMAL`/`WARNING` status on a 16×2 I²C LCD
- Pushbutton toggle between Celsius and Fahrenheit
- Red LED warning at **26°C or higher**
- Continuous audible alarm using a transistor-controlled buzzer at **26°C or higher**
- Temperature and humidity measurements approximately every **2 seconds**
- Sensor-error detection with an LED fault indication
- Python-compatible CSV output at **9600 baud**
- Automatic timestamped CSV recordings using Python and PySerial
- Temperature and humidity graphs from an initial sensor recording
- Documented KiCad circuit schematic (Revision 2.0)

## Hardware Components

| Component | Purpose |
|---|---|
| Arduino Uno R3 | Main microcontroller |
| DHT11 three-pin sensor module | Temperature and humidity measurements |
| LCD1602 with I²C adapter | Live measurements and system status |
| Momentary pushbutton | Celsius/Fahrenheit selection |
| Red LED | Visual high-temperature warning |
| 220 Ω resistor | LED current limiting |
| 2N2222A NPN transistor | Switches the buzzer |
| 1 kΩ resistor | Limits transistor base current |
| Buzzer | Continuous audible temperature warning |
| Breadboard and jumper wires | Circuit assembly and electrical connections |
| USB cable | Power, firmware upload, and serial data |

## Hardware Connections

| Component / terminal | Arduino or circuit connection |
|---|---|
| DHT11 signal (S) | Digital pin **D2** |
| DHT11 VCC (+) | **5V** |
| DHT11 GND (−) | **GND** |
| Pushbutton | **D4** to **GND**; firmware uses `INPUT_PULLUP` |
| Red LED anode (+) | **D8** through a **220 Ω** resistor |
| Red LED cathode (−) | **GND** |
| Transistor base (B) | **D9** through a **1 kΩ** resistor |
| Transistor emitter (E) | **GND** |
| Transistor collector (C) | Buzzer negative (−) |
| Buzzer positive (+) | Appropriate positive supply (**5V only for a 5V-rated buzzer**) |
| LCD SDA | **A4** |
| LCD SCL | **A5** |
| LCD VCC | **5V** |
| LCD GND | **GND** |

**Hardware note:** The table identifies transistor terminals by function (B, C, E), not by the physical left-to-right position of the leads. The lead arrangement depends on the specific transistor package and manufacturer. The buzzer supply and any required inductive flyback protection must also match the actual buzzer. Verify component datasheets before reproducing or redesigning the circuit.

## Circuit Schematic

The Arduino breadboard circuit was designed and documented using **KiCad 10**. The schematic includes the Arduino Uno R3, DHT11, warning LED and resistor, I²C LCD interface, Celsius/Fahrenheit pushbutton, and the 2N2222A transistor-driven buzzer.

**Revision 2.0** includes the completed LCD, button, and buzzer connections. KiCad's Electrical Rules Checker (ERC) reported **zero violations under the enabled checks**. ERC does not independently verify breadboard wiring, component pinouts, or buzzer characteristics.

### Schematic Files

- [View Circuit Schematic (PDF)](hardware/Environmental_Monitor_Schematic.pdf)
- [Download Editable KiCad Schematic](hardware/Environmental_Monitor_Schematic.kicad_sch)
- [Download KiCad Project File](hardware/Environmental_Monitor_Schematic.kicad_pro)

All major functions represented in the schematic have been implemented in the breadboard prototype.

## Software and Libraries

### Arduino

- Arduino IDE
- Arduino C/C++
- **Adafruit DHT Sensor Library**
- **Adafruit Unified Sensor Library** (DHT library dependency)
- **hd44780 by Bill Perry** (LCD library)
- **Wire** (included with the Arduino environment)

### Python

- Python 3
- **PySerial 3.5**
- Python standard-library modules used by the logger, including `csv`, `datetime`, and `pathlib`

### Other Tools

- **KiCad 10** for circuit documentation and ERC
- **Google Sheets** for plotting sensor data
- **GitHub** for version control and documentation

## System Operation

1. The Arduino initializes the DHT11, LCD, serial connection, pushbutton, LED, and buzzer control pin.
2. Approximately every two seconds, it reads the temperature and relative humidity.
3. The LCD displays the readings and status; pressing the button changes the displayed temperature between °C and °F.
4. The measured **Celsius** temperature is compared against the fixed **26°C** threshold.
5. At or above the threshold, the LED turns **ON** and the buzzer sounds **continuously**. Below it, both remain **OFF**.
6. If a sensor reading is invalid, the LCD shows `SENSOR ERROR`, the LED turns **ON**, and the buzzer stays **OFF**.
7. The Arduino transmits the reading and its status as CSV over USB serial at **9600 baud**. The Python logger can save this data for analysis.

### Warning Conditions

| Condition | LED | Buzzer | System status |
|---|---|---|---|
| Temperature below 26°C | OFF | OFF | `NORMAL` |
| Temperature at or above 26°C | ON | Continuous sound | `WARNING` |
| Invalid DHT11 reading | ON | OFF | `SENSOR_ERROR` |

**Unit conversion:** The LCD can show Fahrenheit, but the alarm threshold and CSV temperature field remain in Celsius. **26°C = 78.8°F.**

## Data Logging

The Arduino transmits comma-separated measurements over USB serial at **9600 baud**. Each record contains four fields:

| Field | Description |
|---|---|
| `time_ms` | Milliseconds since Arduino startup |
| `temperature_c` | Measured temperature in °C |
| `humidity_pct` | Relative humidity in % |
| `status` | `NORMAL`, `WARNING`, or `SENSOR_ERROR` |

### Example Serial Output

```csv
time_ms,temperature_c,humidity_pct,status
2000,22.6,52.0,NORMAL
4000,22.6,52.0,NORMAL
6000,22.7,53.0,NORMAL
```

These are illustrative readings; the final firmware prints temperature and humidity with one decimal place. An invalid sensor measurement is recorded using `NaN` and the `SENSOR_ERROR` status.

### Final Integrated System Dataset

After completing the LCD, Celsius/Fahrenheit button, LED,
and buzzer integration, a final data logging test was performed.

The Arduino successfully transmitted temperature, humidity,
and system status measurements every 2 seconds to the
Python serial logger.

During the recorded test:
- Temperature remained approximately 21.3–21.4°C.
- Relative humidity was approximately 53%.
- The system remained in NORMAL status.
- The Python logger successfully saved the measurements
  into a CSV file.

**[View Final System Dataset](data/final_system_readings.csv)**

This test verified that the Python data logger continued
working with the completed Arduino firmware.


### Manual Data Collection

During initial development, readings were copied from Arduino Serial Monitor and saved to a CSV file. This initial dataset contains **35 measurements collected over approximately 70 seconds**.

[View Sample Sensor Dataset](data/sample_readings.csv)

### Automatic Data Logging with Python

A Python serial logger was developed to receive measurements from the Arduino and save them automatically. Each recording session generates a timestamped CSV filename, avoiding overwriting previous sessions.

**Source code:** [View Automatic Serial Logger](logger/serial_logger.py)

#### Requirements

- Python 3 and PySerial
- Arduino Uno connected over USB
- Environmental monitoring firmware uploaded to the Arduino
- The current Arduino serial port (for example, `COM23` on one test setup)

#### Install PySerial

On the Windows setup used during development, Python 3.15 was invoked with:

```bash
py -3.15 -m pip install pyserial
```

Alternatively, use the command appropriate for your installed Python version:

```bash
python -m pip install pyserial
```

#### Run the Python Logger

1. Connect the Arduino to your computer using USB and make sure the environmental-monitoring firmware is running.
2. Close Arduino Serial Monitor and Serial Plotter so the logger can access the serial port.
3. Open `logger/serial_logger.py` and set its `PORT` variable to the Arduino's current COM port.
4. Open Command Prompt in the repository's root folder.
5. Run:

   ```bash
   py -3.15 logger/serial_logger.py
   ```

   Use your installed Python command if it differs from `py -3.15`.
6. Observe incoming measurements. Press **Ctrl+C** to stop recording.
7. Open the generated CSV file to review your data.

Example terminal output:

```text
Connected to Arduino!
Recording sensor measurements...
Press Ctrl+C to stop.
Saved: 2000,22.6,62.0,NORMAL
Saved: 4000,22.6,62.0,NORMAL
Saved: 6000,22.7,62.0,NORMAL
```

The logger writes timestamped CSV files to the same folder as `serial_logger.py`. This allows automatic recording without manually copying measurements from Serial Monitor.

## Hardware Demonstration

The completed Arduino prototype was tested in Celsius mode,
Fahrenheit mode, and high-temperature warning mode.

### Normal Operation — Celsius

![Normal operation in Celsius](images/hardware_normal_operation_celsius.jpg)

The LCD displays real-time temperature and humidity readings
in Celsius. The warning LED and buzzer remain OFF below 26°C.

### Normal Operation — Fahrenheit

![Normal operation in Fahrenheit](images/hardware_normal_operation_fahrenheit.jpg)

Pressing the pushbutton switches the LCD temperature display
from Celsius to Fahrenheit without changing the 26°C warning
threshold.

### High-Temperature Warning

![High-temperature warning](images/hardware_warning_operation.jpg)

When the measured temperature reaches 26°C, the system
activates the red warning LED and continuous buzzer alarm.
The LCD displays WARNING while monitoring continues.

## Experimental Results

An **initial 70-second recording** captured **35 sensor measurements** at approximately two-second intervals. These plots document early sensor testing; they were collected before the final LCD, button, and buzzer integration.

### Temperature vs. Time

![Temperature vs. Time](images/temperature_vs_time.png)

Temperature remained approximately **22.6°C** during the initial recording.

### Humidity vs. Time

![Humidity vs. Time](images/humidity_vs_time.png)

Relative humidity varied between **52% and 53%** during the initial recording.

### Observations

- Temperature remained stable during the initial recording.
- Humidity varied by approximately one percentage point.
- The initial dataset remained in `NORMAL` status.
- Later testing verified that the warning LED and continuous buzzer activate when the measured temperature reaches the 26°C threshold.
- The Python logger was separately tested with real serial readings and generated a CSV file.

## Testing and Verification

The breadboard prototype and supporting software were tested during development.

| Test | Expected result | Outcome |
|---|---|---|
| DHT11 temperature and humidity | Obtain sensor measurements | Passed |
| LCD1602 display | Show live readings and status | Passed |
| Celsius/Fahrenheit button | Toggle displayed temperature units | Passed |
| Normal temperature (below 26°C) | LED and buzzer OFF; `NORMAL` status | Passed |
| High temperature (26°C or higher) | LED ON and continuous buzzer; `WARNING` status | Passed |
| CSV serial output | Output formatted sensor data at 9600 baud | Passed |
| Manual data capture | Save initial readings as CSV | Passed |
| Python serial logger | Record readings to a timestamped CSV file | Passed |
| Data visualization | Generate temperature and humidity plots | Passed |
| KiCad ERC | Zero violations under enabled checks | Passed |

**Note:** The plotted dataset is from initial sensor testing, while the LCD, button, and buzzer were tested during subsequent hardware integration. The system uses a fixed 26°C warning threshold in both Celsius and Fahrenheit display modes.

## Repository Structure

```text
arduino-environmental-monitor/
├── README.md
├── firmware/
│   └── environmental_monitor/
│       └── environmental_monitor.ino
├── logger/
│   └── serial_logger.py
├── data/
│   └── sample_readings.csv
├── images/
│   ├── README.md
│   ├── temperature_vs_time.png
│   └── humidity_vs_time.png
└── hardware/
    ├── README.md
    ├── Environmental_Monitor_Schematic.pdf
    ├── Environmental_Monitor_Schematic.kicad_pro
    └── Environmental_Monitor_Schematic.kicad_sch
```

## How to Run

### Arduino Firmware

1. Assemble the circuit according to the [Hardware Connections](#hardware-connections) table and the [Circuit Schematic](#circuit-schematic). Verify the actual transistor pinout and buzzer rating for your parts before applying power.
2. Install **Adafruit DHT Sensor Library**, its **Adafruit Unified Sensor** dependency, and **hd44780 by Bill Perry** using Arduino IDE's Library Manager.
3. Open [`firmware/environmental_monitor/environmental_monitor.ino`](firmware/environmental_monitor/environmental_monitor.ino) in Arduino IDE.
4. Select **Arduino Uno** and the correct serial port.
5. Verify and upload the sketch.
6. Open Serial Monitor at **9600 baud** to view temperature, humidity, and system status. Close Serial Monitor before starting the Python logger.
7. Press the physical button to toggle °C/°F on the LCD. The alarm threshold remains 26°C.

### Automatic Recording

1. Install Python and PySerial.
2. Close Arduino Serial Monitor and Serial Plotter.
3. Configure `PORT` in `logger/serial_logger.py`.
4. Run `py -3.15 logger/serial_logger.py` (or the equivalent command for your Python version).
5. Let the logger collect measurements, then press **Ctrl+C** to stop.
6. Open the generated CSV file for analysis.

## Engineering Skills Demonstrated

- Embedded C/C++ programming
- Python programming and serial communication
- Digital sensor interfacing
- I²C LCD interfacing
- Debounced pushbutton input using `INPUT_PULLUP`
- NPN transistor switching of an external load
- Breadboard prototyping and hardware troubleshooting
- Hardware–software integration
- Threshold-based control and sensor-fault handling
- Non-blocking sensor sampling with `millis()`
- Serial data acquisition and CSV formatting
- Automated file generation and data visualization
- KiCad schematic capture and electrical rules checking
- Git version control and technical documentation

## Potential Future Improvements

- Add a user-adjustable temperature warning threshold
- Improve sensor-fault handling and recovery
- Support automatic serial port selection in the Python logger
- Add photographs of the completed breadboard prototype
- Design a protective enclosure for the system
- Consider a more accurate temperature/humidity sensor for future versions
