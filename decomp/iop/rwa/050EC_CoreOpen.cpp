// rwa 0x50EC int CoreOpen(memoryFunctions, platformOwn): opens the core: minimum work size 16, keeps both
// arguments for PlatformOpen, opens the 11 subsystems (g_subsystems); when that worked marks the core open and
// not suspended. 1 then, else 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_coreMemFuncs = 0x1F2AC;    // CoreOpen's first argument (memory functions, or 0)
static constexpr uint32_t g_corePlatformOwn = 0x1F2B8; // CoreOpen's second: nonzero when the caller set up the platform
static constexpr uint32_t SubsystemsOpen = 0x4FE4, CoreOnOpen = 0x50DC, CoreOnFail = 0x50E4, SetMinWorkSize = 0x52A4;

IOP_DECOMP(rwa, 0x50EC, CoreOpen)
{
    frame(c, 0x20);
    call(c, mod(c, SetMinWorkSize), 0x10);
    st32(c, mod(c, g_corePlatformOwn), arg(c, 1));
    st32(c, mod(c, g_coreMemFuncs), arg(c, 0));
    if (call(c, mod(c, SubsystemsOpen), mod(c, g_subsystems), 11, mod(c, CoreOnOpen), mod(c, CoreOnFail)) != 1)
        return ret(c, 0);
    st32(c, mod(c, g_coreSuspended), 0);
    st32(c, mod(c, g_coreSuspends), 0);
    st32(c, mod(c, g_coreOpen), 1);
    ret(c, 1);
}
