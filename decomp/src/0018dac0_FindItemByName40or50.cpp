// 0x18DAC0 FindItemByName40or50(obj, name): h = IdHash (0x197100)(name, -1), or 0 for no name (all 64
// bits); returns the first item of the list obj->+0x40, else of obj->+0x50 (entries {item +0, next +4}), with
// item->+0x4C == h (all 64 bits) and StrEqualNoCase (0x1971A0)(name, item + 0x28) non-zero (all 64 bits); else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18DAC0, FindItemByName40or50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t nameWhole = reg64(ctx, 5);
    uint64_t h = 0;
    if (nameWhole != 0)
    {
        setReg64(ctx, 4, nameWhole);
        setReg(ctx, 5, 0xFFFFFFFFu);
        call(rdram, ctx, runtime, 0x197100u);
        h = reg64(ctx, 2);
    }
    uint32_t found = 0;
    for (uint32_t list : {0x40u, 0x50u})
    {
        if (list == 0x50u && found != 0)
            break;
        for (uint32_t e = g.ld32(obj + list); e != 0; e = g.ld32(e + 4))
        {
            const uint32_t item = g.ld32(e);
            if (h != sext(g.ld32(item + 0x4C)))
                continue;
            setReg64(ctx, 4, nameWhole);
            setReg(ctx, 5, item + 0x28);
            call(rdram, ctx, runtime, 0x1971A0u);
            if (reg64(ctx, 2) != 0)
            {
                found = g.ld32(e);
                break;
            }
        }
    }
    ret(ctx, found);
}
