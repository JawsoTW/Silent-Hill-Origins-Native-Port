// rwa 0xED64 Spu2IrqHook(): saves the current SPU2 interrupt handler and argument and puts Spu2Irq in (argument
// g_irqInfo 0x21AA4). For both cores the IRQ is turned off, its address set back to the saved one and its enable
// attribute restored. Marks the handler as ours (g_irqHandlerFree = 0). v0 is CpuResumeIntr's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t Spu2Irq = 0xEBE0, g_irqInfo = 0x21AA4;
static constexpr uint32_t g_savedIrqHandler = 0x21A9C, g_savedIrqArgument = 0x21AA0;
static constexpr uint32_t g_savedIrqAddr = 0x21A20, g_savedIrqEnable = 0x21A28, g_irqHandlerFree = 0x1E6F0;

IOP_DECOMP(rwa, 0xED64, Spu2IrqHook)
{
    const uint32_t state = frame(c, 0x28) + 0x24;
    st32(c, mod(c, g_savedIrqArgument), call(c, mod(c, stub::sceSdGetSpu2IntrHandlerArgument)));
    call(c, mod(c, stub::CpuSuspendIntr), state);
    st32(c, mod(c, g_savedIrqHandler),
         call(c, mod(c, stub::sceSdSetSpu2IntrHandler), mod(c, Spu2Irq), mod(c, g_irqInfo)));
    for (uint32_t core = 0; core < 2; ++core)
    {
        call(c, mod(c, stub::sceSdSetCoreAttr), (core | 4) & 0xFFFF, 0);
        call(c, mod(c, stub::sceSdSetAddr), (core | 0x1F00) & 0xFFFF, ld32(c, mod(c, g_savedIrqAddr) + core * 4));
        call(c, mod(c, stub::sceSdSetCoreAttr), (core | 4) & 0xFFFF, ld16(c, mod(c, g_savedIrqEnable) + core * 2));
    }
    st32(c, mod(c, g_irqHandlerFree), 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
