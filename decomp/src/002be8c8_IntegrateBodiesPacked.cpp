// 0x2BE8C8 IntegrateBodiesPacked (mats, quats, velocities, {axes, list}, flags, dt f12): IntegrateBodies (0x2BE530) with the velocities packed in
// list order (velocities -> +0 array, 32 bytes per list entry) and the list in the upper half of a3
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2BE8C8, IntegrateBodiesPacked, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x160);
    const uint32_t mats = arg(ctx, 0), quats = arg(ctx, 1), flags = arg(ctx, 4);
    const uint64_t packed = reg64(ctx, 7);
    const uint32_t axes = static_cast<uint32_t>(packed), list = static_cast<uint32_t>(packed >> 32);
    const uint32_t info = frame.at(0x20);
    // the velocity block descriptor (12 bytes) is copied first; its first word is the velocity array
    g.stu64(info, g.ldu64(arg(ctx, 2)));
    g.st32(info + 8, g.ld32(arg(ctx, 2) + 8));
    const float dt = ctx->f[12];
    const uint32_t spin = frame.at(0x50), pos = frame.at(0x60);
    g.stu64(frame.at(0), reg64(ctx, 4));
    g.stu64(frame.at(0x10), reg64(ctx, 5));
    g.stu64(frame.at(0x30), packed);
    g.stu64(frame.at(0x40), reg64(ctx, 8));
    if (g.ld32(list + 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t n = 0;
    do
    {
        const uint32_t i = g.ld32(g.ld32(list) + n * 4);
        const uint32_t vel = g.ld32(info) + n * 32; // by list position, not body index
        const float sx = g.ldf(vel + 0x10), sy = g.ldf(vel + 0x14), sz = g.ldf(vel + 0x18);
        g.stf(spin, sx);
        g.stf(spin + 4, sy);
        g.stf(spin + 8, sz);
        if (g.ld32(flags + i * 4) & 1)
        {
            const uint32_t axis = axes + i * 16;
            const float along = add_s(add_s(mul_s(sx, g.ldf(axis)), mul_s(sy, g.ldf(axis + 4))), mul_s(sz, g.ldf(axis + 8)));
            ctx->f[12] = mul_s(along, dt);
            jal(rdram, ctx, runtime, 0x2BDF78u, {quats + i * 16, axis});
            for (uint32_t c = 0; c < 12; c += 4)
                g.stf(spin + c, sub_s(g.ldf(spin + c), mul_s(g.ldf(axis + c), along)));
        }
        ctx->f[12] = dt;
        const uint32_t quat = quats + i * 16;
        jal(rdram, ctx, runtime, 0x2BE0F8u, {quat, spin});
        const uint32_t mat = mats + i * 64;
        g.stu64(pos, g.ldu64(mat + 0x30));
        g.st32(pos + 8, g.ld32(mat + 0x38));
        const auto q = [&](int k) { return g.ldf(quat + k * 4); };
        const float s = div_s(2.0f, add_s(mul_s(q(3), q(3)), add_s(add_s(mul_s(q(0), q(0)), mul_s(q(1), q(1))), mul_s(q(2), q(2)))));
        const float xs = mul_s(q(0), s), ys = mul_s(q(1), s), zs = mul_s(q(2), s);
        const float wx = mul_s(xs, q(3)), wy = mul_s(ys, q(3)), wz = mul_s(zs, q(3));
        const float xx = mul_s(q(0), xs), yy = mul_s(q(1), ys), zz = mul_s(q(2), zs);
        const float yz = mul_s(q(1), zs), xz = mul_s(q(2), xs), xy = mul_s(q(0), ys);
        g.stf(mat + 0x00, sub_s(1.0f, add_s(yy, zz)));
        g.stf(mat + 0x04, add_s(xy, wz));
        g.stf(mat + 0x08, sub_s(xz, wy));
        g.stf(mat + 0x10, sub_s(xy, wz));
        g.stf(mat + 0x14, sub_s(1.0f, add_s(zz, xx)));
        g.stf(mat + 0x18, add_s(yz, wx));
        g.stf(mat + 0x20, add_s(xz, wy));
        g.stf(mat + 0x24, sub_s(yz, wx));
        g.st32(mat + 0x30, 0);
        g.st32(mat + 0x34, 0);
        g.st32(mat + 0x38, 0);
        g.st32(mat + 0xC, 3);
        g.stf(mat + 0x28, sub_s(1.0f, add_s(xx, yy)));
        // the position: velocity * dt, then plus the old position
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(mat + 0x30 + c, mul_s(g.ldf(vel + c), dt));
        g.stf(mat + 0x30, add_s(g.ldf(mat + 0x30), g.ldf(pos)));
        const float y = g.ldf(mat + 0x34), z = g.ldf(mat + 0x38);
        g.stf(mat + 0x34, add_s(y, g.ldf(pos + 4)));
        g.stf(mat + 0x38, add_s(z, g.ldf(pos + 8)));
        jal(rdram, ctx, runtime, 0x24B650u, {mat});
        ++n;
    } while (n != g.ld32(list + 4));
    ret(ctx, g.ld32(list + 4));
}
