#!/usr/bin/env bash
set -euo pipefail

source "$(dirname "$0")/firmware-config.sh" "${1:?A firmware ID is required}"
output=${2:?An output directory is required}
mkdir -p "$output"
output=$(cd "$output" && pwd)

hex="$sketch.ino.hex"
for cpu in atmega328 atmega328old; do
  arduino-cli compile --clean --fqbn "arduino:avr:nano:cpu=$cpu" --build-path "$output/$cpu" "$sketch"
  test -s "$output/$cpu/$hex"
done

cmp "$output/atmega328/$hex" "$output/atmega328old/$hex"
cp "$output/atmega328/$hex" "$output/Firmware-Nano.hex"
