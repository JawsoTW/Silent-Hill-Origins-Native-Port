// 0x113A78 CreateSingleton_113A78(): allocates 0x1B0 bytes (func_2023C0 (0x2023C0)(0x1B0, 2)),
// constructs it (func_111D10 (0x111D10)) and keeps it in the word at 0x33830C; returns it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x113A78, CreateSingleton_113A78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x1B0, 2});
    const uint32_t made = call(rdram, ctx, runtime, 0x111D10u, {memory});
    g.st32(0x33830Cu, made);
    retVoid(ctx);
}
