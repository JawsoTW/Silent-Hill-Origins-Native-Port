// 0x25D6D0 HookSectorRender(obj): clears obj's plugin word (at obj + the offset at gp - 0x7A04), saves the callback
// at +0x10 there (+4) and puts 0x25D668 in its place; +0x60 = the short at 0x730FD0 - 1; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25D6D0, HookSectorRender, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7A04u);
    g.st32(data, 0);
    const uint32_t count = (g.ld16(0x730FD0u) - 1u);
    const uint32_t callback = g.ld32(obj + 0x10u);
    g.st16(obj + 0x60u, static_cast<uint16_t>(count));
    g.st32(data + 4u, callback);
    g.st32(obj + 0x10u, 0x25D668u);
    setReg(ctx, 5, data);
    setReg(ctx, 8, 0x730000u);
    setReg(ctx, 6, 0x25D668u);
    setReg(ctx, 3, count);
    setReg(ctx, 7, callback);
    return ret(ctx, obj);
}
