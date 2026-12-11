// 0x1F6B40 FloatDiSf(u): libgcc's __floatdisf (soft float): a 64-bit integer to a float through double: out of the
// exact double range (|u| >= 2^53) a set low bit sticks as bit 11; then (double)(int)(u >> 32) * 65536.0 * 65536.0
// + (double)(unsigned)(u & 0xFFFFFFFF), rounded to a float. Helpers: 0x1F7C40 __floatsidf, 0x1F76C8 __muldf3,
// 0x1F7608 __adddf3, 0x1F7E60 __truncdfsf2 (all values as 64-bit registers).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F6B40, FloatDiSf, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    uint64_t u = reg64(ctx, 4);
    constexpr uint64_t k65536 = 0x40F0000000000000ull, k2Pow32 = 0x41F0000000000000ull; // as doubles
    const auto sext32 = [](uint64_t x) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(x))); };
    const auto callWith = [&](uint32_t fn, uint64_t a0, const uint64_t *a1)
    {
        setReg64(ctx, 4, a0);
        if (a1)
            setReg64(ctx, 5, *a1);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    if (u + 0x1FFFFFFFFFFFFFull > 0x3FFFFFFFFFFFFEull && (u & 0x7FFu) != 0)
        u |= 0x800u;
    uint64_t high = callWith(0x1F7C40u, sext32(u >> 32), nullptr);
    high = callWith(0x1F76C8u, high, &k65536);
    high = callWith(0x1F76C8u, high, &k65536);
    const uint64_t lowWord = sext32(u);
    uint64_t low = callWith(0x1F7C40u, lowWord, nullptr);
    if (static_cast<int64_t>(lowWord) < 0)
        low = callWith(0x1F7608u, low, &k2Pow32);
    const uint64_t sum = callWith(0x1F7608u, high, &low);
    callWith(0x1F7E60u, sum, nullptr);
    retVoid(ctx);
}
