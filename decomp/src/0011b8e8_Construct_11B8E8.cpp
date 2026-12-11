// 0x11B8E8 Construct_11B8E8(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj), vtables
// +0x34 = 0x68B0F0 and +0x3C = 0x68B0D0, the members at +0x44, +0x4C, +0x54 set up (func_1FEF98 (0x1FEF98)) and
// cleared (func_1FEFE0 (0x1FEFE0)(member, 0)), the words +0x5C .. +0x7C = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11B8E8, Construct_11B8E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x68B0F0u);
    g.st32(o + 0x3C, 0x68B0D0u);
    for (const uint32_t at : {0x44u, 0x4Cu, 0x54u})
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    for (const uint32_t at : {0x44u, 0x4Cu, 0x54u})
        call(rdram, ctx, runtime, 0x1FEFE0u, {o + at, 0});
    for (uint32_t at = 0x5C; at <= 0x7C; at += 4)
        g.st32(o + at, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
