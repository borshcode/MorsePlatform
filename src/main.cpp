#include <Arduino.h>
#include <ArxContainer.h>

//? время для единиц общения (мс)
#define dotTime 200
#define symTime 400
#define wordTime 1000

//? частота пищалки (Гц)
#define TONE 1500

#define keyPin 2
#define zumPin 3
#define zumType 0 //? 0 - активный зуммер, 1 - пассивный зуммер

#define antiClick 30 //! настройка антидребезга (мс)

uint64_t keyTimer;
uint64_t pauseTimer;


void setup() {
  Serial.begin(9600);

  pinMode(keyPin, INPUT_PULLUP);
  pinMode(zumPin, OUTPUT);
}


bool keyFlag = false;
bool pauseFlag = false;
String symCode = "";

const std::map<String, String> morseCodeRU = {
  {".-", "а"},
  {"-...", "б"},
  {".--", "в"},
  {"--.", "г"},
  {"-..", "д"},
  {".", "е"},
  {"...-", "ж"},
  {"--..", "з"},
  {"..", "и"},
  {".---", "й"},
  {"-.-", "к"},
  {".-..", "л"},
  {"--", "м"},
  {"-.", "н"},
  {"---", "о"},
  {".--.", "п"}  
};
const std::map<String, String> morseCodeRU2 = {
  {".-.", "р"},
  {"...", "с"},
  {"-", "т"},
  {"..-", "у"},
  {"..-.", "ф"},
  {"....", "х"},
  {"-.-.", "ц"},
  {"---.", "ч"},
  {"----", "ш"},
  {"--.-", "щ"},
  {".--.-.", "ъ"},
  {"-.--", "ы"},
  {"-..-", "ь"},
  {"..-..", "э"},
  {"..--", "ю"},
  {".-.-", "я"}
};

void loop() {
  uint8_t keyState = !digitalRead(keyPin);

  if (millis() - pauseTimer >= symTime && pauseFlag && !keyFlag) {
    auto iter = morseCodeRU.find(symCode);
    auto iter2 = morseCodeRU2.find(symCode);
    if (iter != morseCodeRU.end()) {
      Serial.print(iter->second);
    }
    if (iter2 != morseCodeRU2.end()) {
      Serial.print(iter2->second);
    }

    symCode = "";
    pauseFlag = false;
  }

  if (keyState && !keyFlag) {
    keyTimer = millis();
    keyFlag = true;

    if (zumType) {
      tone(zumPin, TONE);
    } else {
      digitalWrite(zumPin, HIGH);
    }
  }

  if (!keyState && keyFlag) {
    if (millis() - keyTimer > dotTime) {
      symCode += "-";
    } else if (millis() - keyTimer > antiClick) {
      symCode += ".";
    }

    pauseTimer = millis();
    pauseFlag = true;
    keyFlag = false;
    if (zumType) {
      noTone(zumPin);
    } else {
      digitalWrite(zumPin, LOW);
    }
  }
}