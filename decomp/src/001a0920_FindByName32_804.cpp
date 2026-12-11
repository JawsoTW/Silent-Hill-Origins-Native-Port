// 0x1A0920 FindByName32_804(obj, name): table = obj+0x804 {count, ?, records of 0x98 bytes}: the index of the
// first record whose name (+4) gives 0x317358(record+4, name, 0x20) == 0; 0 if none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A0920, FindByName32_804, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    uint32_t t = g.ld32(o + 0x804u);
    if (static_cast<int32_t>(g.ld32(t)) <= 0)
        return ret(ctx, 0);
    uint32_t off = 0;
    for (int32_t i = 0;;)
    {
        setReg(ctx, 4, g.ld32(t + 8u) + off + 4u);
        setReg64(ctx, 5, name);
        setReg(ctx, 6, 0x20);
        call(rdram, ctx, runtime, 0x317358u);
        if (reg64(ctx, 2) == 0)
            return ret(ctx, static_cast<uint32_t>(i));
        t = g.ld32(o + 0x804u);
        ++i;
        if (!(i < static_cast<int32_t>(g.ld32(t))))
            return ret(ctx, 0);
        off += 0x98u;
    }
}
