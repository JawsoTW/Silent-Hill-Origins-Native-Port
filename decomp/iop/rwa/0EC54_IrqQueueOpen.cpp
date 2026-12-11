// rwa 0xEC54 int IrqQueueOpen(): sets up the SPU2 interrupt queue (g_irqQueue, callback IrqQueueBlockDone 0xEEFC,
// 9) and, when that works, marks it open and puts rwa's SPU2 interrupt handler in. Returns 1, or 0 on failure.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t QueueSetup = 0xF598, IrqQueueBlockDone = 0xEEFC, Spu2IrqHook = 0xED64;
static constexpr uint32_t g_irqQueue = 0x21A7C, g_irqQueueOpen = 0x21A10;

IOP_DECOMP(rwa, 0xEC54, IrqQueueOpen)
{
    frame(c, 0x18);
    if (call(c, mod(c, QueueSetup), mod(c, g_irqQueue), mod(c, IrqQueueBlockDone), 9) == 0)
        return ret(c, 0);
    st32(c, mod(c, g_irqQueueOpen), 1);
    call(c, mod(c, Spu2IrqHook));
    ret(c, 1);
}
