#!/usr/bin/env bash
# port 11029 (Linux): the START-UP check on OPENGL only (spots_startup.txt: the start spot)
AT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
exec bash "$AT/autotest.sh" spots_startup.txt opengl
