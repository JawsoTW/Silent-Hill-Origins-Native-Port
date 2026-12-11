// 0x16C180 HandleMessage_16C180(obj, msg): after the base DoNothing_13C2F0 (0x13C2F0), the message id *msg turns
// obj+0xF8 on (id obj+0xFC, logging 0x694950 with VarArgsStub16A060 (0x16A060)) or off (id obj+0x104, logging
// 0x694970); the id of the object behind obj+0x44 copies the vector at msg+4 (+4..+0xF) to obj+0x58. The id obj+0x50
// with +0xF8 on logs VarArgsStub1691F0 (0x1691F0)(2, 0x694990, 0, id ? id+0x14 : 0) and, unless +0xF0 is set and the
// float msg+4 is not above 0.2, runs ModuleHookC (0x24EBE8)(sp, obj+0x58, 1, obj+0xB0); with all three answers inside
// (-0.5, 0.5) it fires the vtable entry at obj+0x34 (+0x40 offset, +0x44 function) with the ref obj+0x48, releases what
// that leaves (NotifyAndRelease (0x1FF460)), logs (4, 0x6949B8, 0, *(obj+0x48) ? its +0x14 : 0) and, with +0xF4 set
// and +0xF0 set, clears msg+4. Returns the value left in v0 (0x690000 from a lui on one path).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x16C180, HandleMessage_16C180, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    if (g.ld32(msg) == g.ld32(obj + 0xFC))
    {
        call(rdram, ctx, runtime, 0x16A060u, {0x694950u, 0});
        g.st32(obj + 0xF8, 1);
    }
    if (g.ld32(msg) == g.ld32(obj + 0x104))
    {
        call(rdram, ctx, runtime, 0x16A060u, {0x694970u, 0});
        g.st32(obj + 0xF8, 0);
    }
    const uint32_t target = g.ld32(obj + 0x44);
    if (target != 0 && g.ld32(msg) == g.ld32(target))
    {
        const uint32_t data = g.ld32(msg + 4);
        if (data != 0)
        {
            g.stu64(obj + 0x58, g.ldu64(data + 4));
            g.st32(obj + 0x60, g.ld32(data + 0xC));
        }
    }
    const uint32_t watched = g.ld32(obj + 0x50);
    const uint32_t id = g.ld32(msg);
    if (id != watched)
        return ret(ctx, watched);
    if (g.ld32(obj + 0xF8) == 0)
        return ret(ctx, 0x690000u); // the lui left in v0
    call(rdram, ctx, runtime, 0x1691F0u, {2, 0x694990u, 0, id != 0 ? g.ld32(id + 0x14) : 0});

    uint32_t clear = 0;
    const uint32_t gated = g.ld32(obj + 0xF0);
    // PS2RECOMP-QUIRK: c.lt.s goes through the recompiler's FPU helpers.
    if (gated != 0)
    {
        ctx->f[0] = fbits(0x3E4CCCCDu); // 0.2
        clear = msg + 4;
        if (!lt_s(ctx->f[0], g.ldf(msg + 4)))
            return ret(ctx, gated);
    }
    const uint32_t out = frame.at(0);
    const uint32_t hooked = call(rdram, ctx, runtime, 0x24EBE8u, {out, obj + 0x58, 1, obj + 0xB0});
    ctx->f[0] = g.ldf(out);
    if (!lt_s(ctx->f[0], 0.5f))
        return ret(ctx, hooked);
    const float x = ctx->f[0];
    ctx->f[0] = g.ldf(out + 4);
    if (!lt_s(-0.5f, x) || !lt_s(ctx->f[0], 0.5f))
        return ret(ctx, hooked);
    const float y = ctx->f[0];
    ctx->f[0] = g.ldf(out + 8);
    if (!lt_s(-0.5f, y) || !lt_s(ctx->f[0], 0.5f) || !lt_s(-0.5f, ctx->f[0]))
        return ret(ctx, hooked);

    const uint32_t slot = frame.at(0x10);
    g.st32(slot + 4, 0);
    g.st32(slot, g.ld32(obj + 0x48));
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int16_t adjust = int16_t(g.ld16(vtable + 0x40));
    call(rdram, ctx, runtime, g.ld32(vtable + 0x44), {obj + uint32_t(int32_t(adjust)), slot});
    const uint32_t left = g.ld32(slot);
    if (left != g.ld32(0x701A70u) && g.ld32(left) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {slot});
    const uint32_t named = g.ld32(obj + 0x48);
    call(rdram, ctx, runtime, 0x1691F0u, {4, 0x6949B8u, 0, named != 0 ? g.ld32(named + 0x14) : 0});
    const uint32_t once = g.ld32(obj + 0xF4);
    if (once != 0 && clear != 0)
        g.st32(clear, 0);
    ret(ctx, once);
}
