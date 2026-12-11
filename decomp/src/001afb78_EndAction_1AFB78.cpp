// 0x1AFB78 EndAction_1AFB78(actor, quick, readPad2): 0x1D7588() with f12 = 1, f13 = 0.01. Quick: 0x1B2808(actor, 1)
// and +0x24 = 1. Else 0x1B23F0(actor), method 0x40 of the held object +0x158 when its +0x20 is set, raises the
// state +0x150 to 27 (dropping the effect +0x210 / +0x214 then, 0x247148(effect, 0)), reads the pads *0x6BF020,
// (with readPad2: 0x1D75D8() and) *0x6CBCD0 and *0x6B4340 (0x1FF460; handles equal to *0x701A70 or holding 0 are
// skipped) and, unless +0x244 is set, 0x17BB88(*0x33870C, 1) and 0x1D81A0(3, 0). Always ends with 0x1B0AB0(actor)
// and, for each of the lists 0x6B4710 / 0x6B4718 that hold the actor (0x1FF338), 0x1FEC30(actor, list).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AFB78, EndAction_1AFB78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t actor = arg(ctx, 0), quick = arg(ctx, 1), readPad2 = arg(ctx, 2);
    const uint32_t none = 0x701A70u;
    Frame f(ctx, 0x50);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        const uint32_t offs[3] = {0x40u, 0x30u, 0x20u}; // s0 .. s2
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    auto readPad = [&](uint32_t handle)
    {
        setReg(ctx, 4, handle);
        if (handle == g.ld32(none) || g.ld32(handle) == 0)
            return;
        g.st32(f.at(0), handle);
        g.st32(f.at(4u), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    };
    ctx->f[12] = 1.0f;
    ctx->f[13] = asFloat(0x3C23D70Au);
    call(rdram, ctx, runtime, 0x1D7588u, {});
    if (quick != 0)
    {
        call(rdram, ctx, runtime, 0x1B2808u, {actor, 1});
        g.st32(actor + 0x24u, 1);
    }
    else
    {
        call(rdram, ctx, runtime, 0x1B23F0u, {actor});
        const uint32_t held = g.ld32(actor + 0x158u);
        setReg(ctx, 5, held);
        if (g.ld32(held + 0x20u) != 0)
        {
            const uint32_t vtable = g.ld32(held + 0x258u);
            call(rdram, ctx, runtime, g.ld32(vtable + 0x44u), {held + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x40u))))});
        }
        if (static_cast<int32_t>(g.ld32(actor + 0x150u)) < 27)
        {
            const uint32_t playing = g.ld32(actor + 0x214u);
            g.st32(actor + 0x150u, 27);
            if (playing != 0)
            {
                call(rdram, ctx, runtime, 0x247148u, {g.ld32(actor + 0x210u), 0});
                g.st32(actor + 0x214u, 0);
            }
        }
        readPad(g.ld32(0x6BF020u));
        if (readPad2 != 0)
        {
            call(rdram, ctx, runtime, 0x1D75D8u, {});
            readPad(g.ld32(0x6CBCD0u));
        }
        readPad(g.ld32(0x6B4340u));
        if (g.ld32(actor + 0x244u) == 0)
        {
            call(rdram, ctx, runtime, 0x17BB88u, {g.ld32(0x33870Cu), 1});
            call(rdram, ctx, runtime, 0x1D81A0u, {3, 0});
        }
    }
    call(rdram, ctx, runtime, 0x1B0AB0u, {actor});
    const uint32_t lists[2] = {0x6B4710u, 0x6B4718u};
    for (uint32_t list : lists)
    {
        const bool member = call(rdram, ctx, runtime, 0x1FF338u, {actor, list}) != 0;
        setReg(ctx, 4, actor);
        setReg(ctx, 5, list);
        if (member)
            call(rdram, ctx, runtime, 0x1FEC30u, {actor, list});
    }
    retVoid(ctx);
}
