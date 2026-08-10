# Smart Care

**A tactile, audio-first connected-care companion prototype for older adults living alone with chronic conditions.**

Smart Care explores how familiar physical controls, voice interaction and lightweight connected-care records can reduce interaction barriers in everyday health-management routines while supporting authorised family review.

> **Prototype boundary:** Smart Care is an interaction-design prototype for portfolio demonstration and technical feasibility exploration. It is **not a medical device**, does not diagnose conditions, and is not intended for clinical use.

## Prototype Goal

The project focuses on one clear connected-care loop:

```text
Speak / Press / Pull
        ↓
Arduino Nano ESP32
        ↓
Wi-Fi Upload
        ↓
Care Record
        ↓
Daily Review
        ↓
Authorised Family Review
```

## Key Interaction Scenarios

- **Voice Companion** — hold-to-speak interaction rather than always-on listening
- **Continuous Care Record** — timestamped check-ins that can be organised for later review
- **Medication Reminder** — reminder feedback followed by user confirmation and record upload
- **Emergency Help** — long-press SOS interaction and event logging
- **Pull-to-Adjust Volume** — audio level is controlled through the physical extension of the product control rather than a rotary knob

## System Documentation

### System Architecture

![Smart Care System Architecture](docs/system_architecture.png)

### Core Interaction Flow

![Smart Care Core Interaction Flow](docs/interaction_flow.png)

### Prototype Wiring

![Smart Care Prototype Wiring Diagram](hardware/wiring_diagram.png)

## Prototype Status

Current repository scope:

- Arduino Nano ESP32 starter firmware
- Wi-Fi connection and HTTP event upload
- Local Flask care-record server
- Browser-based daily review page
- Hardware bill of materials
- System architecture, interaction flow and wiring documentation
- Local credential template with secrets excluded from Git

Planned prototype extensions:

1. SSD1306 OLED status feedback
2. SPH0645 I2S microphone capture
3. Speech-to-text processing
4. Non-diagnostic daily summarisation
5. MAX98357A + speaker audio feedback
6. Medication reminder confirmation flow
7. Long-press SOS event flow
8. B10K linear potentiometer for pull-distance volume sensing

## Hardware

Main controller:

- **Arduino Nano ESP32 (ESP32-S3)**

Interaction modules:

- Hold-to-Speak momentary button
- Medication confirmation button
- SOS button
- RGB / status LED
- SPH0645 I2S microphone
- MAX98357A I2S amplifier
- 4 Ω / 3 W speaker
- SSD1306 0.96 in OLED display
- B10K linear potentiometer linked to the pull / extension mechanism

See [`hardware/BOM.md`](hardware/BOM.md) for the prototype bill of materials.

## Repository Structure

```text
Smart-Care/
├── .gitignore
├── LICENSE
├── README.md
│
├── docs/
│   ├── README.md
│   ├── system_architecture.png
│   └── interaction_flow.png
│
├── firmware/
│   └── SmartCareNanoESP32/
│       ├── SmartCareNanoESP32.ino
│       └── secrets.example.h
│
├── hardware/
│   ├── BOM.md
│   └── wiring_diagram.png
│
└── server/
    ├── app.py
    ├── requirements.txt
    └── templates/
        └── index.html
```

## Run the Local Prototype

### 1. Start the Flask server

```bash
cd server
python -m venv .venv
```

Activate the environment and install dependencies:

```bash
pip install -r requirements.txt
python app.py
```

The prototype server runs on port `5000`.

### 2. Configure local device credentials

Inside `firmware/SmartCareNanoESP32/`, copy:

```text
secrets.example.h → secrets.h
```

Then edit only your local `secrets.h`:

```cpp
#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define SERVER_URL "http://YOUR_COMPUTER_IP:5000/record"
```

`secrets.h` is excluded by `.gitignore` and should never be committed.

### 3. Upload the firmware

Open:

```text
firmware/SmartCareNanoESP32/SmartCareNanoESP32.ino
```

Select **Arduino Nano ESP32** in Arduino IDE and upload the sketch. The Nano ESP32 and the computer running Flask should be on the same local network for this prototype setup.

## Server Scope & Security

The Flask server in this repository is a **local interaction-prototyping server only**. It is used to validate event upload, care-record generation and the daily-review interface.

It is **not intended for public deployment** and does not currently implement production-level authentication, encryption, access control, clinical data governance or medical-record compliance.

For portfolio demos, use mock or synthetic records rather than identifiable personal health data.

## Design Rationale

The prototype translates research findings into interaction decisions:

- Privacy concern → push-to-talk rather than always-on listening
- Touchscreen difficulty → persistent tactile physical controls
- Need for continuity → timestamped Care Records
- Family distance → authorised remote review
- Need for reassurance → multimodal visual and audio feedback
- Physical form as interface → pull distance directly maps to perceived audio volume

## License

Copyright © 2026 610LULU. All rights reserved. See [`LICENSE`](LICENSE).
