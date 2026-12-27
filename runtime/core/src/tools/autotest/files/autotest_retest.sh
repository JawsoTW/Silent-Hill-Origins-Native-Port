#!/usr/bin/env bash
# port 11024 (Linux): only the spots the last run of this kind flagged, plus spots_retest.txt. bash autotest_retest.sh [opengl|vulkan] [psp]
AT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exec bash "$AT/autotest.sh" retest "${1:-}" "${2:-}"
