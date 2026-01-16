#include <ESP8266WiFi.h>
#include <WiFiUdp.h>

WiFiUDP Udp;
const int port = 1234;
char packetBuffer[255];
const int ledPin = 5;
bool ledStatus = LOW;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  WiFi.begin("ESP_Master", "12345678");
  while (WiFi.status() != WL_CONNECTED) { delay(500); }
  Udp.begin(port);
}

void loop() {
  int packetSize = Udp.parsePacket();
  if (packetSize) {
    int len = Udp.read(packetBuffer, 255);
    packetBuffer[len] = 0; // Null terminate
    
    if (String(packetBuffer) == "TOGGLE") {
      ledStatus = !ledStatus;
      digitalWrite(ledPin, ledStatus);
      Serial.println("LED Toggled via UDP!");
    }
  }
}
