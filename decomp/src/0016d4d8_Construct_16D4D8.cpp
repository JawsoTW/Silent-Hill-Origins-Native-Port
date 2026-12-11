// 0x16D4D8 Construct_16D4D8(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x694C90 and +0x34 = 0x694CB0, the members at +0x48 set up (func_1FEF98 (0x1FEF98)); +0x44 = 0;
// returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16D4D8, Construct_16D4D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x694C90u);
    g.st32(o + 0x34, 0x694CB0u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x48});
    g.st32(o + 0x44, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
