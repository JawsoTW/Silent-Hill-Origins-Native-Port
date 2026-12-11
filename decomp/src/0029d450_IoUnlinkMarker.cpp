// 0x29D450 IoUnlinkMarker(marker) (libio _IO_remove_marker): takes the marker out of the marker chain of its
// streambuf (marker+4; chain head at +0x30, each marker's next at +0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D450, IoUnlinkMarker, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t marker = arg(ctx, 0);
    const uint32_t sb = g.ld32(marker + 4u);
    uint32_t link = sb + 0x30u; // the word that points at cur
    uint32_t cur = g.ld32(link);
    setReg(ctx, 2, sb);
    setReg(ctx, 5, link);
    setReg(ctx, 3, cur);
    if (cur == 0)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    for (;;)
    {
        if (cur == marker)
        {
            const uint32_t next = g.ld32(cur);
            g.st32(link, next);
            setReg(ctx, 2, next);
            setReg(ctx, 5, link);
            ctx->pc = reg(ctx, 31);
            return;
        }
        link = cur;
        cur = g.ld32(link);
        setReg(ctx, 5, link);
        setReg(ctx, 2, cur);
        setReg(ctx, 3, cur);
        if (cur == 0)
        {
            ctx->pc = reg(ctx, 31);
            return;
        }
    }
}
