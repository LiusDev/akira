#!/bin/bash
# Applies the patches under patches/<library>/ to the matching submodule in
# library/<library>/, in file name order. A patch that is already applied is
# skipped, so running this again is safe. A patch that neither applies nor is
# already applied stops the build: the submodule has moved and the patch needs
# updating.
#
# Usage: scripts/apply-patches.sh [source dir] [library...]
set -euo pipefail

SOURCE_DIR="${1:-$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)}"
shift || true
LIBRARIES=("$@")
if [ "${#LIBRARIES[@]}" -eq 0 ]; then
    for series in "${SOURCE_DIR}"/patches/*/; do
        [ -d "${series}" ] && LIBRARIES+=("$(basename "${series}")")
    done
fi

for library in "${LIBRARIES[@]}"; do
    target="${SOURCE_DIR}/library/${library}"
    if [ ! -e "${target}/.git" ]; then
        echo "=== Patches: library/${library} is not checked out ==="
        exit 1
    fi
    for patch in "${SOURCE_DIR}/patches/${library}"/*.patch; do
        [ -f "${patch}" ] || continue
        name="${library}/$(basename "${patch}")"
        if git -C "${target}" apply --check "${patch}" 2>/dev/null; then
            git -C "${target}" apply "${patch}"
            echo "=== Patch applied: ${name} ==="
        elif git -C "${target}" apply --reverse --check "${patch}" 2>/dev/null; then
            echo "=== Patch already applied: ${name} ==="
        else
            echo "=== Patch does not apply: ${name} ==="
            git -C "${target}" apply --check "${patch}" || true
            exit 1
        fi
    done
done
