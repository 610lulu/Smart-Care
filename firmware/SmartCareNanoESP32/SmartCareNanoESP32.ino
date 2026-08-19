#include <WiFi.h>
#include <HTTPClient.h>
#include "secrets.h"

/*
  Smart Care / Love Voice — Arduino Nano ESP32
  V2 Interaction Validation Firmware

  Purpose
  -------
  This firmware validates the physical interaction logic used in the
  portfolio prototype. It focuses on the mapping between tangible inputs,
  device state and connected event responses.

  Validated interactions
  ----------------------
  1. Heart button -> request / listen to latest family voice message
  2. Hold-to-Speak in DAILY mode -> start / stop a voice-reply interaction
  3. Pull control -> map analog pull distance to 0–100% volume
  4. DAILY / SOS physical selector -> explicit safety-state transition
  5. Hold-to-Speak in SOS mode -> long-hold emergency confirmation
  6. Medication confirm button -> confirm a simulated reminder
  7. Wi-Fi -> upload timestamped interaction events to the local Flask server

  Prototype boundary
  ------------------
  This V2 sketch is an interaction-test firmware, not a medical-device
  implementation. It validates input/state/event logic and leaves actual
  microphone recording, AI processing and speaker playback as integration
  hooks for later prototype stages.

  Local setup
  -----------
  Copy secrets.example.h to secrets.h and edit only the local copy.
  Do not commit real Wi-Fi credentials.
*/

// -----------------------------------------------------------------------------
// Pin mapping
// -----------------------------------------------------------------------------
// Buttons / selector use INPUT_PULLUP and are active LOW.
// Change these constants if your breadboard wiring uses different pins.

const uint8_t HEART_BUTTON_PIN = 2;
const uint8_t SPEAK_BUTTON_PIN = 3;
const uint8_t SAFETY_SELECTOR_PIN = 4;   // HIGH = DAILY, LOW = SOS
const uint8_t MED_CONFIRM_PIN = 5;
const uint8_t VOLUME_SENSOR_PIN = A0;    // B10K linear potentiometer

// -----------------------------------------------------------------------------
// Timing / thresholds
// -----------------------------------------------------------------------------

const uint32_t DEBOUNCE_MS = 35;
const uint32_t HOLD_TO_SPEAK_MS = 350;
const uint32_t SOS_CONFIRM_HOLD_MS = 2000;
const uint32_t WIFI_RETRY_MS = 10000;
const uint32_t HTTP_TIMEOUT_MS = 3000;
const uint32_t VOLUME_SAMPLE_MS = 100;
const uint32_t VOLUME_UPLOAD_MIN_MS = 500;
const int VOLUME_CHANGE_THRESHOLD = 4;   // percentage points

// -----------------------------------------------------------------------------
// Device state
// -----------------------------------------------------------------------------

enum DeviceMode {
  MODE_DAILY,
  MODE_SOS
};

DeviceMode currentMode = MODE_DAILY;
DeviceMode previousMode = MODE_DAILY;

int currentVolumePercent = 50;
int lastUploadedVolumePercent = -100;

bool voiceReplyActive = false;
bool sosTriggeredForCurrentHold = false;
bool medicationReminderActive = false;
bool newFamilyMessageAvailable = false;

uint32_t speakPressedAt = 0;
uint32_t lastWiFiAttemptAt = 0;
uint32_t lastVolumeSampleAt = 0;
uint32_t lastVolumeUploadAt = 0;

// -----------------------------------------------------------------------------
// Debounced button helper
// -----------------------------------------------------------------------------

struct DebouncedButton {
  uint8_t pin;
  bool stablePressed;
  bool lastRawPressed;
  uint32_t rawChangedAt;
  uint32_t pressedAt;
};

DebouncedButton heartButton = {HEART_BUTTON_PIN, false, false, 0, 0};
DebouncedButton speakButton = {SPEAK_BUTTON_PIN, false, false, 0, 0};
DebouncedButton medButton = {MED_CONFIRM_PIN, false, false, 0, 0};

enum ButtonEvent {
  BUTTON_NONE,
  BUTTON_PRESSED,
  BUTTON_RELEASED
};

