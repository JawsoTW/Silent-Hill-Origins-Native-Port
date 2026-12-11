// 0x17C6C8 Construct_17C6C8(obj): obj+0 = 1, +4 = the vtable 0x697358, +8 = 0, ClearTable338760 (0x17CFD8), then
// sets the ten static names 0x6BF8E8 ... 0x6BF930 (func_1FE690 (0x1FE690)(name, text, 0x697170); 0x6BF920 before
// 0x6BF918), takes the refs 0x6BF928, 0x6BF930 and 0x6BF880 into obj (Call1FECD8IfNot701A70 (0x1FF260)(obj, name, 0,
// 0x8000)) and ends with ClearTable338760Once (0x17CCB0)(obj). v0 = obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17C6C8, Construct_17C6C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    static const uint32_t kNames[10][2] = {
        {0x6BF8E8u, 0x697158u}, {0x6BF8F0u, 0x697180u}, {0x6BF8F8u, 0x697198u}, {0x6BF900u, 0x6971B0u},
        {0x6BF908u, 0x6971D0u}, {0x6BF910u, 0x6971E8u}, {0x6BF920u, 0x697200u}, {0x6BF918u, 0x697218u},
        {0x6BF928u, 0x697230u}, {0x6BF930u, 0x697248u}};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    g.st32(obj + 8, 0);
    g.st32(obj + 0, 1);
    g.st32(obj + 4, 0x697358u);
    setReg(ctx, 2, 0x697358u);
    setReg(ctx, 3, 1);
    call(rdram, ctx, runtime, 0x17CFD8u);
    for (const auto &name : kNames)
        call(rdram, ctx, runtime, 0x1FE690u, {name[0], name[1], 0x697170u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF928u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF930u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF880u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x17CCB0u, {obj});
    ret(ctx, obj);
}
