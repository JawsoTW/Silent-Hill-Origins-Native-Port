// 0x18BD88 ReleaseSceneEntry_18BD88(obj): RemoveFromSceneList_1920F0 (0x1920F0)(obj); with the current object from
// func_1F48D0 (0x1F48D0)(), func_1F4F58 (0x1F4F58)(it, 0x698F50, 0) and Call1F4EE0ByName (0x1F4E98)(that, obj->+0xC0,
// 1) find an entry; its virtual method (vtable +0x24, int16 delta at +8, method at +0xC)(entry + delta, 3, entry) runs
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18BD88, ReleaseSceneEntry_18BD88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1920F0u);
    const uint32_t name = g.ld32(obj + 0xC0);
    call(rdram, ctx, runtime, 0x1F48D0u); // a0 left as the call before left it
    const uint64_t current = reg64(ctx, 2);
    setReg(ctx, 5, 0x698F50u);
    if (current == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, current);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x1F4F58u);
    const uint64_t found = reg64(ctx, 2);
    setReg(ctx, 6, 1);
    if (found == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, found);
    setReg(ctx, 5, name);
    const uint32_t entry = call(rdram, ctx, runtime, 0x1F4E98u);
    setReg(ctx, 6, entry);
    setReg(ctx, 5, 3);
    if (entry == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(entry + 0x24);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 8));
    const uint32_t method = g.ld32(vtable + 0xC);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {entry + delta, 3, entry});
    retVoid(ctx);
}
