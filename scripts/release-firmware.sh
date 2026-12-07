#!/usr/bin/env bash
set -euo pipefail

source "$(dirname "$0")/firmware-config.sh" "${1:?A firmware ID is required}"
firmware=${2:?A HEX path is required}
baseline=${3:?A baseline ref is required}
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

previous=$(bash "$(dirname "$0")/firmware-baseline.sh" "$firmware_id" "$commit")
if [[ "$baseline" != "$previous" ]]; then
  if [[ $(git rev-parse "$previous^{commit}") == "$commit" ]]; then
    echo "This commit is already tagged as $previous."
    exit 0
  fi
  echo "The release baseline changed from $baseline to $previous. Rerun the workflow to compare against the new tag." >&2
  exit 1
fi
if [[ "$previous" == "$initial_ref" ]]; then
  version=$initial_version
else
  pattern="^${firmware_id}-v"'([0-9]+)\.([0-9]+)\.([0-9]+)$'
  [[ "$previous" =~ $pattern ]]
  version="${BASH_REMATCH[1]}.${BASH_REMATCH[2]}.$((10#${BASH_REMATCH[3]} + 1))"
fi

sources=()
for extension in ino c cpp h hpp S; do
  sources+=(":(glob)$sketch/**/*.$extension")
done
test -s "$firmware"

tag="$firmware_id-v$version"
title="$firmware_title v$version"
marker="<!-- generated-by:$firmware_id-actions -->"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

asset="${firmware_title// /-}-v$version-Nano.hex"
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
  if [[ -f "$sketch/MANUAL-EN.md" ]]; then
    printf '\n[English manual](https://github.com/%s/blob/%s/%s/MANUAL-EN.md)\n' "$repo" "$tag" "$sketch"
  fi
  printf '\n## Français\n\n'
  write_changes FR 'Titre du commit — '
  printf '\nTéléverse `%s` sur un Arduino Nano ATmega328P avec l’un ou l’autre bootloader. Débranche l’alimentation Eurorack avant de connecter l’USB.\n' "$asset"
  if [[ -f "$sketch/MANUEL-FR.md" ]]; then
    printf '\n[Manuel français](https://github.com/%s/blob/%s/%s/MANUEL-FR.md)\n' "$repo" "$tag" "$sketch"
  fi
  printf '\n[MIT License / Licence MIT](https://github.com/%s/blob/%s/LICENSE) · © 2026 s0ca\n' "$repo" "$tag"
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
  gh release edit "$tag" --draft=false "--latest=$release_latest" --repo "$repo"
else
  gh release create "$tag" "$work/$asset" --target "$commit" --title "$title" --notes-file "$work/notes.md" "--latest=$release_latest" --repo "$repo"
fi
