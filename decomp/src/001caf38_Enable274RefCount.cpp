// 0x1CAF38 Enable274RefCount(obj, on): 0x1AF2B8(obj, on) (the base class); if obj+0x274 is set, obj+0x278 =
// 0x1B44D0(it) and, when that is not 0, its count at +0x54 goes up by 1 (on) or down by 1 (off); then if obj+0x260
// is set, 0x1B6D90(it, on).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CAF38, Enable274RefCount, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1AF2B8u);
    const uint32_t key = g.ld32(obj + 0x274u);
    setReg(ctx, 4, key);
    if (key != 0)
    {
        call(rdram, ctx, runtime, 0x1B44D0u);
        const uint32_t ref = reg(ctx, 2);
        setReg64(ctx, 3, reg64(ctx, 2));
        g.st32(obj + 0x278u, ref);
        if (ref != 0)
        {
            const uint32_t count = g.ld32(ref + 0x54u) + (on != 0 ? 1u : 0xFFFFFFFFu);
            setReg(ctx, 2, count);
            g.st32(ref + 0x54u, count);
        }
    }
    const uint32_t part = g.ld32(obj + 0x260u);
    setReg(ctx, 4, part);
    if (part != 0)
    {
        setReg64(ctx, 5, on);
        call(rdram, ctx, runtime, 0x1B6D90u);
    }
    retVoid(ctx);
}
