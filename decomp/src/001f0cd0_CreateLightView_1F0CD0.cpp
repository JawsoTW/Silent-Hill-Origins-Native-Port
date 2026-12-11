// 0x1F0CD0 CreateLightView_1F0CD0(view, def): builds a view from def: its texture (0x22AD40) at +8, 0x247148(def,
// 1), def's +0xC / +0x10 at +0x5C / +0x60, a box of +-100 (0x25C808) at +0x6C, two frames (0x226248) at +0x78 and
// +0x7C, a material (0x225270) at +0x74 that takes the player's (0x1D8030()->+0xC) +0x60 / +0x64 and a light
// (0x257830(0x80)) at +0x70. The frames are linked and placed (0x226810, 0x22B5A8, 0x226760 at a zero position,
// 0x2265D0), the light gets 50 (0x2570E8) and the material 0.1 / 250 / {1, 1} (0x224EF0, 0x224F30, 0x225158); both
// go into the box (0x25E440, 0x25E7F8). The view is pushed on the list at 0x33E950 (next at +4). Returns the view.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F0CD0, CreateLightView_1F0CD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0), def = arg(ctx, 1);
    Frame f(ctx, 0x70);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x60u), q[0]); g.st64(f.at(0x68u), q[1]); // s0
        g.st64(f.at(0x50u), q[2]); g.st64(f.at(0x58u), q[3]); // s1
        g.st64(f.at(0x40u), reg64(ctx, 31));
    }
    g.st32(view + 0xCu, def);
    g.st32(view + 8u, call(rdram, ctx, runtime, 0x22AD40u, {def}));
    call(rdram, ctx, runtime, 0x247148u, {g.ld32(view + 0xCu), 1});
    g.st32(view + 0x5Cu, g.ld32(def + 0xCu));
    g.st32(view + 0x60u, g.ld32(def + 0x10u));
    g.st32(view, 0);
    g.st32(view + 0x84u, 0);
    const float box[6] = {100.0f, 100.0f, 100.0f, -100.0f, -100.0f, -100.0f};
    for (uint32_t k = 0; k < 6; ++k)
        g.stf(f.at(k * 4u), box[k]);
    ctx->f[0] = -100.0f;
    ctx->f[1] = 100.0f;
    g.st32(view + 0x6Cu, call(rdram, ctx, runtime, 0x25C808u, {f.at(0)}));
    g.st32(view + 0x78u, call(rdram, ctx, runtime, 0x226248u, {}));
    g.st32(view + 0x7Cu, call(rdram, ctx, runtime, 0x226248u, {}));
    g.st32(view + 0x74u, call(rdram, ctx, runtime, 0x225270u, {}));
    g.st32(view + 0x70u, call(rdram, ctx, runtime, 0x257830u, {0x80u}));
    const uint32_t player = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0xCu);
    g.st32(g.ld32(view + 0x74u) + 0x60u, g.ld32(player + 0x60u));
    g.st32(g.ld32(view + 0x74u) + 0x64u, g.ld32(player + 0x64u));
    setReg(ctx, 5, player);
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(view + 0x78u)});
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(view + 0x7Cu)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(view + 0x74u), g.ld32(view + 0x78u)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(view + 0x70u), g.ld32(view + 0x7Cu)});
    call(rdram, ctx, runtime, 0x3124F4u, {f.at(0x20u), 0, 0xCu});
    call(rdram, ctx, runtime, 0x226760u, {g.ld32(view + 0x7Cu), f.at(0x20u), 0});
    ctx->f[12] = 50.0f;
    call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(view + 0x70u)});
    call(rdram, ctx, runtime, 0x2265D0u, {g.ld32(view + 0x78u), g.ld32(view + 0x7Cu)});
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(view + 0x7Cu)});
    ctx->f[12] = asFloat(0x3DCCCCCDu);
    call(rdram, ctx, runtime, 0x224EF0u, {g.ld32(view + 0x74u)});
    ctx->f[12] = 250.0f;
    call(rdram, ctx, runtime, 0x224F30u, {g.ld32(view + 0x74u)});
    ctx->f[0] = 1.0f;
    g.stf(f.at(0x34u), 1.0f);
    g.stf(f.at(0x30u), 1.0f);
    call(rdram, ctx, runtime, 0x225158u, {g.ld32(view + 0x74u), f.at(0x30u)});
    call(rdram, ctx, runtime, 0x25E440u, {g.ld32(view + 0x6Cu), g.ld32(view + 0x74u)});
    call(rdram, ctx, runtime, 0x25E7F8u, {g.ld32(view + 0x6Cu), g.ld32(view + 0x70u)});
    g.st32(view + 0x80u, 0);
    g.st32(view + 4u, g.ld32(0x33E950u));
    g.st32(0x33E950u, view);
    setReg(ctx, 4, 0x340000u);
    ret(ctx, view);
}
