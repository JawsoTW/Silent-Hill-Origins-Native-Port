// 0x1031B0 CheckListed338280(out, obj): looks for obj in the list at (*0x338280)->+8 (entries {obj +0,
// next +4}, compared as whole 64-bit registers); *out = 1, except *out = 0 when it is there, obj is not 0 and
// obj->+0x294 is not 0; returns obj->+0x294 when it read it, else 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1031B0, CheckListed338280, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1);
    const uint64_t obj64 = reg64(ctx, 5);
    bool found = false;
    for (uint32_t e = g.ld32(g.ld32(0x338280u) + 8); e != 0; e = g.ld32(e + 4))
    {
        if (sext(g.ld32(e)) == obj64)
        {
            found = true;
            break;
        }
    }
    g.st32(out, 1);
    if (!found || obj64 == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t flag = g.ld32(obj + 0x294);
    if (flag != 0)
        g.st32(out, 0);
    ret(ctx, flag);
}
