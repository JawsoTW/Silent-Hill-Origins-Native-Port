// 0x1969E8 SetupFromKey_1969E8(obj, name): finds the entry for name (FindFree_1FC700 (0x1FE2A8)(name), then
// FindByKey16 (0x2018F0)(it, &kind, 0, 0)); unless the kind string differs from 0x699B28 (the compare hook at the word
// 0x7310B0 says not 0), obj->+0x1C = 1 and obj->+0 = the entry's +0x18; then BoundsOfPoints (0x222D28)(obj + 4,
// obj->+0->+4, obj->+0->+0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1969E8, SetupFromKey_1969E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    setReg64(ctx, 4, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x1FE2A8u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, frame.at(0));
    setReg(ctx, 7, 0);
    setReg(ctx, 6, 0);
    const uint32_t entry = call(rdram, ctx, runtime, 0x2018F0u);
    const uint32_t compare = g.ld32(0x7310B0u);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, compare);
    if (call(rdram, ctx, runtime, compare, {0x699B28u, g.ld32(frame.at(0))}) == 0)
    {
        const uint32_t data = g.ld32(entry + 0x18);
        g.st32(obj + 0x1C, 1);
        g.st32(obj + 0, data);
    }
    const uint32_t points = g.ld32(obj + 0);
    call(rdram, ctx, runtime, 0x222D28u, {obj + 4, g.ld32(points + 4), g.ld32(points)});
    retVoid(ctx);
}
