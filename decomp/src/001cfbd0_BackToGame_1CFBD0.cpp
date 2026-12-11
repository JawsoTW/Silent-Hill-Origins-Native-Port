// 0x1CFBD0 BackToGame_1CFBD0(): *0x339A08 = 0; sounds *0x6B4358 and *0x6B4330 play (0x1FF460 on {sound, 0}, unless
// it is the current one (*0x701A70) or its first word is 0) around 0x17B250(*0x33870C, 1) and
// 0x10D908(*0x3382F0, 0, 1, 1); 0x180F38() when 0x180F90(); with a player *0x339168: 0x1AFB78(p, 0, 0), +0x244 =
// +0x240 = 0, 0x1B0930(p, 0, 0, 1, 1); then 0x1D81A0(1, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CFBD0, BackToGame_1CFBD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    uint64_t q[2];
    std::memcpy(q, &ctx->r[16], 16);
    g.st64(f.at(0x20u), q[0]); // the prologue's saves, which 0x1FF460 sees next to {sound, 0}
    g.st64(f.at(0x28u), q[1]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    auto play = [&](uint32_t sound)
    {
        if (sound == g.ld32(0x701A70u))
            return;
        setReg(ctx, 2, g.ld32(sound));
        setReg(ctx, 4, f.at(0));
        if (g.ld32(sound) == 0)
            return;
        g.st32(f.at(0), sound);
        g.st32(f.at(4u), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    };
    const uint32_t first = g.ld32(0x6B4358u);
    setReg(ctx, 5, first);
    setReg(ctx, 3, g.ld32(0x701A70u));
    setReg(ctx, 2, 0x340000u);
    g.st32(0x339A08u, 0);
    play(first);
    call(rdram, ctx, runtime, 0x17B250u, {g.ld32(0x33870Cu), 1});
    call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0, 1, 1});
    const uint32_t second = g.ld32(0x6B4330u);
    setReg(ctx, 2, g.ld32(0x701A70u));
    setReg(ctx, 3, second);
    play(second);
    if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0)
        call(rdram, ctx, runtime, 0x180F38u, {});
    const uint32_t player = g.ld32(0x339168u);
    setReg(ctx, 4, player);
    if (player != 0)
    {
        call(rdram, ctx, runtime, 0x1AFB78u, {player, 0, 0});
        g.st32(player + 0x244u, 0);
        g.st32(player + 0x240u, 0);
        call(rdram, ctx, runtime, 0x1B0930u, {player, 0, 0, 1, 1});
    }
    call(rdram, ctx, runtime, 0x1D81A0u, {1, 0});
    retVoid(ctx);
}
