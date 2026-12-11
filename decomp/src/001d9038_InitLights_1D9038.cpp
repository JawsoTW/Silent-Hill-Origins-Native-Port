// 0x1D9038 InitLights_1D9038(): fills the 15 handles at 0x6F8C68 with 0x2ECC38(*0x6F8A64, 0, 2, 0, 0) and hands them
// to 0x2DFB18(*0x6F8A64, 0x6F8C68, 15); makes the 64 lights at 0x6F8A68 (8 bytes apart) with 0x2E1D30(0, 0, 0, 0,
// 0): +0x58 = 1.0, +0x5C = 0, and when they have a node (+0x48) 0x2D9D48(node, 5, 1) with f12 = 1.0 and
// 0x2D9D48(node, 10, 1) with f12 = 0. When *0x3382F0 is set, *0x3382F4 = 1 and the handle *0x6B4320 goes through
// 0x1FF460 unless it is the global *0x701A70 or empty.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9038, InitLights_1D9038, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x70);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1FF460 sees next to the handle
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[18], 32);
        g.st64(f.at(0x30u), q[0]);
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), q[2]);
        g.st64(f.at(0x28u), q[3]);
    }
    const uint32_t kScene = 0x6F8A64u, kHandles = 0x6F8C68u, kLights = 0x6F8A68u;
    for (uint32_t i = 0; i < 15; ++i)
        g.st32(kHandles + i * 4u, call(rdram, ctx, runtime, 0x2ECC38u, {g.ld32(kScene), 0, 2, 0, 0}));
    call(rdram, ctx, runtime, 0x2DFB18u, {g.ld32(kScene), kHandles, 15});
    for (uint32_t i = 0; i < 64; ++i)
    {
        const uint32_t slot = kLights + i * 8u;
        const uint32_t light = call(rdram, ctx, runtime, 0x2E1D30u, {0, 0, 0, 0, 0});
        g.st32(slot, light);
        g.stf(light + 0x58u, 1.0f);
        if (g.ld32(g.ld32(slot) + 0x48u) != 0)
        {
            ctx->f[12] = 1.0f;
            call(rdram, ctx, runtime, 0x2D9D48u, {g.ld32(g.ld32(slot) + 0x48u), 5, 1});
        }
        else
            setReg(ctx, 5, 5);
        g.st32(g.ld32(slot) + 0x5Cu, 0);
        if (g.ld32(g.ld32(slot) + 0x48u) != 0)
        {
            ctx->f[12] = 0.0f;
            call(rdram, ctx, runtime, 0x2D9D48u, {g.ld32(g.ld32(slot) + 0x48u), 10, 1});
        }
        else
            setReg(ctx, 5, 10);
    }
    if (g.ld32(0x3382F0u) == 0)
    {
        ret(ctx, 0x6B0000u);
        return;
    }
    const uint32_t handle = g.ld32(0x6B4320u);
    g.st32(0x3382F4u, 1);
    setReg(ctx, 5, g.ld32(0x701A70u));
    setReg(ctx, 6, handle);
    if (handle == g.ld32(0x701A70u))
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(handle) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(f.at(0), handle);
    g.st32(f.at(4u), 0);
    call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    retVoid(ctx);
}
