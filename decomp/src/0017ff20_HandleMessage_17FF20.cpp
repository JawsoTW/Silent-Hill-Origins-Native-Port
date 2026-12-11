// 0x17FF20 HandleMessage_17FF20(obj, msg): matches the message id *msg against the ids in 0x6BF9E8..0x6BFA10 (step
// 0x05 up / down on the values behind CallGetFloat10_17F570 (0x17F570) / CallGetFloat14_17F598 (0x17F598) /
// CallGetFloat18_17F5C0 (0x17F5C0), stored with CallWithGlobal3382F0_17F6A8 (0x17F6A8) / ForwardGlobal_17F6D0
// (0x17F6D0) / ForwardGlobal_17F6F8 (0x17F6F8)), 0x6F86D0 (func_17EAE0 (0x17EAE0) then ApplyTable_17E488
// (0x17E488)), 0x6F86C8 (func_17F0F0 (0x17F0F0) then ApplyFloatTable_17E530 (0x17E530)), 0x6BFA18 (turns obj+0x44
// on and adds the ref 0x6F8880 to obj+0x38) and 0x6BFA20 (turns it off and drops the ref); with obj+0x44 on, a
// message with the id in 0x6F8880 adds the float at *(msg+4)+8 to float 0x10 (GetFloat6BF9A0 (0x17E428) /
// SetFloat6BF9A0 (0x17E440)). Returns the last callee's answer, or the value left in v0 (obj+0x44, or 0x700000).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x17FF20, HandleMessage_17FF20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id);  // a1 = the id and a2 = obj, as the getters below see them
    setReg(ctx, 6, obj);
    const float kStep = fbits(0x3D4CCCCDu); // 0.05
    // PS2RECOMP-QUIRK: add.s / sub.s go through the recompiler's FPU helpers.
    const auto step = [&](uint32_t getter, uint32_t setter, bool up) {
        call(rdram, ctx, runtime, getter, {});
        ctx->f[12] = up ? add_s(ctx->f[0], kStep) : sub_s(ctx->f[0], kStep);
        (static_cast<void>(call(rdram, ctx, runtime, setter, {})), retVoid(ctx));
    };
    const auto pair = [&](uint32_t first, uint32_t second) {
        call(rdram, ctx, runtime, first, {});
        (static_cast<void>(call(rdram, ctx, runtime, second, {})), retVoid(ctx));
    };
    if (id == g.ld32(0x6BF9E8u))
        return step(0x17F570u, 0x17F6A8u, true);
    if (id == g.ld32(0x6BF9F0u))
        return step(0x17F570u, 0x17F6A8u, false);
    if (id == g.ld32(0x6BF9F8u))
        return step(0x17F598u, 0x17F6D0u, true);
    if (id == g.ld32(0x6BFA00u))
        return step(0x17F598u, 0x17F6D0u, false);
    if (id == g.ld32(0x6BFA08u))
        return step(0x17F5C0u, 0x17F6F8u, true);
    if (id == g.ld32(0x6BFA10u))
        return step(0x17F5C0u, 0x17F6F8u, false);
    if (id == g.ld32(0x6F86D0u))
        return pair(0x17EAE0u, 0x17E488u);
    if (id == g.ld32(0x6F86C8u))
        return pair(0x17F0F0u, 0x17E530u);

    const uint32_t refs = obj + 0x38;
    if (id == g.ld32(0x6BFA18u))
    {
        const uint32_t on = g.ld32(obj + 0x44);
        if (on != 0)
        {
            ret(ctx, on);
            return;
        }
        g.st32(obj + 0x44, 1);
        (static_cast<void>(call(rdram, ctx, runtime, 0x1FF260u, {refs, 0x6F8880u, 0, 0x8000})), retVoid(ctx));
        return;
    }
    const uint32_t on = g.ld32(obj + 0x44);
    if (id == g.ld32(0x6BFA20u))
    {
        if (on == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(obj + 0x44, 0);
        (static_cast<void>(call(rdram, ctx, runtime, 0x1FEC30u, {refs, 0x6F8880u})), retVoid(ctx));
        return;
    }
    if (on == 0 || g.ld32(msg) != g.ld32(0x6F8880u))
    {
        ret(ctx, 0x700000u); // the lui left in v0
        return;
    }
    call(rdram, ctx, runtime, 0x17E428u, {0x10});
    ctx->f[12] = add_s(ctx->f[0], g.ldf(g.ld32(msg + 4) + 8));
    (static_cast<void>(call(rdram, ctx, runtime, 0x17E440u, {0x10})), retVoid(ctx));
}
