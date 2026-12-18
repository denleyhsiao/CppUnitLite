#!/usr/bin/env bash
set -euo pipefail

TAG="${1:-}"
if [ -z "${TAG}" ]; then
  TAG="$(git describe --tags --exact-match 2>/dev/null || echo "Unreleased")"
fi

VERSION="${TAG#v}"
CHANGELOG_FILE="${CHANGELOG_FILE:-CHANGELOG.md}"

extract_section() {
  local target="$1"
  local file="$2"
  awk -v target="${target}" '
    BEGIN { in_section = 0 }
    /^## \[/ {
      heading = $0
      sub(/^## \[/, "", heading)
      sub(/\].*$/, "", heading)
      if (in_section) {
        exit
      }
      if (heading == target || heading == ("v" target) || ("v" heading) == target) {
        in_section = 1
        next
      }
    }
    in_section { print }
  ' "${file}" | awk '
    NF { found = 1 }
    found { lines[++n] = $0 }
    END {
      while (n > 0 && lines[n] ~ /^[[:space:]]*$/) n--
      for (i = 1; i <= n; i++) print lines[i]
    }
  '
}

SECTION=""
if [ -f "${CHANGELOG_FILE}" ]; then
  SECTION="$(extract_section "${VERSION}" "${CHANGELOG_FILE}")"
fi

if git rev-parse -q --verify "refs/tags/${TAG}" >/dev/null 2>&1; then
  TARGET_REF="${TAG}"
  PREV_TAG="$(git describe --tags --abbrev=0 "${TAG}^" 2>/dev/null || true)"
else
  TARGET_REF="HEAD"
  PREV_TAG="$(git describe --tags --abbrev=0 HEAD 2>/dev/null || true)"
fi

if [ -n "${SECTION}" ]; then
  printf '%s\n' "${SECTION}"
else
  printf '## What'\''s Changed\n\n'
  if [ -n "${PREV_TAG}" ]; then
    git log "${PREV_TAG}..${TARGET_REF}" --no-merges --pretty=format:'- %s (%h)'
  else
    git log "${TARGET_REF}" --no-merges --pretty=format:'- %s (%h)'
  fi
  printf '\n'
fi

if [ -n "${PREV_TAG}" ]; then
  if [ -n "${SECTION}" ]; then
    printf '\n### Commits since `%s`\n\n' "${PREV_TAG}"
    git log "${PREV_TAG}..${TARGET_REF}" --no-merges --pretty=format:'- %s (%h)'
    printf '\n'
  fi

  if [ -n "${GITHUB_REPOSITORY:-}" ]; then
    printf '\n**Full Changelog**: https://github.com/%s/compare/%s...%s\n' \
      "${GITHUB_REPOSITORY}" "${PREV_TAG}" "${TAG}"
  fi
fi
