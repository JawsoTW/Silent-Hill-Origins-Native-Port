// 0x2ADD58 SetJointInertia (joint, src): unless a component of src's diagonal (+0, +4, +8) is 0 (returns 0): builds the 3x3 matrix of src's
// rotation (+0xC, 16 bytes; 0x2B3020 (out, values)) and the one of the inverse square roots of the diagonal and its rotation,
// and copies their rows (12 bytes at +0 / +0x10 / +0x20) into entry joint +4 (48 bytes each) of the joint owner's tables at
// +0x20 and +0x28 ([joint +0] +0x10). Returns joint
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2ADD58, SetJointInertia, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = frame.at(0);
    const uint64_t joint64 = reg64(ctx, 4);
    const uint32_t joint = static_cast<uint32_t>(joint64), src = arg(ctx, 1);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    if (eq_s(ld(src), 0.0f) || eq_s(ld(src + 4), 0.0f) || eq_s(ld(src + 8), 0.0f))
    {
        ctx->f[0] = 0.0f;
        ret(ctx, 0);
        return;
    }
    const float one = 1.0f;
    for (uint32_t i = 0; i < 12; i += 4)
        st(sp + 0x60 + i, rsqrt_s(one, ld(src + i)));
    g.stu64(sp + 0x6C, g.ldu64(src + 0xC));
    g.stu64(sp + 0x74, g.ldu64(src + 0x14));
    jal(rdram, ctx, runtime, 0x2B3020u, {sp, src});
    jal(rdram, ctx, runtime, 0x2B3020u, {sp + 0x30, sp + 0x60});
    const auto row = [&](uint32_t table, uint32_t at, uint32_t from) {
        const uint32_t to = g.ld32(g.ld32(g.ld32(joint) + 0x10) + table) + g.ld32(joint + 4) * 0x30 + at;
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    for (uint32_t r = 0; r < 3; ++r)
        row(0x20, r * 0x10, sp + r * 0xC);
    for (uint32_t r = 0; r < 3; ++r)
        row(0x28, r * 0x10, sp + 0x30 + r * 0xC);
    setReg64(ctx, 2, joint64);
    retVoid(ctx);
}
