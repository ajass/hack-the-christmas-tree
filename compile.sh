#!/bin/bash
# compile.sh — Build and flash firmware for the ESP32-S3 N16R8
#
# Usage:
#   ./compile.sh [port] [sketch_path]
#
# Defaults:
#   port:   /dev/ttyUSB0
#   sketch: firmware/cc1101_test/cc1101_test.ino
#
# Board: ESP32-S3 N16R8
# FQBN:  esp32:esp32:esp32s3

FQBN="esp32:esp32:esp32s3"
OPTS="FlashMode=qio,FlashSize=16M,PsramSize=8M,PartitionScheme=default"
PORT="${1:-/dev/ttyUSB0}"
SKETCH="${2:-firmware/cc1101_test/cc1101_test.ino}"

echo "Compiling: $SKETCH"
echo "Board:     $FQBN ($OPTS)"
echo "Port:      $PORT"
echo ""

if arduino-cli compile --fqbn "$FQBN" --board-options "$OPTS" "$SKETCH"; then
    echo ""
    echo "Compile OK. Flashing..."
    arduino-cli upload --fqbn "$FQBN" --port "$PORT" --board-options "$OPTS" "$SKETCH"
else
    echo "Compile FAILED."
    exit 1
fi
