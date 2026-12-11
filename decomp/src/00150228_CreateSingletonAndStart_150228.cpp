// 0x150228 CreateSingletonAndStart_150228(): allocates 0x2C bytes (func_2023C0 (0x2023C0)(0x2C, 2)), constructs
// it (func_14F2B8 (0x14F2B8)), keeps it in the word at 0x3384F4, then func_1512A8 (0x1512A8); returns what that
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x150228, CreateSingletonAndStart_150228, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x2C, 2});
    const uint32_t made = call(rdram, ctx, runtime, 0x14F2B8u, {memory});
    g.st32(0x3384F4u, made);
    call(rdram, ctx, runtime, 0x1512A8u);
    retVoid(ctx);
}
