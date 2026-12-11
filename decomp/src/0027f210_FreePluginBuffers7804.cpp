// 0x27F210 FreePluginBuffers7804(obj): frees (memoryFuncs rwfree) and clears the two buffers at +0 / +4 of obj's
// plugin data (obj + the offset at gp - 0x7804), and clears its +8; returns obj.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x27F210, FreePluginBuffers7804, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7804u);
    for (uint32_t at = data; at <= data + 4u; at += 4u)
    {
        const uint32_t block = g.ld32(at);
        setReg(ctx, 4, block);
        setReg(ctx, 3, 0x730000u);
        if (block != 0)
        {
            const uint32_t fn = g.ld32(rw_engine::kFree);
            setReg(ctx, 2, fn);
            call(rdram, ctx, runtime, fn);
            g.st32(at, 0);
        }
    }
    g.st32(data + 8u, 0);
    return ret(ctx, obj);
}
