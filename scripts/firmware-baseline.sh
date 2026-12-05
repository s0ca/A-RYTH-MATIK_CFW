#!/usr/bin/env bash
set -euo pipefail

source "$(dirname "$0")/firmware-config.sh" "${1:?A firmware ID is required}"
commit=${2:-HEAD}
pattern="^${firmware_id}-v"'[0-9]+\.[0-9]+\.[0-9]+$'
tags=$(git tag --merged "$commit" --list "${firmware_id}-v*" --sort=-version:refname)
while IFS= read -r tag; do
  if [[ "$tag" =~ $pattern ]]; then
    printf '%s\n' "$tag"
    exit 0
  fi
done <<< "$tags"

if [[ -n "$initial_ref" ]] && git merge-base --is-ancestor "$initial_ref" "$commit"; then
  printf '%s\n' "$initial_ref"
  exit 0
fi

echo "No baseline for $firmware_id is reachable from $commit." >&2
exit 1
