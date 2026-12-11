// 0x28EF68 CreateObject78(): takes a 0x78-byte object from the free list at *0x7068B0 (RwEngineInstance free-list
// alloc 0x7310E0, hint 0x301A2), clears it (0x3124F4 memset), sets its four colours to opaque white (0x28F098 with
// one {FF,FF,FF,FF} for all four) and its four texture coordinates to (0, 0) (0x28F1F0), resets it with
// 0x28F2C0(object, 0), and sets +0x74 = 1 and +0x70 = 0.5; returns it (0.5 in f0), or 0 when the list is empty.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28EF68, CreateObject78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the colour is at its +0, the coordinates at +0x10
    setReg(ctx, 6, 0x700000u); // the game's leftover a2 (the high half of 0x7068B0)
    const uint32_t object = call(rdram, ctx, runtime, g.ld32(0x7310E0u), {g.ld32(0x7068B0u), 0x301A2u});
    if (object == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {object, 0, 0x78u});
    const uint32_t colour = stackFrame.at(0), coords = stackFrame.at(0x10);
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(colour + i, 0xFF);
    call(rdram, ctx, runtime, 0x28F098u, {object, colour, colour, colour, colour});
    g.st32(coords, 0);
    g.st32(coords + 4u, 0);
    call(rdram, ctx, runtime, 0x28F1F0u, {object, coords, coords, coords, coords});
    call(rdram, ctx, runtime, 0x28F2C0u, {object, 0});
    g.st32(object + 0x74u, 1);
    g.stf(object + 0x70u, 0.5f);
    ctx->f[0] = 0.5f;
    return ret(ctx, object);
}
