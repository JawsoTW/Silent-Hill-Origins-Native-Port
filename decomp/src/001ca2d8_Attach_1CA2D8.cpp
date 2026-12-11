// 0x1CA2D8 Attach_1CA2D8(obj): with a model id at (+0x268)+0xE8: e = 0x165AB8(*0x338668, id, (*0x33870C)+0xC,
// callbacks, 0, 0) where callbacks = {0x1CAA60, 0x1CA9D8, 0, 0x1CAAB8, ... obj at +0x1C} (32 bytes, cleared first);
// 0x165718(*0x338668, e[0], 0) when e+0x20 is set; +0x260 = e[0]; 0x17BA68(*0x33870C, e[0]+4) and
// 0x25E578(+0x2A0, e[0]+4). Without an id +0x260 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CA2D8, Attach_1CA2D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x70);
    uint64_t q[8];
    std::memcpy(q, &ctx->r[16], 64);
    g.st64(f.at(0x60u), q[0]); // the prologue's saves, which the callees see next to the callbacks
    g.st64(f.at(0x68u), q[1]);
    g.st64(f.at(0x50u), q[2]);
    g.st64(f.at(0x58u), q[3]);
    g.st64(f.at(0x40u), q[4]);
    g.st64(f.at(0x48u), q[5]);
    g.st64(f.at(0x30u), q[6]);
    g.st64(f.at(0x38u), q[7]);
    g.st64(f.at(0x20u), reg64(ctx, 31));
    const uint32_t cb = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {cb, 0, 0x20u});
    g.st32(cb + 4u, 0x1CA9D8u);
    g.st32(cb + 0xCu, 0x1CAAB8u);
    g.st32(cb + 0x1Cu, obj);
    g.st32(cb, 0x1CAA60u);
    setReg(ctx, 3, 0x1CA9D8u);
    setReg(ctx, 4, 0x1CAAB8u);
    const uint32_t scene = g.ld32(0x338668u);
    const uint32_t id = g.ld32(g.ld32(obj + 0x268u) + 0xE8u);
    const uint32_t view = g.ld32(0x33870Cu);
    setReg(ctx, 5, id);
    setReg(ctx, 2, view);
    if (id == 0)
    {
        g.st32(obj + 0x260u, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t e = call(rdram, ctx, runtime, 0x165AB8u, {scene, id, g.ld32(view + 0xCu), cb, 0, 0});
    setReg(ctx, 2, g.ld32(e + 0x20u));
    setReg(ctx, 4, scene);
    if (g.ld32(e + 0x20u) != 0)
        call(rdram, ctx, runtime, 0x165718u, {scene, g.ld32(e), 0});
    const uint32_t model = g.ld32(e);
    g.st32(obj + 0x260u, model);
    call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(model + 4u)});
    setReg(ctx, 3, g.ld32(obj + 0x260u));
    call(rdram, ctx, runtime, 0x25E578u, {g.ld32(obj + 0x2A0u), g.ld32(g.ld32(obj + 0x260u) + 4u)});
    retVoid(ctx);
}
