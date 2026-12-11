// 0x114AB8 Construct_114AB8(obj, a1): a constructor: func_111890 (0x111890)(obj, a1, 1), vtables +0x34 =
// 0x68ABA8 and +0x3C = 0x68AB88, the members at +0xD0 and +0xD8 set up (func_1FEF98 (0x1FEF98)) and cleared
// (func_1FEFE0 (0x1FEFE0)(member, 0)), +0xEC = 1, +0xE8 = 1.0f, +0xF0, +0xF8, +0xFC = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x114AB8, Construct_114AB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    call(rdram, ctx, runtime, 0x111890u, {o, arg(ctx, 1), 1});
    g.st32(o + 0x34, 0x68ABA8u);
    g.st32(o + 0x3C, 0x68AB88u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xD0});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xD8});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0xD0, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0xD8, 0});
    ctx->f[0] = 1.0f;
    g.st32(o + 0xEC, 1);
    g.stf(o + 0xE8, 1.0f);
    g.st32(o + 0xF0, 0);
    g.st32(o + 0xF8, 0);
    g.st32(o + 0xFC, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
