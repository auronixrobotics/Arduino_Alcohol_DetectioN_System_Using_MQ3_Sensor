#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);

int sensorPin = A0;
int redLED = 7;
int greenLED = 6;
int buzzer = 8;

int threshold = 400;

void setup()
{
  lcd.init();
  lcd.backlight();

  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);

  lcd.setCursor(0,0);
  lcd.print("Alcohol Sensor");
  delay(2000);
  lcd.clear();
}

void loop()
{
  int alcoholValue = analogRead(sensorPin);

  Serial.println(alcoholValue);

  lcd.setCursor(0,0);
  lcd.print("Value:");
  lcd.print(alcoholValue);
  lcd.print("   ");

  if(alcoholValue > threshold)
  {
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);
    digitalWrite(buzzer, HIGH);

    lcd.setCursor(0,1);
    lcd.print("ALCOHOL FOUND ");
  }
  else
  {
    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);
    digitalWrite(buzzer, LOW);

    lcd.setCursor(0,1);
    lcd.print("SAFE          ");
  }

  delay(500);
}