// 0x1467D0 UpdateFlag100(obj): sets obj->+0x100 and the mode byte (obj->+0x114)->+2 from the globals at 0x338474 /
// 0x338478 and obj->+0x104 / +0x108: with 0x338474 set: +0x100 = 1, mode = 0 (no +0x104), 1 (+0x108 set) or 3;
// else +0x100 = (0x338478 != 0), mode = 0. Returns 1, or obj->+0x114 when 0x338474 is clear.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1467D0, UpdateFlag100, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(0x338474u) == 0)
    {
        const uint32_t on = g.ld32(0x338478u) != 0;
        const uint32_t mode = g.ld32(obj + 0x114);
        g.st8(mode + 2, 0);
        g.st32(obj + 0x100, on);
        return ret(ctx, mode);
    }
    uint8_t m = 0;
    if (g.ld32(obj + 0x104) != 0)
        m = g.ld32(obj + 0x108) != 0 ? 1 : 3;
    g.st8(g.ld32(obj + 0x114) + 2, m);
    g.st32(obj + 0x100, 1);
    ret(ctx, 1);
}
