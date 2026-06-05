#include <SD.h>
#define SD_ChipSelectPin 53   // Mega = 53, Uno/Nano = 10

#include <TMRpcm.h>

TMRpcm tmrpcm;

// ======================================================
// BUTTON PINS
// ======================================================

const int buttonPins[8] = {30, 31, 32, 34, 35, 36, 33, 37};

const char *audioFiles[8] = {
  "BLZ_1.WAV", //blz_1
  "BLZ_3.WAV", //blz_2
  "BLZ_5.WAV", //blz_3
  "BLZ_4.WAV", //blz_6
  "BLZ_6.WAV", //blz_7
  "BLZ_7.WAV", //blz_4
  "BLZ_2.WAV", //blz_5
  "BLZ_8.WAV"  //blz_8
};

bool lastButtonState[8];  

// ======================================================
// SETUP
// ======================================================

void setup() {

  Serial.begin(9600);

  // ================= SD + SPEAKER =================

  tmrpcm.speakerPin = 11;   // Uno/Nano = 9

  pinMode(SD_ChipSelectPin, OUTPUT);

  if (!SD.begin(SD_ChipSelectPin)) {
    Serial.println("SD fail");
    return;
  }

  tmrpcm.setVolume(5);
  tmrpcm.quality(0);

  Serial.println("SD CARD INITIALIZED.");

  // ================= BUTTONS =================

  for (int i = 0; i < 8; i++) {

    pinMode(buttonPins[i], INPUT_PULLUP);

    lastButtonState[i] = digitalRead(buttonPins[i]);
  }

  // Startup sound
  //tmrpcm.play("AUDIO_32.WAV");
}

// ======================================================
// LOOP
// ======================================================

void loop() {

  readButtons();
}

// ======================================================
// READ BUTTONS
// ======================================================

void readButtons() {

  for (int i = 0; i < 8; i++) {

    bool currentState = digitalRead(buttonPins[i]);

    // Detect button press
    if (lastButtonState[i] == HIGH && currentState == LOW) {

      Serial.print("Button ");
      Serial.print(i + 1);
      Serial.println(" pressed");

      playAudio(audioFiles[i]);

      delay(50); // debounce
    }

    lastButtonState[i] = currentState;
  }
}

// ======================================================
// PLAY AUDIO
// ======================================================

void playAudio(const char *filename) {

  Serial.print("Playing: ");
  Serial.println(filename);

  if (tmrpcm.isPlaying()) {
    tmrpcm.stopPlayback();
  }

  tmrpcm.play(filename);
}
