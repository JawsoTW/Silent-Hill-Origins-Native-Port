// 0x14D5F0 SetFacing14D5F0(obj, dir): obj->+0x24 = dir; side = dir x (0, 0, 1) when |dir.y| is over 0.7,
// else dir x (0, 1, 0), except that the game reads 0 for every part of the reference axis (its x), so side is just
// the cross terms against 0; side is normalised (Vec3Normalize (0x24EA20)) on the stack, then the basis rows go to
// obj->+0x30 (side), +0x40 (dir x side), +0x50 (dir) and +0x60 = (0, 0, 0); returns obj + 0x60 (f0 = 0)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x14D5F0, SetFacing14D5F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    g.stu64(obj + 0x24, g.ldu64(dir));
    g.st32(obj + 0x2C, g.ld32(dir + 8));
    const float dy = g.ldf(dir + 4);
    // the two reference axes the game builds; only the word at +0 (0.0) is ever read
    g.st32(frame.at(0), 0);
    g.stf(frame.at(0x14), 1.0f);
    g.st32(frame.at(4), 0);
    g.stf(frame.at(8), 1.0f);
    g.st32(frame.at(0x10), 0);
    g.st32(frame.at(0x18), 0);
    const uint32_t side = frame.at(0x20);
    if (setCC(ctx, FPU_C_LT_S(asFloat(0x3F333333u), FPU_ABS_S(dy))))
    {
        const float dz = g.ldf(dir + 8), r = g.ldf(frame.at(0)), dx = g.ldf(dir + 0);
        const float a = FPU_MUL_S(dz, r), b = FPU_MUL_S(dx, r), c = FPU_MUL_S(dy, r);
        g.stf(side + 4, FPU_SUB_S(a, dx));
        g.stf(side + 0, FPU_SUB_S(dy, a));
        g.stf(side + 8, FPU_SUB_S(b, c));
    }
    else
    {
        const float dz = g.ldf(dir + 8), r = g.ldf(frame.at(0)), dx = g.ldf(dir + 0);
        const float a = FPU_MUL_S(dy, r), b = FPU_MUL_S(dz, r), c = FPU_MUL_S(dx, r);
        g.stf(side + 8, FPU_SUB_S(a, dx));
        g.stf(side + 0, FPU_SUB_S(dz, a));
        g.stf(side + 4, FPU_SUB_S(c, b));
    }
    call(rdram, ctx, runtime, 0x24EA20u, {side, side});
    const float dy2 = g.ldf(dir + 4), dz = g.ldf(dir + 8), sy = g.ldf(side + 4), dx = g.ldf(dir + 0);
    const float sz = g.ldf(side + 8), sx = g.ldf(side + 0);
    const uint32_t up = frame.at(0x30);
    g.stf(up + 0, FPU_SUB_S(FPU_MUL_S(dy2, sz), FPU_MUL_S(dz, sy)));
    g.stf(up + 8, FPU_SUB_S(FPU_MUL_S(dx, sy), FPU_MUL_S(dy2, sx)));
    g.stf(up + 4, FPU_SUB_S(FPU_MUL_S(dz, sx), FPU_MUL_S(dx, sz)));
    for (uint32_t row : {0x50u, 0x40u, 0x30u})
    {
        const uint32_t from = row == 0x50u ? dir : row == 0x40u ? up : side;
        g.stu64(obj + row, g.ldu64(from));
        g.st32(obj + row + 8, g.ld32(from + 8));
    }
    g.st32(obj + 0x64, 0);
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x60, 0);
    ctx->f[0] = 0.0f;
    ret(ctx, obj + 0x60);
}
