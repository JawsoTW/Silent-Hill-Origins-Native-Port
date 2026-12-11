// 0x100880 SetupAnims_100880(obj): func_13B928 (0x13B928)(obj); when +0x2A0 is set: with the skeleton s =
// func_101A20 (0x101A20)(obj, 1), +0xF0 = func_250480 (0x250480)(obj->+0xEC, s, obj->+0xEC->+0, -1), the two anims
// +0x188/+0x18C = func_276590 (0x276590)(+0x128 / +0x168, s, +0xF0->+4, -1) each get the callback 0x1024A8
// (func_276450
// (0x276450)(it, 0x1024A8, obj)), so does +0x19C = +0xF0->+0x20; the slot +0xE0 flips, +0x194 / +0x190 get the old
// and new
// slot's anim (+0x19C too when +0x1D4 is 0); the first of the +0xE4 entries (0x60 bytes at +0xD8) with +0x5C set is
// started (func_275570 (0x275570)(+0xF0->+0x20, entry->+0x24), func_276498 (0x276498) with 0.0f, +0x1A8 = its index);
// +0x1D4 = 1; returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x100880, SetupAnims_100880, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13B928u, {obj});
    setReg(ctx, 2, g.ld32(obj + 0x2A0));
    if (g.ld32(obj + 0x2A0) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t skeleton = call(rdram, ctx, runtime, 0x101A20u, {obj, 1});
    const uint32_t source = g.ld32(obj + 0xEC);
    g.st32(obj + 0xF0, call(rdram, ctx, runtime, 0x250480u, {source, skeleton, g.ld32(source), 0xFFFFFFFFu}));
    for (uint32_t k = 0; k < 2; ++k)
    {
        const uint32_t from = g.ld32(obj + 0x128 + k * 0x40);
        const uint32_t base = g.ld32(g.ld32(obj + 0xF0) + 4);
        const uint32_t anim = call(rdram, ctx, runtime, 0x276590u, {from, skeleton, base, 0xFFFFFFFFu});
        g.st32(obj + 0x188 + k * 4, anim);
        call(rdram, ctx, runtime, 0x276450u, {anim, 0x1024A8u, obj});
    }
    const uint32_t clump = g.ld32(g.ld32(obj + 0xF0) + 0x20);
    g.st32(obj + 0x19C, clump);
    call(rdram, ctx, runtime, 0x276450u, {clump, 0x1024A8u, obj});
    const uint32_t slot = g.ld32(obj + 0xE0);
    const uint32_t started = g.ld32(obj + 0x1D4);
    g.st32(obj + 0xE0, slot ^ 1);
    g.st32(obj + 0x194, g.ld32(obj + 0x188 + slot * 4));
    const uint32_t next = g.ld32(obj + 0x188 + (slot ^ 1) * 4);
    g.st32(obj + 0x190, next);
    if (started == 0)
        g.st32(obj + 0x19C, next);
    const uint32_t count = g.ld32(obj + 0xE4);
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t e = g.ld32(obj + 0xD8) + i * 0x60;
        if (g.ld32(e + 0x5C) == 0)
            continue;
        call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0xF0) + 0x20), g.ld32(e + 0x24)});
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0xF0) + 0x20)});
        g.st32(obj + 0x1A8, i);
        break;
    }
    g.st32(obj + 0x1D4, 1);
    ret(ctx, 1);
}
