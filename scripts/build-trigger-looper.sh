#!/usr/bin/env bash
set -euo pipefail

output=${1:?Usage: build-trigger-looper.sh OUTPUT_DIRECTORY}
bash "$(dirname "$0")/build-firmware.sh" trigger-looper "$output"
cp "$output/Firmware-Nano.hex" "$output/Trigger-Looper-Nano.hex"
