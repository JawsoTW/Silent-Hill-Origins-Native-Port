// 0x14D4A8 InitObject14D4A8(obj): sets up obj: +0 = 0 then 3, +4 = 0x68F600 then 0x691F20, InitVtable68A2D0
// (0x10F140)(obj + 8), +0xC = 0x691F08, +0x14 = -1.0, +0x20 = 10001.0, +0x138 = 0.01, +0x98 / +0x94 = 1.0, +0xD0 =
// 2.0, +0xBC = -1, and the rest of its fields 0 (the zero floats copied from +0x18 after it is cleared, as the game
// does); returns obj (the whole register; f0 = 0.0 as read back)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14D4A8, InitObject14D4A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    g.st32(obj, 0);
    g.st32(obj + 4, 0x68F600u);
    call(rdram, ctx, runtime, 0x10F140u, {obj + 8});
    g.st32(obj + 0xC, 0x691F08u);
    g.st32(obj + 4, 0x691F20u);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0xC0, 0);
    g.st32(obj + 0xC8, 0);
    g.st32(obj + 0xC4, 0);
    g.st32(obj + 0x18, 0);
    const float t1 = g.ldf(obj + 0x18);
    g.stf(obj + 0x14, -1.0f);
    g.stf(obj + 0x20, 10001.0f);
    g.stf(obj + 0x138, 0.01f);
    g.stf(obj + 0x2C, t1);
    g.stf(obj + 0x28, t1);
    g.stf(obj + 0x24, t1);
    g.stf(obj + 0x70, t1);
    g.stf(obj + 0x74, t1);
    g.stf(obj + 0x78, t1);
    g.stf(obj + 0x98, 1.0f);
    g.stf(obj + 0xAC, t1);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0xE0, 0);
    g.st32(obj + 0xE4, 0);
    g.st32(obj + 0xE8, 0);
    g.st32(obj + 0xD4, 0);
    g.st32(obj + 0xD8, 0);
    g.st32(obj + 0xDC, 0);
    g.st32(obj + 0x9C, 0);
    g.st32(obj + 0xA4, 0);
    g.st32(obj + 0xA8, 0);
    g.st32(obj + 0xB0, 0);
    g.st32(obj + 0xB4, 0);
    g.st32(obj + 0xA0, 0);
    g.st32(obj + 0xB8, 0);
    g.st32(obj + 0xBC, 0xFFFFFFFFu);
    g.stf(obj + 0xD0, 2.0f);
    g.stf(obj + 0x94, 1.0f);
    g.st32(obj, 3);
    g.stf(obj + 0x130, t1);
    g.stf(obj + 0xEC, t1);
    g.stf(obj + 0xF0, t1);
    g.stf(obj + 0xF4, t1);
    g.stf(obj + 0xF8, t1);
    g.stf(obj + 0xFC, t1);
    g.st32(obj + 0x100, 0);
    g.st32(obj + 0x104, 0);
    g.st32(obj + 0x108, 0);
    g.st32(obj + 0x10C, 0);
    g.st32(obj + 0x110, 0);
    ctx->f[0] = t1;
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
