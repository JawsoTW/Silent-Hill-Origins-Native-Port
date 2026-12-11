// 0x14C110 ScatterPieces_14C110(obj, dir): starts a model breaking into pieces. Copies +0x8..+0x1F to +0x20 and
// clears the old place (memset_3124F4 (0x3124F4)), counts the clump's (+0x20) atomics into +0x54
// (RpClumpGetNumAtomics_255098 (0x255098)), makes a frame for each at +0xE0 (NewImageObject_226248 (0x226248)) and
// hands
// them out with RpClumpForAllAtomics_255168 (0x255168) (callback 0x14CD28, data {0, +0xE0, +0x100}). Each piece i
// gets a
// velocity at +0x60 + 0x10 * i: a random direction (rand_316030 (0x316030), each part 2 * rand / 2^31 - 1, again
// while
// all three are 0) made unit length (sqrt of Dot3_1190B0 (0x1190B0); left as is when not above 0), turned around when
// dir is given and it points against it, y kept at 0 or above, made unit length again and scaled by a random speed
// 1..3. Last, unless +0x28 is 8, ApplyTintToModel_14CB50 (0x14CB50)(obj).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x14C110, ScatterPieces_14C110, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 1);
    const Frame frame(ctx, 0xF0);
    const uint32_t data = frame.at(0), copy = frame.at(0x10), rnd = frame.at(0x20), zero = frame.at(0x30);
    for (uint32_t o = 0; o < 0x18; o += 4)
        g.st32(obj + 0x20 + o, g.ld32(obj + 0x8 + o));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x8, 0, 0x18});
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x54, call(rdram, ctx, runtime, 0x255098u, {g.ld32(obj + 0x20)}));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x54)); ++i)
        g.st32(obj + 0xE0 + 4 * i, call(rdram, ctx, runtime, 0x226248u));
    g.st32(data + 0, 0);
    g.st32(data + 4, obj + 0xE0);
    g.st32(data + 8, obj + 0x100);
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(obj + 0x20), 0x14CD28u, data});
    const float kScale = asFloat(0x30000000u); // 2^-31
    // 2 * rand / 2^31 + base
    auto random = [&](float base) {
        const float r = FPU_MUL_S(FPU_CVT_S_W(call(rdram, ctx, runtime, 0x316030u)), kScale);
        return FPU_ADD_S(FPU_ADD_S(r, r), base);
    };
    // v made unit length; left as is when its length is not above 0
    auto normalize = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float len = FPU_SQRT_S(ctx->f[0]);
        ctx->f[3] = len;
        if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
            ctx->f[3] = FPU_DIV_S(1.0f, len);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), ctx->f[3]));
    };
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x54)); ++i)
    {
        const float speed = random(1.0f);
        float lenSq;
        do
        {
            g.stf(rnd + 0, random(-1.0f));
            g.stf(rnd + 4, random(-1.0f));
            const float z = random(-1.0f);
            g.stf(rnd + 8, z);
            const float x = g.ldf(rnd + 0), y = g.ldf(rnd + 4);
            lenSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
        } while (setCC(ctx, FPU_C_EQ_S(lenSq, 0.0f)));
        normalize(rnd);
        const uint32_t vel = obj + 0x60 + 0x10 * i;
        for (uint32_t o = 0; o < 12; o += 4)
        {
            g.st32(copy + o, g.ld32(rnd + o));
            g.st32(vel + o, g.ld32(copy + o));
        }
        if (dir != 0)
        {
            const float dx = FPU_MUL_S(g.ldf(vel + 0), g.ldf(dir + 0)), dy = FPU_MUL_S(g.ldf(vel + 4), g.ldf(dir + 4));
            const float d = FPU_ADD_S(FPU_ADD_S(dx, dy), FPU_MUL_S(g.ldf(vel + 8), g.ldf(dir + 8)));
            if (setCC(ctx, FPU_C_LT_S(d, 0.0f)))
                for (uint32_t o = 0; o < 12; o += 4)
                    g.stf(vel + o, -g.ldf(vel + o));
        }
        g.st32(zero, 0);
        if (setCC(ctx, FPU_C_LT_S(g.ldf(vel + 4), g.ldf(zero))))
            g.st32(vel + 4, g.ld32(zero));
        const int32_t copiedZ = static_cast<int32_t>(g.ld32(copy + 8));
        setReg64(ctx, 6, static_cast<uint64_t>(static_cast<int64_t>(copiedZ))); // a2: left by the copy
        normalize(vel);
        for (uint32_t o = 0; o < 12; o += 4)
        {
            ctx->f[0] = FPU_MUL_S(g.ldf(vel + o), speed);
            g.stf(vel + o, ctx->f[0]);
        }
    }
    const uint32_t kind = g.ld32(obj + 0x28);
    if (kind == 8)
    {
        ret(ctx, 0); // v0: +0x28 ^ 8
        return;
    }
    call(rdram, ctx, runtime, 0x14CB50u, {obj});
    retVoid(ctx);
}
