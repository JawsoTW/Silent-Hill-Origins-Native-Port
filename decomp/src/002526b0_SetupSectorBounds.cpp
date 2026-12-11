// 0x2526B0 SetupSectorBounds(sector): with the plugin data at sector + (word 0x735620), whose box is the max at +0x1C
// and the min at +0x28: the centre ((max + min) * 0.5) goes to +0x50..+0x58, and for each axis of the size (max - min,
// divided by the largest of the three; x and y compared first, then z) that is not 0 the shift -(int)(log(1 / size) /
// log(2.0)) goes to +0x5C / +0x60 / +0x64 (1F8150 the log, 26C708 to double, 1F7970 the divide, 1F7E60 back to float,
// cvt.w.s truncating). The box is copied to the frame first and the sizes kept there, as the game does.
// Returns sector. 0x90-byte frame: the sizes +0 / +0x10, the box +0x20, ra +0x40, s2..s0 +0x50..+0x70, f20 +0x80.
// Reached only through a pointer.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2526B0, SetupSectorBounds, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t sector = reg64(ctx, 4);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[3] = {0x70u, 0x60u, 0x50u};
    for (int i = 0; i < 3; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x40u, reg64(ctx, 31));
    g.stf(sp + 0x80u, ctx->f[20]);
    const uint32_t d = static_cast<uint32_t>(sector) + g.ld32(0x735620u);
    setReg64(ctx, 18, sector);
    setReg(ctx, 17, d);
    uint8_t box[24];
    for (uint32_t i = 0; i < 24u; ++i)
        box[i] = g.ld8(d + 0x1Cu + i);
    for (uint32_t i = 0; i < 24u; ++i)
        g.st8(sp + 0x20u + i, box[i]);
    uint64_t a0;
    std::memcpy(&a0, box + 16, 8);
    setReg64(ctx, 4, a0); // a0 keeps the last doubleword of the copy
    const float maxX = g.ldf(sp + 0x20u), minX = g.ldf(sp + 0x2Cu), maxY = g.ldf(sp + 0x24u), minY = g.ldf(sp + 0x30u);
    const float maxZ = g.ldf(sp + 0x28u), minZ = g.ldf(sp + 0x34u);
    g.stf(d + 0x50u, mul_s(add_s(maxX, minX), 0.5f));
    g.stf(d + 0x54u, mul_s(add_s(maxY, minY), 0.5f));
    g.stf(d + 0x58u, mul_s(add_s(maxZ, minZ), 0.5f));
    const float sx = sub_s(maxX, minX), sy = sub_s(maxY, minY), sz = sub_s(maxZ, minZ);
    for (uint32_t base : {0u, 0x10u})
    {
        g.stf(sp + base, sx);
        g.stf(sp + base + 4u, sy);
        g.stf(sp + base + 8u, sz);
    }
    const float xy = lt_s(sy, sx) ? sx : sy;
    const float largest = lt_s(xy, sz) ? sz : xy;
    ctx->f[20] = 0.0f;
    g.stf(sp + 0x10u, div_s(sx, largest));
    g.stf(sp + 0x18u, div_s(sz, largest));
    g.stf(sp + 0x14u, div_s(sy, largest));
    for (uint32_t k = 0; k < 3u; ++k)
    {
        const float v = g.ldf(sp + 0x10u + k * 4u);
        if (eq_s(v, 0.0f))
        {
            ctx->f[0] = v;
            continue;
        }
        ctx->f[12] = div_s(1.0f, v);
        call(rdram, ctx, runtime, 0x1F8150u);
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x26C708u);
        const uint64_t logV = reg64(ctx, 2);
        setReg64(ctx, 16, logV);
        setReg64(ctx, 4, 0x4000000000000000ull); // 2.0
        call(rdram, ctx, runtime, 0x26C708u);
        setReg64(ctx, 4, logV);
        setReg64(ctx, 5, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1F7970u);
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1F7E60u);
        g.st32(d + 0x5Cu + k * 4u, 0u - static_cast<uint32_t>(cvtws(ctx->f[0])));
    }
    setReg64(ctx, 2, sector);
    for (int i = 0; i < 3; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x40u));
    ctx->f[20] = g.ldf(sp + 0x80u);
    retVoid(ctx);
}
