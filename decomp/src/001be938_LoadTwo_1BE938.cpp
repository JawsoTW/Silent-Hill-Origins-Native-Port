// 0x1BE938 LoadTwo_1BE938(obj): obj+0xF0 / +0xF4 = 0x1B44D0 of the names at 0x33931C / 0x339320.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE938, LoadTwo_1BE938, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xF0u, call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(0x33931Cu)}));
    setReg(ctx, 2, 0x340000u);
    g.st32(obj + 0xF4u, call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(0x339320u)}));
    retVoid(ctx);
}
