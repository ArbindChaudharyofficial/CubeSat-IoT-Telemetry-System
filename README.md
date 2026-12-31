\# 🛰️ CubeSat IoT Telemetry System



\### Embedded Systems · Wireless Telemetry · Environmental Monitoring · Internet of Things



!\[Platform](https://img.shields.io/badge/Platform-ESP32-00979D?style=for-the-badge)

!\[LoRa](https://img.shields.io/badge/LoRa-433MHz-FF6F00?style=for-the-badge)

!\[Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge)

!\[IoT](https://img.shields.io/badge/Technology-IoT-00A86B?style=for-the-badge)

!\[Status](https://img.shields.io/badge/Status-Prototype-orange?style=for-the-badge)



\---



\## 📡 Project Overview



The \*\*CubeSat IoT Telemetry System\*\* is an educational engineering prototype designed to explore satellite-inspired communication, embedded systems, environmental monitoring, wireless telemetry, and real-time IoT data visualization.



The system integrates an ESP32-based transmitter, multiple environmental sensors, LoRa wireless communication, and a ground station receiver equipped with a web-based monitoring dashboard.



The project demonstrates the integration of hardware, embedded firmware, wireless networking, web technologies, and custom 3D enclosure design into a unified telemetry platform.



\## 🚀 Project Objectives



\- Explore CubeSat-inspired telemetry architecture.

\- Implement wireless communication using LoRa technology.

\- Monitor environmental and proximity sensor parameters.

\- Develop a real-time IoT monitoring dashboard.

\- Integrate embedded hardware with web technologies.

\- Design a modular and expandable telemetry platform.

\- Explore custom 3D enclosure development.



\---



\## 📸 Project Gallery



\### CubeSat Transmitter — Front View



!\[CubeSat Transmitter Front](images/cubesat-prototype-transmitter-front.jpg)



\### CubeSat Transmitter — Back View



!\[CubeSat Transmitter Back](images/cubesat-prototype-transmitter-back.jpg)



\### Ground Station Receiver



!\[Ground Station Receiver](images/cubesat-prototype-receiver.jpg)



\---



\## ⚡ Key Features



| Feature | Description |

|---|---|

| Wireless Telemetry | LoRa-based data communication |

| Environmental Monitoring | Temperature and humidity sensing |

| Air Quality Monitoring | MQ135 analog sensor measurements |

| Obstacle Detection | Multiple IR proximity sensors |

| Real-Time Dashboard | Web-based telemetry visualization |

| Signal Monitoring | RSSI and SNR measurements |

| Extended Telemetry | GPS, pressure and motion sensing firmware |

| Modular Architecture | Independent transmitter and receiver modules |

| 3D Enclosure | Custom STL enclosure models |

| Expandability | Architecture designed for future sensor integration |



\---



\## 🏗️ System Architecture



!\[System Architecture](hardware/circuit-diagrams/system-diagram.jpeg)



The system is organized into four primary subsystems:



\### 1. CubeSat Transmitter



Responsible for sensor data acquisition, processing, telemetry packet generation, and wireless transmission.



\### 2. LoRa Communication



Provides wireless telemetry communication between the transmitter and the ground station receiver.



\### 3. Ground Station Receiver



Receives telemetry packets, processes sensor information, monitors signal quality, and provides data to the web dashboard.



\### 4. IoT Monitoring Dashboard



Displays received environmental parameters, obstacle detection information, and communication statistics through a web interface.



The architecture diagram represents the firmware-defined design. Physical electrical connections require independent hardware verification.



\---



\## 🖥️ Real-Time IoT Dashboard



!\[IoT Dashboard](images/iot-dashboard.jpeg)



The dashboard provides a centralized interface for monitoring telemetry information received from the CubeSat transmitter.



\### Dashboard Parameters



\- Temperature in Celsius and Fahrenheit

\- Relative humidity

\- Heat index

\- Analog air quality readings

\- Sensor voltage

\- IR proximity sensor status

\- Obstacle detection alerts

\- Received Signal Strength Indicator (RSSI)

\- Signal-to-Noise Ratio (SNR)

\- Telemetry packet counter



The dashboard uses Wi-Fi and WebSocket communication for live data updates.



\---



\## 🔧 Hardware Components



| Component | Model | Function |

|---|---|---|

| Microcontroller | ESP32 | Data processing and communication |

| Camera Module | ESP32-CAM OV2640 | Independent camera subsystem |

| LoRa Module | SX1278 | Wireless telemetry |

| GPS Module | NEO-6M | Geographic positioning |

| Pressure Sensor | BMP280 | Atmospheric pressure sensing |

| Motion Sensor | MPU6050 | Acceleration and angular velocity |

| Temperature Sensor | LM35 | Analog temperature sensing |

| Gas Sensor | MQ135 | Analog air quality monitoring |

| Humidity Sensor | DHT11 | Temperature and humidity |

| Proximity Sensor | IR Sensor | Obstacle detection |

| Battery | 18650 Li-ion | Power subsystem |

| Charging Module | TP4056 | Battery charging subsystem |

| Voltage Regulator | AMS1117 | Voltage regulation |

| Solar Panel | 6V / 1A | Auxiliary power concept |

| Antenna | 433 MHz | Radio communication |

| Switch | SPST | Power control |

| PCB | Prototype Board | Component integration |



\### Bill of Materials



!\[Bill of Materials](hardware/components/bill-of-materials.jpeg)



\---



\## 📶 LoRa Communication Configuration



| Parameter | Configuration |

|---|---|

| Communication Module | SX1278 |

| Operating Frequency | 433 MHz |

| Spreading Factor | SF7 |

| Signal Bandwidth | 125 kHz |

| Coding Rate | 4/5 |

| Sync Word | 0xF3 |

| Communication Interface | SPI |

| Serial Baud Rate | 115200 |

| Telemetry Format | Key-value packets |



\### Telemetry Packet Architecture



| Packet | Purpose |

|---|---|

| PKT | Primary environmental and proximity telemetry |

| PKT2 | Additional air quality and sensor information |

| PKT3 | Extended GPS, pressure and motion telemetry |



PKT3 dashboard integration is planned for a future firmware release.



\---



\## 💻 Firmware Architecture



The firmware is organized into three independent modules for modular development, maintainability, and future expansion.



\### Transmitter Firmware



Responsible for sensor data acquisition, processing, telemetry packet generation, and LoRa communication.



\[View Transmitter Source Code](firmware/cubesattransmitter/cubesattransmitter.ino)



\### Receiver Firmware



Responsible for wireless packet reception, telemetry processing, signal monitoring, Wi-Fi communication, and real-time dashboard visualization.



\[View Receiver Source Code](firmware/cubesatreceiver/cubesatreceiver.ino)



\### Extended Transmitter Firmware



Provides additional firmware capabilities for GPS positioning, atmospheric pressure, motion sensing, and analog temperature measurements.



\[View Extended Firmware](firmware/cubesat\_extended/cubesat\_extended.ino)



The transmitter firmware is designed to support the receiver communication protocol. Compilation and physical hardware validation are completed.



\---



\## 🧊 3D Enclosure Design



The project includes custom STL models representing the CubeSat enclosure design.



| Model | File |

|---|---|

| CubeSat Middle Section | \[View STL](3d-models/CubeSat%20middle.stl) |

| CubeSat Top Section | \[View STL](3d-models/CubeSat%20top.stl) |



These models are available for visualization, mechanical design exploration, and future enclosure development.



\---



\## 🛠️ Technologies \& Tools



\### Embedded Systems



!\[ESP32](https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge\&logo=espressif\&logoColor=white)

!\[Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge\&logo=arduino\&logoColor=white)

!\[C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge\&logo=cplusplus\&logoColor=white)



\### Web Technologies



!\[HTML5](https://img.shields.io/badge/HTML5-E34F26?style=for-the-badge\&logo=html5\&logoColor=white)

!\[CSS3](https://img.shields.io/badge/CSS3-1572B6?style=for-the-badge\&logo=css3\&logoColor=white)

!\[JavaScript](https://img.shields.io/badge/JavaScript-F7DF1E?style=for-the-badge\&logo=javascript\&logoColor=black)



\### Communication Technologies



\- LoRa

\- Wi-Fi

\- WebSocket

\- SPI

\- I2C

\- UART

\- Analog and Digital Sensor Interfaces



\### Engineering \& Development



\- Embedded firmware development

\- Sensor integration

\- Wireless communication

\- IoT dashboard development

\- Electronics prototyping

\- 3D CAD modeling

\- Git and GitHub



\---



\## 📂 Repository Structure



```text

CubeSat-IoT-Telemetry-System/

│

├── firmware/

│   ├── cubesattransmitter/

│   │   └── cubesattransmitter.ino

│   ├── cubesatreceiver/

│   │   └── cubesatreceiver.ino

│   └── cubesat\_extended/

│       └── cubesat\_extended.ino

│

├── hardware/

│   ├── circuit-diagrams/

│   │   └── system-diagram.jpeg

│   └── components/

│       └── bill-of-materials.jpeg

│

├── 3d-models/

│   ├── CubeSat middle.stl

│   └── CubeSat top.stl

│

├── images/

│   ├── cubesat-prototype-receiver.jpg

│   ├── cubesat-prototype-transmitter-back.jpg

│   ├── cubesat-prototype-transmitter-front.jpg

│   └── iot-dashboard.jpeg

│

└── README.md

```



\---



\## 📋 Development Status



| Module | Status |

|---|---|

| Physical Prototype | Developed |

| Transmitter Firmware | Available |

| Receiver Firmware | Available |

| IoT Dashboard | Available |

| Extended Sensor Firmware | Available |

| Extended Dashboard Integration | Planned |

| 3D Enclosure Models | Available |

| Hardware Documentation | Available |

| Firmware V3.0 | Planned |



\---



\## 🔍 Technical Considerations



\- Hardware testing has been completed.

\- GPIO assignments require verification against physical hardware.

\- Accurate gas concentration measurements require suitable sensors and calibration.

\- Unavailable gas measurements may currently be represented by -1.

\- Extended telemetry requires additional receiver and dashboard integration.

\- ESP32-CAM operates as a separate subsystem; its firmware is not included.

\- The architecture diagram is intended for technical documentation rather than verified electrical assembly.



\---



\## 🔮 Future Development



\- \[ ] Firmware V3.0

\- \[ ] GPS dashboard integration

\- \[ ] Atmospheric pressure visualization

\- \[ ] Motion and orientation visualization

\- \[ ] Improved sensor calibration

\- \[ ] Advanced packet validation

\- \[ ] Wi-Fi automatic reconnection

\- \[ ] Historical telemetry logging

\- \[ ] Data export functionality

\- \[ ] Camera subsystem integration

\- \[ ] Improved power management

\- \[ ] Additional performance testing



\---



\## 🎓 Learning Outcomes



This project explores practical engineering concepts across multiple technical domains:



\- Embedded systems architecture

\- Microcontroller programming

\- Wireless data communication

\- Sensor interfacing and integration

\- Telemetry packet design

\- Real-time web visualization

\- Electronics prototyping

\- Mechanical enclosure design

\- Technical documentation

\- System-level integration



\---



\## 👨‍💻 Author



\### Arbind Chaudhary



\*\*Electronics Engineering | Embedded Systems | IoT | Web Development\*\*



Diploma in Electronics Engineering



New Government Polytechnic, Patna, Bihar, India.



\[!\[GitHub](https://img.shields.io/badge/GitHub-ArbindChaudharyOfficial-181717?style=for-the-badge\&logo=github)](https://github.com/ArbindChaudharyofficial)



\---



\## Disclaimer



This project is an educational CubeSat-inspired engineering prototype intended for research, learning, and experimentation. It is not a flight-qualified satellite or a certified environmental monitoring system.



\---



\*\*Exploring the intersection of electronics, embedded intelligence, wireless communication, and connected technologies.\*\*

