#include <SoftwareSerial.h>
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9

SoftwareSerial esp(2, 3); // RX, TX for ESP01

MFRC522 rfid(SS_PIN, RST_PIN);
String cardID = "";

int balance1 = 50;
int balance2 = 50;

String card1 = "A3 8C D2 1B";  // Card UID 1
String card2 = "63 F7 4A 8B";  // Card UID 2

// Function to send data to ESP
void sendESP(String d) {
  esp.println(d);
  delay(100);
}

void setup() {
  Serial.begin(9600);
  esp.begin(9600);

  SPI.begin();
  rfid.PCD_Init();
  
  Serial.println("Scan RFID Card...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

  cardID = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    cardID += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) cardID += " ";
  }
  cardID.toUpperCase();

  Serial.print("Card UID: ");
  Serial.println(cardID);

  if (cardID == card1) {
    balance1 -= 5;
    if (balance1 < 0) balance1 = 0;
    Serial.print("CARD1 Balance: ");
    Serial.println(balance1);
    sendESP("CARD1:" + String(balance1));
  }

  else if (cardID == card2) {
    balance2 -= 5;
    if (balance2 < 0) balance2 = 0;
    Serial.print("CARD2 Balance: ");
    Serial.println(balance2);
    sendESP("CARD2:" + String(balance2));
  }

  rfid.PICC_HaltA();
}
