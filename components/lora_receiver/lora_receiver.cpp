#include "lora_receiver.h"
#include "esphome/components/api/custom_api_device.h"

namespace esphome {
namespace lora_receiver {

#define LORA_SS 15
#define LORA_DIO0 A0
#define LORA_SYNC_WORD 0xF3

String sanitize_utf8(String input) {
  String sanitized = "";
  for (int i = 0; i < input.length(); i++) {
    char c = input[i];
    if (c >= 32 && c <= 126) {  // Allow only printable ASCII
      sanitized += c;
    }
  }
  return sanitized;
}

void LoRaReceiver::initialize_lora() {
  ESP_LOGI("LoRaReceiver", "Initializing LoRa...");

  LoRa.setPins(LORA_SS, LORA_DIO0);
  if (!LoRa.begin(433E6)) {
    ESP_LOGE("LoRaReceiver", "LoRa initialization failed! Check wiring.");
    return;
  }

  LoRa.setSyncWord(LORA_SYNC_WORD);
//  LoRa.setSpreadingFactor(11); //6 to 12, 6 Means Lower Range high data 12 means higher range lower data
  ESP_LOGI("LoRaReceiver", "LoRa initialized successfully.");
  LoRa.receive();
}

void LoRaReceiver::setup() {
  this->initialize_lora();  // Default startup init
  register_service(&LoRaReceiver::initialize_lora, "initialize_lora");  // <-- makes it callable via YAML
}

void LoRaReceiver::loop() {
  if (LoRa.parsePacket()) {  
    String received = "";
    while (LoRa.available()) {
      received += (char)LoRa.read();  
    }

    String clean_message = sanitize_utf8(received);  
    if (this->sensor_ != nullptr) {
      this->sensor_->publish_state(clean_message.c_str());
    }
    LoRa.receive();
  }
 }
}  // namespace lora_receiver
}  // namespace esphome