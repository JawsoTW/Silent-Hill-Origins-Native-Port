// 0x1BDF70 Key_1BDF70(obj, key): in mode 2 (+0x2AC) 0x1BE1D0(obj) runs first; key 10 moves the mode down
// (0x1BE078(obj, 0)) and key 11 up (0x1BE078(obj, 1)); then sound *0x6B4400 plays (0x1FF460 on {sound, 0}) unless
// it is the current one (*0x701A70) or its first word is 0, and 0x1BE038(obj) runs.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BDF70, Key_1BDF70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t key = reg64(ctx, 5);
    Frame f(ctx, 0x40);
    uint64_t q[4];
    std::memcpy(q, &ctx->r[16], 32);
    g.st64(f.at(0x30u), q[0]); // the prologue's saves, which 0x1FF460 sees next to {sound, 0}
    g.st64(f.at(0x38u), q[1]);
    g.st64(f.at(0x20u), q[2]);
    g.st64(f.at(0x28u), q[3]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    setReg(ctx, 2, 2);
    if (g.ld32(obj + 0x2ACu) == 2)
        call(rdram, ctx, runtime, 0x1BE1D0u, {obj});
    setReg(ctx, 2, 0xB);
    if (key == 10)
    {
        g.st32(obj + 0x2ACu, g.ld32(obj + 0x2ACu) - 1u);
        call(rdram, ctx, runtime, 0x1BE078u, {obj, 0});
    }
    else if (key == 11)
    {
        g.st32(obj + 0x2ACu, g.ld32(obj + 0x2ACu) + 1u);
        call(rdram, ctx, runtime, 0x1BE078u, {obj, 1});
    }
    const uint32_t sound = g.ld32(0x6B4400u);
    setReg(ctx, 2, 0x6B0000u);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 5, sound);
    setReg(ctx, 3, g.ld32(0x701A70u));
    if (sound != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(sound));
        setReg(ctx, 4, f.at(0));
        if (g.ld32(sound) != 0)
        {
            g.st32(f.at(0), sound);
            g.st32(f.at(4u), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
        }
    }
    call(rdram, ctx, runtime, 0x1BE038u, {obj});
    retVoid(ctx);
}
