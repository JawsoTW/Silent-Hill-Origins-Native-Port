// 0x2B1820 PlaceOnLink (world, index, point): entry index of world's 12-byte link table ([world+0x10]: object, joint ref, matrix). Gets
// the object's point (0x2A9218 (object, 0, point)), moves it by the entry's matrix (4x3, translation +0x30), adds its distance
// to the joint ([ref] +0x10's node table, node [ref+4], 64 bytes each, position +0x30) to point +0xC and then puts point on
// the joint. Returns point (0 when the object gave none)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B1820, PlaceOnLink, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = frame.at(0);
    const uint32_t world = arg(ctx, 0), index = arg(ctx, 1), point = arg(ctx, 2);
    const auto entry = [&] { return g.ld32(world + 0x10) + index * 12; };
    const uint32_t ref = g.ld32(entry() + 4), object = g.ld32(entry());
    const uint32_t owner = g.ld32(ref);
    const uint32_t nodes = g.ld32(owner + 0x10);
    const uint32_t joint = g.ld32(nodes) + (g.ld32(ref + 4) << 6);
    setReg(ctx, 7, owner);           // a3 and t0: what the game leaves there
    setReg(ctx, 8, nodes);
    if (jal(rdram, ctx, runtime, 0x2A9218u, {object, 0, point}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t matrix = g.ld32(entry() + 8);
    const auto m = [&](uint32_t i) { return fbits(g.ld32(matrix + i * 4)); };
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const float px = ld(point), py = ld(point + 4), pz = ld(point + 8);
    const float x = add_s(add_s(mul_s(px, m(0)), mul_s(py, m(4))), mul_s(pz, m(8)));
    st(sp, x);
    const float y = add_s(add_s(mul_s(px, m(1)), mul_s(py, m(5))), mul_s(pz, m(9)));
    st(sp + 4, y);
    const float z = add_s(add_s(mul_s(px, m(2)), mul_s(py, m(6))), mul_s(pz, m(10)));
    st(sp + 8, z);
    const float wx = add_s(x, m(12)), wy = add_s(y, m(13)), wz = add_s(z, m(14));
    st(point, wx);
    st(point + 4, wy);
    st(point + 8, wz);
    const float dx = sub_s(ld(joint + 0x30), wx), dy = sub_s(ld(joint + 0x34), wy), dz = sub_s(ld(joint + 0x38), wz);
    const float distance = sqrt_s(add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz)));
    const float total = add_s(ld(point + 0xC), distance);
    st(point + 0xC, total);
    for (uint32_t i = 0; i < 12; i += 4)
        g.st32(point + i, g.ld32(joint + 0x30 + i));
    ctx->f[0] = distance;
    ctx->f[1] = total;
    ret(ctx, point);
}
