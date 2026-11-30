# ESPHome components

[![License][license-shield]][license]
[![ESPHome release][esphome-release-shield]][esphome-release]

[license-shield]: https://img.shields.io/static/v1?label=License&message=GPL%203.0&color=orange&logo=license
[license]: https://opensource.org/license/gpl-3-0
[esphome-release-shield]: https://img.shields.io/static/v1?label=ESPHome&message=2026.10&color=green&logo=esphome
[esphome-release]: https://GitHub.com/esphome/esphome/releases/



A collection of my ESPHome components.

To use this repository you should configure it inside your yaml-configuration:

```yaml
esphome:
  name: receiver
  friendly_name: receiver
  libraries:
    - "SPI"
    - "sandeepmistry/LoRa@^0.8.0"  # Add LoRa library
on_boot: 
    then:
      - text_sensor.template.publish:
          id: lora_sensor
          state: "_____"
api: 
  custom_services: true # This Line is Required

external_components:
  - source: github://atshome/esphome-components
spi: #SPI BUS
  clk_pin: D5
  miso_pin: D6
  mosi_pin: D7
```

## Usage examples

ATTENTION: Add SPI Bus and add custom_services: true for Receiver and Lora Connect and Lora Receive Can be Added Simultaneously

1. Receiver Needs this Code

```yaml

esphome:
  name: receiver
  friendly_name: receiver
  libraries:
    - "SPI"
    - "sandeepmistry/LoRa@^0.8.0"  # Add LoRa library
on_boot: 
    then:
      - text_sensor.template.publish:
          id: lora_sensor
          state: "_____"

api:  # This Line is Required
  custom_services: true # This Line is Required

external_components:
  - source: github://atshome/esphome-components

spi: #SPI BUS
  clk_pin: D5
  miso_pin: D6
  mosi_pin: D7

lora_receiver: # Lora Receiver Component
  id: lora_receive
  sensor: lora_sensor

```

2. Add Text Sensor to Receiver 

```yaml

text_sensor: # Lora Received Data Will be Stored in this Text Sensor.
  - platform: template
    name: "LoRa Data"
    id: lora_sensor

```

3. Add Reset Switch

```yaml
switch: # Switch to Reset and Initialize Lora
  - platform: template
    id: template1
    name: INIT SX1278
    turn_on_action: 
      then:
        - switch.turn_on: rst
        - delay: 50ms
        - switch.turn_off: rst
        - delay: 50ms
        - lambda: |-
            id(lora_receive)->initialize_lora();
```
## What's next

* Waiting for Your Suggestions 😁😁

## Acknowledgments

You are free to use and modify these code to better fit your project and you can star the project

Cheers!!
