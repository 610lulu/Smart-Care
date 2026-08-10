# Smart Care Documentation

## Design Documentation

This folder contains the visual documentation of the Smart Care interaction prototype.

The project explores a connected-care companion system for older adults living alone with chronic conditions.

## Visual Documents

### 1. System Architecture

`system_architecture.png`

Shows the complete technical structure:

```
User Interaction
        ↓
Arduino Nano ESP32
        ↓
Wi-Fi Communication
        ↓
Cloud Care Record
        ↓
AI Daily Summary
        ↓
Family Review
```

### 2. Interaction Flow

`interaction_flow.png`

Shows the main user journey:

```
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

- Hold-to-speak button
- Medication confirmation button
- SOS button
- Rotary encoder
- Microphone
- Speaker
- Display

### Embedded Control Layer

- Arduino Nano ESP32 (ESP32-S3)
- Local interaction logic
- Wi-Fi communication
- Device status feedback

### Connected Care Layer

- Cloud health record
- Daily summary generation
- Authorised family access

## Prototype Purpose

This documentation supports interaction design validation and technical feasibility exploration.

The prototype focuses on:

- Reducing technology barriers for elderly users
- Supporting independent living
- Creating continuous care records
- Maintaining family connection

> This prototype is for design research and interaction testing. It is not a medical device and does not provide diagnosis.
