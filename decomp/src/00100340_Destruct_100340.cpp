// 0x100340 Destruct_100340(obj, x): the destructor body: the vtables 0x689548 (+0x3C), 0x689330 (+0x48), 0x689508
// (+0x84) and 0x689450 (+0x34) go back in, a child at +0x214 is released (func_1081F0 (0x1081F0)(it, 3)) and cleared,
// func_103540 (0x103540)(obj), StopSounds_1035B8(obj, 1), func_102E60 (0x102E60)(*0x338280, obj), +0x25C = 0, the
// +0xE4 entries (0x60 bytes at +0xD8) with +0x24 set get +0x24 and +0x58 cleared and the count goes to 0; the two
// anims
// +0x128/+0x168 and +0x188/+0x18C are freed with func_276428 (0x276428), +0xF0 with func_2503D0 (0x2503D0), +0xD8
// with
// func_202350 (0x202350), +0x218 = 0, then the base destructor func_13B858 (0x13B858)(obj, x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x100340, Destruct_100340, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t child = g.ld32(obj + 0x214);
    g.st32(obj + 0x3C, 0x689548u);
    g.st32(obj + 0x48, 0x689330u);
    g.st32(obj + 0x84, 0x689508u);
    g.st32(obj + 0x34, 0x689450u);
    setReg(ctx, 7, child);
    if (child != 0)
    {
        call(rdram, ctx, runtime, 0x1081F0u, {child, 3});
        g.st32(obj + 0x214, 0);
    }
    call(rdram, ctx, runtime, 0x103540u, {obj});
    call(rdram, ctx, runtime, 0x1035B8u, {obj, 1});
    call(rdram, ctx, runtime, 0x102E60u, {g.ld32(0x338280u), obj});
    g.st32(obj + 0x25C, 0);
    uint32_t i = 0;
    for (; i < g.ld32(obj + 0xE4); ++i)
    {
        const uint32_t e = g.ld32(obj + 0xD8) + i * 0x60;
        if (g.ld32(e + 0x24) == 0)
            continue;
        g.st32(e + 0x24, 0);
        g.st32(g.ld32(obj + 0xD8) + i * 0x60 + 0x58, 0);
    }
    g.st32(obj + 0xE4, 0);
    setReg(ctx, 5, i);
    setReg(ctx, 6, obj + 0x188);
    for (uint32_t k = 0; k < 2; ++k)
    {
        call(rdram, ctx, runtime, 0x276428u, {g.ld32(obj + k * 0x40 + 0x128)});
        const uint32_t other = g.ld32(obj + 0x188 + k * 4);
        if (other != 0)
        {
            call(rdram, ctx, runtime, 0x276428u, {other});
            g.st32(obj + 0x188 + k * 4, 0);
        }
        g.st32(obj + k * 0x40 + 0x128, 0);
    }
    if (g.ld32(obj + 0xF0) != 0)
    {
        call(rdram, ctx, runtime, 0x2503D0u, {g.ld32(obj + 0xF0)});
        g.st32(obj + 0xF0, 0);
    }
    if (g.ld32(obj + 0xD8) != 0)
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj + 0xD8)});
    g.st32(obj + 0xD8, 0);
    g.st32(obj + 0x218, 0);
    call(rdram, ctx, runtime, 0x13B858u, {obj, x});
    retVoid(ctx);
}
