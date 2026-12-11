// libsd 0x4220 Spu2IntrHandler(unused): the SPU2 interrupt handler. While the SPU2's IRQ info register (0x7C2) has
// core bits (bit 2 core 0, bit 3 core 1): switch those cores' IRQ off (ATTR bit 6), then call
// g_spu2IntrHandler(cores, g_spu2IntrArg), or the old style g_irqCallback(0). Nothing is done when neither is set.
// Returns 1 (handled).
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x4220, Spu2IntrHandler)
{
    frame(c, 0x20);
    saveRa(c, 0x1C);
    if (ld32(c, mod(c, g_spu2IntrHandler)) == 0 && ld32(c, mod(c, g_irqCallback)) == 0)
    {
        ret(c, 1);
        return;
    }
    for (uint32_t cores = (ld16(c, 0xBF9007C2u) & 0xC) >> 2; cores != 0; cores = (ld16(c, 0xBF9007C2u) & 0xC) >> 2)
    {
        if (cores & 1)
            st16(c, SPU2_ATTR, ld16(c, SPU2_ATTR) & 0xFFBF);
        if (cores & 2)
            st16(c, SPU2_ATTR + 0x400, ld16(c, SPU2_ATTR + 0x400) & 0xFFBF);
        const uint32_t handler = ld32(c, mod(c, g_spu2IntrHandler));
        if (handler != 0)
        {
            c.v0 = handler;
            call(c, handler, cores, ld32(c, mod(c, g_spu2IntrArg)));
        }
        else
        {
            const uint32_t callback = ld32(c, mod(c, g_irqCallback));
            if (callback != 0)
            {
                c.v0 = callback;
                call(c, callback, 0);
            }
        }
    }
    ret(c, 1);
}
