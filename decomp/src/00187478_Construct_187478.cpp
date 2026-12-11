// 0x187478 Construct_187478(obj): Construct_13C168 (0x13C168)(obj), the vtables +0x3C / +0x34 = 0x698978 / 0x698930,
// ClearRef (0x1FEF98) on obj+0x44 / +0x4C, clears +0x64..+0x70, sets up the static refs 0x6CBCF0 / 0x6CBCF8 /
// 0x6CBD08 / 0x6CBD00 / 0x6CBD10 (func_1FE690 (0x1FE690)(ref, name, group)), registers 0x6CBCF8 / 0x6CBD08 /
// 0x6CBD10 with the holder obj+0x38 (Call1FECD8IfNot701A70 (0x1FF260)) and sets the state words +0x54..+0x94.
// v0 = obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x187478, Construct_187478, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const uint32_t holder = obj + 0x38;
    constexpr uint32_t kGroup = 0x6987B0u;
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    g.st32(obj + 0x3C, 0x698978u);
    g.st32(obj + 0x34, 0x698930u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x4C});
    for (uint32_t off : {0x64u, 0x68u, 0x6Cu, 0x70u})
        g.st32(obj + off, 0);
    struct StaticRef { uint32_t ref, name, group; };
    constexpr StaticRef kRefs[] = {{0x6CBCF0u, 0x6987A0u, kGroup},     {0x6CBCF8u, 0x6987C0u, kGroup},
                                   {0x6CBD08u, 0x6987C8u, 0x6987D8u}, {0x6CBD00u, 0x6987E0u, kGroup},
                                   {0x6CBD10u, 0x6987E8u, 0x6987F8u}};
    for (const StaticRef &r : kRefs)
        call(rdram, ctx, runtime, 0x1FE690u, {r.ref, r.name, r.group});
    call(rdram, ctx, runtime, 0x1FF260u, {holder, 0x6CBCF8u, kGroup, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {holder, 0x6CBD08u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {holder, 0x6CBD10u, 0, 0x8000});
    g.st32(obj + 0x60, 1);
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0x58, 1);
    for (uint32_t off : {0x5Cu, 0x74u, 0x78u, 0x7Cu, 0x94u, 0x88u, 0x8Cu, 0x90u})
        g.st32(obj + off, 0);
    ret(ctx, obj);
}
