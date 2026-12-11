// 0x17AF70 CreateSingleton_17AF70(): allocates 0xD0 bytes (func_2023C0 (0x2023C0)(0xD0, 2)),
// constructs it (func_1796A8 (0x1796A8)) and keeps it in the word at 0x33870C; returns it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17AF70, CreateSingleton_17AF70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xD0, 2});
    const uint32_t made = call(rdram, ctx, runtime, 0x1796A8u, {memory});
    g.st32(0x33870Cu, made);
    retVoid(ctx);
}
