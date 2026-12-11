// 0x25C0F0 ForAllClumpsInCurrentWorld(callBack, data) (RenderWare): walks the clump list of the current world
// (RwEngineInstance's second word, list head at world+0x3C, a clump's link at clump+0x34, next read first) and calls
// callBack(clump, data) for each (skipping a NULL clump), stopping when it returns NULL. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25C0F0, ForAllClumpsInCurrentWorld, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t callBack = reg64(ctx, 4), data = reg64(ctx, 5);
    const uint32_t world = g.ld32(rw_engine::kGlobals + 4u);
    setReg(ctx, 3, world);
    const uint32_t head = world + 0x3Cu;
    uint32_t link = g.ld32(head);
    setReg(ctx, 4, link);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        const uint32_t clump = link - 0x34u;
        setReg(ctx, 4, clump);
        if (clump != 0)
        {
            setReg64(ctx, 5, data);
            call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
            if (reg64(ctx, 2) == 0)
                return ret(ctx, 1);
        }
        link = next;
        setReg(ctx, 4, next);
    }
    ret(ctx, 1);
}
