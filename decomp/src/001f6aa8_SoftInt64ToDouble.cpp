// 0x1F6AA8 SoftInt64ToDouble(x): soft double of the 64-bit x: from32(hi) * 65536.0 * 65536.0 + from32(lo), with
// 2^32 added to from32(lo) when lo is negative as 32 bits (from32 = 0x1F7C40, mul = 0x1F76C8, add = 0x1F7608).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F6AA8, SoftInt64ToDouble, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 4);
    const uint64_t k65536 = 0x40F0000000000000ull;
    setReg64(ctx, 4, static_cast<uint64_t>(static_cast<int64_t>(x) >> 32));
    call(rdram, ctx, runtime, 0x1F7C40u);
    setReg64(ctx, 5, k65536);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F76C8u);
    setReg64(ctx, 5, k65536);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F76C8u);
    const uint64_t hi = reg64(ctx, 2);
    const uint64_t lo = sext(static_cast<uint32_t>(x));
    setReg64(ctx, 4, lo);
    call(rdram, ctx, runtime, 0x1F7C40u);
    setReg64(ctx, 4, hi);
    if (static_cast<int64_t>(lo) < 0)
    {
        setReg64(ctx, 5, 0x41F0000000000000ull);
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1F7608u);
        setReg64(ctx, 4, hi);
    }
    setReg64(ctx, 5, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F7608u);
    retVoid(ctx);
}
