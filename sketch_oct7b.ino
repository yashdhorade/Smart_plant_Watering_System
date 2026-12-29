#define BLYNK_TEMPLATE_ID "TMPL3vQRqBqIq"
#define BLYNK_TEMPLATE_NAME "plant watering"
#define BLYNK_AUTH_TOKEN "w00skVDvH7ocs4SIasA9h-rN1kzD6SlM"

// #define BLYNK_TEMPLATE_ID "TMPL3wVSj3Xjb"
// #define BLYNK_TEMPLATE_NAME "Plant watering system"
// #define BLYNK_AUTH_TOKEN "tKwd_I4-gJdvDjcEMdZOHJTbJGuFxgUm"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ==== Pin Definitions ====
#define SOIL_PIN A0
#define RELAY_PIN D5

// ==== LCD Setup ====
LiquidCrystal_I2C lcd(0x3F, 16, 2);  // Change 0x3F if needed

// ==== Soil Calibration ====
int dryValue = 1024;   // Dry soil value
int wetValue = 200;    // Wet soil value
int threshold = 40;    // Moisture % below this → Watering ON
bool relayActiveLow = true; // Set true if relay works LOW

// ==== Variables ====
int soilValue = 0;
int moisturePercent = 0;
bool pumpState = false;

// ==== WiFi Credentials ====
char ssid[] = "Redmi10";
char pass[] = "1234567890";

void setup() {
  Serial.begin(9600);
  pinMode(SOIL_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);

  // Initial relay state
  if (relayActiveLow)
    digitalWrite(RELAY_PIN, HIGH);
  else
    digitalWrite(RELAY_PIN, LOW);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");
  lcd.setCursor(0, 1);
  lcd.print("Please Wait...");
  
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);


  lcd.clear();+
  lcd.print("Connected!");
  delay(1500);
  lcd.clear();
}

void loop() {
  Blynk.run();
  readSoilMoisture();
  controlMotor();
  updateDisplay();
  sendToBlynk();
  delay(2000);
}

// ==== Function: Read Soil Moisture ====
void readSoilMoisture() {
  soilValue = analogRead(SOIL_PIN);
  moisturePercent = map(soilValue, dryValue, wetValue, 0, 100);
  moisturePercent = constrain(moisturePercent, 0, 100);
  
  Serial.print("Soil Analog: ");
  Serial.print(soilValue);
  Serial.print(" | Moisture: ");
  Serial.print(moisturePercent);
  Serial.println("%");
}

// ==== Function: Control Pump via Relay ====
void controlMotor() {
  if (moisturePercent < threshold) {
    pumpState = true;
    if (relayActiveLow)
      digitalWrite(RELAY_PIN, LOW);
    else
      digitalWrite(RELAY_PIN, HIGH);
    Serial.println("Soil Dry → Pump ON");
  } else {
    pumpState = false;
    if (relayActiveLow)
      digitalWrite(RELAY_PIN, HIGH);
    else
      digitalWrite(RELAY_PIN, LOW);
    Serial.println("Soil Wet → Pump OFF");
  }
}

// ==== Function: Update LCD ====
void updateDisplay() {
  lcd.setCursor(0, 0);
  lcd.print("Moisture:");
  lcd.print(moisturePercent);
  lcd.print("%   ");

  lcd.setCursor(0, 1);
  if (pumpState)
    lcd.print("Watering...     ");
  else
    lcd.print("Soil OK         ");
}

// ==== Function: Send Data to Blynk ====
void sendToBlynk() {
  Blynk.virtualWrite(V0, moisturePercent);
  Blynk.virtualWrite(V1, pumpState ? 1 : 0);
}

