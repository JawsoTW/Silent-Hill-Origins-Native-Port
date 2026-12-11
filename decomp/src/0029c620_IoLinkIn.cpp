// 0x29C620 IoLinkIn(fp) (libio _IO_link_in): if the file is not linked yet (flag 0x80), marks it and puts it at the
// head of the list of all files at 0x682C10 (its chain at +0x34).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C620, IoLinkIn, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kListAll = 0x682C10u;
    const uint32_t fp = arg(ctx, 0);
    const uint32_t flags = g.ld32(fp);
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 3, flags);
    setReg(ctx, 2, 0x680000u);
    if (flags & 0x80u)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t head = g.ld32(kListAll);
    g.st32(kListAll, fp);
    g.st32(fp, flags | 0x80u);
    g.st32(fp + 0x34u, head);
    setReg(ctx, 3, flags | 0x80u);
    setReg(ctx, 4, head);
    ctx->pc = reg(ctx, 31);
}
