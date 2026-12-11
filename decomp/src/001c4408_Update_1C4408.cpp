// 0x1C4408 Update_1C4408(obj, ...): runs 0x1B5FB0 with the same arguments; when obj has nothing at +0x2E8:
// - active (+0x20 and +0x10 both set): unless 0x10E8E0(the word at 0x3382F0) says busy or the flag word at
//   0x339838 is already set, 0x10D908(that word, 0x69E450, 1, 1) and the flag = 1;
// - otherwise, with the flag set, 0x10D908(that word, 0, 1, 1) and the flag = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4408, Update_1C4408, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1B5FB0u, {});
    const uint32_t other = g.ld32(obj + 0x2E8u);
    if (other != 0)
    {
        ret(ctx, other);
        return;
    }
    uint32_t v0 = g.ld32(obj + 0x20u);
    bool active = false;
    if (v0 != 0)
    {
        v0 = g.ld32(obj + 0x10u);
        active = v0 != 0;
    }
    setReg(ctx, 2, v0);
    setReg(ctx, 4, active ? 1u : 0u);
    if (active)
    {
        const uint32_t busy = call(rdram, ctx, runtime, 0x10E8E0u, {g.ld32(0x3382F0u)});
        if (busy != 0)
        {
            retVoid(ctx);
            return;
        }
        const uint32_t flag = g.ld32(0x339838u);
        setReg(ctx, 2, flag);
        if (flag != 0)
        {
            retVoid(ctx);
            return;
        }
        call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0x69E450u, 1u, 1u});
        setReg(ctx, 3, 1);
        g.st32(0x339838u, 1);
        retVoid(ctx);
        return;
    }
    const uint32_t flag = g.ld32(0x339838u);
    setReg(ctx, 2, 0x340000u);
    if (flag != 0)
    {
        call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0u, 1u, 1u});
        g.st32(0x339838u, 0);
    }
    retVoid(ctx);
}
