// 0x25EA08 UpdateWorldIfFlag8(obj): unless flag 0x10 of the world flags at gp - 0x79E8 is set, first needs
// 0x25B778(obj) to give non-zero; then, with flag 8 set, 0x25E908(obj); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25EA08, UpdateWorldIfFlag8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    uint32_t flags = g.ld32(reg(ctx, 28) - 0x79E8u);
    setReg(ctx, 3, flags);
    if ((flags & 0x10u) == 0)
    {
        call(rdram, ctx, runtime, 0x25B778u);
        const bool ok = reg64(ctx, 2) != 0;
        flags = g.ld32(reg(ctx, 28) - 0x79E8u);
        setReg(ctx, 2, flags);
        if (!ok)
            return ret(ctx, obj);
    }
    if (flags & 8u)
        call(rdram, ctx, runtime, 0x25E908u, {obj});
    return ret(ctx, obj);
}
