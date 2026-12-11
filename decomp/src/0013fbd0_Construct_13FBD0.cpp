// 0x13FBD0 Construct_13FBD0(obj): a constructor: the base constructor func_13B6A8 (0x13B6A8)(obj), vtables
// +0x3C = 0x690908, +0x48 = 0x6907E8, +0x84 = 0x6907A8, +0x34 = 0x690928; then func_107C40 (0x107C40)(obj + 0x4C);
// returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13FBD0, Construct_13FBD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13B6A8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x690908u);
    g.st32(o + 0x48, 0x6907E8u);
    g.st32(o + 0x84, 0x6907A8u);
    g.st32(o + 0x34, 0x690928u);
    setReg(ctx, 5, 0x6907A8u);
    setReg(ctx, 6, 0x690928u);
    call(rdram, ctx, runtime, 0x107C40u, {o + 0x4C});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
