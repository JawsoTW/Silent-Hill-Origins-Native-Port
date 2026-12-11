// 0x1BF368 PickDirection_1BF368(dial, direction): ignored while +0x308 or +0x310 is set (returns it). Directions 4,
// 5, 6 and 7 are allowed by the flags +0x2B4, +0x2B8, +0x2BC and +0x2C0: an allowed one plays the move sound
// *0x6B4430, takes the target from row +0x260 (0x1C bytes) of the table at 0x3394D8 (fields +0xC, +0x10, +0x14,
// +0x18) into +0x264 and starts the turn with 0x1C13F0(dial, 1, 1, row * 0x1C, f12 = 5.0); a refused one plays
// *0x6B43B0. Sounds go through 0x1FF460 unless empty or already the current one *0x701A70 (then v0 = 0 or
// 0x6B0000 when refused). Other directions return at once.
// plays the sound unless it is empty or the current one; returns false when it was the current one
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BF368, PickDirection_1BF368, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dial = arg(ctx, 0), direction = arg(ctx, 1);
    Frame f(ctx, 0x30);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    if (g.ld32(dial + 0x308u) != 0)
    {
        ret(ctx, g.ld32(dial + 0x308u));
        return;
    }
    if (g.ld32(dial + 0x310u) != 0)
    {
        ret(ctx, g.ld32(dial + 0x310u));
        return;
    }
    const int32_t d = static_cast<int32_t>(direction);
    if (d < 4 || d > 7)
    {
        ret(ctx, d < 6 ? 4u : 7u); // the last compare constant
        return;
    }
    const uint32_t k = static_cast<uint32_t>(d - 4);
    auto play = [&](uint32_t sound) -> int
    {
        if (sound == g.ld32(0x701A70u))
            return 0;
        if (g.ld32(sound) == 0)
            return 1;
        g.st32(f.at(0), sound);
        g.st32(f.at(4u), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), sound});
        return 2;
    };
    if (g.ld32(dial + 0x2B4u + k * 4u) == 0)
    {
        const int r = play(g.ld32(0x6B43B0u));
        if (r == 0)
            ret(ctx, 0x6B0000u);
        else if (r == 1)
            ret(ctx, 0);
        else
            retVoid(ctx);
        return;
    }
    play(g.ld32(0x6B4430u));
    const uint32_t row = g.ld32(dial + 0x260u) * 0x1Cu;
    g.st32(dial + 0x264u, g.ld32(0x3394D8u + row + 0xCu + k * 4u));
    ctx->f[12] = 5.0f;
    call(rdram, ctx, runtime, 0x1C13F0u, {dial, 1, 1, row});
    retVoid(ctx);
}
