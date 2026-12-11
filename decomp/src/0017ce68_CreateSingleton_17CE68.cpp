// 0x17CE68 CreateSingleton_17CE68(): allocates 0xC bytes (func_2023C0 (0x2023C0)(0xC, 2)),
// constructs it (func_17C6C8 (0x17C6C8)) and keeps it in the word at 0x338754; returns it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17CE68, CreateSingleton_17CE68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xC, 2});
    const uint32_t made = call(rdram, ctx, runtime, 0x17C6C8u, {memory});
    g.st32(0x338754u, made);
    retVoid(ctx);
}
