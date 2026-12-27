#!/bin/sh
# port 12604: the PSP GEOMETRY props check on Vulkan (as autotest_pspgeo_vulkan.bat)
"$(dirname "$0")/autotest.sh" spots_pspgeo.txt vulkan pspgeo
exec "$(dirname "$0")/autotest.sh" spots_pspgeo.txt vulkan psp
