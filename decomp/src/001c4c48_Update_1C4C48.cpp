// 0x1C4C48 Update_1C4C48(obj): runs 0x1B5830(obj); when +0x2E0 is set, hands the part at +0x2D0 a position (virtual
// method at vtable (+0x258) +0xD4, this adjusted by the short at +0xD0): obj+0x250 when +0x10 or +0x264 is set,
// else obj+0x260 when the low 24 bits of the doubleword there are not 0. v0 is what the game leaves.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4C48, Update_1C4C48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1B5830u, {});
    if (g.ld32(obj + 0x2E0u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t position;
    if (g.ld32(obj + 0x10u) != 0 || g.ld32(obj + 0x264u) != 0)
        position = obj + 0x250u;
    else
    {
        const uint64_t low = g.ld64(obj + 0x260u) & 0xFFFFFFull;
        setReg(ctx, 3, 0xFFFFFFu);
        setReg(ctx, 5, obj + 0x260u);
        if (low == 0)
        {
            ret(ctx, 0);
            return;
        }
        position = obj + 0x260u;
    }
    const uint32_t part = g.ld32(obj + 0x2D0u);
    const uint32_t vtable = g.ld32(part + 0x258u);
    setReg(ctx, 6, part);
    call(rdram, ctx, runtime, g.ld32(vtable + 0xD4u),
         {part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0xD0u))), position});
    retVoid(ctx);
}
