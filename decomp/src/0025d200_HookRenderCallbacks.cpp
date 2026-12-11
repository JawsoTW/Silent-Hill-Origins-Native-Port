// 0x25D200 HookRenderCallbacks(obj): saves obj's callbacks +0x18 / +0x1C / +0x10 in its plugin data (obj + the offset
// at gp - 0x7A08; at +0x10 / +0x14 / +0x18, the rest cleared) and puts 0x25D178 / 0x25D100 / 0x25D148 in at +0x10 /
// +0x18 / +0x1C; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25D200, HookRenderCallbacks, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7A08u);
    g.st32(data, 0);
    g.st32(data + 4u, 0);
    g.st32(data + 8u, 0);
    g.st32(data + 0x10u, g.ld32(obj + 0x18u));
    const uint32_t w1c = g.ld32(obj + 0x1Cu);
    g.st32(data + 0x14u, w1c);
    const uint32_t w10 = g.ld32(obj + 0x10u);
    g.st32(data + 0x18u, w10);
    g.st32(obj + 0x10u, 0x25D178u);
    g.st32(obj + 0x18u, 0x25D100u);
    g.st32(obj + 0x1Cu, 0x25D148u);
    g.st32(data + 0xCu, 0);
    setReg(ctx, 6, data);
    setReg(ctx, 8, 0x25D178u);
    setReg(ctx, 9, 0x25D100u);
    setReg(ctx, 7, 0x25D148u);
    setReg(ctx, 3, w10);
    setReg(ctx, 5, w1c);
    return ret(ctx, obj);
}
