// 0x18B228 CreateSingleton_18B228(): allocates 0xA0 bytes (func_2023C0 (0x2023C0)(0xA0, 2)),
// constructs it (func_189E18 (0x189E18)) and keeps it in the word at 0x338ACC; returns it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18B228, CreateSingleton_18B228, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xA0, 2});
    const uint32_t made = call(rdram, ctx, runtime, 0x189E18u, {memory});
    g.st32(0x338ACCu, made);
    retVoid(ctx);
}
