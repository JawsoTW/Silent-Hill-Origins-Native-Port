// 0x29F9D0 BigintEnsureSize(b, k) (C library, dtoa): with no b returns Balloc(k); when b's k (+4) is smaller than k
// (signed, whole registers) returns a new Balloc(k) with b copied in (0x29F988) and b freed (0x29F960 Bfree);
// otherwise returns b.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F9D0, BigintEnsureSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t b = reg64(ctx, 4), k = reg64(ctx, 5);
    setReg64(ctx, 4, k);
    if (b == 0)
    {
        call(rdram, ctx, runtime, 0x29F900u);
        return retVoid(ctx);
    }
    const int64_t bk = static_cast<int32_t>(g.ld32(static_cast<uint32_t>(b) + 4u));
    if (!(bk < static_cast<int64_t>(k)))
    {
        setReg64(ctx, 2, b);
        return retVoid(ctx);
    }
    call(rdram, ctx, runtime, 0x29F900u);
    const uint64_t grown = reg64(ctx, 2);
    setReg64(ctx, 4, grown);
    setReg64(ctx, 5, b);
    call(rdram, ctx, runtime, 0x29F988u);
    setReg64(ctx, 4, b);
    call(rdram, ctx, runtime, 0x29F960u);
    setReg64(ctx, 2, grown);
    ctx->pc = reg(ctx, 31);
}
