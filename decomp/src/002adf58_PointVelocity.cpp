// 0x2ADF58 PointVelocity (body, point, out): velocity of a point on a rigid body: part = body->+4, model = body->+0->+0x10;
// c = point - center (model->+0 + part*64 + 0x30, kept in the stack frame), state = model->+8 + part*32 holding
// linear velocity v (+0) and spin w (+0x10). out = v + w x c (out stored field by field). Returns out, f0 = out.z
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2ADF58, PointVelocity, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t body = arg(ctx, 0), point = arg(ctx, 1), out = arg(ctx, 2);
    const uint32_t model = g.ld32(g.ld32(body) + 0x10);
    const uint32_t part = g.ld32(body + 4);
    const uint32_t center = (part << 6) + g.ld32(model) + 0x30;
    const Frame frame(ctx, 0x20);
    const float cx = sub_s(g.ldf(point), g.ldf(center));
    g.stf(frame.at(0x10), cx);
    const float cy = sub_s(g.ldf(point + 4), g.ldf(center + 4));
    g.stf(frame.at(0x14), cy);
    const float cz = sub_s(g.ldf(point + 8), g.ldf(center + 8));
    g.stf(frame.at(0x18), cz);
    const uint32_t state = (part << 5) + g.ld32(model + 8);
    const uint32_t spin = state + 0x10;
    const float rx = sub_s(mul_s(g.ldf(spin + 4), cz), mul_s(g.ldf(spin + 8), cy));
    g.stf(frame.at(0x0), rx);
    const float ry = sub_s(mul_s(g.ldf(spin + 8), cx), mul_s(g.ldf(spin), cz));
    g.stf(frame.at(0x4), ry);
    const float rz = sub_s(mul_s(g.ldf(spin), cy), mul_s(g.ldf(spin + 4), cx));
    g.stf(frame.at(0x8), rz);
    g.stf(out, add_s(g.ldf(state), rx));
    g.stf(out + 4, add_s(g.ldf(state + 4), ry));
    ctx->f[0] = add_s(g.ldf(state + 8), rz);
    g.stf(out + 8, ctx->f[0]);
    ret(ctx, out);
}
