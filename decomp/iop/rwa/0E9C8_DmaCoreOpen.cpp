// rwa 0xE9C8 int DmaCoreOpen(int core): sets up the core's transfer queue (g_coreQueues + core * 32, block-done
// callback DmaQueueBlockDone, 9) and, when that works, marks the core open and puts rwa's transfer interrupt handler
// in. Returns 1, or 0 when the queue could not be set up.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t DmaQueueBlockDone = 0xC710, DmaCoreHookHandler = 0xEAB8, QueueSetup = 0xF598;
static constexpr uint32_t g_coreQueues = 0x21A2C, g_dmaCoreOpen = 0x21A14;

IOP_DECOMP(rwa, 0xE9C8, DmaCoreOpen)
{
    const uint32_t core = arg(c, 0);
    frame(c, 0x18);
    if (call(c, mod(c, QueueSetup), mod(c, g_coreQueues) + core * 32, mod(c, DmaQueueBlockDone), 9) == 0)
        return ret(c, 0);
    st32(c, mod(c, g_dmaCoreOpen) + core * 4, 1);
    call(c, mod(c, DmaCoreHookHandler), core, 1);
    ret(c, 1);
}
