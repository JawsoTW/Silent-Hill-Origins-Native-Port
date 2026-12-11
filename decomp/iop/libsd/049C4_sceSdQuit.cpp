// libsd 0x49C4 sceSdQuit(): stops both channels' DMA (DmaControl stop), deletes their event flags, and switches
// the DMA 7 / DMA 4 / SPU2 interrupts off and releases their handlers. Returns 0.
#include "libsd.h"
#include <initializer_list>
using namespace libsd;

IOP_DECOMP(libsd, 0x49C4, sceSdQuit)
{
    const uint32_t f = frame(c, 0x20);
    saveRa(c, 0x1C);
    call(c, mod(c, fn_DmaControl), 0xA);
    call(c, mod(c, fn_DmaControl), 0x1A);
    for (uint32_t ch = 0; ch < 2; ++ch)
    {
        const uint32_t event = mod(c, g_transEvent) + 4 * ch;
        if (static_cast<int32_t>(ld32(c, event)) > 0)
            call(c, mod(c, stub::DeleteEventFlag), ld32(c, event));
    }
    for (uint32_t irq : {0x28u, 0x24u, 9u})
        call(c, mod(c, stub::DisableIntr), irq, f + 0x10);
    for (uint32_t irq : {0x28u, 0x24u, 9u})
        call(c, mod(c, stub::ReleaseIntrHandler), irq);
    call(c, mod(c, fn_StackDelay));
    ret(c, 0);
}
