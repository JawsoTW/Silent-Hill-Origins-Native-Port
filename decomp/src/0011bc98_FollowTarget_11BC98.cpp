// 0x11BC98 FollowTarget_11BC98(cam, target): with a target whose +0x34 has one of its low two bits set, the
// camera's frame (+0x40) moves towards a point behind the target and looks at another. The axis is the target's
// direction
// (+0xC..+0x14) crossed with up (0, 1, 0); the offset (0, +0x90, -+0x8C) turned by it (func_24EBA8 (0x24EBA8)) gives
// the
// point the position (frame +0x40..+0x48) closes on by the rate +0x98; the offset (0, 0, +0x94) turned the same way
// is the
// look point, less the new position, handed to BuildLookAxes_111B70 (0x111B70)(cam, frame + 0x10, &look, 0). The
// frame
// is then marked changed (func_2264B8 (0x2264B8)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11BC98, FollowTarget_11BC98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), target = arg(ctx, 1);
    if (target == 0)
    {
        retVoid(ctx);
        return;
    }
    if ((g.ld8(target + 0x34) & 3) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x120);
    const uint32_t axis = frame.at(0), dir = frame.at(0x20), origin = frame.at(0x30);
    const uint32_t from = frame.at(0x40), copy = frame.at(0x50), point = frame.at(0x60), step = frame.at(0x70);
    const uint32_t from2 = frame.at(0x80), copy2 = frame.at(0x90), look = frame.at(0xA0), toLook = frame.at(0xB0);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(origin + i, g.ld32(target + i));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(dir + i, g.ld32(target + 0xC + i));
    const float zero = 0.0f, one = 1.0f;
    g.stf(frame.at(0x14), one);
    g.stf(frame.at(0x18), zero);
    g.stf(frame.at(0x10), zero);
    // the direction crossed with up (0, 1, 0), each part as the game works it out (times 0 included)
    const float x = g.ldf(dir + 0), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
    g.stf(axis + 4, FPU_SUB_S(FPU_MUL_S(x, zero), FPU_MUL_S(z, zero)));
    g.stf(axis + 8, FPU_SUB_S(FPU_MUL_S(y, zero), x));
    g.stf(axis + 0, FPU_SUB_S(z, FPU_MUL_S(y, zero)));
    const uint32_t camFrame = g.ld32(cam + 0x40);
    const uint32_t pos = camFrame + 0x40;
    // a3 / t0: left by the copy of the direction
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(target + 0xC + 4)) << 32 | g.ld32(target + 0xC));
    setReg(ctx, 8, g.ld32(target + 0x14));
    call(rdram, ctx, runtime, 0x3124F4u, {point, 0, 0xC});
    g.stf(point + 4, g.ldf(cam + 0x90));
    g.stf(point + 8, FPU_NEG_S(g.ldf(cam + 0x8C)));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(copy + i, g.ld32(point + i));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(from + i, g.ld32(copy + i));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(copy + 4)) << 32 | g.ld32(copy));
    setReg(ctx, 8, g.ld32(copy + 8));
    call(rdram, ctx, runtime, 0x24EBA8u, {point, from, axis});
    const float rate = g.ldf(cam + 0x98);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(step + i, FPU_MUL_S(FPU_SUB_S(g.ldf(point + i), g.ldf(pos + i)), rate));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(pos + i, FPU_ADD_S(g.ldf(pos + i), g.ldf(step + i)));
    call(rdram, ctx, runtime, 0x3124F4u, {look, 0, 0xC});
    g.stf(look + 8, g.ldf(cam + 0x94));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(copy2 + i, g.ld32(look + i));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(from2 + i, g.ld32(copy2 + i));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(copy2 + 4)) << 32 | g.ld32(copy2));
    setReg(ctx, 8, g.ld32(copy2 + 8));
    call(rdram, ctx, runtime, 0x24EBA8u, {look, from2, axis});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(toLook + i, FPU_SUB_S(g.ldf(look + i), g.ldf(pos + i)));
    call(rdram, ctx, runtime, 0x111B70u, {cam, camFrame + 0x10, toLook, 0});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(cam + 0x40)});
    retVoid(ctx);
}
