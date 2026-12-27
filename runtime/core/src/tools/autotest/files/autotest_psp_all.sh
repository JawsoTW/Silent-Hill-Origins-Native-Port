#!/usr/bin/env bash
# port 11024 (Linux): the PSP mode test run on OPENGL, then VULKAN
AT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
bash "$AT/autotest.sh" "${1:-}" opengl psp
bash "$AT/autotest.sh" "${1:-}" vulkan psp
