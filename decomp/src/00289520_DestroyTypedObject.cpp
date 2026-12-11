// 0x289520 DestroyTypedObject(object): runs the type's destroy handler (type +0, jump table 0x6ACDA0 in the game:
// 1 -> 0x28B770, 2 -> 0x28D2B0, 3 -> 0x289AD0, 4 -> 0x290E70; 0 and 5 up: none, result 0) and gives the object back
// to the free list at 0x7068DC (RwEngineInstance + 0x11C, 0x7310E4); returns the handler's result (0 for no object).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x289520, DestroyTypedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    if (object == 0)
        return ret(ctx, 0);
    static const uint32_t kHandler[5] = {0, 0x28B770u, 0x28D2B0u, 0x289AD0u, 0x290E70u};
    const uint32_t type = g.ld32(object);
    uint32_t result = 0;
    if (type < 5u && kHandler[type] != 0)
    {
        setReg(ctx, 3, 0x6ACDA0u + type * 4u);
        result = call(rdram, ctx, runtime, kHandler[type], {object});
    }
    call(rdram, ctx, runtime, g.ld32(0x7310E4u), {g.ld32(0x7068DCu), object});
    return ret(ctx, result);
}
