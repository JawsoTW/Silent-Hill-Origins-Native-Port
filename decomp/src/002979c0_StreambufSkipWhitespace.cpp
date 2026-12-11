// 0x2979C0 StreambufSkipWhitespace(sb) (C++ library): takes characters (0x29EEF8 sbumpc) until one that isn't white
// space (newlib's ctype table 0x6B11D0, bit 8) or EOF; returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2979C0, StreambufSkipWhitespace, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    // the game's prologue saves s0-s2 and ra (sd) into its frame; the callee can see them
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x20, 18}, {0x10, 17}, {0x0, 16}, {0x30, 31}};
    for (const auto &r : kSaved)
        g.st64(stackFrame.at(r.offset), reg64(ctx, r.n));
    constexpr uint32_t kCtype = 0x6B11D1u; // _ctype_ + 1, indexed by the character
    const uint32_t sb = arg(ctx, 0);
    setReg(ctx, 18, kCtype);
    setReg(ctx, 17, 0xFFFFFFFFu);
    setReg(ctx, 16, sb);
    for (;;)
    {
        call(rdram, ctx, runtime, 0x29EEF8u, {sb});
        const uint64_t c = reg64(ctx, 2);
        setReg64(ctx, 4, c);
        if (c == sext(0xFFFFFFFFu))
            break;
        if ((g.ld8(static_cast<uint32_t>(c) + kCtype) & 8u) == 0)
            break;
    }
    setReg64(ctx, 2, reg64(ctx, 4));
    for (const auto &r : kSaved)
        setReg64(ctx, r.n, g.ld64(stackFrame.at(r.offset)));
    return retVoid(ctx);
}
