// 0x153238 Stop_153238(obj): releases the refs 0x6B4350 and 0x6CBCD0 when live (NotifyAndRelease (0x1FF460)
// ({ref, 0})), calls obj's done callback +0xC4(obj, +0xC8, mode: 0 without +0xA4, else 1 / 2 by +0x9C), releases
// 0x6F8880, 0x6F8898 and 0x6F8918 from the holder obj+0x38 (ReleaseRef (0x1FEC30)), clears obj+0x44 and 0x3385F4,
// calls ClearIfZero_339CEC (0x1D75D8), stops the sounds obj+0x60 and, with +0xA4, +0x8C / +0x94 by +0x9C
// (StopSoundGetResult_153F28 (0x153F28)(sound, 0)), and releases the ref 0x6B46C8 when live with {ref, &1}.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x153238, Stop_153238, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t box = frame.at(0), one = frame.at(0x10);
    constexpr uint32_t kEmptyRef = 0x701A70u;
    for (uint32_t slot : {0x6B4350u, 0x6CBCD0u})
    {
        const uint32_t ref = g.ld32(slot);
        if (ref != g.ld32(kEmptyRef) && g.ld32(ref) != 0)
        {
            g.st32(box, ref);
            g.st32(box + 4, 0);
            call(rdram, ctx, runtime, 0x1FF460u, {box});
        }
    }
    const uint32_t done = g.ld32(obj + 0xC4);
    if (done != 0)
    {
        uint32_t mode = 0;
        if (g.ld32(obj + 0xA4) != 0)
            mode = g.ld32(obj + 0x9C) != 0 ? 1u : 2u;
        setReg(ctx, 7, done);
        call(rdram, ctx, runtime, done, {obj, g.ld32(obj + 0xC8), mode});
    }
    const uint32_t holder = obj + 0x38;
    for (uint32_t ref : {0x6F8880u, 0x6F8898u, 0x6F8918u})
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, ref});
    g.st32(obj + 0x44, 0);
    g.st32(0x3385F4u, 0);
    call(rdram, ctx, runtime, 0x1D75D8u);
    call(rdram, ctx, runtime, 0x153F28u, {obj + 0x60, 0});
    if (g.ld32(obj + 0xA4) != 0)
        call(rdram, ctx, runtime, 0x153F28u, {g.ld32(obj + 0x9C) != 0 ? obj + 0x8C : obj + 0x94, 0});
    g.st32(one, 1);
    const uint32_t ref = g.ld32(0x6B46C8u);
    if (ref == g.ld32(kEmptyRef))
        return ret(ctx, 0x6B0000u);
    if (g.ld32(ref) == 0)
        return ret(ctx, 0u);
    g.st32(box, ref);
    g.st32(box + 4, one);
    call(rdram, ctx, runtime, 0x1FF460u, {box});
    retVoid(ctx);
}
