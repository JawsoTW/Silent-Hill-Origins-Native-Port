// 0x298E18 OstreamPrintInt(os, n) (C++ library, ostream::operator<<(int)): if the stream's state (ios at +0, byte
// +0x1A) is not good, does nothing. Otherwise flushes the tied stream (ios +4) if any (0x299680), then writes n
// with 0x298A78(os, magnitude, sign): as unsigned with sign 1 when n >= 0 or the base is octal/hex (flags +0x10 &
// 0x60), else -n with sign -1. Returns os.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x298E18, OstreamPrintInt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t os = reg64(ctx, 4), n = reg64(ctx, 5);
    const uint32_t ios = g.ld32(static_cast<uint32_t>(os));
    if (g.ld8(ios + 0x1Au) != 0)
    {
        setReg64(ctx, 2, os);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 4, tie);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u);
    uint64_t magnitude = n;
    int32_t sign = 1;
    if (static_cast<int64_t>(n) < 0 && (g.ld32(g.ld32(static_cast<uint32_t>(os)) + 0x10u) & 0x60u) == 0)
    {
        magnitude = static_cast<uint64_t>(static_cast<int64_t>(-static_cast<int32_t>(static_cast<uint32_t>(n))));
        sign = -1;
    }
    setReg64(ctx, 4, os);
    setReg64(ctx, 5, static_cast<uint32_t>(magnitude));
    setReg(ctx, 6, static_cast<uint32_t>(sign));
    call(rdram, ctx, runtime, 0x298A78u);
    setReg64(ctx, 2, os);
    ctx->pc = reg(ctx, 31);
}
