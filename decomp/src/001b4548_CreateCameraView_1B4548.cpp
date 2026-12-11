// 0x1B4548 CreateCameraView_1B4548(view, a, b, f12 fov): +0x1C = a, +0x18 = b, clears the vectors +0x20 / +0x2C
// (0x3124F4) and builds a box of +-100 (0x25C808) at +0, a light (0x257830(0x80)) at +4, a camera (0x225270) at
// +8 that takes the player's (0x1D8030()->+0xC) +0x60 / +0x64 and two frames (0x226248) at +0xC / +0x10. The frames
// are linked and placed (0x226810, 0x22B5A8, 0x226760 at a zero position, 0x2265D0), the light gets 50 (0x2570E8)
// and the camera 0.1 / 250 (0x224EF0, 0x224F30) and a view window of {t / 2, t / 2 / 1.7647} with t =
// 0x26C680(fov in radians) (0x225158). Both go into the box (0x25E7F8, 0x25E440). +0x38 = fov.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B4548, CreateCameraView_1B4548, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float fov = ctx->f[12];
    Frame f(ctx, 0x80);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x60u), q[0]); g.st64(f.at(0x68u), q[1]); // s0
        g.st64(f.at(0x50u), q[2]); g.st64(f.at(0x58u), q[3]); // s1
        g.st64(f.at(0x40u), reg64(ctx, 31));
    }
    g.st32(view + 0x18u, b);
    g.st32(view + 0x1Cu, a);
    call(rdram, ctx, runtime, 0x3124F4u, {view + 0x20u, 0, 0xCu});
    call(rdram, ctx, runtime, 0x3124F4u, {view + 0x2Cu, 0, 0xCu});
    const float box[6] = {100.0f, 100.0f, 100.0f, -100.0f, -100.0f, -100.0f};
    for (uint32_t k = 0; k < 6; ++k)
        g.stf(f.at(k * 4u), box[k]);
    ctx->f[0] = -100.0f;
    ctx->f[1] = 100.0f;
    g.st32(view, call(rdram, ctx, runtime, 0x25C808u, {f.at(0)}));
    g.st32(view + 4u, call(rdram, ctx, runtime, 0x257830u, {0x80u}));
    g.st32(view + 8u, call(rdram, ctx, runtime, 0x225270u, {}));
    g.st32(view + 0xCu, call(rdram, ctx, runtime, 0x226248u, {}));
    g.st32(view + 0x10u, call(rdram, ctx, runtime, 0x226248u, {}));
    const uint32_t player = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0xCu);
    g.st32(g.ld32(view + 8u) + 0x60u, g.ld32(player + 0x60u));
    g.st32(g.ld32(view + 8u) + 0x64u, g.ld32(player + 0x64u));
    setReg(ctx, 5, player);
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(view + 0xCu)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(view + 8u), g.ld32(view + 0xCu)});
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(view + 0x10u)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(view + 4u), g.ld32(view + 0x10u)});
    call(rdram, ctx, runtime, 0x3124F4u, {f.at(0x20u), 0, 0xCu});
    call(rdram, ctx, runtime, 0x226760u, {g.ld32(view + 0x10u), f.at(0x20u), 0});
    ctx->f[12] = 50.0f;
    call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(view + 4u)});
    call(rdram, ctx, runtime, 0x2265D0u, {g.ld32(view + 0xCu), g.ld32(view + 0x10u)});
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(view + 0x10u)});
    ctx->f[12] = asFloat(0x3DCCCCCDu);
    call(rdram, ctx, runtime, 0x224EF0u, {g.ld32(view + 8u)});
    ctx->f[12] = 250.0f;
    call(rdram, ctx, runtime, 0x224F30u, {g.ld32(view + 8u)});
    g.stf(view + 0x38u, fov);
    ctx->f[12] = FPU_MUL_S(fov, asFloat(0x3C8EFA35u)); // degrees to radians
    call(rdram, ctx, runtime, 0x26C680u, {});
    const float half = FPU_MUL_S(ctx->f[0], 0.5f);
    ctx->f[2] = 0.5f;
    ctx->f[0] = half;
    ctx->f[1] = FPU_DIV_S(half, asFloat(0x3FE1E1E2u));
    g.stf(f.at(0x30u), half);
    g.stf(f.at(0x34u), ctx->f[1]);
    call(rdram, ctx, runtime, 0x225158u, {g.ld32(view + 8u), f.at(0x30u)});
    call(rdram, ctx, runtime, 0x25E7F8u, {g.ld32(view), g.ld32(view + 4u)});
    (static_cast<void>(call(rdram, ctx, runtime, 0x25E440u, {g.ld32(view), g.ld32(view + 8u)})), retVoid(ctx));
}
