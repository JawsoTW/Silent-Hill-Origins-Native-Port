// 0x252D90 ReleasePlugin561C(obj): when obj's plugin data (obj + the offset at 0x73561C) has +0x14 set, clears it,
// 0x25C7E0(obj, the data's +0x28) and clears +0x28; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252D90, ReleasePlugin561C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = g.ld32(0x73561Cu);
    const uint32_t data = obj + offset;
    setReg(ctx, 3, offset);
    setReg(ctx, 2, obj);
    if (g.ld32(data + 0x14u) != 0)
    {
        g.st32(data + 0x14u, 0);
        setReg(ctx, 5, g.ld32(data + 0x28u));
        call(rdram, ctx, runtime, 0x25C7E0u);
        g.st32(data + 0x28u, 0);
    }
    return ret(ctx, obj);
}
