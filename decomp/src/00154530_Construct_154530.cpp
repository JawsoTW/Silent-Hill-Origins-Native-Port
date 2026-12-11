// 0x154530 Construct_154530(obj): the base Construct_13C168 (0x13C168), then this class's fields: clears the words at
// +0x44, +0x9C, +0xA0, +0xA8..+0xB0, +0xDC, +0xE0, +0xF0..+0x108, sets the tables +0x3C = 0x692978 and +0x34 =
// 0x692998, the colours +0xE4 / +0xE8 to 0xFFFFFFFF (memset (0x3124F4)) with +0xEC a copy of +0xE4, clears the
// blocks +0x74 / +0x88 (0x14), +0x4C (0x28), +0xB4 / +0xC0 / +0xD0 (0xC), sets +0xCC = 4/3 and +0xF4 = 5.0, names four
// refs (func_1FE690 (0x1FE690): 0x6B46D0, 0x6B46D8, 0x6B46E0 with 0x6928E0, and 0x6BF050) and adds each to the
// ref list +0x38 (Call1FECD8IfNot701A70 (0x1FF260)(+0x38, ref, 0, 0x8000)), and makes the helper at +0xA4
// (SetVtable6929E0 (0x156790)(func_2023C0 (0x2023C0)(4, 2))). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x154530, Construct_154530, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    for (uint32_t off : {0x44u, 0x9Cu, 0xA0u, 0xA8u, 0xACu, 0xB0u, 0xDCu, 0xE0u, 0xF0u, 0xF4u, 0xF8u, 0xFCu, 0x100u, 0x104u,
                         0x108u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x3C, 0x692978u);
    g.st32(obj + 0x34, 0x692998u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xE4, 0xFF, 4});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xE8, 0xFF, 4});
    g.st32(obj + 0xEC, g.ld32(obj + 0xE4));
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x74, 0, 0x14});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x88, 0, 0x14});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x4C, 0, 0x28});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xB4, 0, 0xC});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xC0, 0, 0xC});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xD0, 0, 0xC});
    g.stf(obj + 0xCC, 4.0f / 3.0f); // 0x3FAAAAAB
    g.stf(obj + 0xF4, 5.0f);

    const uint32_t refs = obj + 0x38;
    const auto addRef = [&](uint32_t ref, uint32_t name, uint32_t group) {
        call(rdram, ctx, runtime, 0x1FE690u, {ref, name, group});
        call(rdram, ctx, runtime, 0x1FF260u, {refs, ref, 0, 0x8000});
    };
    addRef(0x6B46D0u, 0x6928C0u, 0x6928E0u);
    addRef(0x6B46D8u, 0x6928E8u, 0x6928E0u);
    addRef(0x6B46E0u, 0x692908u, 0x6928E0u);
    addRef(0x6BF050u, 0x692928u, 0);
    const uint32_t helper = call(rdram, ctx, runtime, 0x2023C0u, {4, 2});
    g.st32(obj + 0xA4, call(rdram, ctx, runtime, 0x156790u, {helper}));
    ret(ctx, obj);
}
