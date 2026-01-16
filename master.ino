#include <ESP8266WiFi.h>
#include <WiFiUdp.h>

WiFiUDP Udp;
const char* clientIP = "192.168.4.2";
const int port = 1234;
const int buttonPin = 4;
bool lastButtonState = HIGH;

void setup() {
  Serial.begin(115200);
  pinMode(buttonPin, INPUT_PULLUP);
  WiFi.softAP("ESP_Master", "12345678");
  Udp.begin(port);
}

void loop() {
  int currentButtonState = digitalRead(buttonPin);
  if (currentButtonState == LOW && lastButtonState == HIGH) {
    Serial.println("Sending UDP Toggle...");
    Udp.beginPacket(clientIP, port);
    Udp.write("TOGGLE");
    Udp.endPacket(); // This is extremely fast (microseconds)
    delay(10); 
  }
  lastButtonState = currentButtonState;
}
