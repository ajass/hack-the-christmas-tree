# Home Assistant Integration

## Overview

The ESP32-S3 connects to Home Assistant via MQTT. The ESP32 publishes
state and subscribes to commands. HA discovers the entities automatically
via MQTT discovery.

## Prerequisites

- Home Assistant OS running with the MQTT broker (Mosquitto) addon
- The ESP32-S3 and HA on the same network (or reachable via MQTT)
- The ESP32-S3 firmware must include PubSubClient and WiFi connectivity

## MQTT Broker Configuration

The ESP32-S3 needs the MQTT broker address. Configure via the web
interface or hardcode in firmware:

```cpp
const char* mqtt_server = "192.168.15.3";  // HA IP or MQTT broker
const int mqtt_port = 1883;
const char* mqtt_user = "addons";           // Mosquitto addon user
const char* mqtt_pass = "";                 // Mosquitto addon password
```

The HA instance is at 192.168.15.3 (IoT VLAN). The ESP32-S3 should be
on the same VLAN or have MQTT access to the broker.

## MQTT Topic Structure

Base topic: `xmas_tree`

### State topics (ESP32 publishes)

| Topic | Payload | Description |
|-------|---------|-------------|
| `xmas_tree/status` | `online` / `offline` | LWT (Last Will and Testament) |
| `xmas_tree/power/state` | `ON` / `OFF` | Current power state |
| `xmas_tree/preset/state` | `1`, `2`, `3`, ... | Current preset number |
| `xmas_tree/mode/state` | `steady`, `fade`, `twinkle`, ... | Current mode |
| `xmas_tree/rssi` | `-65` | WiFi RSSI in dBm |
| `xmas_tree/last_command` | `power_on` | Last RF command sent |

### Command topics (ESP32 subscribes)

| Topic | Payload | Action |
|-------|---------|--------|
| `xmas_tree/power/command` | `ON` / `OFF` | Toggle tree power |
| `xmas_tree/preset/command` | `1`, `2`, `3`, ... | Set preset |
| `xmas_tree/mode/command` | `steady`, `fade`, `twinkle`, ... | Set mode |

## MQTT Discovery Configuration

The ESP32 publishes discovery payloads so HA automatically creates
entities. These are published to the `homeassistant/` topic tree at
boot.

### Switch: Power

Topic: `homeassistant/switch/xmas_tree/power/config`

```json
{
  "name": "Christmas Tree Power",
  "state_topic": "xmas_tree/power/state",
  "command_topic": "xmas_tree/power/command",
  "payload_on": "ON",
  "payload_off": "OFF",
  "state_on": "ON",
  "state_off": "OFF",
  "unique_id": "xmas_tree_power",
  "device": {
    "identifiers": ["xmas_tree_controller"],
    "name": "Christmas Tree",
    "model": "ESP32-S3 + CC1101",
    "manufacturer": "DIY"
  }
}
```

### Select: Preset

Topic: `homeassistant/select/xmas_tree/preset/config`

```json
{
  "name": "Christmas Tree Preset",
  "state_topic": "xmas_tree/preset/state",
  "command_topic": "xmas_tree/preset/command",
  "options": ["1", "2", "3", "4", "5", "6", "7", "8"],
  "unique_id": "xmas_tree_preset",
  "device": {
    "identifiers": ["xmas_tree_controller"]
  }
}
```

### Select: Mode

Topic: `homeassistant/select/xmas_tree/mode/config`

```json
{
  "name": "Christmas Tree Mode",
  "state_topic": "xmas_tree/mode/state",
  "command_topic": "xmas_tree/mode/command",
  "options": ["steady", "fade", "twinkle", "chase", "rainbow"],
  "unique_id": "xmas_tree_mode",
  "device": {
    "identifiers": ["xmas_tree_controller"]
  }
}
```

### Sensor: WiFi RSSI

Topic: `homeassistant/sensor/xmas_tree/rssi/config`

```json
{
  "name": "Christmas Tree WiFi Signal",
  "state_topic": "xmas_tree/rssi",
  "unit_of_measurement": "dBm",
  "device_class": "signal_strength",
  "unique_id": "xmas_tree_rssi",
  "device": {
    "identifiers": ["xmas_tree_controller"]
  }
}
```

## Firmware MQTT Implementation

```cpp
#include <WiFiClient.h>
#include <PubSubClient.h>

WiFiClient espClient;
PubSubClient client(espClient);

void mqttCallback(char* topic, byte* payload, unsigned int length) {
    String message;
    for (int i = 0; i < length; i++) {
        message += (char)payload[i];
    }

    if (String(topic) == "xmas_tree/power/command") {
        if (message == "ON")  sendRFCommand(CMD_POWER_ON);
        if (message == "OFF") sendRFCommand(CMD_POWER_OFF);
        client.publish("xmas_tree/power/state", message.c_str(), true);
    }
    // ... handle preset, mode commands
}

void mqttReconnect() {
    while (!client.connected()) {
        if (client.connect("xmas_tree_controller",
                           mqtt_user, mqtt_pass,
                           "xmas_tree/status", 0, true, "offline")) {
            client.subscribe("xmas_tree/power/command");
            client.subscribe("xmas_tree/preset/command");
            client.subscribe("xmas_tree/mode/command");
            client.publish("xmas_tree/status", "online", true);
            publishDiscovery();
        } else {
            delay(5000);
        }
    }
}
```

## HA Dashboard Card

Example Lovelace card for the Christmas tree:

```yaml
type: entities
title: Christmas Tree
entities:
  - entity: switch.xmas_tree_power
    name: Power
  - entity: select.xmas_tree_preset
    name: Preset
  - entity: select.xmas_tree_mode
    name: Mode
  - entity: sensor.xmas_tree_rssi
    name: WiFi Signal
```

## Automations

Example: Turn on the tree at sunset

```yaml
alias: "Christmas Tree On at Sunset"
trigger:
  platform: sun
  event: sunset
action:
  service: switch.turn_on
  target:
    entity_id: switch.xmas_tree_power
```

## Security Considerations

- MQTT traffic on the local network is unencrypted by default. If the
  broker supports TLS, use it.
- Use MQTT username/password authentication (Mosquitto addon supports this).
- The ESP32-S3 should be on the IoT VLAN, not the main network.
- Do not expose the MQTT broker to the internet.
- The web interface on the ESP32 has no authentication by default. Consider
  adding HTTP basic auth if the device is on a shared network.
