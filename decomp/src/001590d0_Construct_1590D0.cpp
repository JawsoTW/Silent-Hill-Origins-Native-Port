// 0x1590D0 Construct_1590D0(obj, src): Construct_13B6A8 (0x13B6A8)(obj, src), the vtables +0x3C / +0x84 / +0x34 /
// +0x48 = 0x692E40 / 0x692CE0 / 0x692E60 / 0x692D20, ClearRef (0x1FEF98)(obj+0xD8), Call1FECD8IfNot701A70 (0x1FF260)
// (obj+0x38, 0x6F8880, 0, 0x8000), finds the clump named 0x692C60 in src (FindInChunks (0x1FE338)), resets the
// state fields, the matrix obj+0x220 to identity-like values (sets the 0x20003 flags in +0x22C) and +0x2D0..+0x2D8,
// visits the clump's atomics with 0x15A468 (RpClumpForAllAtomics (0x255168)(clump, 0x15A468, obj)), calls
// func_159238 (0x159238)(obj) when +0x274 got set and keeps Attach24A160With1DE650 (0x1DE368)(clump) in +0x27C.
// v0 = obj.
#include "ps2x_decomp.h"

#include "upper_fpu.h"

PS2X_DECOMP(0x1590D0, Construct_1590D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13B6A8u);
    g.st32(obj + 0x3C, 0x692E40u);
    g.st32(obj + 0x84, 0x692CE0u);
    g.st32(obj + 0x34, 0x692E60u);
    g.st32(obj + 0x48, 0x692D20u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xD8});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    setReg64(ctx, 4, src);
    setReg(ctx, 5, 0x692C60u);
    const uint32_t clump = call(rdram, ctx, runtime, 0x1FE338u);
    g.st32(obj + 0x364, 0);
    g.stf(obj + 0x368, ps2x_decomp_fpu::fbits(0x3E4CCCCDu));
    g.st32(obj + 0x26C, 1);
    for (uint32_t off : {0x35Cu, 0x394u, 0x398u, 0x39Cu, 0x274u, 0x2A0u, 0x2A4u})
        g.st32(obj + off, 0);
    const uint32_t m = obj + 0x220;
    for (uint32_t off : {0x28u, 0x14u, 0x0u})
        g.stf(m + off, 1.0f);
    for (uint32_t off : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x34u, 0x38u, 0x30u})
        g.stf(m + off, 0.0f);
    g.st32(m + 0xC, g.ld32(m + 0xC) | 0x20003u);
    for (uint32_t off : {0x2D0u, 0x2D8u, 0x2D4u})
        g.stf(obj + off, 0.0f);
    call(rdram, ctx, runtime, 0x255168u, {clump, 0x15A468u, obj});
    if (g.ld32(obj + 0x274) != 0)
        call(rdram, ctx, runtime, 0x159238u, {obj});
    g.st32(obj + 0x27C, call(rdram, ctx, runtime, 0x1DE368u, {clump}));
    ret(ctx, obj);
}
