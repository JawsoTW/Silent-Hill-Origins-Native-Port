// 0x1BEBA8 LoadRes_1BEBA8(obj, hold): when obj+0x38 names something, obj+0x3C = res = 0x1B44D0(it), obj+0x40 =
// res[0], and res's use count (+0x54) goes up for hold and down otherwise.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BEBA8, LoadRes_1BEBA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t hold = reg64(ctx, 5);
    if (const uint32_t name = g.ld32(obj + 0x38u))
    {
        const uint32_t res = call(rdram, ctx, runtime, 0x1B44D0u, {name});
        g.st32(obj + 0x3Cu, res);
        const uint32_t first = g.ld32(res);
        g.st32(obj + 0x40u, first);
        setReg(ctx, 2, first);
        setReg(ctx, 3, res);
        if (res != 0)
        {
            const uint32_t n = g.ld32(res + 0x54u) + (hold != 0 ? 1u : 0xFFFFFFFFu);
            g.st32(res + 0x54u, n);
            setReg(ctx, 2, n);
        }
    }
    retVoid(ctx);
}
