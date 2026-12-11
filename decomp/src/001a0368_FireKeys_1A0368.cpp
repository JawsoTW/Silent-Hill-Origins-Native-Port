// 0x1A0368 FireKeys_1A0368(anim, track, actor, time in f12): for each key of track (rows of 0x98 at +8 of
// +0x804: count +0x68, keys of 0x28 bytes at +0x80) not yet fired (bytes from +0x870) whose time (+0x14) is not
// after time: marks it fired; kind (+0x24) 0 = 0x10F1F0(actor+0x310, 0x10F398(actor+0x310), 0x13C330(actor)),
// 1 = the actor's method +0x108/+0x10C of its vtable +0x48 (at actor+0x44) with the key's +0x18/+0x1C/+0x20.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A0368, FireKeys_1A0368, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t anim = arg(ctx, 0), actor = arg(ctx, 2);
    const uint32_t row = static_cast<uint32_t>(static_cast<int32_t>(arg(ctx, 1)) * 0x98);
    const float time = ctx->f[12];
    auto track = [&]() { return g.ld32(g.ld32(anim + 0x804u) + 8u) + row; };
    if (static_cast<int32_t>(g.ld32(track() + 0x68u)) > 0)
    {
        for (int32_t i = 0;; ++i)
        {
            const uint32_t fired = anim + 0x870u + static_cast<uint32_t>(i);
            if (g.ld8(fired) == 0)
            {
                const uint32_t key = g.ld32(track() + 0x80u) + static_cast<uint32_t>(i) * 0x28u;
                setReg(ctx, 5, key);
                ctx->f[0] = g.ldf(key + 0x14u);
                if (!FPU_C_OLT_S(time, ctx->f[0]))
                {
                    g.st8(fired, 1);
                    const uint32_t kind = g.ld32(key + 0x24u);
                    if (kind == 0)
                    {
                        const uint32_t a = call(rdram, ctx, runtime, 0x10F398u, {actor + 0x310u});
                        const uint32_t b = call(rdram, ctx, runtime, 0x13C330u, {actor});
                        call(rdram, ctx, runtime, 0x10F1F0u, {actor + 0x310u, a, b});
                    }
                    else if (kind == 1)
                    {
                        const uint32_t vt = g.ld32(actor + 0x48u);
                        ctx->f[12] = g.ldf(key + 0x18u);
                        ctx->f[13] = g.ldf(key + 0x1Cu);
                        ctx->f[14] = g.ldf(key + 0x20u);
                        const uint32_t self = actor + 0x44u + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x108u)));
                        call(rdram, ctx, runtime, g.ld32(vt + 0x10Cu), {self});
                    }
                }
            }
            if (i + 1 >= static_cast<int32_t>(g.ld32(track() + 0x68u)))
                break;
        }
    }
    ret(ctx, track());
}
