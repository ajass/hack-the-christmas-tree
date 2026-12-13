# Firmware

Production firmware for the ESP32-S3 N16R8 + CC1101 Christmas tree controller.

## Directory Structure

| Directory | Purpose | Status |
|-----------|---------|--------|
| `01-rf-detect/` | CC1101 init, detect when remote transmits | Not yet implemented |
| `02-rf-capture/` | Capture raw signal data from the remote | Not yet implemented |
| `03-rf-transmit/` | Reproduce captured commands via CC1101 | Not yet implemented |
| `04-tree-controller/` | Full controller: web + RF + MQTT | Not yet implemented |
| `05-ota/` | OTA firmware update capability | Not yet implemented |

## Building

```bash
./compile.sh [port] [sketch_path]
```

See `05-dev-environment.md` for full setup instructions.

## Library Dependencies

- RadioLib (CC1101 RF control)
- PubSubClient (MQTT)
- ESPAsyncWebServer (web interface)
- AsyncTCP (required by ESPAsyncWebServer)
- ArduinoOTA (bundled with ESP32 Arduino core)
