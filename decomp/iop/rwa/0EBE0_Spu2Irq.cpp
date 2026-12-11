// rwa 0xEBE0 int Spu2Irq(uint32_t cores, void *arg): rwa's SPU2 interrupt handler. Passes the interrupt on
// (0x1737C), remembers which cores fired and the argument, counts core 1 interrupts, and wakes the thread that waits
// for them. Returns 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IrqForward = 0x1737C, g_irqCount1 = 0x21A08, g_irqCores = 0x21A88, g_irqArg = 0x21A8C;
static constexpr uint32_t g_irqThread = 0x21A94;

IOP_DECOMP(rwa, 0xEBE0, Spu2Irq)
{
    const uint32_t cores = arg(c, 0), a = arg(c, 1);
    frame(c, 0x20);
    call(c, mod(c, IrqForward), cores, a, arg(c, 2), arg(c, 3));
    st32(c, mod(c, g_irqArg), a);
    st32(c, mod(c, g_irqCores), cores);
    if (cores & 2)
        st32(c, mod(c, g_irqCount1), ld32(c, mod(c, g_irqCount1)) + 1);
    call(c, mod(c, stub::iWakeupThread), ld32(c, mod(c, g_irqThread)));
    ret(c, 1);
}
