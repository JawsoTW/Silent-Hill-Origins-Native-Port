// 0x2ABA38 LoadAtGpOffset2ABA38 (base): the word at base + (the offset at gp-0x762C), or 0 when that offset is -1
#include "decomp_d.h"

PS2X_DECOMP(0x2ABA38, LoadAtGpOffset2ABA38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = g.ld32(reg(ctx, 28) - 0x762Cu);
    if (off == 0xFFFFFFFFu)
    {
        ret(ctx, 0);
        return;
    }
    ret(ctx, g.ld32(arg(ctx, 0) + off));
}
