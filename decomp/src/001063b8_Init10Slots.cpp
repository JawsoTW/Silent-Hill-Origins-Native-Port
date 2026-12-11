// 0x1063B8 Init10Slots(obj, x): 10 slots of 0x78 bytes from obj + 4: each memset (0x3124F4) to 0, then +0x68
// = 4 and +0x74 = -1; then 0x106448(obj, x); returns obj (all 64 bits)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1063B8, Init10Slots, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4);
    for (uint32_t i = 0; i < 10; ++i)
    {
        const uint32_t e = obj + 4 + i * 0x78;
        call(rdram, ctx, runtime, 0x3124F4u, {e, 0, 0x78});
        g.st32(e + 0x68, 4);
        g.st32(e + 0x74, 0xFFFFFFFFu);
    }
    call(rdram, ctx, runtime, 0x106448u, {obj, x});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
