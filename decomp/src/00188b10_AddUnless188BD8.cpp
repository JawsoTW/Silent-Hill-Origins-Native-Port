// 0x188B10 AddUnless188BD8(obj, x): r = 0x188BD8(obj, x): r >= 0 (all 64 bits, signed): returns r; else
// appends x to the word array at obj (count at obj->+0x100) and returns its slot
#include "ps2x_decomp.h"

PS2X_DECOMP(0x188B10, AddUnless188BD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x188BD8u); // obj and x as they came
    if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t slot = obj + (g.ld32(obj + 0x100) << 2);
    g.st32(slot, x);
    g.st32(obj + 0x100, g.ld32(obj + 0x100) + 1);
    ret(ctx, slot);
}
