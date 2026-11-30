#pragma once

#include "esphome.h"
#include <SPI.h>
#include <LoRa.h>
#include <map>
#include <string>
#include <functional>

namespace esphome {
namespace lora_connect {

class LoRaComponent : public Component {
 public:
  void setup() override;
  void send(const std::string &msg);
};

}  // namespace lora_connect
}  // namespace esphome
