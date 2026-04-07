#define BLYNK_TEMPLATE_ID "YourTemplateID"
#define BLYNK_DEVICE_NAME "GasDetector"
#define BLYNK_AUTH_TOKEN "YourAuthToken"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

#define MQ_PIN 34
#define BUZZER 25

LiquidCrystal_I2C lcd(0x27, 16, 2);

int gasValue = 0;
int threshold = 400;

void setup() {
  Serial.begin(115200);

  pinMode(MQ_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);

  lcd.init();
  lcd.backlight();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  lcd.setCursor(0,0);
  lcd.print("Gas Monitor");
  delay(2000);
  lcd.clear();
}

void loop() {
  Blynk.run();

  gasValue = analogRead(MQ_PIN);

  Serial.println(gasValue);

  lcd.setCursor(0,0);
  lcd.print("Gas:");
  lcd.print(gasValue);

  Blynk.virtualWrite(V0, gasValue);

  if (gasValue > threshold) {
    digitalWrite(BUZZER, HIGH);
    lcd.setCursor(0,1);
    lcd.print("ALERT!!!       ");
    Blynk.virtualWrite(V1, 1);
  } else {
    digitalWrite(BUZZER, LOW);
    lcd.setCursor(0,1);
    lcd.print("Safe           ");
    Blynk.virtualWrite(V1, 0);
  }

  delay(1000);
}
