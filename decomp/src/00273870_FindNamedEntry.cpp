// 0x273870 FindNamedEntry(name): walks the list starting at the pointer at 0x7053C8 (next +0, name +0xC) and returns
// the first entry whose name compares equal (RenderWare's string compare, RwEngineInstance +0xF0, returning 0), or
// NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x273870, FindNamedEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t name = reg64(ctx, 4);
    for (uint32_t entry = g.ld32(0x7053C8u); entry != 0; entry = g.ld32(entry))
    {
        const uint32_t compare = g.ld32(rw_engine::kGlobals + 0xF0u);
        setReg(ctx, 2, compare);
        setReg64(ctx, 4, name);
        setReg(ctx, 5, g.ld32(entry + 0xCu));
        call(rdram, ctx, runtime, compare);
        if (reg64(ctx, 2) == 0)
            return ret(ctx, entry);
    }
    ret(ctx, 0);
}
