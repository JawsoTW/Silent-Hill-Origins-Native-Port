// 0x179A18 HandleMessage_179A18(obj, msg): msg = {id, data}. The id at 0x6F8910 renders: with +0x28 set
// func_179C80 (0x179C80)(obj, data), otherwise one camera update of data->+0xC (RwCameraBeginUpdate 0x224E88,
// func_1D8340 0x1D8340, RwCameraEndUpdate 0x224E68); then the countdown +0x30 goes down by 1, or at 0 copies +0x2C
// into +0x28. The id at 0x6F8880 steps the nodes (ForEachNodeB4Float (0x17B050)(obj) with data->+8 as f12), the id
// at 0x6F8908 calls func_179DA0 (0x179DA0)(obj), and the id at 0x701A90 removes the item data->+8
// (RemoveItem_178D98 (0x178D98)(it, data->+4)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x179A18, HandleMessage_179A18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t data = g.ld32(msg + 4); // read once, before anything runs
    setReg(ctx, 5, 0x700000u);
    if (g.ld32(msg) == g.ld32(0x6F8910u))
    {
        if (g.ld32(obj + 0x28) != 0)
            call(rdram, ctx, runtime, 0x179C80u, {obj, data});
        else if (call(rdram, ctx, runtime, 0x224E88u, {g.ld32(data + 0xC)}) != 0)
        {
            call(rdram, ctx, runtime, 0x1D8340u);
            call(rdram, ctx, runtime, 0x224E68u, {g.ld32(data + 0xC)});
        }
        if (const uint32_t countdown = g.ld32(obj + 0x30); countdown != 0)
            g.st32(obj + 0x30, countdown - 1);
        else
            g.st32(obj + 0x28, g.ld32(obj + 0x2C));
    }
    if (g.ld32(msg) == g.ld32(0x6F8880u))
    {
        ctx->f[12] = g.ldf(data + 8);
        call(rdram, ctx, runtime, 0x17B050u, {obj});
    }
    if (g.ld32(msg) == g.ld32(0x6F8908u))
        call(rdram, ctx, runtime, 0x179DA0u, {obj});
    setReg(ctx, 2, 0x700000u);
    if (g.ld32(msg) != g.ld32(0x701A90u))
        return retVoid(ctx);
    const uint32_t now = g.ld32(msg + 4);
    setReg(ctx, 2, now);
    if (const uint32_t item = g.ld32(now + 8); item != 0)
        call(rdram, ctx, runtime, 0x178D98u, {item, g.ld32(now + 4)});
    retVoid(ctx);
}
