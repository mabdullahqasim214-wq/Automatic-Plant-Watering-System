#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <avr/wdt.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int soilSensor = A0;
const int relayPin = 7;
const int buzzerPin = 8;

const int dryThreshold = 650;
const int wetThreshold = 550;

bool pumpOn = false;
bool lcdAvailable = false;

unsigned long lastDisplay = 0;

void setup() {

  MCUSR = 0;
  wdt_disable();

  digitalWrite(relayPin, HIGH);
  pinMode(relayPin, OUTPUT);

  digitalWrite(buzzerPin, LOW);
  pinMode(buzzerPin, OUTPUT);

  pinMode(soilSensor, INPUT);

  Serial.begin(9600);

  wdt_enable(WDTO_2S);

  Wire.begin();
  Wire.setClock(100000);

#ifdef WIRE_HAS_TIMEOUT
  Wire.setWireTimeout(3000, true);
#endif

  Wire.beginTransmission(0x27);
  lcdAvailable = (Wire.endTransmission() == 0);

  if (lcdAvailable) {
    wdt_reset();
    lcd.init();
    lcd.backlight();
    lcd.clear();
  }

  wdt_reset();
}

void loop() {

  wdt_reset();

  long total = 0;

  for (int i = 0; i < 5; i++) {
    total += analogRead(soilSensor);
    delay(2);
  }

  int soilValue = total / 5;

  int moisture = map(soilValue, 850, 350, 0, 100);
  moisture = constrain(moisture, 0, 100);

  bool wasOn = pumpOn;

  if (soilValue >= dryThreshold) {
    pumpOn = true;
  }
  else if (soilValue <= wetThreshold) {
    pumpOn = false;
  }

  digitalWrite(relayPin, pumpOn ? LOW : HIGH);
  digitalWrite(buzzerPin, pumpOn ? HIGH : LOW);

  // LCD sirf tab dobara init hoga jab pump ON/OFF ho
  if (lcdAvailable && pumpOn != wasOn) {
    delay(100);
    wdt_reset();
    lcd.init();
    lcd.backlight();
    wdt_reset();
  }

  // Har 200 ms par display update
  if (millis() - lastDisplay >= 200) {

    lastDisplay = millis();

    Serial.print("Sensor: ");
    Serial.print(soilValue);
    Serial.print(" | Moisture: ");
    Serial.print(moisture);
    Serial.print("% | Pump: ");
    Serial.println(pumpOn ? "ON" : "OFF");

    if (lcdAvailable) {

      char line[17];

      snprintf(line, sizeof(line), "Moisture:%3d%%   ", moisture);

      lcd.setCursor(0, 0);
      lcd.print(line);

      lcd.setCursor(0, 1);
      lcd.print(pumpOn ? "DRY - PUMP ON   " : "WET - PUMP OFF  ");
    }
  }

  delay(20);
}
