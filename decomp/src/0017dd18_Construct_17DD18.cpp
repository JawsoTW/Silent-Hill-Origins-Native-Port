// 0x17DD18 Construct_17DD18(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x697600 and +0x34 = 0x697620, the members at +0x44 set up (func_1FEF98 (0x1FEF98)); then
// func_1FE690 (0x1FE690)(0x6BF950, 0x6975E0, 0x6975F0); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17DD18, Construct_17DD18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x697600u);
    g.st32(o + 0x34, 0x697620u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF950u, 0x6975E0u, 0x6975F0u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
