// 0x25D668 SectorRenderHook(obj): the render hook 0x25D6D0 puts in: calls the saved callback (+4 of obj's plugin data,
// obj + the offset at gp - 0x7A04) with the arguments as given; NULL when that gives 0; else, when the data's first
// word is set, 0x25D400(obj) and 0x25D458(that word, obj); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25D668, SectorRenderHook, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7A04u);
    const uint32_t fn = g.ld32(data + 4u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t word = g.ld32(data);
    if (word == 0)
        return ret(ctx, obj);
    call(rdram, ctx, runtime, 0x25D400u, {obj});
    call(rdram, ctx, runtime, 0x25D458u, {word, obj});
    return ret(ctx, obj);
}
