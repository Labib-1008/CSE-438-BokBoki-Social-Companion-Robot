<div align="center">

# 🤖 BokBoki: AI-Powered Social Companion Robot
### *"A little companion, a little more connection"*

[![University](https://img.shields.io/badge/University-University%20of%20Asia%20Pacific-1f4e78?style=for-the-badge)](https://www.uap-bd.edu/)
[![Microcontroller](https://img.shields.io/badge/ESP32--S3-Xiaozhi%20AI-00979D?style=for-the-badge&logo=espressif&logoColor=white)](https://github.com/78/xiaozhi-esp32)
[![Arduino](https://img.shields.io/badge/Arduino%20Nano-Ultrasonic%20Nav-00878F?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![Budget](https://img.shields.io/badge/Prototype%20Cost-Tk%203%2C876-2ea44f?style=for-the-badge)](#bill-of-materials--cost)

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
        OLED["0.96&quot; I2C OLED Display"]
        SPK["MAX98357A Amp + Speaker"]
        MOT["L298N + Dual TT Motors"]
    end

    MIC --> ESP
    BTN --> ESP
    ESP --> OLED
    ESP --> SPK

    US --> NANO
    NANO --> MOT
