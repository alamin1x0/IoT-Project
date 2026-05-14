#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ESP32Servo.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

String apiKey = "3BCVSSZWGOAOT63Q";

Servo servoMotor;

void setup() {

  Serial.begin(115200);

  servoMotor.attach(18);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi Connected!");
}

void loop() {

  int value = analogRead(34);

  int angle = map(value, 0, 4095, 0, 180);

  servoMotor.write(angle);

  Serial.print("Potentiometer: ");
  Serial.println(value);

  Serial.print("Servo Angle: ");
  Serial.println(angle);

  HTTPClient http;

  String url =
    "http://api.thingspeak.com/update?api_key=" +
    apiKey +
    "&field1=" +
    String(value);

  http.begin(url);

  int code = http.GET();

  Serial.print("HTTP Code: ");
  Serial.println(code);

  http.end();

  delay(1000);
}