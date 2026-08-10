# Smart Care Documentation

This folder contains visual documentation for the Smart Care interaction prototype: a connected-care companion concept for older adults living alone with chronic conditions.

## Visual Documents

### 1. System Architecture

`system_architecture.png`

Shows the technical structure of the prototype:

```text
User Interaction
        ↓
Arduino Nano ESP32
        ↓
Wi-Fi Communication
        ↓
Cloud Care Record
        ↓
AI-assisted Daily Summary
        ↓
Authorised Family Review
```

### 2. Core Interaction Flow

`interaction_flow.png`

Shows the main interaction sequence:

```text
Physical Action
        ↓
Device Feedback
        ↓
Information Upload
        ↓
Care Record Generation
        ↓
Remote Review
```

## System Layers

### Physical Interaction Layer

- Hold-to-Speak button
- Medication confirmation button
- SOS button
- Pull-to-adjust volume control
- B10K linear potentiometer
- I2S microphone
- Speaker
- OLED display
- Status light

### Embedded Control Layer

- Arduino Nano ESP32 (ESP32-S3)
- Local interaction logic
- Wi-Fi communication
- Device-state feedback
- Analog input mapping for volume adjustment

### Connected Care Layer

- Cloud Care Record
- Speech-to-text processing
- Non-diagnostic daily summary generation
- Authorised family review

## Prototype Purpose

The prototype supports interaction-design validation and technical-feasibility exploration. It focuses on:

- reducing technology barriers for older adults
- supporting independent everyday routines
- creating continuous, timestamped Care Records
- maintaining authorised family connection
- providing clear tactile, visual and audio feedback
- connecting physical product form with digital interaction

## Volume Interaction Rationale

Instead of using a traditional rotary control, Smart Care explores a pull-based volume interaction. The physical extension distance becomes the input value, creating a direct relationship between touch, movement and audio feedback.

```text
Pull Distance
      ↓
Linear Potentiometer
      ↓
Arduino Nano ESP32
      ↓
Volume Mapping
      ↓
Speaker Output
```

## Safety Boundary

Smart Care is a design-research and interaction-testing prototype. It is **not a medical device** and does not provide diagnosis, treatment or clinical decision support.

The local Flask server is intended only for prototype testing on a trusted local network. Portfolio demonstrations should use mock or synthetic records rather than identifiable personal health information.
