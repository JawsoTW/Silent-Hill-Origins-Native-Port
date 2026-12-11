// 0x168C78 HandleMessage_168C78(obj, msg): after the base DoNothing_13C2F0 (0x13C2F0), the message id *msg turns
// obj+0xF0 on (id obj+0xF8) or off (id obj+0x100), or stores the word behind msg+4 in obj+0xF4 (id in 0x6B46C8).
// The id of the object behind obj+0x44 copies the vector at msg+4 (+4..+0xF) to obj+0x58; when +0xF0 and +0xF4 are
// both on, it reads the ref at obj+0x50 (NotifyAndRelease (0x1FF460) on a live one), and when the answer word is
// above 0.2 it runs ModuleHookC (0x24EBE8)(sp+0x10, obj+0x58, 1, obj+0xB0); with all three answers inside
// (-0.5, 0.5) it fires the vtable entry at obj+0x34 (+0x40 offset, +0x44 function) with the ref obj+0x48, releases
// what that leaves, and logs VarArgsStub1691F0 (0x1691F0)(4, 0x6941B0, 0, *(obj+0x48) ? its +0x14 : 0). Returns the
// value left in v0
// (0x6B0000 / 0x700000 from a lui in a delay slot on two paths).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x168C78, HandleMessage_168C78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0xF8))
    {
        g.st32(obj + 0xF0, 1);
        ret(ctx, 1);
        return;
    }
    if (id == g.ld32(obj + 0x100))
    {
        g.st32(obj + 0xF0, 0);
        ret(ctx, 0x6B0000u); // the lui left in v0
        return;
    }
    if (id == g.ld32(0x6B46C8u))
    {
        const uint32_t data = g.ld32(msg + 4);
        const uint32_t value = data != 0 ? g.ld32(data) : 0;
        g.st32(obj + 0xF4, value);
        ret(ctx, value);
        return;
    }
    const uint32_t target = g.ld32(obj + 0x44);
    if (target == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t targetId = g.ld32(target);
    const uint32_t data = g.ld32(msg + 4);
    if (id != targetId || data == 0)
    {
        ret(ctx, targetId);
        return;
    }
    g.stu64(obj + 0x58, g.ldu64(data + 4));
    g.st32(obj + 0x60, g.ld32(data + 0xC));
    if (g.ld32(obj + 0xF0) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(obj + 0xF4) == 0)
    {
        ret(ctx, 0x700000u); // the lui left in v0
        return;
    }

    // read the ref at obj+0x50 into a {ref, answer} pair on the stack
    const uint32_t pair = frame.at(0);
    const uint32_t ref = g.ld32(obj + 0x50);
    g.st32(pair, ref);
    g.st32(pair + 4, 0);
    if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {pair, data});
    const uint32_t answer = g.ld32(pair + 4);
    // PS2RECOMP-QUIRK: c.lt.s goes through the recompiler's FPU helpers.
    if (answer == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = fbits(0x3E4CCCCDu); // 0.2
    if (!lt_s(ctx->f[0], g.ldf(pair + 4)))
    {
        ret(ctx, answer);
        return;
    }
    const uint32_t out = frame.at(0x10);
    const uint32_t hooked = call(rdram, ctx, runtime, 0x24EBE8u, {out, obj + 0x58, 1, obj + 0xB0});
    const auto inside = [&](float v) { return lt_s(v, 0.5f) && lt_s(-0.5f, v); };
    ctx->f[0] = g.ldf(out);
    if (!lt_s(ctx->f[0], 0.5f))
        return ret(ctx, hooked);
    const float x = ctx->f[0];
    ctx->f[0] = g.ldf(out + 4);
    if (!lt_s(-0.5f, x) || !lt_s(ctx->f[0], 0.5f))
        return ret(ctx, hooked);
    const float y = ctx->f[0];
    ctx->f[0] = g.ldf(out + 8);
    if (!lt_s(-0.5f, y) || !inside(ctx->f[0]))
        return ret(ctx, hooked);

    const uint32_t slot = frame.at(0x20);
    g.st32(slot + 4, 0);
    g.st32(slot, g.ld32(obj + 0x48));
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int16_t adjust = int16_t(g.ld16(vtable + 0x40));
    call(rdram, ctx, runtime, g.ld32(vtable + 0x44), {obj + uint32_t(int32_t(adjust)), slot});
    const uint32_t left = g.ld32(slot);
    if (left != g.ld32(0x701A70u) && g.ld32(left) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {slot});
    const uint32_t named = g.ld32(obj + 0x48);
    const uint32_t name = named != 0 ? g.ld32(named + 0x14) : 0;
    (static_cast<void>(call(rdram, ctx, runtime, 0x1691F0u, {4, 0x6941B0u, 0, name})), retVoid(ctx));
}
