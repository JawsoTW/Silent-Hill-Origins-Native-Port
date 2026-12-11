// 0x25D378 UnlinkAndFreeTie(tie): an entry that sits on two lists at once (link A at +0: next +0, prev +4; link B
// at +0xC: next +0xC, prev +0x10; owners at +8 and +0x14). If both owners are set, takes it off both lists and gives
// it back to its free list (the one at RwEngineInstance + the offset in 0x6B3FE8) through memoryFuncs freeListFree.
// Always returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25D378, UnlinkAndFreeTie, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kFreeListOffset = 0x6B3FE8u;
    const uint64_t tie = reg64(ctx, 4);
    const uint32_t t = static_cast<uint32_t>(tie);
    setReg64(ctx, 8, tie);
    if (g.ld32(t + 8u) != 0)
    {
        if (g.ld32(t + 0x14u) != 0)
        {
            g.st32(g.ld32(t + 0x10u), g.ld32(t + 0xCu));
            g.st32(g.ld32(t + 0xCu) + 4u, g.ld32(t + 0x10u));
            g.st32(g.ld32(t + 4u), g.ld32(t));
            g.st32(g.ld32(t) + 4u, g.ld32(t + 4u));
            const uint32_t freeList = g.ld32(rw_engine::kGlobals + g.ld32(kFreeListOffset));
            call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree),
                 {freeList, static_cast<uint32_t>(tie), g.ld32(t), rw_engine::kGlobals});
        }
        else
            setReg(ctx, 7, 0x730000u);
    }
    return ret(ctx, 1);
}
