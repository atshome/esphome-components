#include "lora_connect.h"

namespace esphome {
namespace lora_connect {

static LoRaComponent *global_lora = nullptr;

void LoRaComponent::setup() {
  global_lora = this;

  LoRa.setPins(15, A0);
  LoRa.setTxPower(20);
  LoRa.setSyncWord(0xF3);
//  LoRa.setSpreadingFactor(11);
  if (!LoRa.begin(433E6)) {  
    ESP_LOGE("LoRa", "Starting LoRa failed!");
  } else {
    ESP_LOGI("LoRa", "LoRa initialized on 433 MHz");
  }
}

void LoRaComponent::send(const std::string &msg) {
  LoRa.beginPacket();
  LoRa.print(msg.c_str());
  LoRa.endPacket(true);  
  ESP_LOGI("LoRa", "Sent message: %s", msg.c_str());
}

void loop() {
    
}

}  // namespace lora_connect
}  // namespace esphome
