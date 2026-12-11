// 0x106D10 Construct_106D10(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x34 = 0x689958 and +0x3C = 0x689938, the member list at +0x44 (vtable +0x50 = 0x6899C0, +0x44, +0x48,
// +0x4C = 0), +0x54 = 0, then func_1FE690 (0x1FE690)(0x6B46A0, 0x689928, 0); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106D10, Construct_106D10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x689958u);
    g.st32(o + 0x3C, 0x689938u);
    g.st32(o + 0x50, 0x6899C0u);
    g.st32(o + 0x44, 0);
    g.st32(o + 0x4C, 0);
    g.st32(o + 0x48, 0);
    g.st32(o + 0x54, 0);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B46A0u, 0x689928u, 0});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
