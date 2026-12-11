// 0x2B2F18 InitTimer2B2F18 (obj): fills obj with its defaults (+4 = 3, +0x10 +0x14 +0x18 +8 +0xC = 0, +0x20 = 100, +0x24 = 10,
// +0x1C = 100, +0 = -1), 0x2B2FE8(obj, 100, 1000, 1000, 40, 10), then +0x2C = +0x28 = 160; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2B2F18, InitTimer2B2F18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 4, 3);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x20, 100);
    g.st32(obj + 0x24, 10);
    g.st32(obj + 0x1C, 100);
    g.st32(obj, 0xFFFFFFFFu);
    jal(rdram, ctx, runtime, 0x2B2FE8u, {obj, 100u, 1000u, 1000u, 40u, 10u});
    g.st32(obj + 0x2C, 0xA0);
    g.st32(obj + 0x28, 0xA0);
    ret(ctx, obj);
}
