# ESP32-S3 Super Mini — Xiaozhi AI Firmware & Wiring Notes

## 1. Hardware Pin Mappings

### INMP441 Digital MEMS Microphone (I2S Input)
| INMP441 Pin | ESP32-S3 Super Mini Pin | Notes |
| :--- | :--- | :--- |
| `VDD` | `3V3` | Regulated 3.3 V logic supply |
| `GND` | `GND` | Common ground |
| `SCK` (BCLK) | `GPIO 4` *(verify against schematic)* | I2S Serial Clock |
| `WS` (LRC) | `GPIO 5` *(verify against schematic)* | I2S Word Select |
| `SD` | `GPIO 6` *(verify against schematic)* | I2S Serial Data |
| `L/R` | `GND` | Selects Left channel |

### MAX98357A Class-D Amplifier (I2S Output)
| MAX98357A Pin | ESP32-S3 Super Mini Pin | Notes |
| :--- | :--- | :--- |
| `VIN` | `5V` (from `LM2596` buck) | Amplifier power supply |
| `GND` | `GND` | Common ground |
| `BCLK` | `GPIO 15` *(verify against schematic)* | I2S Bit Clock |
| `LRC` | `GPIO 16` *(verify against schematic)* | I2S Left/Right Clock |
| `DIN` | `GPIO 7` *(verify against schematic)* | I2S Digital Audio Input |
| `Speaker + / -` | Speaker Terminals | 4 Ω / 8 Ω speaker output |

### 0.96" OLED Display (I2C)
| OLED Pin | ESP32-S3 Super Mini Pin | Notes |
| :--- | :--- | :--- |
| `VCC` | `3V3` | 3.3 V display power |
| `GND` | `GND` | Common ground |
| `SDA` | `GPIO 8` *(verify against schematic)* | I2C Data |
| `SCL` | `GPIO 9` *(verify against schematic)* | I2C Clock |

### Manual Control Push Buttons (×3)
| Button | ESP32-S3 Super Mini Pin | Function |
| :--- | :--- | :--- |
| `BTN 1` | `GPIO 1` *(verify against schematic)* | Wake / Manual Trigger |
| `BTN 2` | `GPIO 2` *(verify against schematic)* | Volume / Mode Control |
| `BTN 3` | `GPIO 3` *(verify against schematic)* | Reset / Interaction Control |

---

## 2. Power Isolation
* Two `3.7 V 18650` Li-ion cells in series (`~7.4 V`) feed an **`LM2596` DC-DC buck converter** stepped down to `5 V` for the `ESP32-S3 Super Mini` and `MAX98357A` amplifier.
* Keep the `ESP32-S3` audio ground tied cleanly to the `LM2596` output ground so motor switching on the `L298N` rail does not inject noise into the microphone or speaker.

---

## 3. Flashing & Wi-Fi Setup
1. Clone the upstream Xiaozhi repository: `https://github.com/78/xiaozhi-esp32`
2. Open `main/boards/` and configure the custom board pin header to match the GPIO assignments above.
3. Build and flash via **ESP-IDF** (`idf.py set-target esp32s3 && idf.py build flash`).
4. Connect to the `Xiaozhi-XXXX` Wi-Fi access point on your phone to enter your home Wi-Fi credentials.