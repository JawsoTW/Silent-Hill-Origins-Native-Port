// 0x252CB8 ResetPluginData5620(obj): obj's plugin data (obj + the offset at 0x735620): +0 = -1, +8 = 0, and the block
// at +0xC is freed (memoryFuncs rwfree) and cleared when there is one; returns obj.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x252CB8, ResetPluginData5620, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = g.ld32(0x735620u);
    const uint32_t data = obj + offset;
    g.st32(data, 0xFFFFFFFFu);
    const uint32_t block = g.ld32(data + 0xCu);
    g.st32(data + 8u, 0);
    setReg(ctx, 3, offset);
    setReg(ctx, 4, 0xFFFFFFFFu);
    setReg(ctx, 2, block);
    if (block != 0)
    {
        const uint32_t fn = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, 0x730000u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {block});
        g.st32(data + 0xCu, 0);
    }
    return ret(ctx, obj);
}
