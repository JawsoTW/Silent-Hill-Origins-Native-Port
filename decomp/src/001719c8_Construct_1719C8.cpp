// 0x1719C8 Construct_1719C8(obj): a constructor: the base constructor func_171AD8 (0x171AD8)(obj),
// vtables +0x3C = 0x695650 and +0x34 = 0x695670, the members at +0xF0, +0xF8 set up (func_1FEF98 (0x1FEF98)); +0x100,
// +0x108, +0x10C, +0x110 = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1719C8, Construct_1719C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x171AD8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x695650u);
    g.st32(o + 0x34, 0x695670u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xF0});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xF8});
    g.st32(o + 0x100, 0);
    g.st32(o + 0x108, 0);
    g.st32(o + 0x10C, 0);
    g.st32(o + 0x110, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
