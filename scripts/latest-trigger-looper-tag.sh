#!/usr/bin/env bash
set -euo pipefail

commit=${1:-HEAD}
pattern='^trigger-looper-v[0-9]+\.[0-9]+\.[0-9]+$'
tags=$(git tag --merged "$commit" --list 'trigger-looper-v*' --sort=-version:refname)
while IFS= read -r tag; do
  if [[ "$tag" =~ $pattern ]]; then
    printf '%s\n' "$tag"
    exit 0
  fi
done <<< "$tags"

echo "No Trigger Looper release tag is reachable from $commit." >&2
exit 1
