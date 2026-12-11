// 0x2601F0 LightAtomic2601F0(data) (RenderWare's per-atomic lighting setup): for the atomic at data +8 whose geometry
// (atomic +0x18) has the light flag (+8 bit 0x20): the engine's light pass counter (0x730FD2) goes up; the atomic's
// frame matrix (0x226528 RwFrameGetLTM) is copied to sp + 0x10 (0x24B9F0) and its inverse scale (1 / length of the
// matrix's first row, 1 when the matrix flags +0xC say orthonormal (3)) put at sp + 0x50 / 0x54; the world's
// directional lights are applied through 0x25C0F0 with the callback 0x25FCC0 (data block sp, sp + 0 = the world's
// ambient colour); then, for each world sector the atomic is in (list at atomic +0x64, each entry's sector +8 with its
// light list at +0x40), each local light not done this pass (+0x3C), whose type mask (+2) matches the atomic's
// (+0x62), is marked done and applied (0x25FD40) when the atomic's bounding sphere (0x254CF0) reaches it (distance
// under sphere radius + light radius +0x14). The light-to-sphere vector is left at sp + 0x60.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x2601F0, LightAtomic2601F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x100);
    static const uint32_t kAt[8] = {0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));
    auto finish = [&]()
    {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t sp = frame.at(0);
    float *f = ctx->f;

    const uint32_t atomic = g.ld32(reg(ctx, 4) + 8u);
    const uint32_t geometry = g.ld32(atomic + 0x18u);
    if ((g.ld32(geometry + 8u) & 0x20u) == 0)
    {
        setReg(ctx, 2, 0);
        return finish();
    }
    const uint32_t engine = 0x730FC8u;
    g.st16(engine + 0xAu, static_cast<uint16_t>(g.ld16(engine + 0xAu) + 1u));
    const uint32_t ltm = call(rdram, ctx, runtime, 0x226528u, {g.ld32(atomic + 4u)});
    setReg64(ctx, 16, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x24B9F0u, {sp + 0x10u, ltm});
    setReg64(ctx, 5, reg64(ctx, 16));
    f[0] = g.ldf(sp + 0x30u);
    if ((g.ld32(ltm + 0xCu) & 3u) == 3u) // orthonormal: scale 1
    {
        f[0] = 1.0f;
        g.stf(sp + 0x54u, f[0]);
        g.stf(sp + 0x50u, f[0]);
    }
    else
    {
        f[2] = g.ldf(sp + 0x34u);
        f[0] = mul_s(f[0], f[0]);
        f[1] = g.ldf(sp + 0x38u);
        f[2] = mul_s(f[2], f[2]);
        f[1] = mul_s(f[1], f[1]);
        f[0] = add_s(f[0], f[2]);
        f[0] = add_s(f[0], f[1]);
        f[2] = sqrt_s(f[0]);
        f[1] = 0.0f;
        const bool positive = setCC(ctx, lt_s(f[1], f[2]));
        g.stf(sp + 0x50u, f[2]);
        if (positive)
        {
            f[0] = div_s(1.0f, f[2]);
            g.stf(sp + 0x54u, f[0]);
        }
        else
            g.stf(sp + 0x54u, f[2]);
    }

    const uint32_t world = g.ld32(geometry + 0x54u);
    g.st32(sp, g.ld32(g.ld32(world + 0xCu) + world + 0x18u) + 0xCu);
    setReg(ctx, 3, g.ld32(world + 0xCu) + world);
    const uint32_t sectors = atomic + 0x64u; // the list head (and its end)
    setReg(ctx, 21, sectors);
    call(rdram, ctx, runtime, 0x25C0F0u, {0x25FCC0u, sp, world});
    setReg(ctx, 23, 0x730000u);
    for (uint32_t link = g.ld32(sectors); link != sectors; link = g.ld32(link))
    {
        setReg(ctx, 18, link);
        const uint32_t sector = g.ld32(link + 8u);
        setReg(ctx, 2, sector);
        const uint32_t lights = sector + 0x40u;
        setReg(ctx, 20, lights);
        for (uint32_t l = g.ld32(lights); l != lights; l = g.ld32(l))
        {
            setReg(ctx, 17, l);
            setReg(ctx, 22, engine);
            const uint32_t light = g.ld32(l + 8u);
            if (light == 0)
                continue;
            const uint32_t pass = g.ld16(engine + 0xAu);
            setReg(ctx, 5, pass);
            setReg(ctx, 2, g.ld16(light + 0x3Cu));
            if (g.ld16(light + 0x3Cu) == pass)
                continue;
            setReg(ctx, 2, g.ld8(atomic + 0x62u));
            if ((g.ld8(light + 2u) & g.ld8(atomic + 0x62u)) == 0)
                continue;
            g.st16(light + 0x3Cu, static_cast<uint16_t>(pass));
            const uint32_t pos = call(rdram, ctx, runtime, 0x226528u, {g.ld32(g.ld32(l + 8u) + 4u)}) + 0x30u;
            setReg64(ctx, 16, reg64(ctx, 2));
            const uint32_t sphere = call(rdram, ctx, runtime, 0x254CF0u, {atomic});
            setReg(ctx, 3, pos);
            f[4] = sub_s(g.ldf(sphere), g.ldf(pos));
            g.stf(sp + 0x60u, f[4]);
            f[0] = g.ldf(pos + 4u);
            f[2] = sub_s(g.ldf(sphere + 4u), f[0]);
            g.stf(sp + 0x64u, f[2]);
            f[1] = g.ldf(pos + 8u);
            f[0] = sub_s(g.ldf(sphere + 8u), f[1]);
            g.stf(sp + 0x68u, f[0]);
            f[4] = mul_s(f[4], f[4]);
            const uint32_t lightNow = g.ld32(l + 8u);
            f[2] = mul_s(f[2], f[2]);
            f[1] = g.ldf(sphere + 0xCu);
            f[0] = mul_s(f[0], f[0]);
            f[3] = g.ldf(lightNow + 0x14u);
            f[4] = add_s(f[4], f[2]);
            f[1] = add_s(f[1], f[3]);
            f[4] = add_s(f[4], f[0]);
            f[1] = mul_s(f[1], f[1]);
            if (setCC(ctx, lt_s(f[4], f[1])))
                call(rdram, ctx, runtime, 0x25FD40u, {lightNow, sp});
            else
                setReg(ctx, 4, lightNow);
        }
    }
    finish();
}
