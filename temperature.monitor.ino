#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

void setup() {
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  lcd.begin(16, 2);
  Serial.begin(9600);
}

void loop() {
  float voltage = analogRead(A0) * 5.0 / 1024;
  float temp = (voltage - 0.5) * 100;

  lcd.clear();
  lcd.print("Temp: ");
  lcd.print(temp);
  lcd.print(" C");
  lcd.setCursor(0, 1);

  if (temp > 40) {
    lcd.print("ALERT!");
    digitalWrite(6, HIGH);
    tone(7, 1000);
  } else {
    lcd.print("Normal");
    digitalWrite(6, LOW);
    noTone(7);
  }                          // if-else ends here

  Serial.print("Time(s): "); // runs for every temperature
  Serial.print(millis() / 1000);
  Serial.print("  Temp: ");
  Serial.println(temp);

  delay(500);
}