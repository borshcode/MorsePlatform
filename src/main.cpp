#include <Arduino.h>

//? время для единиц общения (мс)
#define dotTime 100
#define symTime 500
#define wordTime 1000

//? частота пищалки (Гц)
#define TONE 1500

#define keyPin 2
#define zumPin 3


void setup() {
  Serial.begin(9600);

  pinMode(keyPin, INPUT_PULLUP);
}


bool keyFlag = false;
void loop() {
  uint8_t keyState = !digitalRead(keyPin);

  if (keyState && !keyFlag) {
    keyFlag = true;

    tone(zumPin, TONE);
  }

  if (!keyState && keyFlag) {
    keyFlag = false;

    noTone(zumPin);
  }
}