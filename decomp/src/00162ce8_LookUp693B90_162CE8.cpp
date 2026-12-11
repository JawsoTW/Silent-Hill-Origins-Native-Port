// 0x162CE8 LookUp693B90_162CE8(obj): obj->+0x1D3C = func_1FC8A0 (0x1FC8A0)(obj + 4, 0x693B90); returns
// it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x162CE8, LookUp693B90_162CE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t found = call(rdram, ctx, runtime, 0x1FC8A0u, {obj + 4, 0x693B90u});
    g.st32(obj + 0x1D3C, found);
    retVoid(ctx);
}
