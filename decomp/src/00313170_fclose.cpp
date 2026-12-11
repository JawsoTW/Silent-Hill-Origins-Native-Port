// 0x313170 fclose (fp) (newlib fclose.c, without the buffer free): picks the reent (fp->_data, else _impure_ptr at 0x686CCC),
// runs __sinit (0x3133F8) when not done (+0x38); a FILE not in use (_flags +0xC) gives 0; else flushes a write stream
// (flag 8, fflush 0x313228), calls _close (+0x2C) on the cookie (+0x1C) when there is one (a negative result gives -1),
// clears _flags and returns the flush result
#include "decomp_d.h"

PS2X_DECOMP(0x313170, fclose, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t fp64 = reg64(ctx, 4);
    const uint32_t fp = static_cast<uint32_t>(fp64);
    if (fp64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(fp + 0x54) == 0)
        g.st32(fp + 0x54, g.ld32(0x686CCCu));
    const uint32_t data = g.ld32(fp + 0x54);
    setReg(ctx, 4, data);
    if (g.ld32(data + 0x38) == 0)
        jal(rdram, ctx, runtime, 0x3133F8u);
    if (static_cast<int16_t>(g.ld16(fp + 0xC)) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint64_t result = 0;
    if ((g.ld16(fp + 0xC) & 8) != 0)
    {
        setReg64(ctx, 4, fp64);
        jal(rdram, ctx, runtime, 0x313228u);
        result = reg64(ctx, 2);
    }
    const uint32_t close = g.ld32(fp + 0x2C);
    if (close != 0)
    {
        setReg(ctx, 4, g.ld32(fp + 0x1C));
        jal(rdram, ctx, runtime, close);
        if (!(static_cast<int64_t>(reg64(ctx, 2)) > -1))
            result = 0xFFFFFFFFFFFFFFFFull;
    }
    g.st16(fp + 0xC, 0);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
