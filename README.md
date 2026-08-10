# Smart Care

A functional interaction prototype for a health-management companion robot for older adults living alone with chronic conditions.

## Prototype Goal

The project explores a connected-care interaction loop:

```
Physical Interaction → Arduino Nano ESP32 → Wi-Fi Upload → Care Record → Daily Review
```

## Prototype Scenarios

- **Voice Companion** — hold-to-speak interaction
- **Continuous Care Record** — timestamped check-in records
- **Medication Reminder** — reminder confirmation and record upload
- **Emergency Help** — SOS trigger and event upload
- **Volume Control** — physical rotary interaction

## System Documentation

The complete design system is documented through:

### System Architecture

![System Architecture](docs/system_architecture.png)

### Interaction Flow

![Interaction Flow](docs/interaction_flow.png)

## Repository Structure

```text
Smart-Care/
├── firmware/
│   └── SmartCareNanoESP32/
├── server/
├── hardware/
│   └── BOM.md
└── docs/
    ├── system_architecture.png
    ├── interaction_flow.png
    └── README.md
```

## Hardware

Main controller:

- Arduino Nano ESP32 (ESP32-S3)

Interaction modules:

- Hold-to-Speak button
- Medication confirmation button
- SOS button
- Status LED
- SPH0645 I2S microphone
- MAX98357A amplifier
- Speaker
- SSD1306 OLED display
- EC11 rotary encoder

## Server Scope

The Flask server included in this repository is a **local prototype server for interaction testing only**.

It is used to validate:

- Event upload
- Care record generation
- Daily review interface

It is not designed for public deployment and does not implement production-level authentication, encryption, or medical data management.

## Design Principle

The prototype follows a research-to-technology approach:

- Privacy concern → push-to-talk interaction
- Touchscreen difficulty → physical controls
- Need for continuity → care records
- Family distance → authorised remote review

> This repository is for interaction prototyping and portfolio demonstration. It is not a medical device and does not provide diagnosis.
