// 0x169498 HandleMessage_169498(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj, msg), then by the message id: obj+0xEC's
// sets obj+0xE0, obj+0xF4's clears it, 0x6B46C8's keeps the data's first word (0 without data) in obj+0xE8; for
// 0x6F8880's, while +0xE0 and +0xE8 are set, it releases the ref obj+0x4C (NotifyAndRelease (0x1FF460)({ref, 0}))
// and, when the box's second word reads as more than 0.2 the first time (+0xE4), calls obj's handler (vtable +0x34:
// +0x44 at this + the half +0x40) with {obj+0x44's ref, 0}, releases that box's ref when live and logs 0x694300
// (VarArgsStub1691F0 (0x1691F0)(4, fmt, 0, ref ? ref+0x14 : 0)); +0xE4 tracks "already done".
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float compares follow host IEEE rules (NaN, Inf, denormals), as PS2Recomp's c.cond.s does; the
// real EE FPU has no NaN/Inf/denormals, so odd inputs can compare differently (see RECOMP_QUIRKS.md).

PS2X_DECOMP(0x169498, HandleMessage_169498, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    constexpr uint32_t kEmptyRef = 0x701A70u;
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0xEC))
    {
        g.st32(obj + 0xE0, 1);
        return ret(ctx, 1u);
    }
    const uint32_t offId = g.ld32(obj + 0xF4);
    if (id == offId)
    {
        g.st32(obj + 0xE0, 0);
        return ret(ctx, 0x6B0000u);
    }
    if (id == g.ld32(0x6B46C8u))
    {
        const uint32_t data = g.ld32(msg + 4);
        const uint32_t value = data != 0 ? g.ld32(data) : 0;
        g.st32(obj + 0xE8, value);
        return ret(ctx, value);
    }
    if (id != g.ld32(0x6F8880u))
        return ret(ctx, 0x700000u);
    if (g.ld32(obj + 0xE0) == 0 || g.ld32(obj + 0xE8) == 0)
    {
        g.st32(obj + 0xE4, 1);
        return ret(ctx, 1u);
    }
    const uint32_t box = frame.at(0);
    const uint32_t ref = g.ld32(obj + 0x4C);
    g.st32(box, ref);
    g.st32(box + 4, 0);
    uint32_t last = 0x700000u;
    if (ref != g.ld32(kEmptyRef))
    {
        last = g.ld32(ref);
        if (last != 0)
            last = call(rdram, ctx, runtime, 0x1FF460u, {box});
    }
    ctx->f[1] = g.ldf(box + 4);
    ctx->f[0] = fbits(0x3E4CCCCDu);
    if (!setCC(ctx, lt_s(ctx->f[0], ctx->f[1])))
    {
        g.st32(obj + 0xE4, 0);
        return ret(ctx, last);
    }
    const uint32_t done = g.ld32(obj + 0xE4);
    if (done != 0)
        return ret(ctx, done);
    const uint32_t handled = frame.at(0x10);
    const uint32_t handledRef = g.ld32(obj + 0x44);
    g.st32(obj + 0xE4, 1);
    g.st32(handled, handledRef);
    g.st32(handled + 4, 0);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const uint32_t self = obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x40))));
    call(rdram, ctx, runtime, g.ld32(vtable + 0x44), {self, handled});
    const uint32_t back = g.ld32(handled);
    if (back != g.ld32(kEmptyRef) && g.ld32(back) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {handled});
    const uint32_t named = g.ld32(obj + 0x44);
    call(rdram, ctx, runtime, 0x1691F0u, {4, 0x694300u, 0, named != 0 ? g.ld32(named + 0x14) : 0});
    retVoid(ctx);
}
