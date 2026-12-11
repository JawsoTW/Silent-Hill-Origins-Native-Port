// 0x27F108 GetOrCreatePluginArray(object): the object's plugin array (object + the offset at gp - 0x7804); when not
// made yet, allocates 4 bytes for each of the 0x27E428(object +0x18) entries (RwEngineInstance malloc 0x7310D0, hint
// 0x30122) and zeroes it (memset), or on failure reports RwError {0x122, _rwerror(0x80000013, bytes)} (0x24A120,
// 0x24A068). Returns the array (0 on failure).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F108, GetOrCreatePluginArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the RwError record is at its +0
    const uint32_t object = arg(ctx, 0);
    const uint32_t slot = object + g.ld32(reg(ctx, 28) - 0x7804u);
    if (g.ld32(slot) != 0)
        return ret(ctx, g.ld32(slot));
    const uint32_t bytes = call(rdram, ctx, runtime, 0x27E428u, {g.ld32(object + 0x18u)}) << 2;
    const uint32_t array = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {bytes, 0x30122});
    g.st32(slot, array);
    if (array != 0)
        call(rdram, ctx, runtime, 0x3124F4u, {array, 0, bytes});
    else
    {
        g.st32(stackFrame.at(0), 0x122);
        g.st32(stackFrame.at(4), call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes}));
        call(rdram, ctx, runtime, 0x24A068u, {stackFrame.at(0)});
    }
    return ret(ctx, g.ld32(slot));
}
