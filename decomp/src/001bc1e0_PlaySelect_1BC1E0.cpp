// 0x1BC1E0 PlaySelect_1BC1E0(menu): the selected item (+0x320 into the list *(+0x2DC), node +0 = item, +4 = next)
// is checked with 0x18FAE8(*0x338B2C, item); for kind +0x54 12 or 13 (with or without +0x68) it plays the sound
// 0x6B4478/0x6B4480/0x6B4448/0x6B4450 through 0x1FF460({sound, 0}) unless it is the one already playing (*0x701A70)
// or empty.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BC1E0, PlaySelect_1BC1E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    Frame f(ctx, 0x40);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x30u), q[0]); // the prologue's saves, which 0x1FF460 sees next to the request
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), q[2]);
        g.st64(f.at(0x28u), q[3]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    uint32_t node = g.ld32(g.ld32(menu + 0x2DCu) + 4u);
    if (node != 0)
    {
        const uint32_t sel = g.ld32(menu + 0x320u);
        for (uint32_t i = 0; i != sel; ++i)
        {
            node = g.ld32(node + 4u);
            if (node == 0)
                break;
        }
    }
    const uint32_t item = g.ld32(node);
    const uint32_t big = g.ld32(item + 0x68u);
    if (call(rdram, ctx, runtime, 0x18FAE8u, {g.ld32(0x338B2Cu), item}) == 0)
    {
        setReg(ctx, 2, 0xCu);
        retVoid(ctx);
        return;
    }
    const uint32_t kind = g.ld32(item + 0x54u);
    uint32_t sound;
    if (kind == 0xCu)
        sound = g.ld32(big != 0 ? 0x6B4480u : 0x6B4478u);
    else if (kind == 0xDu)
        sound = g.ld32(big != 0 ? 0x6B4450u : 0x6B4448u);
    else
    {
        setReg(ctx, 2, 0xDu);
        retVoid(ctx);
        return;
    }
    const uint32_t playing = g.ld32(0x701A70u);
    setReg(ctx, 2, 0x6B0000u);
    setReg(ctx, 3, playing);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 5, sound);
    if (sound == playing)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(sound));
    if (g.ld32(sound) == 0)
    {
        setReg(ctx, 4, f.at(0));
        retVoid(ctx);
        return;
    }
    g.st32(f.at(0), sound);
    g.st32(f.at(4), 0);
    call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), sound});
    retVoid(ctx);
}
