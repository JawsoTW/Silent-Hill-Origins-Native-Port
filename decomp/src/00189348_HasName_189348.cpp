// 0x189348 HasName_189348(obj): 1 when func_189500 (0x189500)(obj) is set and obj->+0xA8 is a non-empty
// string, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189348, HasName_189348, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t ok = (call(rdram, ctx, runtime, 0x189500u), reg64(ctx, 2));
    setReg64(ctx, 2, 0);
    if (ok != 0)
    {
        const uint32_t name = g.ld32(obj + 0xA8);
        setReg(ctx, 4, name);
        if (name != 0)
        {
            const int8_t first = static_cast<int8_t>(g.ld8(name));
            setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(first)));
            setReg(ctx, 2, first != 0 ? 1 : 0);
        }
    }
    retVoid(ctx);
}
