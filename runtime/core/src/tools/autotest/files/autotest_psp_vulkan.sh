#!/usr/bin/env bash
# port 11024 (Linux): the automatic test run in GRAPHICS MODE PSP on VULKAN (runs/NNN_psp-vulkan)
AT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exec bash "$AT/autotest.sh" "${1:-}" vulkan psp
