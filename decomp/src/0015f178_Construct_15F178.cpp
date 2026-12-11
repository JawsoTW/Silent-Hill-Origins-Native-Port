// 0x15F178 Construct_15F178(obj): Construct_13C168 (0x13C168)(obj), the vtables +0x3C / +0x34 = 0x693530 /
// 0x693550, clears the state words, sets the tuning values (+0x54 = 1500, floats +0x58..+0xAC and +0x90),
// Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, 0x6F8880, 0, 0x8000) and pushes obj on the list 0x338644 (obj+0x44 =
// the old head). v0 = obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15F178, Construct_15F178, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    for (uint32_t off : {0x50u, 0xB4u, 0x88u, 0x8Cu, 0x94u, 0x98u, 0x6Cu, 0x70u, 0x4Cu})
        g.st32(obj + off, 0);
    g.st32(obj + 0x3C, 0x693530u);
    g.st32(obj + 0x34, 0x693550u);
    g.st32(obj + 0x54, 1500);
    // the float registers the game loads the constants into (they are still there at the call)
    struct Tuning { uint32_t off; int reg; uint32_t bits; };
    constexpr Tuning kTuning[] = {
        {0x58, 12, 0x41500000u}, {0x5C, 13, 0x40400000u}, {0x64, 11, 0x3E99999Au}, {0x60, 10, 0x41C80000u},
        {0x9C, 8, 0x3F266666u},  {0xA0, 14, 0x3F800000u}, {0xA4, 9, 0x3F333333u},  {0xA8, 7, 0x3E6B851Fu},
        {0xAC, 6, 0x3EBD70A4u},  {0x68, 5, 0x3F400000u},  {0x74, 0, 0x40800000u},  {0x78, 1, 0x400CCCCDu},
        {0x7C, 2, 0x41A00000u},  {0x80, 3, 0x3E4CCCCDu},  {0x84, 4, 0x3F000000u},  {0x90, 14, 0x3F800000u},
    };
    for (const Tuning &t : kTuning)
    {
        g.st32(obj + t.off, t.bits);
        std::memcpy(&ctx->f[t.reg], &t.bits, 4);
    }
    setReg(ctx, 8, 1500);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    constexpr uint32_t kList = 0x338644u;
    g.st32(obj + 0x44, g.ld32(kList));
    g.st32(kList, obj);
    ret(ctx, obj);
}
