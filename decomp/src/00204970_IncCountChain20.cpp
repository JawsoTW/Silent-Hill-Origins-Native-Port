// 0x204970 IncCountChain20(obj): obj+0x1C += 1, then the same for the object at obj+0x20 (recursively) if set.
// Returns the last count written.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204970, IncCountChain20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 0x1Cu) + 1u;
    const uint32_t next = g.ld32(obj + 0x20u);
    g.st32(obj + 0x1Cu, n);
    setReg(ctx, 2, n);
    if (next != 0)
        call(rdram, ctx, runtime, 0x204970u, {next});
    retVoid(ctx);
}
