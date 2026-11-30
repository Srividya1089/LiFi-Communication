# Li-Fi Communication (PC to LCD)

![Status](https://img.shields.io/badge/Status-Completed%20Prototype-brightgreen)
![Platform](https://img.shields.io/badge/Platform-Dual%20Arduino%20Uno%20R3-00979D?logo=arduino&logoColor=white)
![Domain](https://img.shields.io/badge/Domain-Optoelectronics%20%7C%20VLC%20Communication-6F42C1)
![Milestone](https://img.shields.io/badge/Built-Diploma%20Industrial%20Training-blue)

> A simplex Visible Light Communication (Li-Fi) prototype that transmits real-time alphanumeric text from a PC Serial Monitor to a 16×2 I2C LCD using high-speed optical On-Off Keying (OOK) modulation.

![Assembled Li-Fi Transmitter and Receiver Prototype](Hardware_Module.jpg)

## Project Overview & Scope
Traditional Radio Frequency (RF) wireless systems face spectrum congestion, electromagnetic interference (EMI), and signal leakage through walls. Built during 6th-semester industrial training, this project implements a point-to-point **Simplex Li-Fi Link** across the unregulated visible light spectrum (400–800 THz) to demonstrate interference-free, line-of-sight digital communication suitable for RF-restricted environments such as hospitals, aircraft cabins, and underground mines.

- **Completed:** Full hardware fabrication of separate Transmitter and Receiver modules soldered onto dual Zero PCBs, custom MOSFET LED current-driver stage, solar-panel + LM358 optical comparator receiver, and Embedded C OOK modulation/demodulation firmware.
- **Measured Performance:** Verified accurate text reconstruction on the 16×2 I2C LCD with **zero character loss at 10–20 cm** line-of-sight under indoor ambient lighting.
- **Purpose:** Demonstrates end-to-end physical-layer wireless communication—bridging microcontroller firmware, power switching, analog signal conditioning, and optical transmission.

### RF (Wi-Fi) vs. Li-Fi (VLC) Trade-offs

| Parameter | RF Communication (Wi-Fi) | Li-Fi Communication (VLC) |
| :--- | :--- | :--- |
| **Carrier Medium** | Radio Waves | Visible Light (400–800 THz) |
| **Spectrum Availability** | Limited & heavily congested | Unregulated (~10,000× wider than RF) |
| **Physical Layer Security** | Low (penetrates walls) | High (confined to illuminated Line-of-Sight) |
| **EMI Risk** | High (unsuitable for mines/hospitals) | Zero (safe around medical & industrial electronics) |
| **Deployment** | Dedicated RF infrastructure | Dual-utility via existing LED lighting |

## Mechanical & Hardware Build
- **Transmitter Switching Stage:** An Arduino Uno R3 drives the gate of an `IRF540N` N-Channel MOSFET via Digital Pin 3 through a `330 Ω` gate-protection resistor and a `10 kΩ` pull-down resistor (ensuring crisp turn-off). Four `330 Ω` resistors wired in parallel (~82.5 Ω, 1W equivalent) safely limit current from the 9V rail to the high-power **3W White LED**.
- **Optical Detector & Conditioning Stage:** A **5V Solar Panel** serves as a wide-area photodetector paired with a parallel `1 kΩ` drain resistor to rapidly discharge cell capacitance and sharpen pulse edges.
- **Threshold Comparator:** An **LM358 Dual Op-Amp** compares the solar panel output (Pin 3) against an adjustable reference voltage from a `10 kΩ` potentiometer (Pin 2), rejecting steady ambient room light and outputting clean 5V logic pulses (Pin 1) to the receiver Arduino.
- **Display & Prototyping:** Both nodes are soldered onto dedicated **Zero PCBs** powered by 9V batteries, with the receiving Arduino driving a **16×2 LCD** over a two-wire `PCF8574` I2C backpack (`A4`/`A5`).

## System Architecture

![Li-Fi System Block Diagram](Block_Diagram.png)

    [ PC Serial Monitor ] ──► USB ──► [ Arduino Uno (Tx) ] ──► [ IRF540N MOSFET ] ──► [ 3W White LED ]
                                                                                              │
                                                                              Visible Light (OOK Channel)
                                                                                              │
                                                                                              ▼
    [ 16x2 I2C LCD ] ◄── I2C (A4/A5) ◄── [ Arduino Uno (Rx) ] ◄── D2 ◄── [ LM358 Stage ] ◄── [ 5V Solar Panel ]

## Bill of Materials (BOM)

| Component | Qty | Function / Role |
| :--- | :---: | :--- |
| **Arduino Uno R3 (ATmega328P)** | 2 | Transmitter OOK modulator (Tx) and receiver demodulator (Rx) |
| **IRF540N N-Channel MOSFET** | 1 | High-speed current switch driving the 3W LED from the 9V rail |
| **High-Power 3W White LED** | 1 | Optical carrier emitter converting digital pulses to light |
| **5V Solar Panel** | 1 | High-surface-area photodetector capturing incident optical pulses |
| **LM358 Dual Op-Amp IC** | 1 | Comparator / signal conditioner filtering ambient optical noise |
| **16×2 LCD with PCF8574 I2C Module** | 1 | Real-time display for reconstructed alphanumeric messages |
| **10 kΩ Potentiometer** | 1 | Calibrates LM358 comparator threshold for ambient light conditions |
| **Resistors (`330 Ω` ×5, `10 kΩ` ×1, `1 kΩ` ×1)** | 7 | Gate protection, pull-down, 4× parallel LED limiter, and solar drain |
| **Zero PCBs, 9V Batteries & Snap Connectors** | 2 sets | Permanent soldered prototyping boards and untethered power |

## Hardware Pin Mapping

### Transmitter Module (Tx)
| Component | Pin / Terminal | Connection Point | Purpose |
| :--- | :---: | :--- | :--- |
| **Arduino Uno (Tx)** | `D3` | `330 Ω` Gate Resistor → `IRF540N` Gate (Pin 1) | OOK modulated signal output |
| **IRF540N MOSFET** | `Gate` (Pin 1) | `10 kΩ` Pull-Down Resistor → Common `GND` | Prevents floating gate / ensures crisp OFF state |
| **IRF540N MOSFET** | `Drain` (Pin 2) | `3W LED (-)` Cathode | Low-side current switching |
| **IRF540N MOSFET** | `Source` (Pin 3) | Common `GND` | Ground return |
| **4× `330 Ω` Parallel Bundle** | End 1 / End 2 | `9V Battery (+)` → `3W LED (+)` Anode | 1W-rated LED current limiting |
| **9V Battery (Tx)** | `(-)` | Common `GND` (shared with Arduino `GND`) | Shared reference rail |

### Receiver Module (Rx)
| Component | Pin / Terminal | Connection Point | Purpose |
| :--- | :---: | :--- | :--- |
| **5V Solar Panel** | `(+)` / `(-)` | `LM358` Pin 3 (Non-Inverting) & Common `GND` | Optical-to-electrical signal capture |
| **`1 kΩ` Drain Resistor** | Across Panel | Parallel between Solar `(+)` and `GND` | Discharges panel capacitance for sharper edges |
| **`10 kΩ` Potentiometer** | Left / Wiper / Right | `5V` / `LM358` Pin 2 (Inverting) / `GND` | Ambient light threshold calibration |
| **LM358 Op-Amp** | `Pin 8` / `Pin 4` | Arduino `5V` / Common `GND` | Comparator power supply |
| **LM358 Op-Amp** | `Pin 1` (Output) | Arduino Uno (Rx) `D2` | Squared 5V digital pulse output |
| **16×2 I2C LCD** | `SDA` / `SCL` | Arduino `A4` / `A5` | I2C display bus (`0x27` / `0x3F`) |
| **16×2 I2C LCD** | `VCC` / `GND` | Arduino `5V` / Common `GND` | Display power |
| **9V Battery (Rx)** | `(+)` / `(-)` | Arduino `Vin` (or Barrel Jack) / Common `GND` | Portable receiver supply |

## Firmware & Software Workflow
1. **Serial Capture (Tx):** The transmitter Arduino reads incoming ASCII characters from the PC over USB Serial at **9600 baud**.
2. **OOK Modulation (Tx):** Each byte is serialized LSB-first over 8 bit periods (`bitDelay = 10 ms`), switching Digital Pin 3 (`HIGH` = LED ON, `LOW` = LED OFF).
3. **Signal Conditioning (Rx):** The solar panel + LM358 stage strips out steady room lighting (tuned via the `10 kΩ` pot) and delivers crisp digital pulses to `D2`.
4. **Demodulation & Display (Rx):** Upon detecting a rising edge, the receiver delays by half a bit period (`bitDelay / 2`) for mid-bit sampling, reconstructs the 8-bit character, and prints it onto the 16×2 I2C LCD with automatic line wrapping.

## Setup & Usage
1. Install the **`LiquidCrystal_I2C`** library in the Arduino IDE Library Manager.
2. Flash `src/transmitter.ino` to the Transmitter Arduino Uno and `src/receiver.ino` to the Receiver Arduino Uno.
3. Align the 3W LED facing the 5V solar panel (~10–20 cm apart) and adjust the `10 kΩ` potentiometer until idle ambient room light stays cleanly `LOW` at LM358 Pin 1.
4. Open the Arduino IDE **Serial Monitor** on the Tx port (`9600 baud`), type a message, and press **Enter** to see it appear on the LCD.

## Known Limitations & Future Scope
- **Framing & Sync:** Adding a dedicated start bit, parity/CRC check, and Manchester encoding (or hardware timer interrupts) would eliminate bit-drift on characters starting with `0` and push data rates from 100 bps into the kbps range.
- **Optical Range & Photodetector Speed:** Replacing the high-capacitance solar panel with a fast PIN photodiode + transimpedance amplifier (TIA) and collimating optics would increase both range and bandwidth.
- **Full-Duplex Link:** Duplicating the emitter/detector pair at both nodes enables bidirectional Li-Fi communication.

## Repository Structure

    LiFi-Communication/
    ├── src/
    │   ├── transmitter.ino        # PC Serial-to-OOK optical transmitter firmware
    │   └── receiver.ino           # OOK optical demodulator and 16x2 I2C LCD firmware
    ├── Hardware_Module.jpg        # Dual Zero-PCB assembled Tx & Rx hardware
    ├── Block_Diagram.png          # End-to-end Li-Fi system block diagram
    └── README.md                  # Circuit tables, BOM, and project documentation

> Complete industrial training technical report and slides are available upon request.

## Contributors
- **Gottumukkala Sri Vaishnavi** ([@Sri-Vaishnavi-G](https://github.com/Sri-Vaishnavi-G)) — Hardware assembly, MOSFET/LM358 circuit integration, firmware, and documentation
- **Varikuppala Srividya** ([@Srividya1089](https://github.com/Srividya1089)) — Hardware assembly and testing