ButtonEvent updateButton(DebouncedButton &button, uint32_t now) {
  const bool rawPressed = (digitalRead(button.pin) == LOW);

  if (rawPressed != button.lastRawPressed) {
    button.lastRawPressed = rawPressed;
    button.rawChangedAt = now;
  }

  if ((now - button.rawChangedAt) >= DEBOUNCE_MS &&
      rawPressed != button.stablePressed) {
    button.stablePressed = rawPressed;

    if (button.stablePressed) {
      button.pressedAt = now;
      return BUTTON_PRESSED;
    }

    return BUTTON_RELEASED;
  }

  return BUTTON_NONE;
}

// -----------------------------------------------------------------------------
// Utility helpers
// -----------------------------------------------------------------------------

const char* modeName(DeviceMode mode) {
  return mode == MODE_SOS ? "SOS" : "DAILY";
}

String jsonEscape(const String &input) {
  String out;
  out.reserve(input.length() + 8);

  for (size_t i = 0; i < input.length(); ++i) {
    const char c = input[i];

    switch (c) {
      case '\\': out += "\\\\"; break;
      case '"':  out += "\\\""; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default:   out += c; break;
    }
  }

  return out;
}

// -----------------------------------------------------------------------------
// Wi-Fi / HTTP
// -----------------------------------------------------------------------------

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  Serial.println();
  Serial.print("[WiFi] Connecting to ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  const uint32_t startedAt = millis();

  while (WiFi.status() != WL_CONNECTED &&
         (millis() - startedAt) < 8000) {
    delay(250);
    Serial.print('.');
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("[WiFi] Connected. IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("[WiFi] Offline. Physical interaction testing continues locally.");
  }
}

void maintainWiFi(uint32_t now) {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  if ((now - lastWiFiAttemptAt) >= WIFI_RETRY_MS) {
    lastWiFiAttemptAt = now;
    connectWiFi();
  }
}

bool uploadEvent(const String &type, const String &content) {
  Serial.print("[EVENT] ");
  Serial.print(type);
  Serial.print(" -> ");
  Serial.println(content);

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[HTTP] Skipped: Wi-Fi offline");
    return false;
  }

  HTTPClient http;
  http.setTimeout(HTTP_TIMEOUT_MS);

  if (!http.begin(SERVER_URL)) {
    Serial.println("[HTTP] Could not open SERVER_URL");
    return false;
  }

  http.addHeader("Content-Type", "application/json");

  const String payload =
    "{\"type\":\"" + jsonEscape(type) +
    "\",\"content\":\"" + jsonEscape(content) + "\"}";

  const int responseCode = http.POST(payload);

  Serial.print("[HTTP] Response: ");
  Serial.println(responseCode);

  http.end();

  return responseCode >= 200 && responseCode < 300;
}

// -----------------------------------------------------------------------------
// Interaction hooks
// -----------------------------------------------------------------------------

void requestFamilyMessagePlayback() {
  /*
    Audio integration hook:
    Later, this function can request / decode the latest family voice file
    and play it through MAX98357A + speaker.

    For V2 interaction testing we validate the physical command and event
    path without claiming that the full audio pipeline is implemented here.
  */

  if (newFamilyMessageAvailable) {
    uploadEvent("family_message_listen",
                "Heart button pressed; latest family message requested");
    newFamilyMessageAvailable = false;
  } else {
    uploadEvent("family_message_listen",
                "Heart button pressed; playback interaction requested");
  }

  Serial.println("[AUDIO HOOK] Family voice playback requested");
}

void startVoiceReply() {
  if (voiceReplyActive) {
    return;
  }

  voiceReplyActive = true;

  uploadEvent("voice_reply_start",
              "Hold-to-Speak threshold reached in DAILY mode");

  Serial.println("[VOICE HOOK] Start microphone capture here");
}

void finishVoiceReply(uint32_t heldMs) {
  if (!voiceReplyActive) {
    uploadEvent("voice_reply_tap_ignored",
                "Speak control released before hold threshold");
    return;
  }

  voiceReplyActive = false;

  uploadEvent("voice_reply_sent",
              "Hold-to-Speak released after " + String(heldMs) + " ms");

  Serial.println("[VOICE HOOK] Stop capture / upload voice reply here");
}

