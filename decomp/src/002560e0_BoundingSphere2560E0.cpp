// 0x2560E0 BoundingSphere2560E0(morphTarget, sphere): the sphere round a morph target's vertices (+0x14; count
// from its geometry, +0 -> +0x14): centre = middle of their bounding box (0x222D28), radius = the farthest one's
// distance times 1.001 (0x3F8020C5), written to sphere (16 bytes, any alignment). Gives the morph target.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x2560E0, BoundingSphere2560E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    const float savedF20 = ctx->f[20];
    // the game's own frame holds what its prologue saved (the bounding-box call gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[16], 16);
    g.stf(frame.at(0x80), savedF20);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t target = arg(ctx, 0), sphere = arg(ctx, 1);
    const uint32_t box = frame.at(0x10), centre = frame.at(0), offset = frame.at(0x30);
    ctx->f[20] = 0.0f;
    uint32_t count = g.ld32(g.ld32(target) + 0x14u);
    call(rdram, ctx, runtime, 0x222D28u, {box, g.ld32(target + 0x14u), count});
    const float half = fbits(0x3F000000u);
    const float z = mul_s(add_s(g.ldf(box + 0x14u), g.ldf(box + 8u)), half);
    const float x = mul_s(add_s(g.ldf(box + 0xCu), g.ldf(box)), half);
    const float y = mul_s(add_s(g.ldf(box + 0x10u), g.ldf(box + 4u)), half);
    g.stf(centre + 8u, z);
    g.stf(centre, x);
    g.stf(centre + 4u, y);
    float farthest = 0.0f;
    for (uint32_t v = g.ld32(target + 0x14u); count != 0; --count, v += 12u)
    {
        const float dx = sub_s(g.ldf(v), x);
        g.stf(offset, dx);
        const float dy = sub_s(g.ldf(v + 4u), y);
        g.stf(offset + 4u, dy);
        const float dz = sub_s(g.ldf(v + 8u), z);
        g.stf(offset + 8u, dz);
        const float d2 = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
        if (lt_s(farthest, d2))
            farthest = d2;
    }
    if (lt_s(0.0f, farthest))
        farthest = sqrt_s(farthest);
    const float radius = mul_s(farthest, fbits(0x3F8020C5u));
    g.stf(centre + 0xCu, radius);
    for (uint32_t i = 0; i < 16; ++i) // ldl / ldr, sdl / sdr
        g.st8(sphere + i, g.ld8(centre + i));
    ctx->f[0] = radius;
    ctx->f[20] = savedF20;
    return ret(ctx, target);
}
