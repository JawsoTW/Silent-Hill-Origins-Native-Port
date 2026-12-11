// 0x14A338 Construct_14A338(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj), vtables
// +0x3C = 0x691AB8 and +0x34 = 0x691A70, the members at +0x44, +0x4C, +0x54, +0x5C set up (func_1FEF98 (0x1FEF98)),
// +0x68 = +0x70 = 0, +0x6C = +0x64 = 1, +0x74 = -1; the globals 0x6BEEA0, 0x6BEEA8, 0x6BEEB0 set up with func_1FE690
// (0x1FE690)(at, 0x6919F0 / 0x691A08 / 0x691A18, 0 / 0 / 0x691A30), and the first registered on obj + 0x38
// (func_1FF260 (0x1FF260)(.., 0, 0x8000)); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14A338, Construct_14A338, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x691AB8u);
    g.st32(o + 0x34, 0x691A70u);
    for (const uint32_t at : {0x44u, 0x4Cu, 0x54u, 0x5Cu})
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    g.st32(o + 0x68, 0);
    g.st32(o + 0x70, 0);
    g.st32(o + 0x6C, 1);
    g.st32(o + 0x74, 0xFFFFFFFFu);
    g.st32(o + 0x64, 1);
    setReg(ctx, 2, 0xFFFFFFFFu);
    setReg(ctx, 3, 1);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEEA0u, 0x6919F0u, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BEEA0u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEEA8u, 0x691A08u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BEEB0u, 0x691A18u, 0x691A30u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
