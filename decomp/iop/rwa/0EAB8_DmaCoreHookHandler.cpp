// rwa 0xEAB8 DmaCoreHookHandler(int core): saves the core's current transfer interrupt handler and argument and puts
// CoreWaitWake in (argument: the core). v0 is CpuResumeIntr's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t CoreWaitWake = 0xE984;
static constexpr uint32_t g_savedHandler = 0x21A6C, g_savedArgument = 0x21A74, g_coreHandlerFree = 0x1E6F4;

IOP_DECOMP(rwa, 0xEAB8, DmaCoreHookHandler)
{
    const uint32_t core = arg(c, 0);
    const uint32_t state = frame(c, 0x28) + 0x24;
    st32(c, mod(c, g_savedArgument) + core * 4, call(c, mod(c, stub::sceSdGetTransIntrHandlerArgument), core));
    call(c, mod(c, stub::CpuSuspendIntr), state);
    st32(c, mod(c, g_savedHandler) + core * 4,
         call(c, mod(c, stub::sceSdSetTransIntrHandler), core, mod(c, CoreWaitWake), core));
    st32(c, mod(c, g_coreHandlerFree) + core * 4, 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
