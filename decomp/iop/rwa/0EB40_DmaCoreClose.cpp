// rwa 0xEB40 DmaCoreClose(int core): puts the saved transfer interrupt handler back (as DmaCoreRestoreHandler),
// tears down the core's transfer queue and marks the core closed. v0 is the queue teardown's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t QueueTeardown = 0xF6A8;
static constexpr uint32_t g_coreQueues = 0x21A2C, g_dmaCoreOpen = 0x21A14;
static constexpr uint32_t g_savedHandler = 0x21A6C, g_savedArgument = 0x21A74, g_coreHandlerFree = 0x1E6F4;

IOP_DECOMP(rwa, 0xEB40, DmaCoreClose)
{
    const uint32_t core = arg(c, 0);
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSdSetTransIntrHandler), core, ld32(c, mod(c, g_savedHandler) + core * 4),
         ld32(c, mod(c, g_savedArgument) + core * 4));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    st32(c, mod(c, g_coreHandlerFree) + core * 4, 1);
    call(c, mod(c, QueueTeardown), mod(c, g_coreQueues) + core * 32);
    st32(c, mod(c, g_dmaCoreOpen) + core * 4, 0);
}
