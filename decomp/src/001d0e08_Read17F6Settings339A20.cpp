// 0x1D0E08 Read17F6Settings339A20(): stores the results of five getters: 0x17F658() -> 0x339A20, 0x17F668() ->
// 0x339A24, 0x17F678() -> 0x339A28, 0x17F688() -> 0x339A2C, 0x17F698() -> 0x339A30. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D0E08, Read17F6Settings339A20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    static const uint32_t kGetters[5] = {0x17F658u, 0x17F668u, 0x17F678u, 0x17F688u, 0x17F698u};
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t v = call(rdram, ctx, runtime, kGetters[i]);
        g.st32(0x339A20u + i * 4u, v);
    }
    setReg(ctx, 3, 0x340000u);
    ret(ctx, 1);
}
