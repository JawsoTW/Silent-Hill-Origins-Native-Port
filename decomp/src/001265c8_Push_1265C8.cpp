// 0x1265C8 Push_1265C8(obj, hit, a2, f12): only for an amount f12 of at least 0.001: the hit's point (+0x7C) and
// direction (+0x24) are taken (the direction also to +0xE00); when the body obj + 0x44 says no to its method +0x50,
// the
// method obj+0x34/+0xD0 (obj, 0, &point, a2, 0, f12) runs, else the body's +0xE0 (&point); then the body's +0x100
// (&point,
// &direction, its +0x50 again) and its result is returned (the hit when the amount is too small).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1265C8, Push_1265C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), hit = arg(ctx, 1), a2 = arg(ctx, 2);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0x80);
    const uint32_t point = frame.at(0), dir = frame.at(0x10);
    ctx->f[0] = asFloat(0x3A83126Fu); // 0.001
    if (setCC(ctx, FPU_C_OLT_S(amount, ctx->f[0])))
    {
        ret(ctx, hit);
        return;
    }
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(point + i, g.ld32(hit + 0x7C + i));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(dir + i, g.ld32(hit + 0x24 + i));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0xE00 + i, g.ld32(dir + i));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(hit + 0x28)) << 32 | g.ld32(hit + 0x24)); // left by the 64-bit copy
    const uint32_t body = obj + 0x44;
    const uint32_t vtableAsk = g.ld32(body + 0x4);
    const int32_t deltaAsk = static_cast<int16_t>(g.ld16(vtableAsk + 0x50));
    const uint32_t methodAsk = g.ld32(vtableAsk + 0x54);
    setReg(ctx, 3, vtableAsk);
    setReg(ctx, 2, methodAsk);
    call(rdram, ctx, runtime, methodAsk, {body + deltaAsk, body});
    if (reg(ctx, 2) == 0)
    {
        ctx->f[12] = amount;
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xD0));
        const uint32_t method = g.ld32(vtable + 0xD4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta, 0, point, a2, 0});
    }
    else
    {
        const uint32_t vtable = g.ld32(body + 0x4);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xE0));
        const uint32_t method = g.ld32(vtable + 0xE4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {body + delta, point});
    }
    const uint32_t vt = g.ld32(body + 4);
    const uint32_t target = body + static_cast<int16_t>(g.ld16(vt + 0x100));
    const uint32_t vtableLen = g.ld32(body + 0x4);
    const int32_t deltaLen = static_cast<int16_t>(g.ld16(vtableLen + 0x50));
    const uint32_t methodLen = g.ld32(vtableLen + 0x54);
    setReg(ctx, 3, vtableLen);
    setReg(ctx, 2, methodLen);
    call(rdram, ctx, runtime, methodLen, {body + deltaLen});
    const uint32_t len = reg(ctx, 2);
    const uint32_t push = g.ld32(vt + 0x104);
    setReg(ctx, 3, push);
    (static_cast<void>(call(rdram, ctx, runtime, push, {target, point, dir, len})), retVoid(ctx));
}
