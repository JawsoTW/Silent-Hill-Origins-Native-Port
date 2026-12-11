// 0x156AC8 Construct_156AC8(obj): Construct_13C168 (0x13C168)(obj), ReturnArg0_1E4928 (0x1E4928)(obj+0x44), the
// vtables +0x3C / +0x34 = 0x692AA8 / 0x692AC8, ClearRef (0x1FEF98) on the refs obj+0xA8 / +0xB0, the tuning floats
// +0x54..+0x9C, clears the state words, makes obj the current one (0x338608) and SetWord (0x1FEFE0)(ref, 0) on both
// refs. v0 = obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x156AC8, Construct_156AC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t refA = obj + 0xA8, refB = obj + 0xB0;
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    call(rdram, ctx, runtime, 0x1E4928u, {obj + 0x44});
    g.st32(obj + 0x3C, 0x692AA8u);
    g.st32(obj + 0x34, 0x692AC8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {refA});
    call(rdram, ctx, runtime, 0x1FEF98u, {refB});
    // the float registers the game loads the constants into (they are still there at the next call)
    struct Tuning { uint32_t off; int reg; uint32_t bits; };
    constexpr Tuning kTuning[] = {
        {0x54, 13, 0x3F79999Au}, {0x5C, 12, 0x3E99999Au}, {0x60, 11, 0x3DCCCCCDu}, {0x64, 0, 0xBDCCCCCDu},
        {0x78, 1, 0x3FC00000u},  {0x7C, 2, 0x40000000u},  {0x80, 3, 0x40200000u},  {0x84, 4, 0x40400000u},
        {0x88, 5, 0xBCF5C28Fu},  {0x8C, 6, 0x3CA3D70Au},  {0x90, 7, 0xBC23D70Au},  {0x94, 8, 0x3CF5C28Fu},
        {0x98, 9, 0x3F800000u},  {0x9C, 10, 0x3F000000u},
    };
    for (const Tuning &t : kTuning)
    {
        g.st32(obj + t.off, t.bits);
        std::memcpy(&ctx->f[t.reg], &t.bits, 4);
    }
    for (uint32_t off : {0x4Cu, 0x50u, 0x58u, 0x68u, 0x6Cu, 0x70u, 0x74u})
        g.st32(obj + off, 0);
    g.st32(0x338608u, obj);
    call(rdram, ctx, runtime, 0x1FEFE0u, {refA, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {refB, 0});
    ret(ctx, obj);
}
