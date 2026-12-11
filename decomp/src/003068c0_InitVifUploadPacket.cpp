// 0x3068C0 InitVifUploadPacket (owner): the object at owner +0x14 gets its upload packet set up: size 0x3D0 (+0x1C), count 0x20 (+0x20),
// +0x18 cleared, the packet at the first 16-byte boundary from +0x28 (+0x24) with words +0x10..+0x1C cleared and its
// first quadword 0 / STCYCL 4,4 (0x01000404) / UNPACK V4-32 of size+4 qwords (0x6C010000 | size + 4); then the setup
// bytes +1..+0xE (1 2 1 1 3 1 2 0 1 0 2 2 0 0) and words +0x10 / +0x14 cleared; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x3068C0, InitVifUploadPacket, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = g.ld32(arg(ctx, 0) + 0x14);
    const uint32_t packet = (obj + 0x37) & ~15u;
    g.st32(obj + 0x1C, 0x3D0);
    g.st32(obj + 0x24, packet);
    g.st32(obj + 0x20, 0x20);
    g.st32(obj + 0x18, 0);
    g.st32(packet + 0x10, 0);
    g.st32(g.ld32(obj + 0x24) + 0x14, 0);
    g.st32(g.ld32(obj + 0x24) + 0x18, 0);
    g.st32(g.ld32(obj + 0x24) + 0x1C, 0);
    const uint32_t size = g.ld32(obj + 0x1C);
    const uint32_t head = g.ld32(obj + 0x24) & ~15u; // sq
    g.st64(head, 0);
    g.st64(head + 8, static_cast<uint64_t>((size + 4) | 0x6C010000u) << 32 | 0x01000404u);
    g.st8(obj + 5, 3);
    g.st8(obj + 9, 1);
    g.st8(obj + 0xC, 2);
    g.st8(obj + 0xE, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    g.st8(obj + 1, 1);
    g.st8(obj + 2, 2);
    g.st8(obj + 3, 1);
    g.st8(obj + 4, 1);
    g.st8(obj + 6, 1);
    g.st8(obj + 7, 2);
    g.st8(obj + 8, 0);
    g.st8(obj + 0xA, 0);
    g.st8(obj + 0xB, 2);
    g.st8(obj + 0xD, 0);
    ret(ctx, 1);
}
