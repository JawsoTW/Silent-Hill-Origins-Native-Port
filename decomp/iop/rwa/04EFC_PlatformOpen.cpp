// rwa 0x4EFC int PlatformOpen(void): subsystem 0's open: unless the caller set up the platform (CoreOpen's second
// argument), PlatformInit with CoreOpen's memory functions and the platform hooks (0xA06C with a local 1, then
// 0xA074; undone with 0xA08C / 0xA084 when one fails). 1 when all is ready, else 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_coreMemFuncs = 0x1F2AC;    // CoreOpen's first argument (memory functions, or 0)
static constexpr uint32_t g_corePlatformOwn = 0x1F2B8; // CoreOpen's second: nonzero when the caller set up the platform
static constexpr uint32_t PlatformInit = 0x9F3C, PlatformHookA = 0xA06C, PlatformHookB = 0xA074,
                          PlatformUndoA = 0xA084, PlatformUndoB = 0xA08C;

IOP_DECOMP(rwa, 0x4EFC, PlatformOpen)
{
    const uint32_t f = frame(c, 0x20);
    if (ld32(c, mod(c, g_corePlatformOwn)) != 0)
        return ret(c, 1);
    if (call(c, mod(c, PlatformInit), ld32(c, mod(c, g_coreMemFuncs)), 0, 0x400) == 0)
        return ret(c, 0);
    st32(c, f + 0x1C, 1);
    if (call(c, mod(c, PlatformHookA), f + 0x1C) == 0)
    {
        call(c, mod(c, PlatformUndoA));
        return ret(c, 0);
    }
    if (call(c, mod(c, PlatformHookB)) != 0)
        return ret(c, 1);
    call(c, mod(c, PlatformUndoB));
    call(c, mod(c, PlatformUndoA));
    ret(c, 0);
}
