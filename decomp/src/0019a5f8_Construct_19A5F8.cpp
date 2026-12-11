// 0x19A5F8 Construct_19A5F8(obj): builds the object in place: the base fields (vtables obj+0x34 = 0x6A32D0,
// obj+0x20 = 0x68F7A8, obj+0x3C = 0x6A35D0, all three lists cleared), then the final vtables obj+0x3C / +0x34 =
// 0x699FD8 / 0x699FF8 and obj+0x38 = 1, ClearRef (0x1FEF98) on the refs obj+0x7C / +0x84 / +0x94 / +0x9C / +0xA8
// (+0x90 = 10), the tuning values +0x44..+0x70, and Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, 0x6F8880, 0,
// 0x8000). v0 = obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19A5F8, Construct_19A5F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    // the base part, in the game's store order
    g.st32(obj + 0x34, 0x6A32D0u);
    g.st32(obj + 4, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x20, 0x68F7A8u);
    for (uint32_t off : {0x14u, 0x1Cu, 0x18u, 0x24u, 0x30u, 0x28u, 0x2Cu})
        g.st32(obj + off, 0);
    g.st32(obj + 0x3C, 0x6A35D0u);
    for (uint32_t off : {0x40u, 0x74u, 0x78u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x3C, 0x699FD8u);
    g.st32(obj + 0x34, 0x699FF8u);
    g.st32(obj + 0x38, 1);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x7C});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x84});
    g.st32(obj + 0x8C, 0);
    g.st32(obj + 0x90, 10);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x94});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x9C});
    g.st32(obj + 0xA4, 0);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xA8});
    // the float registers the game loads the constants into (they are still there at the call)
    constexpr uint32_t kFloats[6] = {0x3D23D70Au, 0x3F800000u, 0x459C4000u, 0x3CA3D70Au, 0x3F000000u, 0x42C80000u};
    std::memcpy(ctx->f, kFloats, sizeof kFloats);
    for (uint32_t off : {0xB0u, 0x48u, 0x4Cu})
        g.st32(obj + off, 0);
    g.st32(obj + 0x54, kFloats[4]);
    g.st32(obj + 0x50, kFloats[1]);
    g.st32(obj + 0x68, kFloats[5]);
    g.st32(obj + 0x70, kFloats[2]);
    g.st32(obj + 0x58, 1000);
    g.st32(obj + 0x5C, kFloats[3]);
    g.st32(obj + 0x64, kFloats[0]);
    g.st32(obj + 0x44, static_cast<uint32_t>(-10000));
    g.st32(obj + 0x6C, kFloats[5]);
    g.st32(obj + 0x60, static_cast<uint32_t>(-10000));
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    ret(ctx, obj);
}
