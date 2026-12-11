// 0x199288 CreateSingleton_199288(): allocates 0x5B8 bytes (func_2023C0 (0x2023C0)(0x5B8, 2)),
// constructs it (func_198B60 (0x198B60)) and keeps it in the word at 0x338BC4; returns it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199288, CreateSingleton_199288, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x5B8, 2});
    const uint32_t made = call(rdram, ctx, runtime, 0x198B60u, {memory});
    g.st32(0x338BC4u, made);
    retVoid(ctx);
}
