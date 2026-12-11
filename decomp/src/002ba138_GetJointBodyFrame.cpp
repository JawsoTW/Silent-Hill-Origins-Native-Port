// 0x2BA138 GetJointBodyFrame (ref, local, outQuat, outFrame, outMatrix): finds the body a joint end refers to (ref: world at +0, u16 slot at
// +4, 0xFFFF = none; the world's slot table +0x10 holds 12-byte entries, body at +4 and static frame at +8). For a body
// the frame is its solver matrix (table at solver+0, 64 bytes each) and its rotation the solver quaternion (solver+0x10)
// with its centre offset (+8); otherwise the static frame (or the world itself unless its type +0x5C has flag 2 at
// +0x40) is turned into a quaternion by 0x293348 with no offset. *outFrame = frame + 0x30; outQuat = rotation * the
// local quaternion (local +0); outMatrix = that rotation as a 3x4 matrix whose origin is the local point (local +0x10)
// less the offset, taken into the frame. Returns the body (0 for none)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2BA138, GetJointBodyFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0);
    const uint32_t ref = arg(ctx, 0), local = arg(ctx, 1), outQuat = arg(ctx, 2), outFrame = arg(ctx, 3), out = arg(ctx, 4);
    const uint32_t offset = frame.at(0), rot = frame.at(0x20);
    const auto slotEntry = [&](uint32_t slot) { return g.ld32(g.ld32(ref) + 0x10) + slot * 12; };
    const uint32_t slot = g.ld16(ref + 4);
    const uint32_t body = slot != 0xFFFF ? g.ld32(slotEntry(slot) + 4) : 0;
    uint32_t basis;
    if (body != 0)
    {
        const uint32_t index = g.ld32(body + 4);
        basis = g.ld32(g.ld32(g.ld32(body) + 0x10)) + index * 64;
        g.stu64(offset, g.ldu64(body + 8));
        g.st32(offset + 8, g.ld32(body + 0x10));
        const uint32_t q = g.ld32(g.ld32(g.ld32(body) + 0x10) + 0x10) + index * 16;
        const uint64_t q0 = g.ldu64(q), q1 = g.ldu64(q + 8);
        g.stu64(rot, q0);
        g.stu64(rot + 8, q1);
    }
    else
    {
        const uint32_t again = g.ld16(ref + 4);
        if (again != 0xFFFF)
            basis = g.ld32(slotEntry(again) + 8);
        else
        {
            const uint32_t world = g.ld32(ref);
            basis = (g.ld32(g.ld32(world + 0x5C) + 0x40) & 2) ? 0 : world;
        }
        g.st32(offset, 0);
        g.st32(offset + 4, 0);
        g.st32(offset + 8, 0);
        setReg(ctx, 9, ref); // the game still holds ref in t1
        jal(rdram, ctx, runtime, 0x293348u, {rot, basis});
    }
    g.st32(outFrame, basis + 0x30);
    // outQuat = rot * local, written (and local re-read) step by step as the game does
    const float x = g.ldf(rot), y = g.ldf(rot + 4), z = g.ldf(rot + 8), w = g.ldf(rot + 0xC);
    const auto l = [&](int i) { return g.ldf(local + i * 4); };
    const float qw = sub_s(mul_s(w, l(3)), add_s(add_s(mul_s(x, l(0)), mul_s(y, l(1))), mul_s(z, l(2))));
    g.stf(outQuat + 0xC, qw);
    float qx = sub_s(mul_s(y, l(2)), mul_s(z, l(1)));
    g.stf(outQuat, qx);
    float qy = sub_s(mul_s(z, l(0)), mul_s(x, l(2)));
    g.stf(outQuat + 4, qy);
    float qz = sub_s(mul_s(x, l(1)), mul_s(y, l(0)));
    g.stf(outQuat + 8, qz);
    qx = add_s(qx, mul_s(l(0), w)); g.stf(outQuat, qx);
    qy = add_s(qy, mul_s(l(1), w)); g.stf(outQuat + 4, qy);
    qz = add_s(qz, mul_s(l(2), w)); g.stf(outQuat + 8, qz);
    qx = add_s(qx, mul_s(x, l(3))); g.stf(outQuat, qx);
    qy = add_s(qy, mul_s(y, l(3))); g.stf(outQuat + 4, qy);
    qz = add_s(qz, mul_s(z, l(3))); g.stf(outQuat + 8, qz);
    // the rotation matrix of outQuat
    const float xx = mul_s(qx, qx), yy = mul_s(qy, qy), zz = mul_s(qz, qz);
    const float wz = mul_s(qw, qz), yz = mul_s(qy, qz), wx = mul_s(qw, qx), zx = mul_s(qz, qx), wy = mul_s(qw, qy), xy = mul_s(qx, qy);
    g.st32(out + 0x30, 0);
    g.st32(out + 0x34, 0);
    g.st32(out + 0x38, 0);
    g.st32(out + 0xC, 3);
    const uint32_t scratch = frame.at(0x30);
    g.stf(scratch, xx); g.stf(scratch + 4, yy); g.stf(scratch + 8, zz);
    g.stf(scratch + 0x10, yz); g.stf(scratch + 0x14, zx); g.stf(scratch + 0x18, xy);
    g.stf(scratch + 0x20, wx); g.stf(scratch + 0x24, wy); g.stf(scratch + 0x28, wz);
    const auto twice = [](float v) { return add_s(v, v); };
    g.stf(out + 0x28, sub_s(1.0f, twice(add_s(xx, yy))));
    g.stf(out + 0x00, sub_s(1.0f, twice(add_s(yy, zz))));
    g.stf(out + 0x04, twice(add_s(xy, wz)));
    g.stf(out + 0x08, twice(sub_s(zx, wy)));
    g.stf(out + 0x10, twice(sub_s(xy, wz)));
    g.stf(out + 0x14, sub_s(1.0f, twice(add_s(xx, zz))));
    g.stf(out + 0x18, twice(add_s(yz, wx)));
    g.stf(out + 0x20, twice(add_s(zx, wy)));
    g.stf(out + 0x24, twice(sub_s(yz, wx)));
    // the origin: (local point - offset) through the basis' rows, plus its position
    float d[3];
    for (int i = 0; i < 3; ++i)
        d[i] = sub_s(g.ldf(local + 0x10 + i * 4), g.ldf(offset + i * 4));
    for (int i = 0; i < 3; ++i)
        g.stf(frame.at(0x10) + i * 4, d[i]);
    float p[3];
    for (int i = 0; i < 3; ++i)
    {
        p[i] = add_s(add_s(mul_s(d[0], g.ldf(basis + i * 4)), mul_s(d[1], g.ldf(basis + 0x10 + i * 4))), mul_s(d[2], g.ldf(basis + 0x20 + i * 4)));
        g.stf(frame.at(0x60) + i * 4, p[i]);
    }
    float last = 0.0f;
    for (int i = 0; i < 3; ++i)
    {
        last = g.ldf(basis + 0x30 + i * 4);
        g.stf(out + 0x30 + i * 4, add_s(p[i], last));
    }
    ctx->f[0] = last;
    ret(ctx, body);
}
