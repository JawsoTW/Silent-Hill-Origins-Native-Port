// rwa 0xEA3C DmaCoreRestoreHandler(int core): puts back the transfer interrupt handler and argument that were in
// place before DmaCoreHookHandler, and marks the core's handler as not ours (g_coreHandlerFree = 1). v0 is
// CpuResumeIntr's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_savedHandler = 0x21A6C, g_savedArgument = 0x21A74, g_coreHandlerFree = 0x1E6F4;

IOP_DECOMP(rwa, 0xEA3C, DmaCoreRestoreHandler)
{
    const uint32_t core = arg(c, 0);
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSdSetTransIntrHandler), core, ld32(c, mod(c, g_savedHandler) + core * 4),
         ld32(c, mod(c, g_savedArgument) + core * 4));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    st32(c, mod(c, g_coreHandlerFree) + core * 4, 1);
}
