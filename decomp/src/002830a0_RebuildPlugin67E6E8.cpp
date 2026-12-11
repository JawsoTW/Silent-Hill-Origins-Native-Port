// 0x2830A0 RebuildPlugin67E6E8(obj): when obj's plugin word (obj + the offset at 0x67E6E8) is set, 0x283940(obj) and
// then the word = 0x282E90(old word); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2830A0, RebuildPlugin67E6E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kBlock = 0x67E6E0u;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t word = g.ld32(obj + g.ld32(kBlock + 8u));
    setReg(ctx, 3, 0x680000u);
    setReg(ctx, 2, obj);
    if (word == 0)
        return ret(ctx, obj);
    call(rdram, ctx, runtime, 0x283940u);
    call(rdram, ctx, runtime, 0x282E90u, {word});
    const uint32_t slot = obj + g.ld32(kBlock + 8u);
    g.st32(slot, reg(ctx, 2));
    setReg(ctx, 3, slot);
    return ret(ctx, obj);
}