void triggerSOS(uint32_t heldMs) {
  if (sosTriggeredForCurrentHold) {
    return;
  }

  sosTriggeredForCurrentHold = true;

  uploadEvent("sos_triggered",
              "SOS confirmed by physical selector + " +
              String(heldMs) + " ms hold");

  Serial.println("[SOS] Emergency prototype event sent to family-review server");
}

void confirmMedication() {
  if (!medicationReminderActive) {
    uploadEvent("medication_button_pressed",
                "Confirmation button pressed with no active demo reminder");
    return;
  }

  medicationReminderActive = false;

  uploadEvent("medication_confirmed",
              "User confirmed the simulated medication reminder");
}

// -----------------------------------------------------------------------------
// DAILY / SOS selector
// -----------------------------------------------------------------------------

void updateSafetySelector() {
  // With INPUT_PULLUP: switch connected to GND = SOS.
  currentMode = (digitalRead(SAFETY_SELECTOR_PIN) == LOW)
                  ? MODE_SOS
                  : MODE_DAILY;

  if (currentMode == previousMode) {
    return;
  }

  previousMode = currentMode;

  if (currentMode == MODE_SOS) {
    uploadEvent("mode_changed",
                "Selector moved to SOS; long hold required for emergency activation");
  } else {
    uploadEvent("mode_changed",
                "Selector returned to DAILY; everyday interaction restored");
  }

  Serial.print("[MODE] ");
  Serial.println(modeName(currentMode));
}

// -----------------------------------------------------------------------------
// Pull-to-adjust volume
// -----------------------------------------------------------------------------

void updateVolume(uint32_t now) {
  if ((now - lastVolumeSampleAt) < VOLUME_SAMPLE_MS) {
    return;
  }

  lastVolumeSampleAt = now;

  const int raw = analogRead(VOLUME_SENSOR_PIN);
  const int percent = constrain(map(raw, 0, 4095, 0, 100), 0, 100);

  currentVolumePercent = percent;

  const bool meaningfulChange =
    abs(currentVolumePercent - lastUploadedVolumePercent) >=
    VOLUME_CHANGE_THRESHOLD;

  const bool uploadIntervalReady =
    (now - lastVolumeUploadAt) >= VOLUME_UPLOAD_MIN_MS;

  if (meaningfulChange && uploadIntervalReady) {
    lastUploadedVolumePercent = currentVolumePercent;
    lastVolumeUploadAt = now;

    uploadEvent("volume_changed",
                "Pull control mapped to " +
                String(currentVolumePercent) + "% volume");
  }
}

// -----------------------------------------------------------------------------
// Serial demo commands
// -----------------------------------------------------------------------------

void printHelp() {
  Serial.println();
  Serial.println("Smart Care V2 test commands:");
  Serial.println("  n = simulate a new family voice message");
  Serial.println("  m = simulate a medication reminder");
  Serial.println("  s = print current device state");
  Serial.println("  h = print this help");
  Serial.println();
}

void printState() {
  Serial.println();
  Serial.println("--- DEVICE STATE ---");
  Serial.print("Mode: ");
  Serial.println(modeName(currentMode));
  Serial.print("Volume: ");
  Serial.print(currentVolumePercent);
  Serial.println('%');
  Serial.print("Voice reply active: ");
  Serial.println(voiceReplyActive ? "yes" : "no");
  Serial.print("Medication reminder active: ");
  Serial.println(medicationReminderActive ? "yes" : "no");
  Serial.print("New family message: ");
  Serial.println(newFamilyMessageAvailable ? "yes" : "no");
  Serial.print("Wi-Fi: ");
  Serial.println(WiFi.status() == WL_CONNECTED ? "connected" : "offline");
  Serial.println("--------------------");
  Serial.println();
}

