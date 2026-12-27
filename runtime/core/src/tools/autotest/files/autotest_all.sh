#!/usr/bin/env bash
# port 11024 (Linux): the automatic test run on OPENGL, then VULKAN (DIRECTX 9 is Windows only)
AT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
bash "$AT/autotest.sh" "${1:-}" opengl
bash "$AT/autotest.sh" "${1:-}" vulkan
