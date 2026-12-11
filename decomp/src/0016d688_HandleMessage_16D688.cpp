// 0x16D688 HandleMessage_16D688(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj, msg), then by the message id:
// - obj+0x44's: releases the sound ref 0x6CBDC0 (with +0x4C set) or 0x6CBDB8 when it is live (NotifyAndRelease
//   (0x1FF460)({ref, obj+0x50})), copies the time +0x58 to +0x68 and, unless +0x6C is already set, takes the ref
//   0x6F8880 into obj+0x38 (Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, 0x6F8880, 0, 0x8000)) and sets +0x6C.
// - 0x6F8880's: counts +0x68 down by the data's step (msg+4 -> +8) and, once it is <= 0, releases 0x6CBDD0 (with
//   +0x4C set) or 0x6CBDC8 when live ({ref, obj+0x60}), releases obj+0x38 (ReleaseRef (0x1FEC30)(obj+0x38,
//   0x6F8880)) and clears +0x6C.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md). The c.le.s compare
// follows host IEEE rules (NaN, Inf, denormals), which the EE FPU does not have.

PS2X_DECOMP(0x16D688, HandleMessage_16D688, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t box = frame.at(0);
    // releases the ref in the word `word` when it is not the empty ref 0x701A70 and still live
    const auto releaseSound = [&](uint32_t word, uint32_t owner) {
        const uint32_t ref = g.ld32(word);
        if (ref == g.ld32(0x701A70u) || g.ld32(ref) == 0)
            return;
        g.st32(box, ref);
        g.st32(box + 4, owner);
        call(rdram, ctx, runtime, 0x1FF460u, {box, owner});
    };
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x44))
    {
        releaseSound(g.ld32(obj + 0x4C) != 0 ? 0x6CBDC0u : 0x6CBDB8u, obj + 0x50);
        ctx->f[0] = g.ldf(obj + 0x58);
        const uint32_t playing = g.ld32(obj + 0x6C);
        g.stf(obj + 0x68, ctx->f[0]);
        if (playing != 0)
            return ret(ctx, playing);
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
        g.st32(obj + 0x6C, 1);
        return ret(ctx, 1);
    }
    const uint32_t tick = g.ld32(0x6F8880u);
    if (id != tick)
        return ret(ctx, tick);
    const uint32_t data = g.ld32(msg + 4);
    ctx->f[1] = g.ldf(data + 8);
    ctx->f[2] = 0.0f;
    ctx->f[0] = sub_s(g.ldf(obj + 0x68), ctx->f[1]);
    g.stf(obj + 0x68, ctx->f[0]);
    if (!le_s(ctx->f[0], ctx->f[2]))
        return ret(ctx, data);
    releaseSound(g.ld32(obj + 0x4C) != 0 ? 0x6CBDD0u : 0x6CBDC8u, obj + 0x60);
    const uint32_t result = call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    g.st32(obj + 0x6C, 0);
    ret(ctx, result);
}
