// 0x152358 Construct_152358(obj): Construct_13C168 (0x13C168)(obj), clears +0x44 / +0x48, the vtables +0x3C / +0x34
// = 0x692580 / 0x6925A0, clears +0x4C (4 bytes) and +0x50 (0x100 bytes) (memset (0x3124F4)), sets up the static refs
// 0x6BEFE8 / 0x6BEFF0 / 0x6B4548 (func_1FE690 (0x1FE690)(ref, name 0x692530 / 0x692548 / 0x692560, 0 / 0 /
// 0x692578)) and registers 0x6B4548, 0x6F8918 (twice), 0x6F8880, 0x6BEFF8, 0x6BEFE8 and 0x6BEFF0 with the holder
// obj+0x38 (Call1FECD8IfNot701A70 (0x1FF260)(holder, ref, 0, 0 or 0x8000)). v0 = obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x152358, Construct_152358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t holder = obj + 0x38;
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x48, 0);
    g.st32(obj + 0x3C, 0x692580u);
    g.st32(obj + 0x34, 0x6925A0u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x4C, 0, 4});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x50, 0, 0x100});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEFE8u, 0x692530u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEFF0u, 0x692548u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B4548u, 0x692560u, 0x692578u});
    struct Registration { uint32_t ref, flags; };
    constexpr Registration kRefs[] = {{0x6B4548u, 0},      {0x6F8918u, 0},      {0x6F8918u, 0},      {0x6F8880u, 0x8000},
                                      {0x6BEFF8u, 0x8000}, {0x6BEFE8u, 0x8000}, {0x6BEFF0u, 0x8000}};
    for (const Registration &r : kRefs)
        call(rdram, ctx, runtime, 0x1FF260u, {holder, r.ref, 0, r.flags});
    ret(ctx, obj);
}
