// 0x2BD540 CountJointRows (joint): counts the solver rows joint needs. Its description (joint+0x4C) holds the locked-axis flags (+0x3C)
// and the active-limit flags (+0x8C); with none active it returns 0. Otherwise both bodies' frames are fetched (0x2BA138
// on joint+0x50 / +0x58) and their relative quaternion (0x2BA520) turned into a matrix on the stack. Each free linear
// axis with an active limit adds a row when the limit pair +0x90/+0x94 is open (the game checks that same pair for all
// three axes); angular: with no axis locked and a cone limit (bits 0x7000000) +0xA8/+0xAC open adds 3 and stops, else a
// free twist axis with +0x9C/+0xA0 open adds 1, and each free swing axis adds 1 when the matrix's x-x term passes
// its threshold (gp-0x7E08 / gp-0x7E04) and +0xA8/+0xAC is open
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2BD540, CountJointRows, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1C0);
    const uint32_t joint = arg(ctx, 0);
    const uint32_t first = g.ld32(joint + 0x4C);
    if (g.ld32(first + 0x8C) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t sp = frame.at(0);
    // the two bodies' frames: rotations at +0xC0/+0xD0, positions in the matrices at +0x00/+0x40 (+0x30)
    jal(rdram, ctx, runtime, 0x2BA138u, {joint + 0x50, first + 4, sp + 0xC0, sp + 0x160, sp});
    jal(rdram, ctx, runtime, 0x2BA138u, {joint + 0x58, g.ld32(joint + 0x4C) + 0x20, sp + 0xD0, sp + 0x164, sp + 0x40});
    for (int i = 0; i < 3; ++i) // the offset between the anchors (not used further)
        g.stf(sp + 0x120 + i * 4, sub_s(g.ldf(sp + 0x30 + i * 4), g.ldf(sp + 0x70 + i * 4)));
    jal(rdram, ctx, runtime, 0x2BA520u, {sp + 0xC0, sp + 0xD0, sp + 0xE0, sp + 0xF0});
    // the relative quaternion as a rotation matrix (rows at +0x80, +0x90, +0xA0; +0x8C = 3, +0xB0 = 0)
    const float x = g.ldf(sp + 0xE0), y = g.ldf(sp + 0xE4), z = g.ldf(sp + 0xE8), w = g.ldf(sp + 0xEC);
    const float xx = mul_s(x, x), yy = mul_s(y, y), zz = mul_s(z, z);
    const float wz = mul_s(w, z), yz = mul_s(y, z), wx = mul_s(w, x), zx = mul_s(z, x), wy = mul_s(w, y), xy = mul_s(x, y);
    g.stf(sp + 0x130, xx); g.stf(sp + 0x134, yy); g.stf(sp + 0x138, zz);
    g.stf(sp + 0x140, yz); g.stf(sp + 0x144, zx); g.stf(sp + 0x148, xy);
    g.stf(sp + 0x150, wx); g.stf(sp + 0x154, wy); g.stf(sp + 0x158, wz);
    const auto twice = [](float v) { return add_s(v, v); };
    const float m00 = sub_s(1.0f, twice(add_s(yy, zz)));
    const float m02 = twice(sub_s(zx, wy));
    g.stf(sp + 0x80, m00);
    g.stf(sp + 0x84, twice(add_s(xy, wz)));
    g.stf(sp + 0x88, m02);
    g.st32(sp + 0x8C, 3);
    g.stf(sp + 0x90, twice(sub_s(xy, wz)));
    g.stf(sp + 0x94, sub_s(1.0f, twice(add_s(xx, zz))));
    g.stf(sp + 0x98, twice(add_s(yz, wx)));
    g.stf(sp + 0xA0, twice(add_s(zx, wy)));
    g.stf(sp + 0xA4, twice(sub_s(yz, wx)));
    g.stf(sp + 0xA8, sub_s(1.0f, twice(add_s(xx, yy))));
    g.st32(sp + 0xB0, 0);
    g.st32(sp + 0xB4, 0);
    g.st32(sp + 0xB8, 0);
    const uint32_t desc = g.ld32(joint + 0x4C);
    float f0 = m02; // f0 is left holding the last value the game computed
    const auto open = [&](uint32_t a, uint32_t b) { f0 = add_s(g.ldf(desc + a), g.ldf(desc + b)); return lt_s(0.0f, f0); };
    const auto done = [&](uint32_t rows) { ctx->f[0] = f0; ret(ctx, rows); };
    const uint32_t locked = g.ld32(desc + 0x3C);
    uint32_t rows = 0;
    for (uint32_t bit = 8; bit <= 0x20; bit <<= 1) // the linear axes; active bits are bit and bit << 8
        if (!(locked & bit) && (g.ld32(desc + 0x8C) & (bit << 8 | bit)) && open(0x90, 0x94))
            ++rows;
    const uint32_t active = g.ld32(desc + 0x8C);
    if (!(active & 0x707))
    {
        done(rows);
        return;
    }
    if (!(locked & 7) && (active & 0x7000000))
    {
        if (open(0xA8, 0xAC))
            rows += 3;
        done(rows);
        return;
    }
    if (!(locked & 1) && (g.ld32(desc + 0x8C) & 0x101) && open(0x9C, 0xA0))
        ++rows;
    const uint32_t lockedNow = g.ld32(desc + 0x3C);
    f0 = m00;
    if (!(g.ld32(desc + 0x8C) & 0x606))
    {
        done(rows);
        return;
    }
    f0 = add_s(m00, 1.0f);
    const float swing = twice(f0);
    if (!(lockedNow & 2))
    {
        f0 = g.ldf(0x6BB070u - 0x7E08u);
        if (lt_s(f0, swing) && open(0xA8, 0xAC))
            ++rows;
    }
    if (!(lockedNow & 4))
    {
        f0 = g.ldf(0x6BB070u - 0x7E04u);
        if (lt_s(f0, swing) && open(0xA8, 0xAC))
            ++rows;
    }
    done(rows);
}
