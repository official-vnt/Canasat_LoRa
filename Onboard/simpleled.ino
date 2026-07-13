#include <SPI.h>
#include <LoRa.h>

#define LORA_SS   D8
#define LORA_RST  D0

#define LED_PIN   D3

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  SPI.begin();

  LoRa.setPins(LORA_SS, LORA_RST, -1);

  Serial.println("Initializing LoRa...");

  if (!LoRa.begin(433E6)) {
    Serial.println("LoRa init failed!");
    while (true);
  }

  Serial.println("LoRa Receiver Ready");
}

void loop() {
  int packetSize = LoRa.parsePacket();

  if (packetSize) {

    String msg = "";

    while (LoRa.available()) {
      msg += (char)LoRa.read();
    }

    msg.trim();

    Serial.print("Received: ");
    Serial.println(msg);

    if (msg.equalsIgnoreCase("ON")) {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("LED ON");
    }
    else if (msg.equalsIgnoreCase("OFF")) {
      digitalWrite(LED_PIN, LOW);
      Serial.println("LED OFF");
    }
  }
}