#include <Arduino.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110x.h>

#define SW1PIN 4
#define SW2PIN 5
#define SW3PIN 6
#define SW4PIN 7

#define BUZZERPIN 1

#define DHTPIN 0
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

#define OLED_SDA 2
#define OLED_SCL 3

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);
  Serial.println(F("--- Test ---"));
  
  pinMode(SW1PIN, INPUT_PULLUP);
  pinMode(SW2PIN, INPUT_PULLUP);
  pinMode(SW3PIN, INPUT_PULLUP);
  pinMode(SW4PIN, INPUT_PULLUP);

  pinMode(BUZZERPIN, OUTPUT);
  tone(BUZZERPIN, 1000, 150);
  delay(150);
  noTone(BUZZERPIN);

  dht.begin();

  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(0x3C, true)) {
    Serial.println(F("[BŁĄD] Nie znaleziono ekranu OLED!"));
    while (true);
  }

  Serial.println(F("[OK] Ekran OLED wykryty!"));

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE); 
  
  display.setCursor(0, 0);
  display.println(F("HELLO WORLD!"));
  
  display.drawFastHLine(0, 10, 128, SH110X_WHITE);

  display.setTextSize(2);
  display.setCursor(0, 25);
  display.println(F("OLED: OK!"));

  display.display();
}

void loop() {
  float wilgotnosc = dht.readHumidity();
  float temperatura = dht.readTemperature(); 

  if (isnan(wilgotnosc) || isnan(temperatura)) {
    Serial.println(F("Błąd odczytu z czujnika DHT11!"));
    return;
  }

  Serial.print(F("Wilgotność: "));
  Serial.print(wilgotnosc);
  Serial.print(F("%  |  Temperatura: "));
  Serial.print(temperatura);
  Serial.println(F("°C"));

  bool sw1_pressed = (digitalRead(SW1PIN) == LOW);
  bool sw2_pressed = (digitalRead(SW2PIN) == LOW);
  bool sw3_pressed = (digitalRead(SW3PIN) == LOW);
  bool sw4_pressed = (digitalRead(SW4PIN) == LOW);

  if (sw1_pressed) {
    Serial.println(F("[KLIK] Przycisk SW1 (Zegar) wciśnięty!"));
    tone(BUZZERPIN, 523);
    delay(150);
    noTone(BUZZERPIN);
  } 
  else if (sw2_pressed) {
    Serial.println(F("[KLIK] Przycisk SW2 (Pogoda) wciśnięty!"));
    tone(BUZZERPIN, 659);
    delay(150);
    noTone(BUZZERPIN);
  } 
  else if (sw3_pressed) {
    Serial.println(F("[KLIK] Przycisk SW3 (Pomodoro) wciśnięty!"));
    tone(BUZZERPIN, 784);
    delay(150);
    noTone(BUZZERPIN);
  } 
  else if (sw4_pressed) {
    Serial.println(F("[KLIK] Przycisk SW4 (Woda) wciśnięty!"));
    tone(BUZZERPIN, 1047);
    delay(150);
    noTone(BUZZERPIN);
  } 
  else {
    noTone(BUZZERPIN);
  }
  delay(50);
}