#!/usr/bin/env bash
# port 11024 (Linux): the automatic test run on VULKAN (optional: a spot list)
AT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exec bash "$AT/autotest.sh" "${1:-}" vulkan
