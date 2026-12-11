// 0x10C500 Play_10C500(obj, cue, owner, pos): with all three set: unless *0x3382F4 is set while +0x13F0 is
// 0, a cue without a 3D voice (cue->+0x24 = 0) is first tried as a plain one (func_10E880 (0x10E880)(obj, &{cue,
// owner, .., 1.0f}) after func_10E278 (0x10E278)); otherwise a free voice v = func_10E880(obj, &{0, 0, .., 1.0f})
// gets
// {cue, owner, pos (12 bytes), cue->+0x10}; returns 1. Otherwise a 3D cue, or a plain one that func_10E810
// (0x10E810)(obj, &request) does not take, goes to func_10D460 (0x10D460)(obj, cue, owner, pos) with 1.0f and
// cue->+0x10 and its answer is returned
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10C500, Play_10C500, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cue = arg(ctx, 1), owner = arg(ctx, 2), pos = arg(ctx, 3);
    const Frame frame(ctx, 0xA0);
    const uint32_t req = frame.at(0), req2 = frame.at(0x20);
    if (cue == 0 || owner == 0 || pos == 0)
    {
        ret(ctx, 0);
        return;
    }
    // the voice path unless *0x3382F4 is set while +0x13F0 is 0 (beql skips the +0x13F0 test when it is 0)
    const bool live = g.ld32(0x3382F4u) == 0 || g.ld32(obj + 0x13F0) != 0;
    const uint32_t voice3d = g.ld32(cue + 0x24);
    if (live)
    {
        if (voice3d == 0)
        {
            call(rdram, ctx, runtime, 0x10E278u, {req});
            ctx->f[0] = 1.0f;
            g.st32(req + 0, cue);
            g.st32(req + 4, owner);
            g.stf(req + 0x14, ctx->f[0]);
            if (call(rdram, ctx, runtime, 0x10E880u, {obj, req}) != 0)
            {
                ret(ctx, 1);
                return;
            }
        }
        call(rdram, ctx, runtime, 0x10E278u, {req2});
        ctx->f[0] = 1.0f;
        g.st32(req2 + 0, 0);
        g.st32(req2 + 4, 0);
        g.stf(req2 + 0x14, ctx->f[0]);
        const uint32_t v = call(rdram, ctx, runtime, 0x10E880u, {obj, req2});
        if (v != 0)
        {
            g.st32(v + 4, owner);
            g.st32(v + 0, cue);
            g.stu64(v + 8, g.ldu64(pos));
            g.st32(v + 0x10, g.ld32(pos + 8));
            ctx->f[0] = g.ldf(cue + 0x10);
            g.stf(v + 0x18, ctx->f[0]);
        }
        ret(ctx, 1);
        return;
    }
    // *0x3382F4 set and +0x13F0 not set
    if (voice3d == 0)
    {
        ctx->f[0] = 1.0f;
        g.st32(req + 0, 0);
        g.stf(req + 0x1C, ctx->f[0]);
        g.st32(req + 4, cue);
        g.st32(req + 8, owner);
        g.st32(req + 0xC, 0);
        g.st32(req + 0x10, 0);
        g.stf(req + 0x14, ctx->f[0]);
        g.st32(req + 0x18, 0);
        g.st32(req + 0x20, 0);
        g.st32(req + 0x28, 0);
        g.st32(req + 0x24, 0);
        if (call(rdram, ctx, runtime, 0x10E810u, {obj, req}) != 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    ctx->f[12] = 1.0f;
    ctx->f[13] = g.ldf(cue + 0x10);
    (static_cast<void>(call(rdram, ctx, runtime, 0x10D460u, {obj, cue, owner, pos})), retVoid(ctx));
}
