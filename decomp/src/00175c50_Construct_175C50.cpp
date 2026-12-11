// 0x175C50 Construct_175C50(obj): a constructor: the base constructor func_176030 (0x176030)(obj), vtables
// +0x34 = 0x696238 and +0x3C = 0x696218, the 0x14 bytes at +0x5C cleared (memset), SetChildOn_15C (0x1B28A0)(the
// object at 0x339168, 0x12); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x175C50, Construct_175C50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x176030u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x696238u);
    g.st32(o + 0x3C, 0x696218u);
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x5C, 0, 0x14});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x12});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
