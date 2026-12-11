// 0x1CC640 StepFades2C4(obj, time): steps obj's 5 fade entries (0x1C bytes each from +0x2C4; their outputs 0x1C
// bytes each from +0x2D8). For an entry whose +0x18 is set: +0x18 = (0x1B4078(entry, out, time, +8, +4, +0xC, +0x10)
// != 0) (float arguments f12..f16). When one finishes (result 0) while obj+0x270 is set, it clears +0x270, calls
// 0x1CC7A0(obj) and the method at +0x54 of the table at +0x34 of obj+0x264 (this adjusted by the halfword at +0x50)
// with 3. 0x60-byte frame: return address at +0, s3..s0 at +0x10..+0x40, f20 at +0x50.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CC640, StepFades2C4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const float time = ctx->f[12];
    Frame f(ctx, 0x60);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], 64);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), s[4]);
    g.st64(f.at(0x28), s[5]);
    g.st64(f.at(0x10), s[6]);
    g.st64(f.at(0x18), s[7]);
    const float f20 = ctx->f[20];
    g.stf(f.at(0x50), f20);
    g.st64(f.at(0), reg64(ctx, 31));
    ctx->f[20] = time;
    setReg64(ctx, 17, obj64);
    uint32_t entry = obj + 0x2C4u, out = obj + 0x2D8u;
    for (int32_t left = 4; left >= 0; --left)
    {
        setReg(ctx, 16, entry);
        setReg(ctx, 18, out);
        setReg(ctx, 19, static_cast<uint32_t>(left));
        ctx->f[12] = time;
        const uint32_t active = g.ld32(entry + 0x18u);
        setReg(ctx, 2, active);
        if (active != 0)
        {
            ctx->f[13] = g.ldf(entry + 8u);
            ctx->f[14] = g.ldf(entry + 4u);
            ctx->f[15] = g.ldf(entry + 0xCu);
            ctx->f[16] = g.ldf(entry + 0x10u);
            setReg(ctx, 4, entry);
            setReg(ctx, 5, out);
            call(rdram, ctx, runtime, 0x1B4078u);
            const uint32_t running = reg64(ctx, 2) != 0 ? 1u : 0u;
            g.st32(entry + 0x18u, running);
            setReg(ctx, 3, running);
            const uint32_t pending = g.ld32(obj + 0x270u);
            setReg(ctx, 2, pending);
            if (pending != 0 && running == 0)
            {
                g.st32(obj + 0x270u, 0);
                setReg64(ctx, 4, obj64);
                call(rdram, ctx, runtime, 0x1CC7A0u);
                const uint32_t owner = g.ld32(obj + 0x264u);
                const uint32_t table = g.ld32(owner + 0x34u);
                const int32_t adjust = static_cast<int16_t>(g.ld16(table + 0x50u));
                const uint32_t method = g.ld32(table + 0x54u);
                setReg(ctx, 2, table);
                setReg(ctx, 3, method);
                setReg(ctx, 6, owner);
                call(rdram, ctx, runtime, method, {owner + static_cast<uint32_t>(adjust), 3u, owner});
            }
        }
        out += 0x1Cu;
        entry += 0x1Cu;
    }
    std::memcpy(&ctx->r[16], s, 64);
    ctx->f[20] = f20;
    retVoid(ctx);
}
