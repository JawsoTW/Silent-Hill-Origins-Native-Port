// 0x2C0748 MeshBlockSize2(desc): like 0x2C0368 MeshBlockSize, for the other mesh kind (x = +0x28, w = +0x14,
// z = +0x10, t = +0x20 + +0x18): the parts each rounded up to 16 and the whole too, added up in the original's order.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C0748, MeshBlockSize2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0);
    auto up16 = [](uint32_t v) { return (v + 0xF) & ~0xFu; };
    const uint32_t x = g.ld32(desc + 0x28);
    const uint32_t x4 = x << 2;
    const uint32_t t = g.ld32(desc + 0x20) + g.ld32(desc + 0x18);
    const uint32_t w = g.ld32(desc + 0x14), z = g.ld32(desc + 0x10);
    const uint32_t a1 = x << 4, t7 = w << 5;
    const uint32_t t4 = up16(t << 2);
    const uint32_t v1 = up16(x4 << 2);
    const uint32_t a3 = up16(z << 2);
    const uint32_t a2 = up16(x << 8);
    const uint32_t t0 = up16(t << 3);
    const uint32_t t3 = up16((x4 / 3) << 2);
    const uint32_t w30 = up16(w * 0x30u);
    uint32_t v = (a1 << 1) + t7 + (t << 6) + t4 + v1 + v1 + a3 + a3;
    v += w30 + w30 + t7 + a2;
    for (int i = 0; i < 12; ++i)
        v += a1;
    v += t3 + t0 + t4 + a3 + a3 + a3 + a3;
    ret(ctx, up16(v));
}
