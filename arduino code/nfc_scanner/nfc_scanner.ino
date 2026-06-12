#include <SPI.h>
#include <MFRC522.h>

#define RST_PIN   9
#define SS_PIN    10
#define SAMPLES   500

MFRC522 mfrc522(SS_PIN, RST_PIN);

int tag_label = 0;

void setup() {
  Serial.begin(115200);
  SPI.begin();
  mfrc522.PCD_Init();
  delay(200);
  Serial.println("# NFC Tag Fingerprinting Scanner");
  Serial.println("# Send tag label number (e.g. '1') then place card");
  Serial.println("# CSV header:");
  Serial.println("tag_label,response_us,atqa0,atqa1,uid0,uid1,uid2,uid3,gain_reg");
}

void loop() {
  if (Serial.available()) {
    tag_label = Serial.parseInt();
    Serial.flush();
    Serial.print("# Scanning tag label: ");
    Serial.println(tag_label);
    Serial.println("# Place card on reader now...");

    int count = 0;
    while (count < SAMPLES) {

      // reset the reader before every attempt
      mfrc522.PCD_Init();
      delay(5);

      if (!mfrc522.PICC_IsNewCardPresent()) {
        delay(50);
        continue;
      }

      unsigned long t_start = micros();
      byte atqaBuffer[2];
      byte atqaSize = sizeof(atqaBuffer);
      MFRC522::StatusCode status = mfrc522.PICC_RequestA(atqaBuffer, &atqaSize);
      unsigned long t_end = micros();
      unsigned long response_us = t_end - t_start;

      if (status != MFRC522::STATUS_OK) {
        delay(50);
        continue;
      }

      if (!mfrc522.PICC_ReadCardSerial()) {
        delay(50);
        continue;
      }

      byte gain_reg = mfrc522.PCD_GetAntennaGain();

      Serial.print(tag_label);                      Serial.print(",");
      Serial.print(response_us);                    Serial.print(",");
      Serial.print(atqaBuffer[0]);                  Serial.print(",");
      Serial.print(atqaBuffer[1]);                  Serial.print(",");
      Serial.print(mfrc522.uid.uidByte[0]);         Serial.print(",");
      Serial.print(mfrc522.uid.uidByte[1]);         Serial.print(",");
      Serial.print(mfrc522.uid.uidByte[2]);         Serial.print(",");
      Serial.print(mfrc522.uid.uidByte[3]);         Serial.print(",");
      Serial.println(gain_reg);

      count++;

      mfrc522.PICC_HaltA();
      mfrc522.PCD_StopCrypto1();
      delay(30);
    }

    Serial.print("# Done! Collected ");
    Serial.print(SAMPLES);
    Serial.println(" samples. Send next tag label.");
  }
}