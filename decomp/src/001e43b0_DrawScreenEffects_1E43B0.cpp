// 0x1E43B0 DrawScreenEffects_1E43B0(view): draws each screen effect whose object and enable flag are set (globals
// at 0x33E6F4..0x33E72C): 0x1E55B8(*0x33E718, view +0xC, f12 = view +4); 0x1E5F98(*0x33E724, +0xC, *0x33E72C)
// when *0x33E72C is set, then 0x1E5F98(*0x33E724, +0xC, the fade table 0x6F9B80) and 0x1E4198(f12 = +4) under its
// second flag 0x33E704; 0x1E6C70(*0x33E720, +0xC, +0x10 != 0, f12 = +4); 0x1E6330(*0x33E71C, +0xC, f12 =
// *0x33E708); and with a positive alpha *0x33E710 the tint 0x1E5A80(*0x33E728, +0xC, size *0x33E70C kept in 5..90,
// colour 0xFF | alpha << 24). Then puts back the GS registers 0x42 / 0x47 / 0x4E / 0x4C / 0x18 from 0x6B3500 /
// 0x6B34D0 / 0x6B34C0 / 0x6B34C8 / 0x6B34D8 in a packet (0x1E73E8(1), 0x1E7438, 0x1E7280(0)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E43B0, DrawScreenEffects_1E43B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x40u), q[0]);
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    auto on = [&](uint32_t object, uint32_t flag) { return g.ld32(object) != 0 && g.ld32(flag) != 0; };
    if (on(0x33E718u, 0x33E6F4u))
    {
        ctx->f[12] = g.ldf(view + 4u);
        call(rdram, ctx, runtime, 0x1E55B8u, {g.ld32(0x33E718u), g.ld32(view + 0xCu)});
    }
    if (g.ld32(0x33E724u) != 0)
    {
        if (g.ld32(0x33E6F8u) != 0)
        {
            const uint32_t table = g.ld32(0x33E72Cu);
            setReg(ctx, 6, table);
            if (table != 0)
                call(rdram, ctx, runtime, 0x1E5F98u, {g.ld32(0x33E724u), g.ld32(view + 0xCu), table});
        }
        if (g.ld32(0x33E724u) != 0)
            setReg(ctx, 6, 0x700000u); // the game's lui of the table address, before the flag test
        if (on(0x33E724u, 0x33E704u))
        {
            call(rdram, ctx, runtime, 0x1E5F98u, {g.ld32(0x33E724u), g.ld32(view + 0xCu), 0x6F9B80u});
            ctx->f[12] = g.ldf(view + 4u);
            call(rdram, ctx, runtime, 0x1E4198u, {});
        }
    }
    if (on(0x33E720u, 0x33E700u))
    {
        ctx->f[12] = g.ldf(view + 4u);
        call(rdram, ctx, runtime, 0x1E6C70u, {g.ld32(0x33E720u), g.ld32(view + 0xCu), g.ld32(view + 0x10u) != 0 ? 1u : 0u});
    }
    if (on(0x33E71Cu, 0x33E6FCu))
    {
        ctx->f[12] = g.ldf(0x33E708u);
        call(rdram, ctx, runtime, 0x1E6330u, {g.ld32(0x33E71Cu), g.ld32(view + 0xCu)});
    }
    setReg(ctx, 6, 0x340000u); // the game's lui of the globals' page, before each test
    if (g.ld32(0x33E728u) != 0)
        setReg(ctx, 5, 0x340000u);
    if (on(0x33E728u, 0x33E70Cu) && static_cast<int32_t>(g.ld32(0x33E710u)) > 0)
    {
        if (static_cast<int32_t>(g.ld32(0x33E70Cu)) < 5)
            g.st32(0x33E70Cu, 5);
        if (!(static_cast<int32_t>(g.ld32(0x33E70Cu)) < 0x5B))
            g.st32(0x33E70Cu, 0x5A);
        const uint32_t colour = f.at(0);
        g.st8(colour, 0xFF);
        g.st8(colour + 3u, g.ld8(0x33E710u));
        g.st8(colour + 1u, 0);
        g.st8(colour + 2u, 0);
        g.st32(f.at(0x10u), g.ld32(colour));
        setReg64(ctx, 7, g.ld32(f.at(0x10u))); // zero-extended (and with 0xFFFFFFFF)
        setReg64(ctx, 8, 0xFFFFFFFFull);
        call(rdram, ctx, runtime, 0x1E5A80u, {g.ld32(0x33E728u), g.ld32(view + 0xCu), g.ld32(0x33E70Cu)});
    }
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    const uint32_t regs[5][2] = {{0x42u, 0x6B3500u}, {0x47u, 0x6B34D0u}, {0x4Eu, 0x6B34C0u}, {0x4Cu, 0x6B34C8u}, {0x18u, 0x6B34D8u}};
    for (const auto &r : regs)
    {
        setReg64(ctx, 5, g.ld64(r[1]));
        call(rdram, ctx, runtime, 0x1E7438u, {r[0]});
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    retVoid(ctx); // v0 as 0x1E7280 left it
}
