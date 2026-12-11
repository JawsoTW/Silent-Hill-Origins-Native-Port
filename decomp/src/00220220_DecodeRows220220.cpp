// 0x220220 DecodeRows220220(codec, out, outIndex, outLimit): codec's state is at +0x1A8. When the state is not yet
// primed (+0x30 == 0), runs the input step codec->+0x1AC->+0xC(codec, state + 8); if that gives 0 it returns 1,
// else marks the state primed. Then runs the decode step codec->+0x1B0->+4(codec, state + 8, state + 0x34,
// codec +0x13C, out, outIndex, outLimit) and, once state +0x34 has reached codec +0x13C, clears +0x34 and +0x30.
// Returns 1 while rows remain (state +0x34 < codec +0x13C, compared as 64-bit sign-extended words), else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x220220, DecodeRows220220, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60);
    const uint32_t codec = arg(ctx, 0);
    const uint64_t out = reg64(ctx, 5), index = reg64(ctx, 6), limit = reg64(ctx, 7);
    const uint32_t state = g.ld32(codec + 0x1A8);
    if (g.ld32(state + 0x30) == 0)
    {
        const uint32_t input = g.ld32(codec + 0x1AC);
        setReg(ctx, 3, input);
        call(rdram, ctx, runtime, g.ld32(input + 0xC), {codec, state + 8});
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 1);
        g.st32(state + 0x30, 1);
    }
    const uint32_t rows = g.ld32(codec + 0x13C);
    const uint32_t step = g.ld32(codec + 0x1B0);
    const uint32_t fn = g.ld32(step + 4);
    setReg(ctx, 3, fn);
    setReg64(ctx, 8, out);
    setReg64(ctx, 9, index);
    setReg64(ctx, 10, limit);
    call(rdram, ctx, runtime, fn, {codec, state + 8, state + 0x34, rows});
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    if (sx(g.ld32(state + 0x34)) < sx(rows))
        return ret(ctx, 1);
    g.st32(state + 0x34, 0);
    g.st32(state + 0x30, 0);
    return ret(ctx, 0);
}
