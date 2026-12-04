#!/usr/bin/env bash
set -euo pipefail

output=${1:?Usage: compare-trigger-looper.sh OUTPUT_DIRECTORY BASELINE_TAG}
baseline=${2:?A baseline tag is required}
mkdir -p "$output"
output=$(cd "$output" && pwd)

root=$(git rev-parse --show-toplevel)
scratch=$(mktemp -d)
trap 'rm -rf "$scratch"' EXIT
sketch=ARYTHMATIK_TriggerLooper

git -C "$root" archive "$baseline" -- "$sketch" | tar -xf - -C "$scratch"
cd "$scratch"
echo "Building baseline $baseline"
bash "$root/scripts/build-trigger-looper.sh" build
cp build/Trigger-Looper-Nano.hex "$output/baseline.hex"

# Reuse the same source and build paths to keep both compiler invocations comparable.
rm -r "$sketch"
git -C "$root" archive HEAD -- "$sketch" | tar -xf -
echo "Building candidate $(git -C "$root" rev-parse --short HEAD)"
bash "$root/scripts/build-trigger-looper.sh" build
cp build/Trigger-Looper-Nano.hex "$output/Trigger-Looper-Nano.hex"
