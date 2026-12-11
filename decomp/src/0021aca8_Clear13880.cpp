// 0x21ACA8 Clear13880(obj): memset(obj, 0, 0x13880), then the word at obj+0x13880 = 0 too; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21ACA8, Clear13880, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x3124F4u, {arg(ctx, 0), 0u, 0x13880u});
    g.st32(static_cast<uint32_t>(obj) + 0x13880u, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
