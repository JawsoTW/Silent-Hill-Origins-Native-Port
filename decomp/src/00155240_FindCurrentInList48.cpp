// 0x155240 FindCurrentInList48(obj): cur = (*0x338B2C)->+0x6C, or GetPartE0UnlessKind11 (0x191330)(*0x338B2C)
// when (*0x338B2C)->+0xE4 is set; obj->+0xA0 = 0; obj->+0x108 = 1 if cur->+0x50 == 2 and cur->+0x54 == 10, else 0;
// then walks the list (obj->+0x48)->+4 (entries {item +0, next +4}, items compared as whole 64-bit registers) for
// cur,
// counting the entries before it in obj->+0xA0; returns its entry, else the list's first entry (0 for no cur)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x155240, FindCurrentInList48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t w = g.ld32(0x338B2Cu);
    uint64_t cur;
    if (g.ld32(w + 0xE4) == 0)
        cur = sext(g.ld32(w + 0x6C));
    else
    {
        call(rdram, ctx, runtime, 0x191330u, {w});
        cur = reg64(ctx, 2);
    }
    g.st32(obj + 0xA0, 0);
    if (cur == 0)
    {
        g.st32(obj + 0x108, 0);
        ret(ctx, g.ld32(g.ld32(obj + 0x48) + 4));
        return;
    }
    const uint32_t c = static_cast<uint32_t>(cur);
    g.st32(obj + 0x108, g.ld32(c + 0x50) == 2 && g.ld32(c + 0x54) == 10 ? 1u : 0u);
    for (uint32_t e = g.ld32(g.ld32(obj + 0x48) + 4); e != 0; e = g.ld32(e + 4))
    {
        if (sext(g.ld32(e)) == cur)
        {
            ret(ctx, e);
            return;
        }
        g.st32(obj + 0xA0, g.ld32(obj + 0xA0) + 1);
    }
    ret(ctx, g.ld32(g.ld32(obj + 0x48) + 4));
}
