// libsd 0x4644 InitDriverState(flags): sceSdInit's reset of the driver: switches the DMA 4 / DMA 7 / SPU2
// interrupts off and releases their handlers, marks both channels idle with no transfer, handler or callback, and
// (flags & 0xF == 0, a full init) forgets the effect settings and puts both cores' reverb work areas at the top of
// sound RAM (0x1DFFF0 / 0x1FFFF0). Then makes sure each channel has an event flag (created with attr 2, initial
// bit 1; an existing one gets bit 1 set). Returns 0, or -301 when an event flag couldn't be created.
#include "libsd.h"
#include <initializer_list>
using namespace libsd;

IOP_DECOMP(libsd, 0x4644, InitDriverState)
{
    const uint32_t flags = arg(c, 0);
    const uint32_t f = frame(c, 0x38);
    saveRa(c, 0x34);
    const uint32_t oldState = f + 0x20, param = f + 0x10;
    for (uint32_t irq : {0x24u, 0x28u, 9u})
        call(c, mod(c, stub::DisableIntr), irq, oldState);
    for (uint32_t irq : {0x24u, 0x28u, 9u})
        call(c, mod(c, stub::ReleaseIntrHandler), irq);
    for (uint32_t ch = 0; ch < 2; ++ch)
    {
        st32(c, mod(c, g_pioDone) + 4 * ch, 0);
        st32(c, mod(c, g_dmaIdle) + 4 * ch, 1);
        st32(c, mod(c, g_transDone) + 4 * ch, 0);
        st32(c, mod(c, g_transIntrHandler) + 4 * ch, 0);
        st32(c, mod(c, g_chainNext) + 4 * ch, 0);
        st32(c, mod(c, g_transIntrData) + 8 * ch, ch); // what is running: nothing, on channel ch
        st32(c, mod(c, g_transIntrData) + 8 * ch + 4, 0);
        st32(c, mod(c, g_blockCallback) + 8 * ch, 0);
        st32(c, mod(c, g_blockCallback) + 8 * ch + 4, 0);
        st32(c, mod(c, g_transCallback) + 4 * ch, 0);
    }
    st32(c, mod(c, g_spu2IntrHandler), 0);
    st32(c, mod(c, g_spu2IntrArg), 0);
    st32(c, mod(c, g_irqCallback), 0);
    if ((flags & 0xF) == 0)
    {
        call(c, mod(c, stub::bzero), mod(c, 0x55F0), 0x28); // 0x55F0-0x5617: g_effect and the word before it
        st32(c, mod(c, g_effectStart), 0x1DFFF0);
        st32(c, mod(c, g_effectStart) + 4, 0x1FFFF0);
        st16(c, SPU2_ESA, 0xE);
        st16(c, SPU2_ESA + 2, 0xFFF8);
        st16(c, SPU2_ESA + 0x400, 0xF);
        st16(c, SPU2_ESA + 0x402, 0xFFF8);
    }
    uint32_t result = 0;
    st32(c, param + 0, 2); // attr
    st32(c, param + 8, 1); // initial bits
    st32(c, param + 4, 0); // option
    for (uint32_t ch = 0; ch < 2; ++ch)
    {
        const uint32_t event = mod(c, g_transEvent) + 4 * ch;
        if (static_cast<int32_t>(ld32(c, event)) > 0)
        {
            if (call(c, mod(c, stub::QueryIntrContext)) != 0)
                call(c, mod(c, stub::iSetEventFlag), ld32(c, event), 1);
            else
                call(c, mod(c, stub::SetEventFlag), ld32(c, event), 1);
        }
        else
        {
            st32(c, event, call(c, mod(c, stub::CreateEventFlag), param));
            if (!(static_cast<int32_t>(ld32(c, event)) > 0))
                result = static_cast<uint32_t>(-301);
        }
    }
    ret(c, result);
}
