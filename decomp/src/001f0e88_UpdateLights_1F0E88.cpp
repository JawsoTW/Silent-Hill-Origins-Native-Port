// 0x1F0E88 UpdateLights_1F0E88(): unless (*0x33870C)+0x28 is set, each light in the list at *0x33E950 (next at +4):
// a pending one (+0x80) is rebuilt (0x225070(+0x74, {0, 0, 0}, 7), 0x25E578(+0x6C, +0x50), when 0x224E88(+0x74):
// 0x1D8340(), 0x2550E0(+0x50) twice, 0x224E68(+0x74) and 0x1E45A8(+0xC); then 0x25E668(+0x6C, +0x50)), gets a
// countdown +0x84 = 2 and +0x80 = 0; otherwise the countdown drops and on reaching 0 0x190318(*0x338B2C, +0)
// runs and +0 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F0E88, UpdateLights_1F0E88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x50);
    uint64_t q[6];
    std::memcpy(q, &ctx->r[16], 48);
    g.st64(f.at(0x40u), q[0]); // the prologue's saves, which 0x225070 sees next to {0, 0, 0}
    g.st64(f.at(0x48u), q[1]);
    g.st64(f.at(0x30u), q[2]);
    g.st64(f.at(0x38u), q[3]);
    g.st64(f.at(0x20u), q[4]);
    g.st64(f.at(0x28u), q[5]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    const uint32_t view = g.ld32(0x33870Cu);
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 3, view);
    setReg(ctx, 4, g.ld32(view + 0x28u));
    if (g.ld32(view + 0x28u) != 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t light = g.ld32(0x33E950u); light != 0; light = g.ld32(light + 4u))
    {
        setReg(ctx, 5, f.at(0));
        if (g.ld32(light + 0x80u) != 0)
        {
            g.st8(f.at(0), 0);
            g.st8(f.at(2u), 0);
            g.st8(f.at(1u), 0);
            call(rdram, ctx, runtime, 0x225070u, {g.ld32(light + 0x74u), f.at(0), 7});
            call(rdram, ctx, runtime, 0x25E578u, {g.ld32(light + 0x6Cu), g.ld32(light + 0x50u)});
            if (call(rdram, ctx, runtime, 0x224E88u, {g.ld32(light + 0x74u)}) != 0)
            {
                call(rdram, ctx, runtime, 0x1D8340u, {});
                call(rdram, ctx, runtime, 0x2550E0u, {g.ld32(light + 0x50u)});
                call(rdram, ctx, runtime, 0x2550E0u, {g.ld32(light + 0x50u)});
                call(rdram, ctx, runtime, 0x224E68u, {g.ld32(light + 0x74u)});
                call(rdram, ctx, runtime, 0x1E45A8u, {g.ld32(light + 0xCu)});
            }
            call(rdram, ctx, runtime, 0x25E668u, {g.ld32(light + 0x6Cu), g.ld32(light + 0x50u)});
            g.st32(light + 0x84u, 2);
            g.st32(light + 0x80u, 0);
            continue;
        }
        const uint32_t count = g.ld32(light + 0x84u);
        setReg(ctx, 2, count - 1u);
        if (count == 0)
            continue;
        g.st32(light + 0x84u, count - 1u);
        if (count - 1u != 0)
            continue;
        call(rdram, ctx, runtime, 0x190318u, {g.ld32(0x338B2Cu), g.ld32(light)});
        g.st32(light, 0);
    }
    retVoid(ctx);
}
