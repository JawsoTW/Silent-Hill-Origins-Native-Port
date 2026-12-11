// rwa 0xEE2C IrqQueueClose(): puts back the SPU2 interrupt handler that was in place before Spu2IrqHook. For both
// cores it saves the IRQ enable attribute and IRQ address (so Spu2IrqHook can set them again), then turns both cores'
// IRQ off and marks the handler as not ours (g_irqHandlerFree = 1): Spu2IrqRestore. Then tears down the SPU2
// interrupt queue and marks it closed. v0 is the queue teardown's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t QueueTeardown = 0xF6A8, g_irqQueue = 0x21A7C, g_irqQueueOpen = 0x21A10;
static constexpr uint32_t g_savedIrqHandler = 0x21A9C, g_savedIrqArgument = 0x21AA0;
static constexpr uint32_t g_savedIrqAddr = 0x21A20, g_savedIrqEnable = 0x21A28, g_irqHandlerFree = 0x1E6F0;

IOP_DECOMP(rwa, 0xEE2C, IrqQueueClose)
{
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::sceSdSetSpu2IntrHandler), ld32(c, mod(c, g_savedIrqHandler)),
         ld32(c, mod(c, g_savedIrqArgument)));
    for (uint32_t core = 0; core < 2; ++core)
    {
        st16(c, mod(c, g_savedIrqEnable) + core * 2, call(c, mod(c, stub::sceSdGetCoreAttr), (core | 4) & 0xFFFF));
        st32(c, mod(c, g_savedIrqAddr) + core * 4, call(c, mod(c, stub::sceSdGetAddr), (core | 0x1F00) & 0xFFFF));
    }
    call(c, mod(c, stub::sceSdSetCoreAttr), 4, 0); // core 0 IRQ off
    call(c, mod(c, stub::sceSdSetCoreAttr), 5, 0); // core 1 IRQ off
    st32(c, mod(c, g_irqHandlerFree), 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    call(c, mod(c, QueueTeardown), mod(c, g_irqQueue));
    st32(c, mod(c, g_irqQueueOpen), 0);
}
