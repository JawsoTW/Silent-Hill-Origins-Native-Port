// 0x2A9380 MeasureShape (obj, box, centre): asks obj's class (method +0xC of the table at +0x5C: (obj, box, local centre)) for its box
// and extent (f0). Unless the class flags (+0x40) have bit 2, the box's rotation quaternion (+0xC) is turned by obj's own
// (0x293348 (q, obj) from its matrix) and the local centre is moved by obj's matrix (rows at +0, translation +0x30) into
// centre. Returns the extent
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A9380, MeasureShape, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t sp = frame.at(0);
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64), box = arg(ctx, 1), centre = arg(ctx, 2);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    setReg(ctx, 6, sp + 0x20);
    jal(rdram, ctx, runtime, g.ld32(g.ld32(obj + 0x5C) + 0xC));
    const float extent = ctx->f[0];
    const uint32_t keep = g.ld32(g.ld32(obj + 0x5C) + 0x40) & 2;
    setReg(ctx, 2, keep); // v0 is left as what the game's code last put there
    if (keep == 0)
    {
        setReg(ctx, 4, sp);
        setReg64(ctx, 5, obj64);
        jal(rdram, ctx, runtime, 0x293348u); // obj's rotation as a quaternion at sp
        const float qx = ld(sp), qy = ld(sp + 4), qz = ld(sp + 8), qw = ld(sp + 0xC);
        const float bx = ld(box + 0xC), by = ld(box + 0x10), bz = ld(box + 0x14), bw = ld(box + 0x18);
        // q * b
        const float w = sub_s(mul_s(qw, bw), add_s(add_s(mul_s(qx, bx), mul_s(qy, by)), mul_s(qz, bz)));
        const float x = add_s(add_s(sub_s(mul_s(qy, bz), mul_s(qz, by)), mul_s(bx, qw)), mul_s(qx, bw));
        const float z = add_s(add_s(sub_s(mul_s(qx, by), mul_s(qy, bx)), mul_s(bz, qw)), mul_s(qz, bw));
        const float y = add_s(add_s(sub_s(mul_s(qz, bx), mul_s(qx, bz)), mul_s(by, qw)), mul_s(qy, bw));
        st(box + 0xC, x);
        st(box + 0x10, y);
        st(box + 0x14, z);
        st(box + 0x18, w);
        setReg64(ctx, 2, g.ldu64(box + 0xC)); // (the game copies the new quaternion through v0 / v1)
        const float cx = ld(sp + 0x20), cy = ld(sp + 0x24), cz = ld(sp + 0x28);
        const auto col = [&](uint32_t c) {
            return add_s(add_s(mul_s(cx, ld(obj + c)), mul_s(cy, ld(obj + 0x10 + c))), mul_s(cz, ld(obj + 0x20 + c)));
        };
        const float px = col(0), py = col(4), pz = col(8);
        st(centre, add_s(px, ld(obj + 0x30)));
        st(centre + 4, add_s(py, ld(obj + 0x34)));
        st(centre + 8, add_s(pz, ld(obj + 0x38)));
    }
    ctx->f[0] = extent;
    retVoid(ctx);
}
