// 0x12B7A8 SetFlagByName_12B7A8(obj, name, f12, f13, f14): func_124920 (0x124920)(obj + 0x40); then by the name
// (func_197160 (0x197160)): 0x68C968 (only when the method +0x84/+0x50 says yes) sets +0x2D14 = 1, 0x68C978 sets
// +0x2BCC =
// 1, 0x68C988 clears +0x2BC8 and +0x2BCC, 0x68C998 sets +0x2BEC = 1, and 0x68C9A8 sets the slot int(f13) (below 3;
// 0x1C
// bytes from +0x27DC) to whether f14 is not 0.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x12B7A8, SetFlagByName_12B7A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const float slotF = ctx->f[13], on = ctx->f[14];
    call(rdram, ctx, runtime, 0x124920u, {obj + 0x40});
    const uint32_t self = obj + 0x84;
    const uint32_t vtable = g.ld32(self + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x50));
    const uint32_t method = g.ld32(vtable + 0x54);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {self + delta, self});
    if (reg(ctx, 2) != 0 && call(rdram, ctx, runtime, 0x197160u, {name, 0x68C968u}) != 0)
    {
        g.st32(obj + 0x2D14, 1);
        ret(ctx, 1);
        return;
    }
    if (call(rdram, ctx, runtime, 0x197160u, {name, 0x68C978u}) != 0)
    {
        g.st32(obj + 0x2BCC, 1);
        ret(ctx, 1);
        return;
    }
    uint32_t v0 = call(rdram, ctx, runtime, 0x197160u, {name, 0x68C988u});
    if (v0 != 0)
    {
        g.st32(obj + 0x2BC8, 0);
        g.st32(obj + 0x2BCC, 0);
        ret(ctx, v0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x197160u, {name, 0x68C998u}) != 0)
    {
        g.st32(obj + 0x2BEC, 1);
        ret(ctx, 1);
        return;
    }
    if (call(rdram, ctx, runtime, 0x197160u, {name, 0x68C9A8u}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = 0.0f;
    const int32_t slot = cvtWS(slotF);
    ctx->f[1] = asFloat(static_cast<uint32_t>(slot));
    const uint32_t value = setCC(ctx, FPU_C_EQ_S(on, ctx->f[0])) ? 0u : 1u;
    if (slot >= 3)
    {
        ret(ctx, 0x1C);
        return;
    }
    const uint32_t at = obj + static_cast<uint32_t>(slot) * 0x1C;
    g.st32(at + 0x27DC, value);
    ret(ctx, at);
}
