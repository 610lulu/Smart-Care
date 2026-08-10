# Smart Care

A functional interaction prototype for a health-management companion robot for older adults living alone with chronic conditions.

## Prototype goal

The first technical milestone is a minimal connected-care loop:

`Physical interaction → Arduino Nano ESP32 → Wi‑Fi upload → Care record → Daily review`

Current prototype scenarios:

- **Voice Companion** — hold-to-speak interaction (audio integration is the next milestone)
- **Continuous Care Record** — upload timestamped check-in records
- **Medication Reminder** — reminder + user confirmation + record upload
- **Emergency Help** — long-press SOS + event upload
- **Volume Knob** — rotary encoder interaction (next milestone)

> This repository is for interaction prototyping and portfolio demonstration. It is **not a medical device** and does not provide diagnosis.

## Repository structure

```text
Smart-Care/
├── firmware/
│   └── SmartCareNanoESP32/
│       └── SmartCareNanoESP32.ino
├── server/
│   ├── app.py
│   ├── requirements.txt
│   └── templates/
│       └── index.html
└── README.md
```

## Hardware

Main controller:

- Arduino Nano ESP32 (ESP32-S3)

Planned modules:

- Hold-to-Speak momentary button
- Medication confirmation button
- SOS button
- Status LED
- SPH0645 I2S microphone
- MAX98357A I2S amplifier
- 4Ω 3W speaker
- SSD1306 OLED
- EC11 rotary encoder

The first firmware version only requires the Nano ESP32, buttons, status LED and Wi‑Fi.

## Run the local care-record server

```bash
cd server
python -m venv .venv
source .venv/bin/activate   # Windows: .venv\\Scripts\\activate
pip install -r requirements.txt
python app.py
```

The server runs on port `5000`.

Open:

```text
http://<YOUR_COMPUTER_IP>:5000/
```

The Nano ESP32 and computer must be on the same Wi‑Fi network for the local prototype.

## Configure the Nano ESP32

Open:

```text
firmware/SmartCareNanoESP32/SmartCareNanoESP32.ino
```

Change:

```cpp
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* SERVER_URL = "http://YOUR_COMPUTER_IP:5000/record";
```

Then upload the sketch using Arduino IDE with **Arduino Nano ESP32** selected.

## Prototype event flow

### Voice check-in placeholder

Hold the Speak button and release it. The first milestone uploads a placeholder check-in record so that the physical-to-cloud loop can be tested before microphone integration.

### Medication confirmation

Press the medication button to upload a `medication_confirmed` event.

### Emergency help

Hold the SOS button for 3 seconds to upload an `emergency_event`.

## Next milestones

1. OLED feedback: `Ready → Listening → Uploading → Saved`
2. I2S microphone recording
3. Speech-to-text on the server
4. AI-assisted daily summarisation (non-diagnostic)
5. Family review interface with permissions
6. Speaker + audio response
7. EC11 volume control

## Design principle

The prototype follows a research-to-technology logic:

- Privacy concern → push-to-talk rather than always-on listening
- Touchscreen difficulty → persistent physical controls
- Need for continuity → timestamped care records
- Family distance → authorised remote review
