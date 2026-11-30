import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import text_sensor
from esphome.const import CONF_ID

DEPENDENCIES = []

lora_ns = cg.esphome_ns.namespace("lora_receiver")
LoRaReceiver = lora_ns.class_("LoRaReceiver", cg.Component)

CONFIG_SCHEMA = cv.Schema({
    cv.GenerateID(): cv.declare_id(LoRaReceiver),
    cv.Required("sensor"): cv.use_id(text_sensor.TextSensor),
}).extend(cv.COMPONENT_SCHEMA)

async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    sensor = await cg.get_variable(config["sensor"])
    cg.add(var.set_sensor(sensor))
    await cg.register_component(var, config)
