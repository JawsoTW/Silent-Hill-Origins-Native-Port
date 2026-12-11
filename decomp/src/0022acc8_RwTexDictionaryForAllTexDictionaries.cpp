// 0x22ACC8 RwTexDictionaryForAllTexDictionaries(callBack, data) (RenderWare): calls callBack(dict, data) for each
// texture dictionary on the texture module's list (head at the start of the module globals, offset at 0x6B3EA0; a
// dictionary's link is at dict+0x10, next read before each call), stopping when it returns NULL. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x22ACC8, RwTexDictionaryForAllTexDictionaries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t callBack = reg64(ctx, 4), data = reg64(ctx, 5);
    const uint32_t head = g.ld32(0x6B3EA0u) + rw_engine::kGlobals;
    uint32_t link = g.ld32(head);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        setReg(ctx, 4, link - 0x10u);
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
        link = next;
    }
    ret(ctx, 1);
}
