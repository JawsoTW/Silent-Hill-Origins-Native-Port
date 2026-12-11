// 0x1BC3D0 Leave_1BC3D0(obj): with +0x320 > 0: 0x1BE978(+0x35C, 0), 0x40 bytes at (+0x44)+0xF8 cleared, sound
// *0x6B43E8 plays and 0x1BB8B0(obj, 0, 0); otherwise only sound *0x6B43F0 plays. A sound plays (0x1FF460 on {sound,
// 0}) unless it is the current one (*0x701A70) or its first word is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BC3D0, Leave_1BC3D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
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
    if (static_cast<int32_t>(g.ld32(obj + 0x320u)) > 0)
    {
        call(rdram, ctx, runtime, 0x1BE978u, {g.ld32(obj + 0x35Cu), 0});
        call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(obj + 0x44u) + 0xF8u, 0, 0x40u});
        setReg(ctx, 4, obj);
        play(g.ld32(0x6B43E8u));
        call(rdram, ctx, runtime, 0x1BB8B0u, {obj, 0, 0});
    }
    else
    {
        setReg(ctx, 2, 0x6B0000u);
        setReg(ctx, 4, 0x700000u);
        setReg(ctx, 5, g.ld32(0x6B43F0u));
        play(g.ld32(0x6B43F0u));
    }
    retVoid(ctx);
}
