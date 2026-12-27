#!/usr/bin/env bash
# port 11024 (Linux): the retest run on VULKAN
AT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exec bash "$AT/autotest.sh" retest vulkan
