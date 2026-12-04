#!/usr/bin/env bash
set -euo pipefail

firmware=${1:?Usage: release-trigger-looper.sh PATH_TO_HEX}
commit=${GITHUB_SHA:?GitHub Actions commit required}
repo=${GITHUB_REPOSITORY:?GitHub repository required}

if [[ $(git rev-parse HEAD) != "$commit" ]]; then
  echo "The checkout must match the firmware build commit." >&2
  exit 1
fi

main_commit=$(gh api "repos/$repo/git/ref/heads/main" --jq .object.sha)
if [[ "$commit" != "$main_commit" ]]; then
  echo "A newer commit is on main. Its workflow will publish the current firmware."
  exit 0
fi

pattern='^trigger-looper-v([0-9]+)\.([0-9]+)\.([0-9]+)$'
tags=$(git tag --merged "$commit" --list 'trigger-looper-v*' --sort=-version:refname)
previous=
while IFS= read -r tag; do
  if [[ "$tag" =~ $pattern ]]; then
    previous=$tag
    version="${BASH_REMATCH[1]}.${BASH_REMATCH[2]}.$((10#${BASH_REMATCH[3]} + 1))"
    break
  fi
done <<< "$tags"
if [[ -z "$previous" ]]; then
  echo "No previous Trigger Looper release tag is reachable from main." >&2
  exit 1
fi

sources=(
  ':(glob)ARYTHMATIK_TriggerLooper/**/*.ino'
  ':(glob)ARYTHMATIK_TriggerLooper/**/*.c'
  ':(glob)ARYTHMATIK_TriggerLooper/**/*.cpp'
  ':(glob)ARYTHMATIK_TriggerLooper/**/*.h'
  ':(glob)ARYTHMATIK_TriggerLooper/**/*.hpp'
)
changed_sources=$(git diff --name-only "$previous" "$commit" -- "${sources[@]}")
if [[ -z "$changed_sources" ]]; then
  echo "Firmware unchanged since $previous. The CI artifact is available without a new release."
  exit 0
fi

test -s "$firmware"
previous_digest=$(gh api "repos/$repo/releases/tags/$previous" --jq '.assets[] | select(.name | endswith("-Nano.hex")) | .digest // empty')
current_digest="sha256:$(shasum -a 256 "$firmware" | cut -d ' ' -f 1)"
if [[ "$previous_digest" == "$current_digest" ]]; then
  echo "The compiled HEX matches $previous. No new release is needed."
  exit 0
fi

tag="trigger-looper-v$version"
title="Trigger Looper v$version"
marker='<!-- generated-by:trigger-looper-actions -->'
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

asset="Trigger-Looper-v$version-Nano.hex"
cp "$firmware" "$work/$asset"
commits=$(git log --reverse --format=%H "$previous..$commit" -- "${sources[@]}")

write_changes() {
  local language="$1" fallback="$2" sha note
  while IFS= read -r sha; do
    [[ -n "$sha" ]] || continue
    note=$(git show -s --format="%(trailers:key=Changelog-$language,valueonly,unfold)" "$sha")
    if [[ -z "$note" ]]; then
      note="$fallback$(git show -s --format=%s "$sha")"
    fi
    printf -- '- %s ([%s](https://github.com/%s/commit/%s))\n' "$note" "${sha:0:7}" "$repo" "$sha"
  done <<< "$commits"
}

{
  printf '%s\n\n## English\n\n' "$marker"
  write_changes EN ''
  printf '\nFlash `%s` on an Arduino Nano ATmega328P with either bootloader. Disconnect Eurorack power before connecting USB.\n' "$asset"
  printf '\n[English manual](https://github.com/%s/blob/%s/ARYTHMATIK_TriggerLooper/MANUAL-EN.md)\n' "$repo" "$tag"
  printf '\n## Français\n\n'
  write_changes FR 'Titre du commit — '
  printf '\nTéléverse `%s` sur un Arduino Nano ATmega328P avec l’un ou l’autre bootloader. Débranche l’alimentation Eurorack avant de connecter l’USB.\n' "$asset"
  printf '\n[Manuel français](https://github.com/%s/blob/%s/ARYTHMATIK_TriggerLooper/MANUEL-FR.md)\n' "$repo" "$tag"
  printf '\n[Commits](https://github.com/%s/compare/%s...%s)\n' "$repo" "$previous" "$tag"
} > "$work/notes.md"

# gh creates a draft before uploading assets. Recover an interrupted upload
# without touching drafts created by a maintainer.
draft=$(gh api --paginate --slurp "repos/$repo/releases?per_page=100" |
  jq -r --arg tag "$tag" --arg marker "$marker" '
    [.[][] | select(.draft and .tag_name == $tag)] |
    if length == 0 then ""
    elif length == 1 and (.[0].body // "" | startswith($marker)) then .[0].id
    else error("A maintainer draft or multiple drafts already use this tag.")
    end')
if [[ -n "$draft" ]]; then
  gh api --method PATCH "repos/$repo/releases/$draft" -f target_commitish="$commit" -f name="$title" -F body=@"$work/notes.md" > /dev/null
  gh release upload "$tag" "$work/$asset" --clobber --repo "$repo"
  gh release edit "$tag" --draft=false --latest --repo "$repo"
else
  gh release create "$tag" "$work/$asset" --target "$commit" --title "$title" --notes-file "$work/notes.md" --latest --repo "$repo"
fi
