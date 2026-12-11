// 0x1901F0 CreateSingleton_1901F0(): allocates 0xE8 bytes (func_2023C0 (0x2023C0)(0xE8, 2)),
// constructs it (func_18CA18 (0x18CA18)) and keeps it in the word at 0x338B2C; returns it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1901F0, CreateSingleton_1901F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xE8, 2});
    const uint32_t made = call(rdram, ctx, runtime, 0x18CA18u, {memory});
    g.st32(0x338B2Cu, made);
    retVoid(ctx);
}
