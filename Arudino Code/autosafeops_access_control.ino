#include <Wire.h>
#include <LiquidCrystal_I2C.h>


LiquidCrystal_I2C lcd(0x27, 16, 2);


#define sensor_pin A0 
#define G_led 8 
#define R_led 9 
#define buzzer 13
#define relayPin 10


float adcValue = 0, val = 0, mgL = 0;
float baseline = 0;

void setup() {
  pinMode(sensor_pin, INPUT);
  pinMode(G_led, OUTPUT);
  pinMode(R_led, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW);

  lcd.init();
  lcd.backlight();
  Serial.begin(9600);

  // Calibration
  lcd.setCursor(0, 0);
  lcd.print("Calibrating...");
  for (int i = 0; i < 20; i++) {
    baseline += analogRead(sensor_pin);
    delay(100);
  }
  baseline = baseline / 20;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Ready...");
  delay(1000);
  lcd.clear();
}

void loop() {
  // Countdown
  lcd.setCursor(0, 0);
  lcd.print("Blow in: 3...   ");
  delay(1000);
  lcd.setCursor(0, 0);
  lcd.print("Blow in: 2...   ");
  delay(1000);
  lcd.setCursor(0, 0);
  lcd.print("Blow in: 1...   ");
  delay(1000);
  lcd.clear();

  
  float sumADC = 0;
  int count = 0;
  unsigned long startTime = millis();
  while (millis() - startTime < 6000) {
    adcValue = analogRead(sensor_pin);
    sumADC += adcValue;
    count++;

    val = ((adcValue - baseline) * 5.0) / 1024.0;
    if (val < 0) val = 0;
    mgL = 0.67 * val;

    lcd.setCursor(0, 0);
    lcd.print(" BAC: ");
    lcd.print(mgL, 3);
    lcd.print("mg/L   ");
    delay(200);
  }

  
  val = (((sumADC / count) - baseline) * 5.0) / 1024.0;
  if (val < 0) val = 0;
  mgL = 0.67 * val;

  lcd.setCursor(0, 0);
  lcd.print("Final BAC: ");
  lcd.print(mgL, 3);

  lcd.setCursor(0, 1);
  if (mgL > 0.8) {
    lcd.print("      Drunk     ");
    digitalWrite(buzzer, HIGH);
    digitalWrite(G_led, LOW);
    digitalWrite(R_led, HIGH);
    digitalWrite(relayPin, HIGH);
  } else {
    lcd.print("     Normal     ");
    digitalWrite(buzzer, LOW);
    digitalWrite(G_led, HIGH);
    digitalWrite(R_led, LOW);
    digitalWrite(relayPin, LOW);
  }

  Serial.println(String(mgL, 3) + "," + (mgL > 0.8 ? "Alcohol Detected" : "Safe") + "," + (mgL > 0.8 ? "Access Denied" : "Access Granted"));

  
  delay(5000);
  digitalWrite(buzzer, LOW);
  digitalWrite(G_led, LOW);
  digitalWrite(R_led, LOW);
  digitalWrite(relayPin, LOW);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Ready for Next");
  delay(2000);
  lcd.clear();
}
