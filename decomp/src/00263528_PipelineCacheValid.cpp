// 0x263528 PipelineCacheValid(obj): 1 when obj has no pipeline (+0x78), or its cached entry (the word at obj + the
// offset at gp - 0x6EBC) is set and has the pipeline's id (short at +4); else looks it up with 0x264E90(the cache
// word's address, id) and returns 1 when the result's first word is set, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x263528, PipelineCacheValid, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t pipeline = g.ld32(obj + 0x78u);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x6EBCu);
    setReg(ctx, 3, pipeline);
    setReg(ctx, 2, offset);
    if (pipeline == 0)
        return ret(ctx, 1);
    const uint32_t slot = obj + offset;
    const uint32_t cached = g.ld32(slot);
    setReg(ctx, 6, offset);
    setReg(ctx, 5, slot);
    if (cached != 0)
    {
        const uint32_t id = g.ld16(pipeline + 4u);
        const uint32_t cachedId = g.ld32(cached);
        setReg(ctx, 3, id);
        if (cachedId == id)
        {
            setReg(ctx, 3, cached); // the original re-reads the cache word (non-zero here)
            return ret(ctx, 1);
        }
    }
    const uint32_t pipeline2 = g.ld32(obj + 0x78u);
    setReg(ctx, 2, pipeline2);
    call(rdram, ctx, runtime, 0x264E90u, {slot, g.ld16(pipeline2 + 4u)});
    const uint32_t first = g.ld32(reg(ctx, 2));
    setReg(ctx, 3, first);
    return ret(ctx, first != 0 ? 1u : 0u);
}
