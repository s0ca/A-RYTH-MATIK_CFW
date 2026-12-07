#!/usr/bin/env bash
set -euo pipefail

output=${1:?Usage: build-collision.sh OUTPUT_DIRECTORY}
mkdir -p "$output"
output=$(cd "$output" && pwd)
cd "$(dirname "$0")/.."

sketch=ARYTHMATIK_Collision
hex="$sketch.ino.hex"
for cpu in atmega328 atmega328old; do
  arduino-cli compile --clean --fqbn "arduino:avr:nano:cpu=$cpu" --build-path "$output/$cpu" "$sketch"
  test -s "$output/$cpu/$hex"
done

cmp "$output/atmega328/$hex" "$output/atmega328old/$hex"
cp "$output/atmega328/$hex" "$output/Collision-Nano.hex"

archive=Collision-Arduino.zip
package=$(mktemp -d)
trap 'rm -rf "$package"' EXIT
zip -q "$package/$archive" \
  LICENSE \
  "$sketch/$sketch.ino" "$sketch/Collision.h" "$sketch/tests/timing.cpp" \
  "$sketch/README.md" "$sketch/MANUAL-EN.md" "$sketch/MANUEL-FR.md" \
  "$sketch"/images/oled-*.png "$sketch"/images/first-patch-*.svg \
  scripts/build-collision.sh .github/workflows/collision.yml
mv "$package/$archive" "$output/"
