// 0x141D00 Construct_141D00(obj): a constructor: the base constructor func_140110 (0x140110)(obj), vtables
// +0x3C = 0x690AB8 and +0x34 = 0x690AD8, the members at +0x54, +0x5C, +0x64 set up (func_1FEF98 (0x1FEF98)), then
// vtables 0x690C70 / 0x690C90, the member at +0x6C, +0x98 = +0x9C = 0, the messages 0x6B46A0, 0x6BF880, 0x6B4500,
// 0x6B4508 registered on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)), +0x80 = +0x84 = 0 and +0x88 = 0.1f;
// returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x141D00, Construct_141D00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x140110u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x690AB8u);
    g.st32(o + 0x34, 0x690AD8u);
    for (const uint32_t at : {0x54u, 0x5Cu, 0x64u})
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    g.st32(o + 0x3C, 0x690C70u);
    g.st32(o + 0x34, 0x690C90u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x6C});
    g.st32(o + 0x98, 0);
    g.st32(o + 0x9C, 0);
    for (const uint32_t msg : {0x6B46A0u, 0x6BF880u, 0x6B4500u, 0x6B4508u})
        call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, msg, 0, 0x8000});
    ctx->f[0] = 0.1f;
    g.st32(o + 0x80, 0);
    g.stf(o + 0x88, 0.1f);
    g.st32(o + 0x84, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
