// 0x1461D8 MakeRamps_1461D8(): two grey ramp textures: *0x33848C = func_2286C0 (0x2286C0)(256, 256, 8, 0x2505)
// whose 256 palette entries (func_2284C0 (0x2284C0)(it, 1), locked and unlocked with func_228340 (0x228340)) get
// {i, i, i, 0x80}, func_247148 (0x247148)(it, 1), *0x338490 = func_22AD40 (0x22AD40)(it); then *0x338494 =
// func_2286C0(64, 1, 32, 0x504) (only while *0x33848C is set) gets 64 entries {4i, 4i, 4i, 0x80} through func_2287C8
// (0x2287C8)(it, 0, 1) and func_2282C0 (0x2282C0)(it), and *0x338498 = func_22AD40(it)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1461D8, MakeRamps_1461D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t big = call(rdram, ctx, runtime, 0x2286C0u, {0x100, 0x100, 8, 0x2505});
    setReg(ctx, 2, 0x340000u);
    g.st32(0x33848Cu, big);
    if (big == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t p = call(rdram, ctx, runtime, 0x2284C0u, {big, 1});
    if (p != 0)
    {
        for (uint32_t i = 0; i < 0x100; ++i, p += 4)
        {
            g.st8(p + 0, static_cast<uint8_t>(i));
            g.st8(p + 1, static_cast<uint8_t>(i));
            g.st8(p + 2, static_cast<uint8_t>(i));
            g.st8(p + 3, 0x80);
        }
        setReg(ctx, 5, 0x80);
        call(rdram, ctx, runtime, 0x228340u, {g.ld32(0x33848Cu)});
    }
    call(rdram, ctx, runtime, 0x247148u, {g.ld32(0x33848Cu), 1});
    g.st32(0x338490u, call(rdram, ctx, runtime, 0x22AD40u, {g.ld32(0x33848Cu)}));
    const uint32_t small = call(rdram, ctx, runtime, 0x2286C0u, {0x40, 1, 0x20, 0x504});
    g.st32(0x338494u, small);
    if (g.ld32(0x33848Cu) == 0) // the game checks the first texture again here, not the new one
    {
        ret(ctx, 0);
        return;
    }
    p = call(rdram, ctx, runtime, 0x2287C8u, {small, 0, 1});
    if (p != 0)
    {
        for (uint32_t i = 0; i < 0x100; i += 4, p += 4)
        {
            g.st8(p + 0, static_cast<uint8_t>(i));
            g.st8(p + 1, static_cast<uint8_t>(i));
            g.st8(p + 2, static_cast<uint8_t>(i));
            g.st8(p + 3, 0x80);
        }
        setReg(ctx, 5, 0x80);
        call(rdram, ctx, runtime, 0x2282C0u, {g.ld32(0x338494u)});
    }
    const uint32_t id = call(rdram, ctx, runtime, 0x22AD40u, {g.ld32(0x338494u)});
    g.st32(0x338498u, id);
    ret(ctx, id);
}
