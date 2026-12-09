<div align="center">
  <h1>UE Serial Input Bridge</h1>
  <p>
    <img src="https://img.shields.io/badge/Unreal_Engine_5.5+-74070D?style=for-the-badge&logo=unrealengine&logoColor=FCF7E9" alt="Unreal Engine 5.5+" />
    <img src="https://img.shields.io/badge/Blueprints-46462A?style=for-the-badge&logo=unrealengine&logoColor=FCF7E9" alt="Blueprints" />
    <img src="https://img.shields.io/badge/Arduino_%2F_ESP32-240B0C?style=for-the-badge&logo=arduino&logoColor=F3E3B2" alt="Arduino / ESP32" />
    <img src="https://img.shields.io/badge/Serial_Protocol-74070D?style=for-the-badge" alt="Serial Protocol" />
  </p>
  <p>
    <a href="README.pt-br.md"><strong>🇧🇷 Ler em Português</strong></a> •
    <a href="Docs/SerialInputBridge%20-%20Technical%20Documentation%20(EN).pdf"><strong>📄 Full Technical Guide (PDF)</strong></a>
  </p>
</div>

---

### Overview

**UE Serial Input Bridge** is a modular, decoupled architecture for **Unreal Engine 5.5+** designed to translate raw serial streams from microcontrollers (Arduino, ESP32, STM32) into structured gameplay events.

Built on top of the open-source [SerialCOM Plugin](https://github.com/videofeedback/Unreal_Engine_SerialCOM_Plugin) (which handles low-level COM port I/O), this project encapsulates packet framing (`@...#`), token parsing, axis calibration, and bidirectional hardware feedback inside a single reusable Actor Component: **`BPC_SerialReader`**.

---

### Key Features

* **Stream Framing & Buffering:** Accumulates incoming serial chunks and slices complete packets using configurable start (`@`) and end (`#`) delimiters, preventing partial reads or concatenated message corruption.
* **Tag-Based Event Routing:** Parses delimited payloads (`@<TAG>,<VAL1>,<VAL2>#`) and routes them via `Switch on String` into typed **Event Dispatchers** (`OnContinuousAxisUpdated`, `OnActionTriggered`, `OnSecondaryActionTriggered`, `OnAnalogValueUpdated`).
* **Built-In Axis Conditioning:** Inspector-exposed **Offset**, **Deadzone**, and **Sensitivity** parameters for smoothing noisy analog or IMU (MPU6050) readings.
* **Bidirectional Feedback (`Unreal → Hardware`):** Exposes `SendByteToHardware(StateByte)` to trigger physical actuators (vibration motors, LEDs, relays) directly from gameplay Blueprints.
* **Plug-and-Play Reference Setup:** Includes a ready-to-run `BP_FirstPersonCharacter` demo and a non-blocking Arduino sketch (`Firmware/SerialInputBridge_Example/SerialInputBridge_Example.ino`).

---

### Blueprint Architecture

| Core Component (`BPC_SerialReader`) | Gameplay Integration (`BP_FirstPersonCharacter`) |
| :---: | :---: |
| <img src="Docs/images/framing-router.png" alt="Serial Polling, Framing and Tag Routing" /> | <img src="Docs/images/character-bindings.png" alt="Character Event Dispatcher Bindings" /> |
| <sub><strong>Framing & Tag Routing:</strong> Accumulates serial bytes, slices packets between <code>@</code> and <code>#</code>, and routes tags via <code>Switch on String</code>.</sub> | <sub><strong>Decoupled Gameplay Events:</strong> Binds typed Event Dispatchers directly to character movement, jumping, and sensor readout.</sub> |

---

### Repository Structure

| Path | Description |
| :--- | :--- |
| **`Content/`** | Unreal Engine 5.5+ assets including `BPC_SerialReader` and the `BP_FirstPersonCharacter` demo. |
| **`Firmware/SerialInputBridge_Example/`** | Non-blocking Arduino `.ino` sketch implementing MPU6050 tilt (`@M`), digital/analog inputs (`@S`), and serial feedback. |
| **`Docs/`** | Complete 11-page architectural manuals in [English (PDF)](Docs/SerialInputBridge%20-%20Technical%20Documentation%20(EN).pdf) and [Portuguese (PDF)](Docs/SerialInputBridge%20-%20Documentação%20Técnica%20(PT-BR).pdf). |

---

### Quick Start

1. **Install the SerialCOM Dependency:** Clone or download the [Unreal_Engine_SerialCOM_Plugin](https://github.com/videofeedback/Unreal_Engine_SerialCOM_Plugin) into `Plugins/SerialCOM/` at the root of this project.
2. **Rebuild for UE 5.5+:** Double-click `SerialInputBridge.uproject` and click **Yes** when prompted to rebuild the `SerialCOM` module for your engine version.
3. **Upload Example Firmware:** Flash `Firmware/SerialInputBridge_Example/SerialInputBridge_Example.ino` to your Arduino Uno/Nano at **9600 baud**.
4. **Connect & Play:** Plug in your board via USB and press **Play** — `BPC_SerialReader` automatically detects and opens the available COM port (you only need to override `PortNum` manually if multiple serial devices are connected simultaneously).

---

### Credits & Acknowledgments

* **SerialCOM Plugin:** Low-level serial port communication provided by [FusionLabz / videofeedback](https://github.com/videofeedback/Unreal_Engine_SerialCOM_Plugin) (MIT License).
* **Architecture & Documentation:** Designed and maintained by [Giovana Mocelin Costa (`gaiakaa`)](https://github.com/gaiakaa).
