#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")"
plugins=$(./plugin-dir.sh)
if [[ ! -f "$plugins/org.kde.darkly.so" ]]; then
    echo "Install Darkly for Plasma 6 first. Expected $plugins/org.kde.darkly.so" >&2
    exit 1
fi
cmake -S . -B build-addon -DCMAKE_INSTALL_PREFIX=/usr -DCMAKE_BUILD_TYPE=Release
cmake --build build-addon --parallel "${JOBS:-4}"
file=org.kde.darklypets.so
if [[ -n ${DESTDIR:-} ]]; then
    install -Dm755 "build-addon/bin/$file" "$DESTDIR$plugins/$file"
else
    sudo install -m755 "build-addon/bin/$file" "$plugins/$file"
fi
