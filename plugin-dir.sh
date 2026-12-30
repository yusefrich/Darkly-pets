#!/usr/bin/env bash
set -euo pipefail
for tool in qtpaths6 qtpaths-qt6 /usr/lib/qt6/bin/qtpaths /usr/lib64/qt6/bin/qtpaths; do
    if command -v "$tool" >/dev/null; then
        root=$("$tool" --plugin-dir)
        [[ $root = /* ]] || exit 1
        printf '%s/org.kde.kdecoration3\n' "$root"
        exit 0
    fi
done
echo 'Cannot locate Qt 6 qtpaths.' >&2
exit 1
