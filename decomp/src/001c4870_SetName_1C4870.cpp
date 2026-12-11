// 0x1C4870 SetName_1C4870(obj, name): with a name, +0x264 = 0x1F3648(name, 0). (v0 is left as it came without one.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4870, SetName_1C4870, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    setReg64(ctx, 4, name); // moved into a0 first, either way
    if (name != 0)
        g.st32(obj + 0x264u, call(rdram, ctx, runtime, 0x1F3648u, {static_cast<uint32_t>(name), 0u}));
    retVoid(ctx);
}
