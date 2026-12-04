#!/usr/bin/env bash
set -euo pipefail

output=${1:?Usage: build-trigger-looper.sh OUTPUT_DIRECTORY}
mkdir -p "$output"
output=$(cd "$output" && pwd)

sketch=ARYTHMATIK_TriggerLooper
hex="$sketch.ino.hex"
for cpu in atmega328 atmega328old; do
  arduino-cli compile --clean --fqbn "arduino:avr:nano:cpu=$cpu" --build-path "$output/$cpu" "$sketch"
  test -s "$output/$cpu/$hex"
done

cmp "$output/atmega328/$hex" "$output/atmega328old/$hex"
cp "$output/atmega328/$hex" "$output/Trigger-Looper-Nano.hex"
