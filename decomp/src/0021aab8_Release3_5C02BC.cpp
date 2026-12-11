// 0x21AAB8 Release3_5C02BC(): 0x24C418 on the words at 0x5C02C0, 0x5C02BC and 0x5C02C4, in that order.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21AAB8, Release3_5C02BC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(0x5C02C0u)});
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(0x5C02BCu)});
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(0x5C02C4u)});
    retVoid(ctx);
}
