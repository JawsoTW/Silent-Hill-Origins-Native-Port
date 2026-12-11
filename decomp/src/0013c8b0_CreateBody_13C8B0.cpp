// 0x13C8B0 CreateBody_13C8B0(obj): unless it has one (+0xF4), builds the physics body: the old atomic goes
// (Release_13D530 (0x13D530)), a new one (NewObject2552E0_2552E0 (0x2552E0), kept in +0xF0) gets a new frame
// (NewImageObject_226248 (0x226248), RpAtomicSetFrame_255FC0 (0x255FC0)). The frame's matrix (+0x40, +0x10..+0x4F) is
// copied and its three axes normalised, their lengths kept as the scale +0x160..+0x168 (Vec3Normalize_24EA20
// (0x24EA20)).
// The shape (CreateObject54_2D6FB0 (0x2D6FB0), its +0) is a box (+0x140 = 0: half the scale, or of +0x148..+0x150
// without
// +0x17C; ConstructWithVtable6AE300_2A81F8 (0x2A81F8)) or a sphere (1: radius +0x144, InitWithRadius_2A9038
// (0x2A9038)),
// the volume worked out from it; it gets +0x16C, +0x170 and the sphere's radius (SetTreeFloat50_2A9DE8 (0x2A9DE8),
// SetTreeFloat54_2A9D58 (0x2A9D58), SetFloat4C_2A9C68 (0x2A9C68)), the body the mass +0x174 * volume (func_2B2D88
// (0x2B2D88)). The body object (CreateObject34_2D6DC0 (0x2D6DC0), kept in +0xF4) is set up
// (DestroyUnlessField50_2D7000
// (0x2D7000)), attached to the atomic (SetAttachedChild_2D7278 (0x2D7278)) and given the normalised matrix (+0x10
// +8);
// +0x44 = 4.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13C8B0, CreateBody_13C8B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t m = frame.at(0), half = frame.at(0x40);
    if (g.ld32(obj + 0xF4) != 0)
    {
        ret(ctx, g.ld32(obj + 0xF4));
        return;
    }
    if (g.ld32(obj + 0xF0) != 0)
        call(rdram, ctx, runtime, 0x13D530u, {obj});
    g.st32(obj + 0xF0, call(rdram, ctx, runtime, 0x2552E0u));
    const uint32_t atomicFrame = call(rdram, ctx, runtime, 0x226248u);
    call(rdram, ctx, runtime, 0x255FC0u, {g.ld32(obj + 0xF0), atomicFrame});
    const uint32_t from = g.ld32(obj + 0x40) + 0x10;
    for (uint32_t i = 0; i < 0x40; i += 4)
        g.st32(m + i, g.ld32(from + i));
    // a2 / a3 / t0: left by the 64-bit copy
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(from + 0x28 + 4)) << 32 | g.ld32(from + 0x28));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(from + 0x30 + 4)) << 32 | g.ld32(from + 0x30));
    setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(from + 0x38 + 4)) << 32 | g.ld32(from + 0x38));
    for (uint32_t axis = 0; axis < 3; ++axis)
    {
        call(rdram, ctx, runtime, 0x24EA20u, {m + 0x10 * axis, m + 0x10 * axis});
        g.stf(obj + 0x160 + 4 * axis, ctx->f[0]);
    }
    const uint32_t body = call(rdram, ctx, runtime, 0x2D6FB0u);
    const uint32_t shape = g.ld32(body);
    const float zero = 0.0f;
    float volume = zero, radius = zero;
    const uint32_t kind = g.ld32(obj + 0x140);
    if (kind == 0)
    {
        const uint32_t size = g.ld32(obj + 0x17C) != 0 ? obj + 0x160 : obj + 0x148;
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.stf(half + i, FPU_MUL_S(g.ldf(size + i), 0.5f));
        call(rdram, ctx, runtime, 0x2A81F8u, {shape, half});
        volume = FPU_MUL_S(FPU_MUL_S(g.ldf(size + 0), g.ldf(size + 4)), g.ldf(size + 8));
    }
    else if (kind == 1)
    {
        ctx->f[12] = g.ldf(obj + 0x144);
        call(rdram, ctx, runtime, 0x2A9038u, {shape});
        radius = g.ldf(obj + 0x144);
        // 4/3 pi r^3, in the game's order
        volume = FPU_MUL_S(FPU_MUL_S(radius, radius), radius);
        volume = FPU_MUL_S(volume, asFloat(0x40490FDBu));
        volume = FPU_MUL_S(volume, 4.0f);
        volume = FPU_DIV_S(volume, 3.0f);
    }
    ctx->f[12] = g.ldf(obj + 0x16C);
    call(rdram, ctx, runtime, 0x2A9DE8u, {shape});
    ctx->f[12] = g.ldf(obj + 0x170);
    call(rdram, ctx, runtime, 0x2A9D58u, {shape});
    ctx->f[12] = radius;
    call(rdram, ctx, runtime, 0x2A9C68u, {shape});
    ctx->f[12] = FPU_MUL_S(g.ldf(obj + 0x174), volume);
    call(rdram, ctx, runtime, 0x2B2D88u, {body, 0});
    g.st32(obj + 0xF4, call(rdram, ctx, runtime, 0x2D6DC0u, {body}));
    call(rdram, ctx, runtime, 0x2D7000u, {body});
    call(rdram, ctx, runtime, 0x2D7278u, {g.ld32(obj + 0xF0), g.ld32(obj + 0xF4)});
    const uint32_t to = g.ld32(g.ld32(g.ld32(obj + 0xF4) + 0x10) + 8);
    for (uint32_t i = 0; i < 0x40; i += 4)
        g.st32(to + i, g.ld32(m + i));
    g.st32(obj + 0x44, 4);
    setReg64(ctx, 2, static_cast<uint64_t>(g.ld32(m + 0x20 + 4)) << 32 | g.ld32(m + 0x20)); // v0: left by the copy
    retVoid(ctx);
}
