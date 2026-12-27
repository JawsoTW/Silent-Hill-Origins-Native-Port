#!/bin/sh
# port 12601: the spots the fix checks need (spots_fixes.txt) on vulkan; the result is fixcheck.txt in the run's folder.
exec "$(dirname "$0")/autotest.sh" spots_fixes.txt vulkan
