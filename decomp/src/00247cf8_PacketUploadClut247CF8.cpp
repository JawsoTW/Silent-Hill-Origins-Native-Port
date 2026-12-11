// 0x247CF8 PacketUploadClut247CF8(palette, cbp, count): for a 16- or 256-entry palette (any other count does
// nothing), adds a GS image transfer to the packet: a flush (0x2479C8), a 4-register block (0x247930) with
// BITBLTBUF (destination cbp, width 1), TRXPOS 0, TRXREG 8x2 or 16x16 and TRXDIR 0, then an IMAGE GIF tag and the
// palette's quadwords: 4 as they are, or 64 with each 0x80-byte group in the GS CSM1 order (0, 1, 4, 5, 2, 3, 6, 7),
// with room asked for first (0x22EF58), and another flush. lq/sq: the low 4 address bits are ignored.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x247CF8, PacketUploadClut247CF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t palette = arg(ctx, 0), cbp = arg(ctx, 1), count = arg(ctx, 2);
    if (count != 0x100u && count != 0x10u)
        return ret(ctx, 0x10u); // v0 still holds the 16 it was compared with

    auto add = [&](uint64_t reg, uint64_t value) // PacketAddQword(reg, value)
    {
        setReg64(ctx, 4, reg);
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x247998u, {});
    };
    auto put = [&](uint64_t lo, uint64_t hi) // sq at the packet pointer (0x6B412C), which moves on
    {
        const uint32_t p = g.ld32(0x6B412Cu);
        g.st64(p & ~0xFu, lo);
        g.st64((p & ~0xFu) + 8u, hi);
        g.st32(0x6B412Cu, p + 0x10u);
    };
    auto copy = [&](uint32_t from) { put(g.ld64(from & ~0xFu), g.ld64((from & ~0xFu) + 8u)); };

    call(rdram, ctx, runtime, 0x2479C8u, {});
    call(rdram, ctx, runtime, 0x247930u, {4});
    add(0x50, (static_cast<uint64_t>(cbp) << 32) | 0x1000000000000ull);
    add(0x51, 0);
    if (count == 0x10u)
        add(0x52, 0x200000008ull);
    else
        add(0x52, 0x1000000010ull);
    add(0x53, 0);

    uint32_t from = palette;
    if (count == 0x10u)
    {
        call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 5});
        put(0x1800000000008004ull, 0);
        for (int i = 0; i < 4; ++i, from += 0x10u)
            copy(from);
    }
    else
    {
        static const uint32_t kOrder[8] = {0x00, 0x10, 0x40, 0x50, 0x20, 0x30, 0x60, 0x70};
        call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 0x41});
        put(0x1800000000008040ull, 0);
        for (int i = 0; i < 8; ++i, from += 0x80u)
            for (uint32_t at : kOrder)
                copy(from + at);
    }
    call(rdram, ctx, runtime, 0x2479C8u, {});
    return retVoid(ctx);
}
