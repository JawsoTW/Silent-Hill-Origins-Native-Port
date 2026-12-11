// rwa 0x4FA0 void PlatformClose(void): subsystem 0's close: undoes PlatformOpen's hooks (0xA07C, 0xA08C, 0xA084)
// unless the caller set up the platform.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_coreMemFuncs = 0x1F2AC;    // CoreOpen's first argument (memory functions, or 0)
static constexpr uint32_t g_corePlatformOwn = 0x1F2B8; // CoreOpen's second: nonzero when the caller set up the platform
static constexpr uint32_t PlatformUndoC = 0xA07C, PlatformUndoA = 0xA084, PlatformUndoB = 0xA08C;

IOP_DECOMP(rwa, 0x4FA0, PlatformClose)
{
    frame(c, 0x18);
    if (ld32(c, mod(c, g_corePlatformOwn)) != 0)
        return;
    call(c, mod(c, PlatformUndoC));
    call(c, mod(c, PlatformUndoB));
    call(c, mod(c, PlatformUndoA));
}
