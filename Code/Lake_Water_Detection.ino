#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Potentiometer pins
const int phPin = A0;
const int turbidityPin = A1;

// DS18B20 temperature sensor
const int tempPin = 8;
OneWire oneWire(tempPin);
DallasTemperature sensors(&oneWire);

// LED pins
const int greenLED = 6;
const int redLED = 7;

void setup()
{
  Serial.begin(9600);

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  // LCD initialization
  lcd.init();
  lcd.backlight();

  // Temperature sensor initialization
  sensors.begin();

  lcd.setCursor(0, 0);
  lcd.print("SMART LAKE");
  lcd.setCursor(0, 1);
  lcd.print("MONITORING");

  delay(2000);
  lcd.clear();
}

void loop()
{
  // Read pH potentiometer
  int phRaw = analogRead(phPin);
  float pH = phRaw * 14.0 / 1023.0;

  // Read turbidity potentiometer
  int turbidityRaw = analogRead(turbidityPin);
  int turbidity = map(turbidityRaw, 0, 1023, 0, 100);

  // Read DS18B20 temperature
  sensors.requestTemperatures();
  float temperature = sensors.getTempCByIndex(0);

  bool sensorError = (temperature == DEVICE_DISCONNECTED_C);

  // Check water quality
  bool pollution = false;

  if (pH < 6 || pH > 9)
    pollution = true;

  if (turbidity > 70)
    pollution = true;

  if (!sensorError)
  {
    if (temperature < 15 || temperature > 35)
      pollution = true;
  }

  // LED indication
  if (pollution || sensorError)
  {
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);
  }
  else
  {
    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);
  }

  // Display readings
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("pH:");
  lcd.print(pH, 1);

  lcd.print(" Turb:");
  lcd.print(turbidity);

  lcd.setCursor(0, 1);

  if (sensorError)
  {
    lcd.print("Temp: SENSOR ERR");
  }
  else
  {
    lcd.print("Temp:");
    lcd.print(temperature, 1);
    lcd.print((char)223);
    lcd.print("C");
  }

  // Serial Monitor readings
  Serial.print("pH: ");
  Serial.print(pH, 1);

  Serial.print(" | Turbidity: ");
  Serial.print(turbidity);
  Serial.print("%");

  Serial.print(" | Temperature: ");

  if (sensorError)
  {
    Serial.print("SENSOR ERROR");
  }
  else
  {
    Serial.print(temperature, 1);
    Serial.print(" C");
  }

  Serial.print(" | Status: ");

  if (sensorError)
    Serial.println("CHECK TEMPERATURE SENSOR");
  else if (pollution)
    Serial.println("POLLUTION ALERT");
  else
    Serial.println("WATER NORMAL");

  delay(2500);

  // Display water quality status
  lcd.clear();

  if (sensorError)
  {
    lcd.setCursor(0, 0);
    lcd.print("CHECK TEMP");
    lcd.setCursor(0, 1);
    lcd.print("SENSOR");
  }
  else if (pollution)
  {
    lcd.setCursor(0, 0);
    lcd.print("POLLUTION");
    lcd.setCursor(0, 1);
    lcd.print("ALERT!");
  }
  else
  {
    lcd.setCursor(0, 0);
    lcd.print("WATER QUALITY");
    lcd.setCursor(0, 1);
    lcd.print("NORMAL");
  }

  delay(2500);
}