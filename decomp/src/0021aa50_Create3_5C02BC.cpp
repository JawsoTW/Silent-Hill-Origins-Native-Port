// 0x21AA50 Create3_5C02BC(): the words at 0x5C02C0, 0x5C02BC and 0x5C02C4 = 0x24C310(0x18, 0x80, 4, 5),
// 0x24C310(0x14, 0x200, 4, 5) and 0x24C310(0x18, 0x80, 4, 5); returns the last.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21AA50, Create3_5C02BC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x24C310u, {0x18u, 0x80u, 4u, 5u});
    g.st32(0x5C02C0u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24C310u, {0x14u, 0x200u, 4u, 5u});
    g.st32(0x5C02BCu, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24C310u, {0x18u, 0x80u, 4u, 5u});
    g.st32(0x5C02C4u, reg(ctx, 2));
    retVoid(ctx);
}
