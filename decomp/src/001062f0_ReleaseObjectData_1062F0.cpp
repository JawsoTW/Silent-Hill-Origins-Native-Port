// 0x1062F0 ReleaseObjectData_1062F0(obj, owner): a callback (registered at 0x106990; funcs2 starts it 4 words early
// at
// 0x1062E0, a dead tail). For obj's data +0x18: clears its plugin array (GetOrCreatePluginArray_27F108, the count
// from GetPluginObjectFirstWord_27E428) and frees its resource +0x58 (ResourceEntryFree_24CD58). An owner not yet
// done (+0x4B4 clear) goes to state 3 (SetState4B8To3_106AC0). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1062F0, ReleaseObjectData_1062F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), owner = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    if (obj == 0)
    {
        ret(ctx, obj);
        return;
    }
    const uint32_t data = g.ld32(obj + 0x18);
    if (data != 0)
    {
        const uint32_t count = call(rdram, ctx, runtime, 0x27E428u, {data});
        const uint32_t words = call(rdram, ctx, runtime, 0x27F108u, {obj});
        uint32_t i = 0;
        setReg(ctx, 4, 0);
        for (; i < count; ++i)
            g.st32(words + 4 * i, 0);
        if (count != 0)
        {
            setReg(ctx, 4, i);
            setReg(ctx, 3, words + 4 * i);
            setReg(ctx, 2, 0);
        }
        const uint32_t resource = g.ld32(data + 0x58);
        if (resource != 0)
        {
            call(rdram, ctx, runtime, 0x24CD58u, {resource});
            g.st32(data + 0x58, 0);
        }
    }
    if (owner != 0 && g.ld32(owner + 0x4B4) == 0)
        call(rdram, ctx, runtime, 0x106AC0u, {owner});
    ret(ctx, obj);
}
