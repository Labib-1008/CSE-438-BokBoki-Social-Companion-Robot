<div align="center">

# 🤖 BokBoki: AI-Powered Social Companion Robot
### *"A little companion, a little more connection"*

[![University](https://img.shields.io/badge/University-University%20of%20Asia%20Pacific-1f4e78?style=for-the-badge)](https://www.uap-bd.edu/)
[![Microcontroller](https://img.shields.io/badge/ESP32--S3-Xiaozhi%20AI-00979D?style=for-the-badge&logo=espressif&logoColor=white)](https://github.com/78/xiaozhi-esp32)
[![Arduino](https://img.shields.io/badge/Arduino%20Nano-Ultrasonic%20Nav-00878F?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![Budget](https://img.shields.io/badge/Prototype%20Cost-Tk%203%2C876-2ea44f?style=for-the-badge)](#-hardware--pin-interfaces)

**A low-cost, tabletop conversational and mobile companion robot designed to ease daytime solitude for homemakers and mothers.**

[Architecture](#-system-architecture) • [Hardware & Wiring](#-hardware--pin-interfaces) • [Installation](#-quick-start--setup) • [Evaluation](#-survey--evaluation-highlights) • [Team](#-team-bugbuggy)

</div>

---

## 🌟 Overview

Voice assistants answer commands, yet remain passive objects on a table without physical presence or expressive attention. Meanwhile, existing companion robots are expensive research platforms built outside the local Bangladeshi context.

**BokBoki** (from the Bangla word for *"chatter"*) bridges this gap by combining **cloud-powered natural voice conversation**, **expressive OLED visual feedback**, and **gentle proximity-based movement** in a compact, locally buildable prototype costing **Tk 3,876**.

### Key Capabilities
* 🗣️ **Natural Voice Companionship:** Captures speech via an `INMP441` digital MEMS microphone and streams audio over Wi-Fi to the open-source **Xiaozhi AI** platform for spoken LLM replies.
* 😊 **Expressive Visual Feedback:** Displays real-time listening, thinking, speaking states, and facial expressions on a `0.96"` I2C OLED display.
* 🛞 **Safe Proximity Movement:** Uses an `HC-SR04` ultrasonic sensor to gently approach a nearby user (`7–15 cm`), step back if too close (`≤ 7 cm`), and stay safely stationary when no one is in range.
* 🔋 **Dual-Rail Portable Power:** Powered by two `3.7 V 18650` Li-ion cells with an `LM2596` buck converter isolating sensitive audio logic from motor current noise.

---

## 🏗️ System Architecture

BokBoki divides processing across two independent microcontrollers to keep audio clear and motor response deterministic:

```mermaid
flowchart LR
    subgraph IN["📥 Input Sensors"]
        MIC["INMP441 I2S Mic"]
        BTN["3x Push Buttons"]
        US["HC-SR04 Ultrasonic"]
    end

    subgraph PROC["🧠 Dual-Controller Processing"]
        ESP["ESP32-S3 Super Mini<br/>(Xiaozhi AI + Wi-Fi)"]
        NANO["Arduino Nano<br/>(NewPing + PWM Logic)"]
    end

    subgraph OUT["📤 Output Actuators"]
        OLED["0.96 in. I2C OLED Display"]
        SPK["MAX98357A Amp + Speaker"]
        MOT["L298N + Dual TT Motors"]
    end

    MIC --> ESP
    BTN --> ESP
    ESP --> OLED
    ESP --> SPK

    US --> NANO
    NANO --> MOT
```

### Proximity Movement Logic (`50 ms` Polling Loop)

```mermaid
graph TD
    A["Read Distance d (cm) via NewPing"] --> B{"d == 0 or d > 15 cm"}
    A --> C{"7 cm < d <= 15 cm"}
    A --> D{"d <= 7 cm"}
    B -->|No target / Out of range| E["🛑 STOP"]
    C -->|Comfortable social zone| F["⬆️ MOVE FORWARD"]
    D -->|Personal space threshold| G["⬇️ MOVE BACKWARD"]
```

---

## 🔌 Hardware & Pin Interfaces

| Subsystem | Component | Interface | Role in BokBoki |
| :--- | :--- | :--- | :--- |
| **Conversation** | `ESP32-S3 Super Mini` | Wi-Fi, I2S, I2C | Runs Xiaozhi AI client & manages audio/display |
| **Conversation** | `INMP441 Microphone` | `I2S` (`SCK, WS, SD`) | Digital voice capture |
| **Conversation** | `MAX98357A Amplifier` | `I2S` (`BCLK, LRC, DIN`) | Class-D audio amplification to speaker |
| **Conversation** | `0.96" OLED Display` | `I2C` (`SDA, SCL`) | Status indicators & animated expressions |
| **Conversation** | `Push Buttons (×3)` | `Digital GPIO` | Manual wake/interaction controls |
| **Movement** | `Arduino Nano` | `Digital / PWM` | Real-time distance polling & motor control |
| **Movement** | `HC-SR04 Ultrasonic` | `Digital` (`Trig, Echo`) | Front obstacle/user distance sensing (`50 ms`) |
| **Movement** | `L298N Motor Driver` | `PWM` (`ENA, ENB`) + `IN1–IN4` | Bidirectional speed control for 2× TT gear motors |
| **Power** | `2× 18650 Cells + LM2596` | `7.4 V` Raw / Regulated Rail | Isolates logic/audio supply from motor current |

---

## 📁 Repository Structure

```text
BokBoki-Social-Companion-Robot/
├── 📂 firmware/
│   ├── 📂 arduino_movement/
│   │   └── sketch_bokboki.ino          # HC-SR04 ultrasonic & L298N motor control firmware
│   └── 📂 esp32_conversation/
│       └── xiaozhi_config_notes.md     # Pin mappings & Xiaozhi AI configuration guide
├── 📂 hardware/
│   ├── 📂 circuits/
│   │   ├── main_controller_circuit.png # Cirkit Designer ESP32-S3 schematic
│   │   └── movement_circuit.png        # Cirkit Designer Arduino Nano schematic
│   └── 📂 3d_chassis/
│       └── chassis_views.png           # Top, bottom & perspective 3D chassis renders
├── 📂 docs/
│   ├── BokBoki_Report_LaTeX.pdf        # Complete UAP CSE Project Report
│   ├── embedded_block_diagram.png      # High-level system block diagram
│   └── 📂 workflow_diagrams/
│       ├── main_workflow.png
│       └── movement_decision.png
└── 📂 evaluation/
    ├── survey1_requirements.csv        # Pre-design user needs survey (n = 16)
    └── survey2_performance.csv         # Post-prototype user testing survey (n = 8)
```

---

## 🚀 Quick Start & Setup

<details>
<summary><b>1️⃣ Flash Movement Firmware (Arduino Nano)</b></summary>

1. Open `firmware/arduino_movement/sketch_bokboki.ino` in **Arduino IDE**.
2. Go to **Sketch → Include Library → Manage Libraries...**, search for **`NewPing`**, and install it.
3. Select **Board:** `Arduino Nano` (and `ATmega328P (Old Bootloader)` if using a CH340 clone).
4. Click **Upload**. Verify via Serial Monitor (`9600` / `115200` baud) that distances update every `50 ms`.

</details>

<details>
<summary><b>2️⃣ Configure Conversation Firmware (ESP32-S3 Super Mini)</b></summary>

1. Clone or download the upstream [78/xiaozhi-esp32](https://github.com/78/xiaozhi-esp32) repository.
2. Map the `INMP441` (I2S Mic), `MAX98357A` (I2S Amp), `SSD1306 0.96" OLED` (I2C), and push-button pins according to `hardware/circuits/main_controller_circuit.png`.
3. Build and flash using **ESP-IDF** or **PlatformIO**, then connect the device to Wi-Fi via its captive portal.

</details>

---

## 📊 Survey & Evaluation Highlights

### Pre-Design Requirements Survey (`n = 16`)
* **93.8%** of respondents at least sometimes wish they had someone to talk to during the day.
* **81.3%** spend **4+ hours alone** at home daily and preferred a **medium, tabletop-sized** companion.
* **87.5%** ranked **conversation** and **daily reminders** as the most valuable features.
* **93.8%** emphasized strict privacy (never sharing personal information), and **62.5%** prefer initiating conversations themselves rather than being interrupted.

### Post-Testing Performance Survey (`n = 8`)
| Evaluation Metric | Top-Two Box Score | Breakdown |
| :--- | :---: | :--- |
| **Overall Interaction Experience** | **100%** | 50.0% Excellent • 50.0% Good |
| **Question Understanding** | **100%** | 50.0% Very Well • 50.0% Well |
| **Response Relevance & Accuracy** | **100%** | 62.5% Very Satisfied • 37.5% Satisfied |
| **Response Speed** | **87.5%** | 25.0% Very Fast • 62.5% Fast • 12.5% Acceptable |

---

## 🗺️ Roadmap & Future Improvements
* [ ] **Unified Single-Controller Architecture:** Merge motor control onto the `ESP32-S3` (or link controllers via UART) so BokBoki turns toward the speaker and pauses movement while listening, reducing cost toward **< Tk 3,000**.
* [ ] **Voice Reminders:** Add scheduled spoken reminders (requested by `87.5%` of survey respondents).
* [ ] **Hardware Privacy Controls:** Integrate a physical microphone cut-off switch and one-click conversation history deletion.
* [ ] **Bangla Persona & Enclosure:** Fine-tune conversational warmth in Bangla and add a minimalist, friendly outer shell.

---

## 👥 Team BugBuggy

Developed in the **Department of Computer Science & Engineering, University of Asia Pacific (UAP)** (November 2026).

| Member | Student ID | Primary Contributions |
| :--- | :---: | :--- |
| **MD. Fairuz Anam** | `23101122` | Main controller circuit, hardware integration, 3D chassis design, physical assembly & demo |
| **MD Asadullah** | `23101126` | Project ideation, movement/power hardware selection & movement subsystem circuit |
| **Nabiha Afrin** | `23101125` | Literature review, Survey 1 & Survey 2 design/analysis & user-centered evaluation |
| **Faiaz Masnun Labib** | `23101128` | System architecture diagrams, workflow/pseudocode, Xiaozhi firmware exploration & Arduino movement code |

> **Supervised by:** **Dr. Nazmun Nahid**, Assistant Professor, Department of CSE, University of Asia Pacific.
````[cite: 3, 4, 8, 10, 11, 15, 16, 17, 19, 20, 21, 22, 24, 26, 27, 29, 30, 31, 32, 34, 35, 36, 37]

**Quick tip:** Click the **Copy** button in the top-right corner of the box above (seen in your screenshot), paste it into `README.md` in VS Code or on GitHub, and make sure the file starts directly with `<div align="center">` (without any ```` ```markdown ```` wrapper around the whole file).
