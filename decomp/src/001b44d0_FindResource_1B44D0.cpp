// 0x1B44D0 FindResource_1B44D0(name): the result word at 0x6F8668 starts at 0; for a non-empty name, it is copied
// (at most 32 bytes, 0x206E68) to 0x6F866C, cut at its last '.' (0x317420), and 0x22ACC8(0x1B4480, 0x6F8668) looks it
// up. Returns the result word.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B44D0, FindResource_1B44D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kOut = 0x6F8668u;
    const uint32_t name = arg(ctx, 0);
    g.st32(kOut, 0);
    if (static_cast<int8_t>(g.ld8(name)) != 0)
    {
        call(rdram, ctx, runtime, 0x206E68u, {kOut + 4u, name, 0x20u});
        call(rdram, ctx, runtime, 0x317420u, {kOut + 4u, 0x2Eu});
        if (reg64(ctx, 2) != 0)
            g.st8(reg(ctx, 2), 0);
        call(rdram, ctx, runtime, 0x22ACC8u, {0x1B4480u, kOut});
    }
    ret(ctx, g.ld32(kOut));
}
