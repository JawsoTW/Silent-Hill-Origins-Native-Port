// 0x1E8270 UpdateParticles(f12 dt, sys, list, matrix, emitter): steps a particle list one frame and packs the live
// ones to the front. sys+0x14 set: gravity = 0x24EC28 of the vector at 0x33E798 by the inverse (0x24B9F0) of
// matrix, else that vector as is. 0x1E9C68(emitter, (int)(list+0x24 * 24)) first. For each of list+8 particles
// (list+0x14, next +0x3C; src and dst walk the same list) with age +0x1C < life +0x20: dst age = age + dt,
// frame = sys+0x34[(int)src+0x24] (last of sys+0x2C when out of range), dst+0x24 = src+0x24 + dt * 24,
// k = dt * frame+0x14; velocity +0x10 += gravity * frame+0x18 * k; then for each of the emitter+0x24 field set's
// +0x6C force fields (+0x70, 0x50 bytes each; type 6 = 0x1E9E08, 7 = 0x1E9EB8) the force (field+0xC applied,
// and the matrix when sys+0x14 is set) * dt * 100 is added; velocity -= velocity * clamp(1 - frame+0x1C) * k * 24;
// dst position = src position + velocity * k. list+8 = the live count.
// 0x160-byte frame: return address at +0xA0, fp at +0xB0, s7..s0 at +0xC0..+0x130, f20/f21/f22 at +0x140/48/50.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E8270, UpdateParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sys = arg(ctx, 1), list = arg(ctx, 2), matrix = arg(ctx, 4), emitter = arg(ctx, 5);
    const float dt = ctx->f[12];
    Frame f(ctx, 0x160);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x130u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x138u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0xB0u), fpSave[0]);
    g.st64(f.at(0xB8u), fpSave[1]);
    g.st64(f.at(0xA0u), reg64(ctx, 31));
    const float f20s = ctx->f[20], f21s = ctx->f[21], f22s = ctx->f[22];
    g.stf(f.at(0x148u), f21s);
    g.stf(f.at(0x150u), f22s);
    g.stf(f.at(0x140u), f20s);
    g.st32(f.at(0x84u), list);
    g.st32(f.at(0x80u), sys);
    const int32_t count = static_cast<int32_t>(g.ld32(list + 8u));
    g.st32(f.at(0x88u), matrix);
    g.st32(f.at(0x8Cu), static_cast<uint32_t>(count));
    uint32_t dst = g.ld32(list + 0x14u), src = dst;
    const uint32_t useMatrix = g.ld32(sys + 0x14u);
    g.st32(f.at(0x94u), useMatrix);
    constexpr uint32_t kGravity = 0x33E798u;
    if (useMatrix != 0)
    {
        call(rdram, ctx, runtime, 0x24B9F0u, {sp, matrix});
        call(rdram, ctx, runtime, 0x24EC28u, {f.at(0x40u), kGravity, sp});
    }
    else
    {
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 3, kGravity);
        g.st64(f.at(0x40u), g.ldu64(kGravity));
        g.st32(f.at(0x48u), g.ld32(kGravity + 8u));
    }
    const float k24 = fbits(0x41C00000u), k100 = fbits(0x42C80000u);
    const int32_t emitFrame = cvtws(mul_s(g.ldf(list + 0x24u), k24));
    const uint32_t fields = g.ld32(emitter + 0x24u);
    g.st32(f.at(0x90u), 0);
    g.st32(f.at(0x98u), fields);
    call(rdram, ctx, runtime, 0x1E9C68u, {emitter, static_cast<uint32_t>(emitFrame)});
    if (count > 0)
    {
        uint32_t alive = 0;
        float lastF0 = 0.0f, lastF1 = 0.0f;
        for (int32_t n = 0; n < count; ++n)
        {
            const float age = g.ldf(src + 0x1Cu), life = g.ldf(src + 0x20u);
            if (!lt_s(age, life))
            {
                lastF0 = life;
                lastF1 = age;
                src = g.ld32(src + 0x3Cu);
                continue;
            }
            g.st32(f.at(0x90u), ++alive);
            g.stf(dst + 0x1Cu, add_s(age, dt));
            g.stf(dst + 0x20u, g.ldf(src + 0x20u));
            int32_t index = cvtws(g.ldf(src + 0x24u));
            const int32_t last = static_cast<int32_t>(g.ld32(sys + 0x2Cu)) - 1;
            if (index < 0 || last < index)
                index = last;
            const float frameNo = add_s(mul_s(dt, k24), g.ldf(src + 0x24u));
            const uint32_t frame = g.ld32((static_cast<uint32_t>(index) << 2) + g.ld32(sys + 0x34u));
            g.stf(dst + 0x24u, frameNo);
            const float k = mul_s(dt, g.ldf(frame + 0x14u));
            g.stf(dst + 0x28u, g.ldf(src + 0x28u));
            g.stf(dst + 0x2Cu, g.ldf(src + 0x2Cu));
            const float pull = mul_s(g.ldf(frame + 0x18u), k);
            for (uint32_t c = 0; c < 3; ++c)
                g.stf(src + 0x10u + 4u * c, add_s(g.ldf(src + 0x10u + 4u * c), mul_s(g.ldf(f.at(0x40u + 4u * c)), pull)));
            const uint32_t fieldSet = g.ld32(f.at(0x98u));
            if (g.ld32(fieldSet + 0x6Cu) != 0)
            {
                if (g.ld32(f.at(0x94u)) != 0)
                    call(rdram, ctx, runtime, 0x24EBA8u, {f.at(0x50u), src, g.ld32(f.at(0x88u))});
                else
                {
                    setReg64(ctx, 3, g.ldu64(src));
                    setReg(ctx, 4, g.ld32(src + 8u));
                    g.st64(f.at(0x50u), g.ldu64(src));
                    g.st32(f.at(0x58u), g.ld32(src + 8u));
                }
                uint32_t field = g.ld32(fieldSet + 0x70u);
                const uint32_t local = f.at(0x60u), force = f.at(0x70u);
                for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(fieldSet + 0x6Cu)); ++i, field += 0x50u)
                {
                    call(rdram, ctx, runtime, 0x24EBA8u, {local, f.at(0x50u), field + 0x10u});
                    const uint32_t type = g.ld32(field);
                    if (type == 6u)
                        call(rdram, ctx, runtime, 0x1E9E08u,
                             {local, force, field, static_cast<uint32_t>(cvtws(g.ldf(src + 0x24u)))});
                    else if (type == 7u)
                        call(rdram, ctx, runtime, 0x1E9EB8u,
                             {local, force, field, static_cast<uint32_t>(cvtws(g.ldf(src + 0x24u)))});
                    call(rdram, ctx, runtime, 0x24EC28u, {force, force, g.ld32(field + 0xCu)});
                    if (g.ld32(f.at(0x94u)) != 0)
                        call(rdram, ctx, runtime, 0x24EC28u, {force, force, sp});
                    const float m = mul_s(dt, k100);
                    for (uint32_t c = 0; c < 3; ++c)
                        g.stf(src + 0x10u + 4u * c, add_s(g.ldf(src + 0x10u + 4u * c), mul_s(g.ldf(force + 4u * c), m)));
                    setReg(ctx, 3, g.ld32(f.at(0x98u)));
                }
            }
            float drag = sub_s(fbits(0x3F800000u), g.ldf(frame + 0x1Cu));
            if (lt_s(drag, 0.0f))
                drag = 0.0f;
            if (lt_s(fbits(0x3F800000u), drag))
                drag = fbits(0x3F800000u);
            const float d = mul_s(mul_s(neg_s(drag), k), k24);
            const float vx = g.ldf(src + 0x10u), vy = g.ldf(src + 0x14u), vz = g.ldf(src + 0x18u);
            g.stf(src + 0x10u, add_s(vx, mul_s(vx, d)));
            g.stf(src + 0x14u, add_s(vy, mul_s(vy, d)));
            g.stf(src + 0x18u, add_s(vz, mul_s(vz, d)));
            const uint64_t v01 = g.ldu64(src + 0x10u);
            const uint32_t v2 = g.ld32(src + 0x18u);
            g.st64(dst + 0x10u, v01);
            g.st32(dst + 0x18u, v2);
            for (uint32_t c = 0; c < 3; ++c)
            {
                lastF0 = mul_s(g.ldf(src + 0x10u + 4u * c), k);
                lastF1 = add_s(g.ldf(src + 4u * c), lastF0);
                g.stf(dst + 4u * c, lastF1);
            }
            dst = g.ld32(dst + 0x3Cu);
            src = g.ld32(src + 0x3Cu);
        }
        setReg(ctx, 2, 0);
        setReg(ctx, 3, static_cast<uint32_t>(count));
        ctx->f[0] = lastF0;
        ctx->f[1] = lastF1;
    }
    else
        setReg(ctx, 2, static_cast<uint32_t>(count));
    const uint32_t liveCount = g.ld32(f.at(0x90u));
    setReg(ctx, 5, liveCount);
    setReg(ctx, 4, list);
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, g.ldu64(f.at(0xA0u)));
    ctx->f[22] = g.ldf(f.at(0x150u));
    ctx->f[21] = g.ldf(f.at(0x148u));
    ctx->f[20] = g.ldf(f.at(0x140u));
    g.st32(list + 8u, liveCount);
    retVoid(ctx);
}
