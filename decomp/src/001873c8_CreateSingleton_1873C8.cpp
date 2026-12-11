// 0x1873C8 CreateSingleton_1873C8(): allocates 0x34 bytes (func_202160 (0x202160)(0x34)),
// constructs it (func_185CB0 (0x185CB0)) and keeps it in the word at 0x338AB8; returns it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1873C8, CreateSingleton_1873C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x202160u, {0x34});
    const uint32_t made = call(rdram, ctx, runtime, 0x185CB0u, {memory});
    g.st32(0x338AB8u, made);
    retVoid(ctx);
}
