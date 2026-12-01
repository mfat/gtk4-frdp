#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
#
# The GTK 4.18 keyboard-layout functions must be weak references in the built
# library (src/frdp-keyboard-layout.c): a package built against GTK >= 4.18
# then still loads on an older GTK instead of failing on an undefined symbol.
#
#   check-weak-gtk-symbols.sh <libgtk4-frdp-4.0.so>
set -eu
LIB=$1
command -v nm >/dev/null || { echo "nm not found"; exit 77; }
symbols=$(nm -D "$LIB")
for name in gdk_device_get_layout_names gdk_device_get_active_layout_index; do
    line=$(printf '%s\n' "$symbols" | grep -E "[[:space:]]$name(@|\$)" || true)
    if [ -z "$line" ]; then
        echo "$name: not referenced (built against GTK < 4.18)"
        continue
    fi
    case "$line" in
        *" w "*) echo "$name: weak" ;;
        *) echo "$name is a strong reference: $line"; exit 1 ;;
    esac
done
