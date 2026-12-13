# OTA Firmware Updates

## Overview

Once the initial firmware is flashed over USB, subsequent updates can be
pushed over Wi-Fi. This eliminates the need to physically connect the
ESP32-S3 to update firmware.

## Approach: ArduinoOTA

The ESP32 Arduino core includes ArduinoOTA support. This provides a
simple OTA update mechanism.

### Partition Scheme

OTA requires two app partitions so the new firmware can be written to
the inactive partition while the current one runs. Create a custom
partition table:

```
# partitions_ota.csv
# Name,   Type, SubType, Offset,   Size,    Flags
nvs,      data, nvs,     0x9000,   0x6000,
phy_init, data, phy,     0xf000,   0x1000,
factory,  app,  factory, 0x10000,  3M,
ota_0,    app,  ota_0,   0x400000, 3M,
ota_1,    app,  ota_1,   0x700000, 3M,
spiffs,   data, spiffs,  0xA00000, 1M,
```

This fits within the 16MB flash of the N16R8. The SPIFFS partition
(1MB) can store web interface assets if needed.

### Compile with OTA Partition

```bash
arduino-cli compile \
  --fqbn esp32:esp32:esp32s3 \
  --board-options "FlashMode=qio,FlashSize=16M,PsramSize=8M,PartitionScheme=partitions_ota.csv" \
  firmware/04-tree-controller/tree-controller.ino
```

### Firmware Code

```cpp
#include <ArduinoOTA.h>
#include <WiFi.h>

void setupOTA() {
    ArduinoOTA.setHostname("xmas-tree-controller");

    // Optional: set OTA password
    ArduinoOTA.setPassword("change-this-password");

    ArduinoOTA.onStart([]() {
        String type = (ArduinoOTA.getCommand() == U_FLASH) ? "sketch" : "filesystem";
        Serial.println("OTA start: " + type);
    });

    ArduinoOTA.onEnd([]() {
        Serial.println("\nOTA complete");
    });

    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
        Serial.printf("OTA progress: %u%%\r", (progress * 100) / total);
    });

    ArduinoOTA.onError([](ota_error_t error) {
        Serial.printf("OTA error[%u]: ", error);
        if (error == OTA_AUTH_ERROR) Serial.println("auth failed");
        else if (error == OTA_BEGIN_ERROR) Serial.println("begin failed");
        else if (error == OTA_CONNECT_ERROR) Serial.println("connect failed");
        else if (error == OTA_RECEIVE_ERROR) Serial.println("receive failed");
        else if (error == OTA_END_ERROR) Serial.println("end failed");
    });

    ArduinoOTA.begin();
}

// In loop():
void loop() {
    ArduinoOTA.handle();
    // ... other tasks
}
```

## Updating via OTA

### From arduino-cli

```bash
arduino-cli upload \
  --fqbn esp32:esp32:esp32s3 \
  --port xmas-tree-controller.local \
  --board-options "FlashMode=qio,FlashSize=16M,PsramSize=8M,PartitionScheme=partitions_ota.csv" \
  --upload-field password=change-this-password \
  firmware/04-tree-controller/tree-controller.ino
```

### From the Web Interface

The production firmware can include an OTA trigger endpoint:

```
POST /api/ota
  {"url": "http://192.168.5.228:8080/firmware.bin"}
```

This allows HA automations or manual web access to trigger a firmware
update from a URL.

### From Home Assistant

Create a HA automation or script that sends an MQTT command to trigger
the OTA update, or use the RESTful switch integration to call the
ESP32's OTA endpoint.

## Hermes Agent OTA Workflow

1. Compile new firmware: `arduino-cli compile ...`
2. Export binary: `arduino-cli compile --export-binaries ...`
3. Serve the binary on a local HTTP server
4. Trigger OTA via web interface or MQTT
5. Monitor serial output (if USB is connected) or check HA entity state
6. Verify the new firmware is running

## Security

- **Set an OTA password.** Without it, anyone on the network can push firmware.
- **OTA password is transmitted in plaintext** over the network. This is a
  known limitation of ArduinoOTA. If this is unacceptable, use HTTPS-based
  OTA with certificate verification instead.
- The user prefers OTA disabled on IoT devices by default. However, for
  this project, OTA is a stated requirement for wireless firmware management.
  Mitigate by:
  - Setting a strong OTA password
  - Keeping the device on the IoT VLAN
  - Disabling OTA after updates are complete (if desired)
  - Using the web-triggered OTA with HTTPS for better security

## Rollback

The ESP32-S3 supports rollback: if the new firmware fails to boot, the
device reverts to the previous partition. Enable this in firmware:

```cpp
#include <esp_ota_ops.h>

// After successful boot and initialization:
esp_ota_mark_app_valid_cancel_rollback();
```

If the firmware crashes before calling this function, the bootloader
will roll back to the previous partition on the next boot.
