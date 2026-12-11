// libsd 0x013C SetEffectParams(core, params): writes the core's reverb registers from params (Sony's
// sceSdEffectAttr-style block: +0 a mask, then 32 halfwords from +4). Bit i of the mask picks halfword i; a mask of
// 0 writes all 32. Halfwords 0-1 and 10-29 are sound RAM addresses (register pairs 0x172, 0x174, 0x176...0x19C via
// SetEffectRegisterPair); 2-9 and 30-31 are the core's plain registers at +0x774...0x786 (+0x28 per core).
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x013C, SetEffectParams)
{
    const uint32_t core = arg(c, 0), params = arg(c, 1);
    frame(c, 0x28);
    const uint32_t mask = ld32(c, params);
    const bool all = mask == 0;
    for (uint32_t i = 0; i < 32; ++i)
    {
        if (!all && (mask & (1u << i)) == 0)
            continue;
        const uint32_t value = ld16(c, params + 4 + 2 * i);
        if (i < 2)
            call(c, mod(c, fn_SetEffectRegisterPair), core, 0x172 + 2 * i, value);
        else if (i < 10)
            st16(c, spu2(c) + core * 0x28 + 0x774 + 2 * (i - 2), value);
        else if (i < 30)
            call(c, mod(c, fn_SetEffectRegisterPair), core, 0x176 + 2 * (i - 10), value);
        else
            st16(c, spu2(c) + core * 0x28 + 0x784 + 2 * (i - 30), value);
    }
    // v0 as the original leaves it: the last register address it worked out, or core * 4 when bit 31 was skipped
    c.v0 = (all || (mask & 0x80000000u)) ? spu2(c) + core * 0x28 : core << 2;
}
