#!/usr/bin/env bash
# port 11024 (Linux): the automatic test run in GRAPHICS MODE PSP on OPENGL (runs/NNN_psp-opengl)
AT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exec bash "$AT/autotest.sh" "${1:-}" opengl psp
