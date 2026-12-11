// 0x1D8458 Pause_1D8458(): when pausing is allowed (*0x339D98) for the player 0x1D8030(): counts the pause
// (*0x339D9C), gives the player the state *0x6F89DC (+0xC, 0x143268(player, it, 0x340000)), plays *0x6F8978
// through 0x1FF460({sound, player}) unless it is already playing or empty, stops the *0x339DA8 effects listed at
// 0x6F89C8 (0x1E45A8) and clears that count, plays *0x6F8998 the same way, then 0x1E4798(player) and 0x1D8778().
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8458, Pause_1D8458, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x90);
    {
        uint64_t q[12];
        std::memcpy(q, &ctx->r[16], 96);
        g.st64(f.at(0x80u), q[0]); // the prologue's saves, which 0x1FF460 sees next to the request
        g.st64(f.at(0x88u), q[1]);
        g.st64(f.at(0x70u), q[2]);
        g.st64(f.at(0x78u), q[3]);
        g.st64(f.at(0x60u), q[4]);
        g.st64(f.at(0x68u), q[5]);
        g.st64(f.at(0x50u), q[6]);
        g.st64(f.at(0x58u), q[7]);
        g.st64(f.at(0x40u), q[8]);
        g.st64(f.at(0x48u), q[9]);
        g.st64(f.at(0x30u), q[10]);
        g.st64(f.at(0x38u), q[11]);
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    const uint32_t player = call(rdram, ctx, runtime, 0x1D8030u, {});
    if (g.ld32(0x339D98u) == 0)
    {
        setReg(ctx, 2, 0x340000u);
        retVoid(ctx);
        return;
    }
    const uint32_t req = f.at(0x10u);
    auto play = [&](uint32_t sound)
    {
        g.st32(req, sound);
        g.st32(req + 4u, player);
        if (sound != g.ld32(0x701A70u) && g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {req});
    };
    g.st32(0x339D9Cu, g.ld32(0x339D9Cu) + 1u);
    const uint32_t state = g.ld32(0x6F89DCu);
    g.st32(player + 0xCu, state);
    call(rdram, ctx, runtime, 0x143268u, {player, state, 0x340000u});
    play(g.ld32(0x6F8978u));
    const int32_t n = static_cast<int32_t>(g.ld32(0x339DA8u));
    if (n != 0)
    {
        if (n > 0)
            for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(0x339DA8u)); ++i)
                call(rdram, ctx, runtime, 0x1E45A8u, {g.ld32(0x6F89C8u + static_cast<uint32_t>(i) * 4u)});
        g.st32(0x339DA8u, 0);
    }
    play(g.ld32(0x6F8998u));
    call(rdram, ctx, runtime, 0x1E4798u, {player});
    call(rdram, ctx, runtime, 0x1D8778u, {});
    retVoid(ctx);
}
