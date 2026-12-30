#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")"
file="$(./plugin-dir.sh)/org.kde.darklypets.so"
if [[ -n ${DESTDIR:-} ]]; then
    rm -f -- "$DESTDIR$file"
else
    sudo rm -f -- "$file"
fi
