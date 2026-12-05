#!/usr/bin/env bash
set -euo pipefail

source "$(dirname "$0")/firmware-config.sh" "${1:?A firmware ID is required}"
output=${2:?An output directory is required}
baseline=${3:?A baseline ref is required}
mkdir -p "$output"
output=$(cd "$output" && pwd)

root=$(git rev-parse --show-toplevel)
scratch=$(mktemp -d)
trap 'rm -rf "$scratch"' EXIT

git -C "$root" archive "$baseline" -- "$sketch" | tar -xf - -C "$scratch"
cd "$scratch"
echo "Building baseline $baseline"
bash "$root/scripts/build-firmware.sh" "$firmware_id" build
cp build/Firmware-Nano.hex "$output/baseline.hex"

# Reuse the same source and build paths to keep both compiler invocations comparable.
rm -r "$sketch"
git -C "$root" archive HEAD -- "$sketch" | tar -xf -
echo "Building candidate $(git -C "$root" rev-parse --short HEAD)"
bash "$root/scripts/build-firmware.sh" "$firmware_id" build
cp build/Firmware-Nano.hex "$output/Firmware-Nano.hex"
