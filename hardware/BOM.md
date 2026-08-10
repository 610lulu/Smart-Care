# Smart Care Functional Prototype — BOM

This bill of materials supports the first functional prototype for **voice interaction, continuous care records, medication reminders, SOS alerts, local feedback, pull-to-adjust volume control, and Wi‑Fi upload**.

> Prototype scope: interaction validation only. This is not a medical device and does not perform diagnosis.

| # | Component | Suggested model / specification | Qty. | Role in prototype | Priority |
|---|---|---|---:|---|---|
| 1 | Main controller | **Arduino Nano ESP32 with Headers (ABX00083)** | 1 | ESP32-S3 controller, Wi‑Fi connectivity, input/output control | Required |
| 2 | Digital microphone | **SPH0645LM4H I2S microphone module** | 1 | Push-to-talk voice capture | Required for voice V2 |
| 3 | Audio amplifier | **MAX98357A I2S Class-D amplifier** | 1 | Converts I2S audio output to speaker drive | Required for voice playback |
| 4 | Speaker | **4 Ω, 3 W mini full-range speaker, ~40 mm** | 1 | Spoken responses and reminder sounds | Required for audio output |
| 5 | Display | **SSD1306 OLED, 0.96 in, 128×64, I2C** | 1 | `Ready / Listening / Uploading / Saved / Reminder` feedback | Recommended |
| 6 | Linear volume sensor | **B10K linear potentiometer** | 1 | Converts physical pull / extension distance into volume control input | Recommended |
| 7 | Hold-to-Speak button | Momentary push button, normally open | 1 | Press-and-hold voice interaction | Required |
| 8 | Medication confirm button | Momentary push button, normally open | 1 | Confirms reminder and uploads record | Required |
| 9 | SOS button | Larger / visually distinct momentary button | 1 | Long-press emergency event trigger | Required |
| 10 | Status indicator | RGB LED or addressable LED | 1 | Ambient feedback for listening, reminders, errors and alerts | Recommended |
| 11 | Breadboard | 830-point solderless breadboard | 1 | First functional electronics prototype | Required for breadboard stage |
| 12 | Jumper wires | Male–male / male–female assortment | 1 set | Module interconnection | Required |
| 13 | USB-C cable | Data-capable USB-C cable | 1 | Programming and prototype power | Required |

## Prototype mapping

### Voice Companion

`Hold-to-Speak Button → SPH0645 I2S Mic → Arduino Nano ESP32 → Wi‑Fi / Speech Service → MAX98357A → Speaker`

### Continuous Care Record

`Voice Check-in → Transcription → Timestamp → Wi‑Fi Upload → Cloud Care Record → Daily Summary`

### Medication Reminder

`Scheduler → Speaker + Status Light → Confirmation Button → Record Upload`

### Emergency Help

`Long-press SOS → Countdown → Wi‑Fi Alert → Family Review + Event Record`

### Pull-to-Adjust Volume

`Physical Extension → B10K Linear Potentiometer → Arduino Nano ESP32 → Volume Mapping → Audio Output`

## Deliberately excluded from V1

The current prototype does **not** require:

- heart-rate sensor
- GPS module
- accelerometer
- external Wi‑Fi module
- Arduino UNO / conventional Nano
- medical-grade sensing hardware
- rotary encoder

The technical prototype is intentionally focused on the interaction loop rather than sensor quantity.
