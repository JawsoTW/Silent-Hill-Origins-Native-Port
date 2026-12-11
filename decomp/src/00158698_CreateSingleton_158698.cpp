// 0x158698 CreateSingleton_158698(): allocates 0x860 bytes (func_202160 (0x202160)(0x860)),
// constructs it (func_156E20 (0x156E20)) and keeps it in the word at 0x33861C; returns it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x158698, CreateSingleton_158698, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x202160u, {0x860});
    const uint32_t made = call(rdram, ctx, runtime, 0x156E20u, {memory});
    g.st32(0x33861Cu, made);
    retVoid(ctx);
}
