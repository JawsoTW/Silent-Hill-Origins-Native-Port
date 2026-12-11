// 0x2AD9C8 InitBodyRecord (rec, owner, desc, matrix): sets up body rec (+4 its index in the owner's solver, owner +0x10): from desc (or
// defaults: flags 0, mass and inertia 1.0, damping from 0x4080FC, zero vectors) it fills the flags table (+0x18), mass
// (0x2AE0E0), inertia (0x2AE1B8, or a full one by 0x2ADD58 when desc+0x48 bit 1), dampings (+0x14/+0x18), the axis (+0x50)
// and rec+8; the solver matrix (+0) and quaternion (+0x10) come from matrix (0x293348) or are reset to identity; then
// 0x24BCD0 places it, rec+0x1C = 0x408100's value / the mass entry (+0x20 table +0xC) and both velocity tables (+0x30, +8)
// are zeroed. Returns rec
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AD9C8, InitBodyRecord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t rec = arg(ctx, 0), owner = arg(ctx, 1), desc = arg(ctx, 2), matrix = arg(ctx, 3);
    const uint32_t zero = frame.at(0);
    g.stf(zero, 0.0f);
    g.st32(rec, owner);
    g.stf(zero + 8, 0.0f);
    g.stf(zero + 4, 0.0f);
    const auto solver = [&]() { return g.ld32(g.ld32(rec) + 0x10); };
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t a = g.ldu64(from);
        const uint32_t b = g.ld32(from + 8);
        g.stu64(to, a);
        g.st32(to + 8, b);
    };
    if (desc != 0)
    {
        const uint32_t flagsTable = g.ld32(g.ld32(owner + 0x10) + 0x18);
        g.st32(flagsTable + g.ld32(rec + 4) * 4, g.ld32(desc + 0x48));
        ctx->f[12] = g.ldf(desc + 0x10);
        jal(rdram, ctx, runtime, 0x2AE0E0u, {rec, flagsTable});
        if (g.ld32(desc + 0x48) & 2)
            jal(rdram, ctx, runtime, 0x2ADD58u, {rec, desc + 0x14});
        else
        {
            ctx->f[12] = g.ldf(desc + 0x30);
            jal(rdram, ctx, runtime, 0x2AE1B8u, {rec});
        }
        const float damping = g.ldf(desc + 0x34);
        const uint32_t ownerNow = g.ld32(rec);
        g.stf(rec + 0x14, damping);
        const uint32_t s = g.ld32(ownerNow + 0x10);
        const uint32_t axisAt = g.ld32(s + 0x50) + g.ld32(rec + 4) * 16;
        g.stf(rec + 0x18, g.ldf(desc + 0x38));
        copy12(axisAt, desc + 0x3C);
        copy12(rec + 8, desc + 4);
    }
    else
    {
        const uint32_t flagsTable = g.ld32(g.ld32(owner + 0x10) + 0x18);
        g.st32(flagsTable + g.ld32(rec + 4) * 4, 0);
        ctx->f[12] = 1.0f;
        jal(rdram, ctx, runtime, 0x2AE0E0u, {rec, flagsTable});
        ctx->f[12] = 1.0f;
        jal(rdram, ctx, runtime, 0x2AE1B8u, {rec});
        const uint32_t s = solver(), index = g.ld32(rec + 4);
        const float damping = g.ldf((0x6BB070u - 0x7F04u));
        const uint32_t axisAt = g.ld32(s + 0x50) + index * 16;
        g.stf(rec + 0x18, damping);
        g.stf(rec + 0x14, damping);
        copy12(axisAt, zero);
        copy12(rec + 8, zero);
    }
    if (matrix != 0)
    {
        const uint32_t m = g.ld32(solver()) + g.ld32(rec + 4) * 64;
        for (uint32_t o = 0; o < 0x40; o += 0x10)
        {
            const uint64_t lo = g.ldu64((matrix + o) & ~15u), hi = g.ldu64(((matrix + o) & ~15u) + 8);
            g.stu64((m + o) & ~15u, lo);
            g.stu64(((m + o) & ~15u) + 8, hi);
        }
        const uint32_t s = solver(), index = g.ld32(rec + 4);
        jal(rdram, ctx, runtime, 0x293348u, {g.ld32(s + 0x10) + index * 16, g.ld32(s) + index * 64, s, index * 64});
    }
    else
    {
        const uint32_t s = solver();
        const uint32_t m = g.ld32(s) + g.ld32(rec + 4) * 64;
        const uint32_t flags = g.ld32(m + 0xC) | 0x20003;
        g.stf(m + 0x28, 1.0f);
        g.stf(m + 0x14, 1.0f);
        g.st32(m + 0xC, flags);
        g.stf(m + 0, 1.0f);
        for (uint32_t at : {0x10u, 8u, 4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
            g.stf(m + at, 0.0f);
        const uint32_t q = g.ld32(s + 0x10) + g.ld32(rec + 4) * 16;
        g.stf(q + 0xC, 1.0f);
        g.stf(q + 8, 0.0f);
        g.stf(q + 0, 0.0f);
        g.stf(q + 4, 0.0f);
    }
    jal(rdram, ctx, runtime, 0x24BCD0u, {g.ld32(solver()) + g.ld32(rec + 4) * 64, rec + 8, 1});
    const uint32_t index = g.ld32(rec + 4), s = solver();
    const uint32_t massTable = g.ld32(s + 0x20), velTable = g.ld32(s + 0x30);
    ctx->f[0] = g.ldf(massTable + index * 0x30 + 0xC);
    g.stf(rec + 0x1C, div_s(g.ldf((0x6BB070u - 0x7F00u)), ctx->f[0]));
    copy12(velTable + index * 32, zero);
    const auto at = [&](uint32_t table, uint32_t extra) { return g.ld32(g.ld32(g.ld32(rec) + 0x10) + table) + g.ld32(rec + 4) * 32 + extra; };
    copy12(at(0x30, 0x10), zero);
    copy12(at(8, 0), zero);
    copy12(at(8, 0x10), zero);
    ret(ctx, rec);
}
