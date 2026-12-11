// 0x1AC890 AvoidOthers_1AC890(steer): when steer's velocity (+0x20) is not about 0, adds to it a
// SteerAround_1AC388 push away from each other one in the list GetGlobal_1A47B0 gives (when
// IsGlobal3390A0Set_1A4760: +8 of them from +0xC, copied to the stack) whose own steering (+0x2740) is not this
// one: from its position (GetPart40Vec40_13C308 of its +0x40), with its +0x2A90 as the speed and twice its
// GetFloat4C_125D68 as the radius. v0 and f0 are left as the game leaves them.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1AC890, AvoidOthers_1AC890, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t steer = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t sum = frame.at(0), push = frame.at(0x10), list = frame.at(0x20), others = frame.at(0x28);
    const uint32_t pos = frame.at(0x50), copyAt = frame.at(0x60);
    const float vx = g.ldf(steer + 0x20), vy = g.ldf(steer + 0x24), vz = g.ldf(steer + 0x28);
    const float speedSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(vx, vx), FPU_MUL_S(vy, vy)), FPU_MUL_S(vz, vz));
    if (setCC(ctx, FPU_C_LT_S(speedSq, asFloat(0x38D1B717u)))) // 0.0001
    {
        ctx->f[0] = speedSq;
        setReg(ctx, 2, steer + 0x20);
        retVoid(ctx);
        return;
    }
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(sum + o, g.ld32(steer + 0x20 + o));
    call(rdram, ctx, runtime, 0x3124F4u, {list, 0, 0x2C}); // +0 the index, +4 the count, +8 the others
    if (call(rdram, ctx, runtime, 0x1A4760u, {}) != 0)
    {
        const uint32_t from = call(rdram, ctx, runtime, 0x1A47B0u, {});
        g.st32(list + 4, g.ld32(from + 8));
        for (uint32_t i = 0; i < g.ld32(list + 4); ++i)
            g.st32(others + 4 * i, g.ld32(from + 0xC + 4 * i));
    }
    auto other = [&]() { return g.ld32(others + 4 * g.ld32(list)); };
    while (g.ld32(list) != g.ld32(list + 4))
    {
        if (steer != other() + 0x2740)
        {
            call(rdram, ctx, runtime, 0x13C308u, {other() + 0x40, pos});
            for (uint32_t o = 0; o < 12; o += 4)
                g.st32(copyAt + o, g.ld32(pos + o));
            call(rdram, ctx, runtime, 0x125D68u, {other() + 0x40});
            ctx->f[13] = FPU_ADD_S(ctx->f[0], ctx->f[0]);
            ctx->f[12] = g.ldf(other() + 0x2A90);
            const bool pushed = call(rdram, ctx, runtime, 0x1AC388u, {steer, copyAt, push}) != 0;
            if (pushed)
                for (uint32_t o = 0; o < 12; o += 4)
                    g.stf(sum + o, FPU_ADD_S(g.ldf(sum + o), g.ldf(push + o)));
            ctx->f[0] = g.ldf(sum);
        }
        if (g.ld32(list) < g.ld32(list + 4))
            g.st32(list, g.ld32(list) + 1);
    }
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(steer + 0x20 + o, g.ld32(sum + o));
    setReg(ctx, 2, g.ld32(list + 4));
    retVoid(ctx);
}
