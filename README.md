# Smart Street Lighting System

### Hardware PWM \& AVR-Based Software PWM Implementation

## Overview :

The **Smart Street Lighting System** is an embedded systems project developed under the **Wameedh Scientific Club – IGEE (Ex-INELEC)**.

I served as the **Project Supervisor**, guiding velopment process and contributing to the technical implementation of the system.

The system uses an LDR to detect ambient light conditions and an ultrasonic sensor to detect approaching vehicles. Based on sensor readings, it automatically adjusts the brightness of eight LEDs to simulate an adaptive street lighting system.

The project includes two firmware versions, demonstrating the progression from standard Arduino Hardware PWM to AVR low-level programming and Software PWM.

## Hardware Components

- Arduino Uno R3 (ATmega328P microcontroller)
- 8 LEDs
- LDR (Light Dependent Resistor)
- Ultrasonic Sensor (HC-SR04)
- Breadboard
- Jumper Wires
- Resistors

## Pin Configuration

| Component | Arduino Pin |
| --- | --- |
| LDR | A0 |
| Ultrasonic TRIG | 7 |
| Ultrasonic ECHO | 8 |
| LED 1 | 3 |
| LED 2 | 5 |
| LED 3 | 6 |
| LED 4 | 9 |
| LED 5 | 10 |
| LED 6 | 11 |
| Additional LED outputs | 12 and 13 |

## Firmware Versions

### 1\. Semi-Final Version – Hardware PWM

**File:** `semi_final.ino`

The initial implementation controls six LEDs using Arduino's built-in Hardware PWM functionality.

- Uses `analogWrite()` for brightness control.
- Uses sensor readings to determine lighting conditions.
- Implements automatic lighting behavior based on ambient light and vehicle detection.

### 2\. Final Version – Hardware PWM + AVR Software PWM

**File:** `final_firmware.ino`

The extended implementation introduces AVR low-level programming concepts to accommodate two additional LEDs.

It combines:

- Hardware PWM for the original six LEDs.
- An 8-step Software PWM approach for the two additional LED outputs.
- Timer1 overflow interrupts (`TIMER1_OVF_vect`).
- Direct AVR register manipulation.
- GPIO control through `PORTB`.
- `volatile` variables for interrupt-driven operations.

This version explores controlling LED brightness beyond the standard Arduino PWM functions.

## System Operating Logic

| Condition | LED Behavior |
| --- | --- |
| Daytime | All LEDs OFF |
| Nighttime – No vehicle detected | Six LEDs at medium brightness and additional LEDs at level 4 |
| Nighttime – Vehicle detected | All LEDs at maximum brightness |

## Sensor Configuration

| Parameter | Value |
| --- | --- |
| LDR Threshold | 1000 |
| Vehicle Detection Distance | 35 cm |
| Medium Brightness | 127 (for Hardware PWM) & 4 (for Software PWM)|
| Serial Baud Rate | 9600 |

## Technologies \& Concepts

- Embedded C/C++
- Arduino IDE
- ATmega328P Microcontroller
- Hardware PWM
- Software PWM
- AVR Register-Level Programming
- Timer1 Overflow Interrupts
- Direct Port Manipulation
- GPIO
- Sensor Interfacing

## Project Documentation

`Project_Pictures.pdf` contains pictures documenting the hardware implementation and the developed project.

## Repository Structure

``` text
Smart-Street-Lighting-System/
│
├── README.md
│
├── Firmware/
│   ├── semi_final.ino
│   └── final_firmware.ino
│
└── Project_Pictures.pdf
```

## My Role

**Project Supervisor \& Embedded Systems Contributor**

Wameedh Scientific Club – IGEE (Ex-INELEC)

Responsibilities included:

- Supervising the project's development.
- Guiding team members through the implementation process.
- Contributing to firmware development.
- Exploring AVR low-level programming to extend the system's PWM capabilities.

## Key Learning Outcomes

- Understanding the differences between Hardware PWM and Software PWM.
- Exploring AVR timers and interrupt service routines.
- Working with microcontroller registers and direct port manipulation.
- Combining sensor-based automation with embedded programming.
- Developing and supervising a collaborative hardware and firmware project.

---

*From standard Arduino functions to low-level AVR programming – exploring embedded systems one step further.*
