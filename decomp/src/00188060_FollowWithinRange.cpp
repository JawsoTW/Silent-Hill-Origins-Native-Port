// 0x188060 FollowWithinRange(obj, out): out = obj->+0x10 + (obj->+0)->+0x30; with a range obj->+0x2C over 0, a
// 0x1D8030 result whose +0x14 is set: the offset from out to GetPart40 (0x13C330)(that) is projected on the axis
// at obj->+0 (dot product, held to -range .. range) and out moves along the axis by it; returns the last word the
// game copied (f0 = the new out.x)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x188060, FollowWithinRange, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t axis = g.ld32(obj);
    const uint32_t base = axis + 0x30;
    const float px = FPU_ADD_S(g.ldf(obj + 0x10), g.ldf(axis + 0x30));
    const float py = FPU_ADD_S(g.ldf(obj + 0x14), g.ldf(base + 4));
    const float pz = FPU_ADD_S(g.ldf(obj + 0x18), g.ldf(base + 8));
    g.stf(out + 0, px);
    g.stf(out + 4, py);
    g.stf(out + 8, pz);
    const float range = g.ldf(obj + 0x2C);
    ctx->f[0] = range;
    if (!setCC(ctx, FPU_C_LT_S(0.0f, range)))
    {
        setReg64(ctx, 2, static_cast<uint64_t>(asBits(px)) | (static_cast<uint64_t>(asBits(py)) << 32));
        retVoid(ctx);
        return;
    }
    setReg(ctx, 4, base);
    const uint32_t found = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t who = g.ld32(found + 0x14);
    if (who == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t part = call(rdram, ctx, runtime, 0x13C330u, {who});
    const uint32_t ax = g.ld32(obj);
    const float tx = g.ldf(part + 0), ty = g.ldf(part + 4), tz = g.ldf(part + 8);
    const float axx = g.ldf(ax + 0), axy = g.ldf(ax + 4), axz = g.ldf(ax + 8);
    const float dx = FPU_SUB_S(tx, g.ldf(out + 0)), dy = FPU_SUB_S(ty, g.ldf(out + 4)), dz = FPU_SUB_S(tz, g.ldf(out + 8));
    const float dot = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, axx), FPU_MUL_S(dy, axy)), FPU_MUL_S(dz, axz));
    const float lim = g.ldf(obj + 0x2C);
    float t = dot;
    if (setCC(ctx, FPU_C_LT_S(lim, dot)))
        t = lim;
    else if (setCC(ctx, FPU_C_LT_S(dot, FPU_NEG_S(lim))))
        t = FPU_NEG_S(lim);
    const float sx = FPU_MUL_S(axx, t), sy = FPU_MUL_S(axy, t), sz = FPU_MUL_S(axz, t);
    const float nx = FPU_ADD_S(g.ldf(out + 0), sx);
    const float oy = g.ldf(out + 4), oz = g.ldf(out + 8);
    g.stf(out + 0, nx);
    g.stf(out + 4, FPU_ADD_S(oy, sy));
    g.stf(out + 8, FPU_ADD_S(oz, sz));
    ctx->f[0] = nx;
    setReg(ctx, 2, asBits(dz)); // the game's last copy of the offset leaves its z in v0
    retVoid(ctx);
}
