// 0x25DA98 HookRenderCallback(object): in the object's plugin data (at the offset in gp-0x79FC) clears +0 and saves
// the object's callback (+0x10) at +4, then puts 0x25D820 in its place. Returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25DA98, HookRenderCallback, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(object);
    const uint32_t data = o + g.ld32(reg(ctx, 28) - 0x79FCu);
    g.st32(data, 0);
    const uint32_t saved = g.ld32(o + 0x10u);
    g.st32(data + 4u, saved);
    g.st32(o + 0x10u, 0x25D820u);
    setReg(ctx, 3, saved);
    setReg(ctx, 5, data);
    setReg(ctx, 6, 0x25D820u);
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
