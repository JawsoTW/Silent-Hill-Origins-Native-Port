// 0x1B5D10 Setup_1B5D10(obj): 0x1AEF80(obj); +0x274 = 0x1F3648(+0x270, 0), +0x2A8 = 0x1B44D0(+0x268) and
// +0x2AC = 0x1B44D0(+0x26C), each only when the source is set; +0x2B4 = +0x2B8 = 0; then for +0x2C0 and +0x2C4 when
// set: w = 0x1B25F0(obj+0x44, it) goes to +0x2C8 / +0x2CC and gets method 0xFC (vtable at +0x258) with obj+0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5D10, Setup_1B5D10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u, {obj});
    uint32_t src = g.ld32(obj + 0x270u);
    setReg(ctx, 4, src);
    if (src != 0)
        g.st32(obj + 0x274u, call(rdram, ctx, runtime, 0x1F3648u, {src, 0}));
    src = g.ld32(obj + 0x268u);
    setReg(ctx, 4, src);
    if (src != 0)
        g.st32(obj + 0x2A8u, call(rdram, ctx, runtime, 0x1B44D0u, {src}));
    src = g.ld32(obj + 0x26Cu);
    setReg(ctx, 4, src);
    if (src != 0)
        g.st32(obj + 0x2ACu, call(rdram, ctx, runtime, 0x1B44D0u, {src}));
    for (uint32_t k = 0; k < 2; ++k)
    {
        const uint32_t id = g.ld32(obj + 0x2C0u + k * 4u);
        setReg(ctx, 5, id);
        if (k == 0)
        {
            g.st32(obj + 0x2B4u, 0);
            g.st32(obj + 0x2B8u, 0);
        }
        if (id == 0)
            continue;
        const uint32_t w = call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), id});
        g.st32(obj + 0x2C8u + k * 4u, w);
        const uint32_t vt = g.ld32(w + 0x258u);
        const uint32_t fn = g.ld32(vt + 0xFCu);
        setReg(ctx, 3, vt);
        setReg(ctx, 6, fn);
        call(rdram, ctx, runtime, fn,
             {w + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u)))), g.ld32(obj + 0x10u)});
    }
    retVoid(ctx);
}
