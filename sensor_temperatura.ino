#include <DHT.h>
#include <LiquidCrystal.h>

#define DHTPIN 2
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// Orden: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

void setup() {
  Serial.begin(9600);
  dht.begin();

  lcd.begin(16, 2);
  lcd.print("Iniciando...");
}

void loop() {
  delay(2000);

  float temperatura = dht.readTemperature();
  float humedad = dht.readHumidity();

  lcd.clear();

  if (isnan(temperatura) || isnan(humedad)) {
    lcd.setCursor(0, 0);
    lcd.print("Error al leer");
    lcd.setCursor(0, 1);
    lcd.print("el DHT22");
    Serial.println("Error al leer el DHT22");
    return;
  }

  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperatura, 1);
  lcd.print(" C");

  lcd.setCursor(0, 1);
  lcd.print("Humedad: ");
  lcd.print(humedad, 1);
  lcd.print("%");

  Serial.print("Temperatura: ");
  Serial.print(temperatura, 1);
  Serial.print(" C   Humedad: ");
  Serial.print(humedad, 1);
  Serial.println("%");
}