void handleSerialCommands() {
  while (Serial.available() > 0) {
    const char command = (char)Serial.read();

    switch (command) {
      case 'n':
      case 'N':
        newFamilyMessageAvailable = true;
        uploadEvent("family_message_received",
                    "Demo family voice message marked as available");
        Serial.println("[DEMO] New family message available. Press HEART to listen.");
        break;

      case 'm':
      case 'M':
        medicationReminderActive = true;
        uploadEvent("medication_reminder",
                    "Demo medication reminder activated");
        Serial.println("[DEMO] Medication reminder active. Press MED_CONFIRM to confirm.");
        break;

      case 's':
      case 'S':
        printState();
        break;

      case 'h':
      case 'H':
        printHelp();
        break;

      default:
        break;
    }
  }
}

// -----------------------------------------------------------------------------
// Setup
// -----------------------------------------------------------------------------

void setup() {
  Serial.begin(115200);
  delay(300);

  pinMode(HEART_BUTTON_PIN, INPUT_PULLUP);
  pinMode(SPEAK_BUTTON_PIN, INPUT_PULLUP);
  pinMode(SAFETY_SELECTOR_PIN, INPUT_PULLUP);
  pinMode(MED_CONFIRM_PIN, INPUT_PULLUP);

  analogReadResolution(12);

  currentMode = (digitalRead(SAFETY_SELECTOR_PIN) == LOW)
                  ? MODE_SOS
                  : MODE_DAILY;
  previousMode = currentMode;

  currentVolumePercent = constrain(
    map(analogRead(VOLUME_SENSOR_PIN), 0, 4095, 0, 100),
    0,
    100
  );

  Serial.println();
  Serial.println("============================================");
  Serial.println(" Smart Care / Love Voice — V2 Prototype");
  Serial.println(" Interaction Validation Firmware");
  Serial.println("============================================");
  Serial.print("Initial mode: ");
  Serial.println(modeName(currentMode));
  Serial.print("Initial volume: ");
  Serial.print(currentVolumePercent);
  Serial.println('%');

  printHelp();
  connectWiFi();

  uploadEvent("device_started",
              "V2 interaction firmware started in " +
              String(modeName(currentMode)) + " mode");
}

// -----------------------------------------------------------------------------
// Main loop
// -----------------------------------------------------------------------------

void loop() {
  const uint32_t now = millis();

  maintainWiFi(now);
  handleSerialCommands();
  updateSafetySelector();
  updateVolume(now);

  // HEART: press once to request the latest family voice message.
  const ButtonEvent heartEvent = updateButton(heartButton, now);

  if (heartEvent == BUTTON_PRESSED) {
    requestFamilyMessagePlayback();
  }

  // MEDICATION: confirm an active simulated reminder.
  const ButtonEvent medEvent = updateButton(medButton, now);

  if (medEvent == BUTTON_PRESSED) {
    confirmMedication();
  }

  // HOLD-TO-SPEAK / SOS shared control.
  const ButtonEvent speakEvent = updateButton(speakButton, now);

  if (speakEvent == BUTTON_PRESSED) {
    speakPressedAt = now;
    voiceReplyActive = false;
    sosTriggeredForCurrentHold = false;

    if (currentMode == MODE_SOS) {
      uploadEvent("sos_hold_started",
                  "SOS selector active; keep holding to confirm emergency");
    }
  }

  if (speakButton.stablePressed) {
    const uint32_t heldMs = now - speakPressedAt;

    if (currentMode == MODE_DAILY &&
        !voiceReplyActive &&
        heldMs >= HOLD_TO_SPEAK_MS) {
      startVoiceReply();
    }

    if (currentMode == MODE_SOS &&
        !sosTriggeredForCurrentHold &&
        heldMs >= SOS_CONFIRM_HOLD_MS) {
      triggerSOS(heldMs);
    }
  }

  if (speakEvent == BUTTON_RELEASED) {
    const uint32_t heldMs = now - speakPressedAt;

    if (currentMode == MODE_DAILY) {
      finishVoiceReply(heldMs);
    } else {
      if (!sosTriggeredForCurrentHold) {
        uploadEvent("sos_cancelled",
                    "SOS hold released before " +
                    String(SOS_CONFIRM_HOLD_MS) + " ms confirmation threshold");
      }

      sosTriggeredForCurrentHold = false;
    }
  }

  delay(5);
}
