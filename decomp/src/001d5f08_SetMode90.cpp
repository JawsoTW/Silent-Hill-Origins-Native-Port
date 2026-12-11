// 0x1D5F08 SetMode90(obj, mode): mode 1 -> obj+0x98 = 0x1D65B8(obj, 0x6A1050); mode 0 -> if obj+0x94 is set,
// 0x1D65A8(obj, it), then if obj+0x98 is set, 0x1D65B8(obj, it); then (every mode) obj+0x90 = mode.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D5F08, SetMode90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), mode = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 1);
    if (mode == 1)
    {
        call(rdram, ctx, runtime, 0x1D65B8u, {obj, 0x6A1050u});
        g.st32(obj + 0x98u, reg(ctx, 2));
    }
    else
    {
        setReg(ctx, 2, static_cast<int64_t>(mode) < 2 ? 1u : 0u);
        if (mode == 0)
        {
            const uint32_t a = g.ld32(obj + 0x94u);
            setReg(ctx, 5, a);
            if (a != 0)
                call(rdram, ctx, runtime, 0x1D65A8u);
            const uint32_t b = g.ld32(obj + 0x98u);
            setReg(ctx, 5, b);
            if (b != 0)
            {
                setReg64(ctx, 4, obj64);
                call(rdram, ctx, runtime, 0x1D65B8u);
            }
        }
    }
    g.st32(obj + 0x90u, static_cast<uint32_t>(mode));
    retVoid(ctx);
}
