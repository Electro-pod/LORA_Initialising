#include <SPI.h>
#include <LoRa.h>

// LoRa pin configuration for ESP32 Wroom DevKit (38-pin)
#define LORA_SCK   18   // GPIO18  - SCK
#define LORA_MISO  19   // GPIO19  - MISO
#define LORA_MOSI  23   // GPIO23  - MOSI
#define LORA_SS    5    // GPIO5   - CS / NSS
#define LORA_RST   32   // GPIO14  - RESET
#define LORA_DIO0  26   // GPIO26  - DIO0

void setup() {
  Serial.begin(9600);
  while (!Serial);
  Serial.println("LoRa Receiver - ESP32 Wroom DevKit");

  // Initialize SPI and LoRa
  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(433E6)) {  // Match frequency with transmitter
    Serial.println("LoRa Initialization Failed!");
    while (1);
  }

  Serial.println("LoRa Receiver Initialized Successfully!");
}

void loop() {
  int packetSize = LoRa.parsePacket();

  if (packetSize) {
    Serial.print("Receiving Data: ");

    // Read received packet
    while (LoRa.available()) {
      String receivedData = LoRa.readString();
      Serial.println(receivedData);
    }

    // Optional: Show signal strength (RSSI)
    Serial.print("RSSI: ");
    Serial.println(LoRa.packetRssi());
  }
}
