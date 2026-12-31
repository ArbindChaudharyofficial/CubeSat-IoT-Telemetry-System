# CubeSat IoT Telemetry System

An ESP32 transmitter sends temperature, humidity, air sensor readings and obstacle alerts to a ground station over **433 MHz LoRa**. A second ESP32 serves a live dashboard over Wi-Fi, so a browser on the same network can display the readings without a cloud service.

[System architecture](#system-architecture) · [Dashboard](#ground-station-dashboard) · [Firmware](#firmware) · [Pin mapping](#gpio-mapping) · [3D models](#enclosure-and-parts)

| ESP32 transmitter · front | ESP32 transmitter · back | Ground station |
|:---:|:---:|:---:|
| ![Front of the CubeSat prototype](images/cubesat-prototype-transmitter-front.jpg) | ![Back of the CubeSat prototype](images/cubesat-prototype-transmitter-back.jpg) | ![ESP32 ground station and LoRa receiver](images/cubesat-prototype-receiver.jpg) |

## System architecture

![Signal path from the CubeSat sensors through two ESP32 boards and a LoRa link to the browser dashboard](hardware/circuit-diagrams/system-diagram.jpeg)

1. The transmitter reads a DHT11, the analog output of an MQ135 module and three infrared proximity sensors.
2. It groups readings into text packets and sends them through an SX1278 radio. The extended sketch adds a third packet with position, pressure, temperature and motion data.
3. The ground station parses the first two packet types, measures link quality and serves the dashboard. Only the ground station needs Wi-Fi.

## Ground station dashboard

![IoT dashboard showing environmental telemetry, obstacle alerts and LoRa link quality](images/iot-dashboard.jpeg)

The dashboard shows temperature in °C and °F, relative humidity, heat index, left/right/front obstacle states, a packet counter and link quality. RSSI reports received signal strength. SNR compares the signal with background noise.

**Reading the air sensor.** The transmitter reports the raw ADC value and voltage from the MQ135. Gas concentration and air quality index fields marked `-1` or `UNAVAILABLE` do not represent measured concentrations. Quantitative readings require appropriate sensors and calibration.

## Firmware

Use one transmitter sketch and the receiver sketch on separate boards.

| Sketch | Role | Main dependencies |
|---|---|---|
| [Primary transmitter](firmware/cubesattransmitter/cubesattransmitter.ino) | Samples the DHT11, MQ135 and three IR inputs. Sends `PKT` and `PKT2`. | SPI, LoRa, DHT |
| [Receiver and dashboard](firmware/cubesatreceiver/cubesatreceiver.ino) | Receives LoRa packets and hosts the dashboard. | SPI, LoRa, WiFi, WebServer, WebSocketsServer |
| [Extended transmitter](firmware/cubesat_extended/cubesat_extended.ino) | Adds NEO-6M GPS, BMP280, MPU6050 and LM35 readings in `PKT3`. | Primary dependencies plus Wire, Adafruit BMP280, Adafruit MPU6050 and TinyGPSPlus |

### Viewing the dashboard

1. Open the receiver sketch in Arduino IDE with ESP32 board support and the libraries listed above. Keep Wi-Fi credentials private when configuring the receiver locally.
2. Open the receiver's Serial Monitor at **115200 baud**. Once Wi-Fi connects, the receiver prints its local IP address.
3. On a device connected to the same network, open the printed HTTP address. The ESP32 serves the page on port **80** and sends live updates over WebSocket on port **81**.
4. With the transmitter running, watch the packet counter change and compare the three IR states with the sensor positions.

## Radio link and packets

Both sketches use the same LoRa settings at each end of the link.

| Radio | Frequency | Spreading factor | Bandwidth | Coding rate | Sync word |
|---|---:|---:|---:|---:|---:|
| SX1278 | 433 MHz | SF7 | 125 kHz | 4/5 | `0xF3` |

Packets use comma-separated key-value pairs. The prefix identifies the packet type.

| Prefix | Payload | Receiver support |
|---|---|---|
| `PKT` | Packet number, temperature, humidity, heat index, IR states, obstacle alert, raw ADC value and voltage | Parsed |
| `PKT2` | Additional gas fields with availability markers | Parsed |
| `PKT3` | GPS coordinates and altitude, pressure, temperature, acceleration and angular velocity | Extended transmitter only. Dashboard support is planned. |

## GPIO mapping

These values describe the ESP32 GPIO assignments in the sketches. The diagram illustrates data flow. For an individual build, compare the pin assignments with the board and module documentation.

| Board | Peripheral | Signal and ESP32 GPIO |
|---|---|---|
| Both | SX1278 SPI | SCK 18 · MISO 19 · MOSI 23 · CS 5 |
| Both | SX1278 control | RESET 14 · DIO0 2 |
| Transmitter | DHT11 | Data 4 |
| Transmitter | MQ135 | Analog input 34 |
| Transmitter | IR sensors | Left 25 · Right 26 · Front 27 · Active low |
| Extended transmitter | BMP280 and MPU6050 | I²C SDA 21 · SCL 22 |
| Extended transmitter | NEO-6M | UART2 RX 16 · TX 17 · 9600 baud |
| Extended transmitter | LM35 | Analog input 35 |

## Enclosure and parts

| Project file | Contents |
|---|---|
| [Middle enclosure](3d-models/CubeSat%20middle.stl) | STL model of the middle section |
| [Top enclosure](3d-models/CubeSat%20top.stl) | STL model of the top section |
| [Bill of materials](hardware/components/bill-of-materials.jpeg) | Components, specifications and reference photographs |

The parts list includes the 18650 cell, TP4056 charging module, AMS1117 regulator and optional solar panel. The ESP32-CAM is a separate camera subsystem. Its firmware is outside the scope of this repository.

## Development status

**Hardware testing is complete for the prototype.** The repository includes the primary and extended transmitter sketches, the receiver with its web dashboard, the system diagram and two enclosure models.

### Roadmap

- [ ] Add receiver support for `PKT3` and display GPS, pressure and motion data.
- [ ] Improve packet validation, Wi-Fi reconnection and timeout handling.
- [ ] Calibrate sensors and document performance measurements.
- [ ] Add historical logging and data export.
- [ ] Explore camera integration and power management for firmware v3.0.

## Author

**[Arbind Chaudhary](https://github.com/ArbindChaudharyofficial)**  
Diploma in Electronics Engineering · New Government Polytechnic, Patna, Bihar, India

This educational prototype explores satellite telemetry on the ground. It has no flight qualification or environmental monitoring certification.
