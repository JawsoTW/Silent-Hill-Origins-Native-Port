// 0x299030 OstreamPutLongLong(stream, n) (C++ library): ostream::operator<<(long long): nothing for a stream in a bad state; else
// the tied ostream (ios +4) is flushed (0x299680) and the 64-bit number is written by 0x298A78(stream, magnitude, sign):
// a negative number goes as its magnitude with sign -1 in decimal, but as it is (sign 1) with oct or hex (flags 0x60).
// Returns the stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299030, OstreamPutLongLong, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const int64_t n = static_cast<int64_t>(reg64(ctx, 5));
    const uint32_t ios = g.ld32(stream);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u, {tie});
    uint64_t magnitude = static_cast<uint64_t>(n);
    int32_t sign = 1;
    if (n < 0 && (g.ld64(g.ld32(stream) + 0x10u) & 0x60u) == 0)
    {
        magnitude = 0 - magnitude; // dsubu: wraps for the most negative number
        sign = -1;
    }
    setReg64(ctx, 5, magnitude);
    setReg(ctx, 6, static_cast<uint32_t>(sign));
    setReg(ctx, 4, stream);
    call(rdram, ctx, runtime, 0x298A78u);
    return ret(ctx, stream);
}
