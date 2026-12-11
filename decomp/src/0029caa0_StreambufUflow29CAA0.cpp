// 0x29CAA0 StreambufUflow29CAA0(sb) (C++ library, libio __uflow): flag 0x800 (currently putting) first switches to
// get mode (0x29C708; -1 = return -1). A byte below the get end (+4 < +8) is taken and returned. Else, in backup mode
// (flag 0x100) 0x29C698 switches back to the main area and a byte there is taken. Else markers (+0x30) are saved
// (0x29C830; non-zero = return -1), or a save area (+0x24) is freed (0x29C7B8), and the stream's own uflow (vtable
// +0x50, slot +0x24) gives the result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29CAA0, StreambufUflow29CAA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame
    const uint32_t sb = arg(ctx, 0);
    const auto take = [&]() -> bool {
        const uint32_t at = g.ld32(sb + 4u);
        if (!(at < g.ld32(sb + 8u)))
            return false;
        const uint32_t c = g.ld8(at);
        g.st32(sb + 4u, at + 1u);
        setReg(ctx, 3, at + 1u);
        setReg(ctx, 2, c);
        return true;
    };
    if (g.ld32(sb) & 0x800u)
    {
        if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x29C708u, {})) == -1)
            return ret(ctx, 0xFFFFFFFFu);
    }
    if (take())
        return retVoid(ctx);
    if (g.ld32(sb) & 0x100u)
    {
        call(rdram, ctx, runtime, 0x29C698u, {sb});
        if (take())
            return retVoid(ctx);
    }
    if (g.ld32(sb + 0x30u) != 0)
    {
        if (call(rdram, ctx, runtime, 0x29C830u, {sb}) != 0)
            return ret(ctx, 0xFFFFFFFFu);
    }
    else if (g.ld32(sb + 0x24u) != 0)
        call(rdram, ctx, runtime, 0x29C7B8u, {sb});
    const uint32_t vtable = g.ld32(sb + 0x50u);
    setReg(ctx, 3, vtable);
    call(rdram, ctx, runtime, g.ld32(vtable + 0x24u), {sb});
    ctx->pc = reg(ctx, 31);
}
