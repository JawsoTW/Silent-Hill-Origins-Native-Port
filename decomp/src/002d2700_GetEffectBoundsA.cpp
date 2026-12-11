// 0x2D2700 GetEffectBoundsA (fx, &box, &centre): with e = fx->+0x40, a negative radius e->+0x84 is first worked out with
// 0x2D5A30(e->+0xC, e->+0x10, e + 0x94, e + 0x88, t0 = 0); then box = the 28 bytes at e + 0x94,
// centre = the 12 at e + 0x88; returns the radius
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2D2700, GetEffectBoundsA, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 1), centre = arg(ctx, 2);
    const uint32_t e = g.ld32(arg(ctx, 0) + 0x40);
    if (lt_s(g.ldf(e + 0x84), 0.0f))
    {
        setReg(ctx, 8, 0);
        jal(rdram, ctx, runtime, 0x2D5A30u, {g.ld32(e + 0xC), g.ld32(e + 0x10), e + 0x94, e + 0x88});
        g.stf(e + 0x84, ctx->f[0]);
    }
    const uint64_t b0 = g.ldu64(e + 0x94), b1 = g.ldu64(e + 0x9C), b2 = g.ldu64(e + 0xA4);
    const uint32_t b3 = g.ld32(e + 0xAC);
    g.stu64(box, b0);
    g.stu64(box + 8, b1);
    g.stu64(box + 0x10, b2);
    g.st32(box + 0x18, b3);
    const uint64_t c0 = g.ldu64(e + 0x88);
    const uint32_t c1 = g.ld32(e + 0x90);
    g.stu64(centre, c0);
    g.st32(centre + 8, c1);
    ctx->f[0] = g.ldf(e + 0x84);
    setReg64(ctx, 2, c0);
    retVoid(ctx);
}
