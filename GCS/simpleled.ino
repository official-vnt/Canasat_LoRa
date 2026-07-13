#include <SPI.h>
#include <LoRa.h>

#define LORA_SS    5
#define LORA_RST   14
#define LORA_DIO0  2

void setup() {
  Serial.begin(115200);

  SPI.begin(18, 19, 23, LORA_SS);

  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(433E6)) {
    Serial.println("LoRa init failed!");
    while (true);
  }

  Serial.println("Type ON or OFF and press Enter");
}

void loop() {
  if (Serial.available()) {

    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd.length()) {

      LoRa.beginPacket();
      LoRa.print(cmd);
      LoRa.endPacket();

      Serial.print("Sent: ");
      Serial.println(cmd);
    }
  }
}