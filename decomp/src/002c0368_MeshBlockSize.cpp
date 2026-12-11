// 0x2C0368 MeshBlockSize(desc): the bytes needed for a mesh block described by desc (x = +0x28, y = +0x14, z =
// +0x10), each part rounded up to 16 and the whole too: 2x*0x60 + 4 * up16(8x) + 4 * up16(4y) + up16(4z) +
// 5 * 16x + 2 * up16(64 * (4x / 3)). Added up in the original's order.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C0368, MeshBlockSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0);
    auto up16 = [](uint32_t v) { return (v + 0xF) & ~0xFu; };
    const uint32_t x4 = g.ld32(desc + 0x28) << 2;
    const uint32_t y = g.ld32(desc + 0x14), z = g.ld32(desc + 0x10);
    const uint32_t third = x4 / 3;
    const uint32_t x = x4 >> 2;
    const uint32_t a0 = up16(x << 3), a1 = up16(y << 2), a2 = up16(z << 2), v1 = x << 4;
    const uint32_t a3 = up16(third << 6);
    uint32_t v = (x << 1) * 0x60u;
    v += a0 + a0 + a1 + a1 + a1 + a1 + a2 + a0 + a0 + v1 + v1 + v1 + v1 + v1 + a3 + a3;
    ret(ctx, up16(v));
}
