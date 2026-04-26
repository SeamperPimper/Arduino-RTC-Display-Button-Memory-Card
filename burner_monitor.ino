#include <Wire.h>
#include <RTClib.h>
#include <SD.h>
#include <LiquidCrystal_I2C.h>

RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 20, 4); // Адрес дисплея
File logFile;

const int gasPin = 2;
const int buttonPin = 3;
bool lastGasState = HIGH;
bool displayMode = 0; // 0 - текущее время, 1 - журнал

void setup() {
  pinMode(gasPin, INPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  
  // Инициализация модулей
  lcd.init(); rtc.begin(); SD.begin(10);
  
  lcd.backlight();
  lcd.print("Система готова");
}

void loop() {
  bool currentGasState = digitalRead(gasPin);
  
  // Фиксация изменения состояния горелки
  if (currentGasState != lastGasState) {
    DateTime now = rtc.now();
    logEvent(now, currentGasState ? "OFF" : "ON");
    lastGasState = currentGasState;
  }
  
  // Обработка кнопки просмотра журнала
  if (digitalRead(buttonPin) == LOW) {
    displayMode = !displayMode;
    if (displayMode) showLastEvents(5);
    else showCurrentTime();
    delay(300); // Защита от дребезга
  }
  
  if (!displayMode) updateDisplayCurrent();
}

void logEvent(DateTime dt, String event) {
  logFile = SD.open("log.csv", FILE_WRITE);
  if (logFile) {
    logFile.print(dt.year()); logFile.print("-");
    logFile.print(dt.month()); logFile.print("-");
    logFile.print(dt.day()); logFile.print(";");
    logFile.print(dt.hour()); logFile.print(":");
    logFile.print(dt.minute()); logFile.print(":");
    logFile.print(dt.second()); logFile.print(";");
    logFile.println(event);
    logFile.close();
  }
}
