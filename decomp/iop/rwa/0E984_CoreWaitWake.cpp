// rwa 0xE984 int CoreWaitWake(uint32_t result, int core): an interrupt-side callback: stores result in the core's
// wait slot (g_coreWaits + core * 32) and wakes the thread waiting there (+0xC). Returns 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_coreWaits = 0x21A38;

IOP_DECOMP(rwa, 0xE984, CoreWaitWake)
{
    const uint32_t result = arg(c, 0), core = arg(c, 1);
    frame(c, 0x18);
    const uint32_t w = mod(c, g_coreWaits) + core * 32;
    st32(c, w, result);
    call(c, mod(c, stub::iWakeupThread), ld32(c, w + 0xC));
    ret(c, 1);
}
