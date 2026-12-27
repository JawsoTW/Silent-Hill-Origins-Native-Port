#!/usr/bin/env bash
# port 11024 (Linux): the automatic test run on OPENGL (optional: a spot list, default spots_quick.txt)
AT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exec bash "$AT/autotest.sh" "${1:-}" opengl
