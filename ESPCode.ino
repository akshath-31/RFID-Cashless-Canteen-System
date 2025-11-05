#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "RFID Wallet"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_TOKEN"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

String data = "";
String card1="", card2="";

void setup() {
  Serial.begin(9600);   // Match Arduino baud
  Blynk.begin(auth, ssid, pass);
  delay(1000);
}

void loop() {
  Blynk.run();

  if (Serial.available()) {
    char c = Serial.read();
    data += c;

    if (c == '\n' || c == '\r') {

      data.trim();

      if (data.startsWith("C1=")) {
        card1 = data.substring(3);
        Blynk.virtualWrite(V1, card1);
        Serial.println("Blynk Updated Card 1 = " + card1);
      }

      if (data.startsWith("C2=")) {
        card2 = data.substring(3);
        Blynk.virtualWrite(V2, card2);
        Serial.println("Blynk Updated Card 2 = " + card2);
      }

      data = "";
    }
  }
}
