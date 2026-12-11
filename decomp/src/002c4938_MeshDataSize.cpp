// 0x2C4938 MeshDataSize (mesh): bytes for a mesh's arrays, each rounded up to 16: verts * 0x4C + verts * 4 + strips (+0x14) * 16 +
// indices (+0xC) * 4 (verts at +8)
#include "decomp_d.h"

PS2X_DECOMP(0x2C4938, MeshDataSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mesh = arg(ctx, 0);
    auto align16 = [](uint32_t n) { return (n + 0xF) & 0xFFFFFFF0u; };
    const uint32_t verts = g.ld32(mesh + 8), strips = g.ld32(mesh + 0x14), indices = g.ld32(mesh + 0xC);
    ret(ctx, align16(verts * 0x4C) + align16(verts << 2) + align16(strips << 4) + align16(indices << 2));
}
