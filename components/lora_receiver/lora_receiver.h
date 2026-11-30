#pragma once

#include "esphome.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/api/custom_api_device.h"
#include <LoRa.h>

namespace esphome {
namespace lora_receiver {

class LoRaReceiver : public Component, public api::CustomAPIDevice {
 public:
  void setup() override;
  void loop() override;
  void initialize_lora();
  void set_sensor(text_sensor::TextSensor *sensor) { this->sensor_ = sensor; };
  

 protected:
  text_sensor::TextSensor *sensor_{nullptr};  
};

}  // namespace lora_receiver
}  // namespace esphome
