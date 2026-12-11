// 0x1654F8 LoadByName_1654F8(obj, name): obj->+0x6AF4 = 0; finds name (FindByKey16 (0x2018F0)(name, &kind, 0, 0)); when
// found and the kind string is 0x693DD0 (the compare hook at the word 0x7310B0 says 0): returns the entry's +0x18->+8
// when set, else func_163890 (0x163890)(obj, entry). Otherwise returns obj + 0x6494.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1654F8, LoadByName_1654F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x40);
    g.st32(obj + 0x6AF4, 0);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 5, frame.at(0));
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x2018F0u);
    const uint64_t entry = reg64(ctx, 2);
    setReg(ctx, 3, 0x730000u);
    if (entry == 0)
    {
        ret(ctx, obj + 0x6494);
        return;
    }
    const uint32_t compare = g.ld32(0x7310B0u);
    setReg(ctx, 2, compare);
    if (call(rdram, ctx, runtime, compare, {0x693DD0u, g.ld32(frame.at(0))}) != 0)
    {
        ret(ctx, obj + 0x6494);
        return;
    }
    const uint32_t loaded = g.ld32(g.ld32(static_cast<uint32_t>(entry) + 0x18) + 8);
    if (loaded != 0)
    {
        ret(ctx, loaded);
        return;
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, entry);
    call(rdram, ctx, runtime, 0x163890u);
    retVoid(ctx);
}
