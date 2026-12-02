#!/usr/bin/env bash
# Runs the RTL demo from /opt/rtl inside a running Cuarzo session (also over SSH).
# Usage: run-demo.sh [rtl|ltr]     (default: rtl)
set -euo pipefail

direction="${1:-rtl}"
export XDG_RUNTIME_DIR="${XDG_RUNTIME_DIR:-/run/user/$(id -u)}"

if [[ -z "${WAYLAND_DISPLAY:-}" ]]; then
  sock="$(ls "$XDG_RUNTIME_DIR" 2>/dev/null | grep -E '^wayland-[0-9]+$' | head -n1 || true)"
  [[ -n "$sock" ]] || { echo "No Wayland socket in $XDG_RUNTIME_DIR. Is the Cuarzo session running?" >&2; exit 1; }
  export WAYLAND_DISPLAY="$sock"
fi

export LD_LIBRARY_PATH="/opt/rtl/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export AK_LAYOUT_DIRECTION="$direction"
echo "Wayland: $WAYLAND_DISPLAY   direction: $direction"
exec /opt/rtl/bin/rtl-demo
