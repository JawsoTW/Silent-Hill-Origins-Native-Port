// 0x162368 Construct_162368(obj): the base Construct_13C168 (0x13C168)(obj) and member ReturnArg0_1E4928 (0x1E4928)
// (obj + 0x44), the vtables 0x6938E8 (+0x3C) and 0x693908 (+0x34), the float settings +0x50 = 0.78, +0x74..+0x80 =
// 1.5, 2, 2.5, 3 and +0x84..+0x90 = -0.03, 0.02, -0.01, 0.03, the words +0x4C and +0x54..+0x70 cleared, and the global
// 0x33865C = obj. Returns obj.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x162368, Construct_162368, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x20);
    call(rdram, ctx, runtime, 0x13C168u);
    call(rdram, ctx, runtime, 0x1E4928u, {obj + 0x44});
    // The game builds the constants in f0-f8 and leaves them there.
    const struct { int fr; uint32_t off, bits; } kSettings[] = {
        {8, 0x50, 0x3F47AE14u}, {7, 0x74, 0x3FC00000u}, {6, 0x78, 0x40000000u}, {5, 0x7C, 0x40200000u},
        {0, 0x80, 0x40400000u}, {1, 0x84, 0xBCF5C28Fu}, {2, 0x88, 0x3CA3D70Au}, {3, 0x8C, 0xBC23D70Au},
        {4, 0x90, 0x3CF5C28Fu}};
    g.st32(obj + 0x3C, 0x6938E8u);
    g.st32(obj + 0x34, 0x693908u);
    for (const auto &setting : kSettings)
    {
        ctx->f[setting.fr] = fbits(setting.bits);
        g.st32(obj + setting.off, setting.bits);
    }
    g.st32(obj + 0x4C, 0);
    for (uint32_t off = 0x54; off <= 0x70; off += 4)
        g.st32(obj + off, 0);
    g.st32(0x33865Cu, obj);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
