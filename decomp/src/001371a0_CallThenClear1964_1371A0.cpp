// 0x1371A0 CallThenClear1964_1371A0(obj): func_124738 (0x124738)(obj), then obj->+0x1964 = 0; returns what
// the call returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1371A0, CallThenClear1964_1371A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x124738u);
    g.st32(obj + 0x1964, 0);
    retVoid(ctx);
}
