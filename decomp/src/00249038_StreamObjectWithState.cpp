// 0x249038 StreamObjectWithState(object, userData, resolveFirst): when resolveFirst and the context at gp-0x7AE4
// has +0x18 set, resolves it first (0x2496A0). Then fills the global stream state at 0x735600 (object, ok = 1,
// userData at +0x10, 0x249008() at +0x14), clears object+0x10 and calls object's handler (vtable +4 of the
// object at object+8) with (that object, &state+0x10); a 0 result clears ok. If object+0x10 is now 2 or more it is
// set to 2 and 0x24F9A0(object+0x14) runs. Clears the state and returns object when ok, else NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249038, StreamObjectWithState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), userData = arg(ctx, 1);
    if (reg64(ctx, 6) != 0) {
        const uint32_t context = g.ld32(reg(ctx, 28) - 0x7AE4u);
        setReg(ctx, 4, context);
        if (g.ld32(context + 0x18u) != 0)
            call(rdram, ctx, runtime, 0x2496A0u);
    }
    const uint32_t state = 0x735600u;
    g.st32(state, object);
    g.st32(state + 8u, 1);
    g.st32(state + 0x10u, userData);
    g.st32(state + 0x14u, call(rdram, ctx, runtime, 0x249008u));
    g.st32(object + 0x10u, 0);
    const uint32_t handlerObject = g.ld32(object + 8u);
    if (call(rdram, ctx, runtime, g.ld32(g.ld32(handlerObject) + 4u), {handlerObject, state + 0x10u}) == 0)
        g.st32(state + 8u, 0);
    if (g.ld32(object + 0x10u) >= 2) {
        g.st32(object + 0x10u, 2);
        call(rdram, ctx, runtime, 0x24F9A0u, {g.ld32(object + 0x14u)});
    }
    const uint32_t ok = g.ld32(state + 8u);
    g.st32(state, 0);
    g.st32(state + 0x10u, 0);
    g.st32(state + 0x14u, 0);
    setReg(ctx, 3, ok);
    return ret(ctx, ok != 0 ? object : 0);
}
