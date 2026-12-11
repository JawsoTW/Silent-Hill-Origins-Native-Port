// 0x1C8D38 SetupView_1C8D38(obj, fov): builds the object's 3D view: a world 0x25C808(box -100 .. 100) into +0x2A0,
// three lights 0x257830(0x80) into +0x2A4 .. +0x2AC with frames 0x226248() into +0x2B8 .. +0x2C0, a camera
// 0x225270() into +0x2B0 with frame 0x226248() into +0x2B4 (taking +0x60/+0x64 from the current scene's 0x1D8030()
// +0xC), attaches each frame (0x226810, 0x22B5A8), places the lights from the 12-byte entries at 0x69FA70
// (0x226760) with range 50 (0x2570E8), sets the camera's near 0.1 / far 50 planes (0x224EF0, 0x224F30), keeps fov
// at +0x38C, sets the view window from tan(fov in radians) (0x26C680; half of it wide and that / 1.142857 high,
// 0x225158), and adds the lights and the camera to the world (0x25E7F8, 0x25E440).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C8D38, SetupView_1C8D38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float fov = ctx->f[12];
    Frame f(ctx, 0xC0);
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t slots[7] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x30u), reg64(ctx, 31));
        g.stf(f.at(0xB0u), ctx->f[20]);
    }
    const uint32_t box = f.at(0);
    for (uint32_t k = 0; k < 3; ++k)
    {
        g.stf(box + k * 4u, 100.0f);
        g.stf(box + 0xCu + k * 4u, -100.0f);
    }
    g.st32(obj + 0x2A0u, call(rdram, ctx, runtime, 0x25C808u, {box}));
    for (uint32_t k = 0; k < 3; ++k)
    {
        g.st32(obj + 0x2A4u + k * 4u, call(rdram, ctx, runtime, 0x257830u, {0x80u}));
        g.st32(obj + 0x2B8u + k * 4u, call(rdram, ctx, runtime, 0x226248u, {}));
    }
    g.st32(obj + 0x2B0u, call(rdram, ctx, runtime, 0x225270u, {}));
    g.st32(obj + 0x2B4u, call(rdram, ctx, runtime, 0x226248u, {}));
    const uint32_t scene = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0xCu);
    g.st32(g.ld32(obj + 0x2B0u) + 0x60u, g.ld32(scene + 0x60u));
    g.st32(g.ld32(obj + 0x2B0u) + 0x64u, g.ld32(scene + 0x64u));
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(obj + 0x2B4u), scene});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x2B0u), g.ld32(obj + 0x2B4u)});
    for (uint32_t k = 0; k < 3; ++k)
    {
        const uint32_t light = obj + 0x2A4u + k * 4u, frame = obj + 0x2B8u + k * 4u;
        call(rdram, ctx, runtime, 0x226810u, {g.ld32(frame)});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(light), g.ld32(frame)});
        call(rdram, ctx, runtime, 0x226760u, {g.ld32(frame), 0x69FA70u + k * 0xCu, 0});
        ctx->f[12] = 50.0f;
        call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(light)});
    }
    ctx->f[12] = asFloat(0x3DCCCCCDu); // 0.1
    call(rdram, ctx, runtime, 0x224EF0u, {g.ld32(obj + 0x2B0u)});
    ctx->f[12] = 50.0f;
    call(rdram, ctx, runtime, 0x224F30u, {g.ld32(obj + 0x2B0u)});
    g.stf(obj + 0x38Cu, fov);
    ctx->f[12] = FPU_MUL_S(fov, asFloat(0x3C8EFA35u)); // degrees to radians
    call(rdram, ctx, runtime, 0x26C680u, {});
    const uint32_t window = f.at(0x20u);
    const float width = FPU_MUL_S(ctx->f[0], 0.5f);
    g.stf(window, width);
    g.stf(window + 4u, FPU_DIV_S(width, asFloat(0x3F924925u)));
    call(rdram, ctx, runtime, 0x225158u, {g.ld32(obj + 0x2B0u), window});
    for (uint32_t k = 0; k < 3; ++k)
        call(rdram, ctx, runtime, 0x25E7F8u, {g.ld32(obj + 0x2A0u), g.ld32(obj + 0x2A4u + k * 4u)});
    call(rdram, ctx, runtime, 0x25E440u, {g.ld32(obj + 0x2A0u), g.ld32(obj + 0x2B0u)});
    retVoid(ctx);
}
