// ENGR 2304 - Display-only dial check and LED countdown
#include <Adafruit_LiquidCrystal.h>

Adafruit_LiquidCrystal lcd(0);
const byte ledPins[] = {13, 12, 8, 4};
const byte ledCount = sizeof(ledPins) / sizeof(ledPins[0]);
const byte targetDialPin = A0;
const unsigned long countdownInterval = 1000;

byte secondsLeft = 0;
unsigned long lastTick = 0;

void showNumber(byte number) {
  for (byte bit = 0; bit < ledCount; ++bit) {
    digitalWrite(ledPins[bit], bitRead(number, bit) ? HIGH : LOW);
  }
  Serial.println(number);
  lcd.clear();
  if (number == 0) {
    lcd.print(F("Display complete"));
    lcd.setCursor(0, 1);
    lcd.print(F("Send C to replay"));
  } else {
    lcd.print(F("Countdown: "));
    lcd.print(number);
    lcd.setCursor(0, 1);
    lcd.print(F("LED display only"));
  }
}

void startCountdown() {
  secondsLeft = 5;
  lastTick = millis();
  showNumber(secondsLeft);
}

void setup() {
  Serial.begin(9600);
  for (byte bit = 0; bit < ledCount; ++bit) {
    pinMode(ledPins[bit], OUTPUT);
    digitalWrite(ledPins[bit], LOW);
  }
  lcd.begin(16, 2);
  lcd.setBacklight(1);
  Serial.println(F("R: read target dial. C: replay LED countdown."));
  startCountdown();
}

void loop() {
  if (Serial.available() > 0) {
    const char command = Serial.read();
    if (command == 'r' || command == 'R') {
      Serial.print(F("Target dial (raw): "));
      Serial.println(analogRead(targetDialPin));
    } else if (command == 'c' || command == 'C') {
      if (secondsLeft == 0) {
        startCountdown();
      } else {
        Serial.println(F("Countdown already running."));
      }
    } else if (command != '\r' && command != '\n') {
      Serial.println(F("Enter R or C."));
    }
  }

  const unsigned long now = millis();
  if (secondsLeft > 0 && now - lastTick >= countdownInterval) {
    lastTick += countdownInterval;
    --secondsLeft;
    showNumber(secondsLeft);
    if (secondsLeft == 0) {
      Serial.println(F("LED countdown complete."));
    }
  }
}
