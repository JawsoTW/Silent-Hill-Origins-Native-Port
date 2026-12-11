// 0x20A440 SkipMarker(cinfo): libjpeg's skip_variable: reads a marker's 2-byte big-endian length from the source
// (+0x18 {+0 next byte, +4 bytes left, +0xC fill_input_buffer, +0x10 skip_input_data}; refilling when empty, and
// giving up with 0 when a refill fails), traces it (code 0x5B with the marker +0x1A0 and length - 2, the error
// manager's +4 callback at level 1), and skips the rest (skip_input_data(cinfo, length - 2) when it is above 0).
// Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20A440, SkipMarker, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x60);

    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t left = g.ld32(src + 4u);
    uint32_t next = g.ld32(src);
    const auto fill = [&] { return call(rdram, ctx, runtime, g.ld32(src + 0xCu), {cinfo}); };
    if (left == 0)
    {
        if (fill() == 0)
            return ret(ctx, 0);
        next = g.ld32(src);
        left = g.ld32(src + 4u);
    }
    int64_t length = static_cast<int64_t>(g.ld8(next)) << 8;
    --left;
    ++next;
    if (left == 0)
    {
        if (fill() == 0)
            return ret(ctx, 0);
        next = g.ld32(src);
        left = g.ld32(src + 4u);
    }
    length += g.ld8(next);
    --left;
    ++next;
    length -= 2;
    const uint32_t err = g.ld32(cinfo);
    g.st32(err + 0x14u, 0x5Bu);
    g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0x1A0u));
    g.st32(g.ld32(cinfo) + 0x1Cu, static_cast<uint32_t>(length));
    const uint32_t emit = g.ld32(g.ld32(cinfo) + 4u);
    setReg(ctx, 3, emit);
    setReg(ctx, 6, g.ld32(cinfo));
    setReg64(ctx, 7, sext(static_cast<uint32_t>(length)));
    call(rdram, ctx, runtime, emit, {cinfo, 1u});
    g.st32(src + 4u, left);
    g.st32(src, next);
    if (static_cast<int32_t>(length) > 0) // PS2Recomp's blez looks at the low 32 bits (the same here: a small value)
    {
        const uint32_t s = g.ld32(cinfo + 0x18u);
        setReg(ctx, 3, s);
        setReg64(ctx, 5, static_cast<uint64_t>(length));
        call(rdram, ctx, runtime, g.ld32(s + 0x10u), {cinfo});
    }
    ret(ctx, 1);
}
