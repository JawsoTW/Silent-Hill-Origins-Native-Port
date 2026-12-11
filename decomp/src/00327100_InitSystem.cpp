// 0x327100 InitSystem (): runs the start-up calls 0x326EF8, 0x326FF0, 0x3273A8, 0x327520(2), 0x327680, 0x321FD0, 0x327228,
// 0x328648, then jumps to 0x3283A0
#include "decomp_d.h"

PS2X_DECOMP(0x327100, InitSystem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    for (uint32_t fn : {0x326EF8u, 0x326FF0u, 0x3273A8u})
        jal(rdram, ctx, runtime, fn);
    jal(rdram, ctx, runtime, 0x327520u, {2u});
    for (uint32_t fn : {0x327680u, 0x321FD0u, 0x327228u, 0x328648u})
        jal(rdram, ctx, runtime, fn);
    tailJump(ctx, 0x3283A0u);
}
