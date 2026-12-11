// 0x1158D0 SlideAlongPlane(obj, pos, prev): keeps a sphere moving from prev to pos off the plane obj->+0x1E8
// (normal, distance +0x200): both points are dropped onto the plane; when obj->+0x224 (the most it may push) is over
// 0 and the old point was less than obj->+0x220 in front, the push obj->+0x1DC = the shortfall (at most that) moves
// both out; the move pos - prev, made flat on the plane and unit length (Vec3Normalize (0x24EA20)), is then taken
// sqrt(max(obj->+0x90^2 - height^2, 0.1)) from the dropped old point, and that goes to pos; returns the game's
// leftovers (f0 = the new y)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1158D0, SlideAlongPlane, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), pos = arg(ctx, 1), prev = arg(ctx, 2);
    const Frame frame(ctx, 0x90);
    const uint32_t move = frame.at(0), from = frame.at(0x10), to = frame.at(0x20), dir = frame.at(0x40);
    const float nx = g.ldf(obj + 0x1E8), ny = g.ldf(obj + 0x1EC), nz = g.ldf(obj + 0x1F0), dist = g.ldf(obj + 0x200);
    const float px = g.ldf(pos + 0), py = g.ldf(pos + 4), pz = g.ldf(pos + 8);
    const float qx = g.ldf(prev + 0), qy = g.ldf(prev + 4), qz = g.ldf(prev + 8);
    g.stf(move + 4, FPU_SUB_S(py, qy));
    g.stf(move + 8, FPU_SUB_S(pz, qz));
    g.stf(move + 0, FPU_SUB_S(px, qx));
    g.stu64(from, g.ldu64(prev));
    g.st32(from + 8, g.ld32(prev + 8));
    g.stu64(to, g.ldu64(pos));
    g.st32(to + 8, g.ld32(pos + 8));
    // drop both points onto the plane
    auto height = [&](float x, float y, float z) {
        return FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(nx, x), FPU_MUL_S(ny, y)), FPU_MUL_S(nz, z)), dist);
    };
    auto addTo = [&](uint32_t at, float x, float y, float z) {
        const float ax = FPU_ADD_S(g.ldf(at + 0), x), ay = FPU_ADD_S(g.ldf(at + 4), y), az = FPU_ADD_S(g.ldf(at + 8), z);
        g.stf(at + 0, ax);
        g.stf(at + 4, ay);
        g.stf(at + 8, az);
        return ay;
    };
    {
        const float h = FPU_NEG_S(height(px, py, pz));
        addTo(to, FPU_MUL_S(nx, h), FPU_MUL_S(ny, h), FPU_MUL_S(nz, h));
    }
    float up = FPU_NEG_S(height(qx, qy, qz));
    addTo(from, FPU_MUL_S(nx, up), FPU_MUL_S(ny, up), FPU_MUL_S(nz, up));
    g.stu64(frame.at(0x30), g.ldu64(to));
    g.st32(frame.at(0x38), g.ld32(to + 8));
    const float most = g.ldf(obj + 0x224);
    const float reach = g.ldf(obj + 0x220);
    if (!setCC(ctx, FPU_C_LT_S(0.0f, most)) || !setCC(ctx, FPU_C_LT_S(up, reach)))
        g.stf(obj + 0x1DC, 0.0f);
    else
    {
        const float push = FPU_SUB_S(reach, up);
        g.stf(obj + 0x1DC, push);
        if (setCC(ctx, FPU_C_LT_S(most, push)))
            g.stf(obj + 0x1DC, most);
        const float k = g.ldf(obj + 0x1DC);
        up = FPU_ADD_S(up, k);
        const float ox = FPU_MUL_S(g.ldf(obj + 0x1E8), k), oy = FPU_MUL_S(g.ldf(obj + 0x1EC), k);
        const float oz = FPU_MUL_S(g.ldf(obj + 0x1F0), k);
        addTo(to, ox, oy, oz);
        addTo(from, ox, oy, oz);
    }
    if (setCC(ctx, FPU_C_LT_S(up, 0.0f)))
        up = FPU_NEG_S(up);
    // the move, made flat on the plane
    g.stu64(dir, g.ldu64(move));
    g.st32(dir + 8, g.ld32(move + 8));
    {
        const float ax = g.ldf(obj + 0x1E8), mx = g.ldf(dir + 0), ay = g.ldf(obj + 0x1EC), my = g.ldf(dir + 4);
        const float az = g.ldf(obj + 0x1F0), mz = g.ldf(dir + 8);
        const float along = FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(ax, mx), FPU_MUL_S(ay, my)), FPU_MUL_S(az, mz)));
        g.stf(dir + 8, FPU_ADD_S(mz, FPU_MUL_S(az, along)));
        g.stf(dir + 0, FPU_ADD_S(mx, FPU_MUL_S(ax, along)));
        g.stf(dir + 4, FPU_ADD_S(my, FPU_MUL_S(ay, along)));
    }
    call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
    const float r = g.ldf(obj + 0x90);
    ctx->f[12] = FPU_SUB_S(FPU_MUL_S(r, r), FPU_MUL_S(up, up));
    if (setCC(ctx, FPU_C_LT_S(ctx->f[12], asFloat(0x3DCCCCCDu))))
        ctx->f[12] = asFloat(0x3DCCCCCDu);
    ctx->f[0] = FPU_SQRT_S(ctx->f[12]);
    if (!setCC(ctx, FPU_C_EQ_S(ctx->f[0], ctx->f[0])))
        call(rdram, ctx, runtime, 0x26D4B8u);
    const float s = ctx->f[0];
    const float sx = FPU_MUL_S(g.ldf(dir + 0), s), sy = FPU_MUL_S(g.ldf(dir + 4), s), sz = FPU_MUL_S(g.ldf(dir + 8), s);
    ctx->f[0] = addTo(from, sx, sy, sz);
    setReg64(ctx, 2, g.ldu64(from));
    g.stu64(pos, g.ldu64(from));
    g.st32(pos + 8, g.ld32(from + 8));
    retVoid(ctx);
}
