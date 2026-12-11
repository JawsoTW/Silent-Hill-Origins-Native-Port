// 0x2A3C90 SetPausedFlag (obj, pause): pause != 0: clears bit 1 of obj->+0 and returns the new word, or -3 when it was clear;
// pause == 0: 2 when bit 1 is set, else calls the method at obj->+0x50 (+0x54, this adjusted by the halfword +0x50)
// with (this, 0, 0), a3 = obj
#include "decomp_d.h"

PS2X_DECOMP(0x2A3C90, SetPausedFlag, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t word = g.ld32(obj);
    if (reg64(ctx, 5) != 0)
    {
        if ((word & 2u) == 0)
        {
            ret(ctx, 0xFFFFFFFDu);
            return;
        }
        g.st32(obj, word & ~2u);
        ret(ctx, word & ~2u);
        return;
    }
    if (word & 2u)
    {
        ret(ctx, 2);
        return;
    }
    const uint32_t table = g.ld32(obj + 0x50);
    const uint32_t self = obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + 0x50))));
    setReg(ctx, 7, obj);
    jal(rdram, ctx, runtime, g.ld32(table + 0x54), {self, 0u, 0u});
    retVoid(ctx);
}
