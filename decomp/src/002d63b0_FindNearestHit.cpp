// 0x2D63B0 FindNearestHit (obj, from, to, best): casts the segment from-to (copied to the stack) against each shape of obj's list (+0x40,
// count 0x2D69A0, shape 0x2D69A8(list, i)) with 0x2A9550(shape, 0, &from, &to, &hit); a hit nearer than best's (+0x1C)
// replaces best (32 bytes); best->+0 = obj at the end; returns whether any hit replaced it
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2D63B0, FindNearestHit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64), from = arg(ctx, 1), to = arg(ctx, 2), best = arg(ctx, 3);
    const uint32_t list = g.ld32(obj + 0x40);
    const uint32_t a = frame.at(0), b = frame.at(0x10), hit = frame.at(0x20);
    uint32_t found = 0;
    for (uint32_t i = 0;;)
    {
        setReg(ctx, 4, list);
        jal(rdram, ctx, runtime, 0x2D69A0u);
        if (!(i < static_cast<uint64_t>(reg64(ctx, 2))))
            break;
        const uint64_t fxy = g.ldu64(from);
        const uint32_t fz = g.ld32(from + 8);
        g.stu64(a, fxy);
        g.st32(a + 8, fz);
        const uint64_t txy = g.ldu64(to);
        const uint32_t tz = g.ld32(to + 8);
        g.stu64(b, txy);
        g.st32(b + 8, tz);
        setReg(ctx, 4, list);
        setReg(ctx, 5, i);
        setReg64(ctx, 6, txy);
        setReg(ctx, 7, tz);
        jal(rdram, ctx, runtime, 0x2D69A8u);
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg(ctx, 5, 0);
        setReg(ctx, 6, a);
        setReg(ctx, 7, b);
        setReg(ctx, 8, hit);
        jal(rdram, ctx, runtime, 0x2A9550u);
        const float t = g.ldf(hit + 0x1C);
        if (reg64(ctx, 2) != 0)
        {
            ctx->f[0] = g.ldf(best + 0x1C);
            if (lt_s(t, ctx->f[0]))
            {
                const uint64_t h0 = g.ldu64(hit), h1 = g.ldu64(hit + 8), h2 = g.ldu64(hit + 0x10), h3 = g.ldu64(hit + 0x18);
                g.stu64(best, h0);
                g.stu64(best + 8, h1);
                g.stu64(best + 0x10, h2);
                g.stu64(best + 0x18, h3);
                setReg64(ctx, 5, h1);
                setReg64(ctx, 6, h2);
                setReg64(ctx, 7, h3);
                found = 1;
            }
        }
        i++;
    }
    g.st32(best, obj);
    ret(ctx, found);
}
