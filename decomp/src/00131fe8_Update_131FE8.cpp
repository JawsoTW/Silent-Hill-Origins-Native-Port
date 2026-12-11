// 0x131FE8 Update_131FE8(obj, dt): the player's per-frame update. After Call19FF28Then1A00B8_126BD8 (0x126BD8), a new
// facing from TakeResult_126878 (0x126878, into a vector that starts as up (0, 1, 0)) first sets each of obj's slots
// (+0x21C, +0x25C of them) that the slot table at 0x338668 has in state 2 (GetCurrentSlotByte_165730 (0x165730),
// OrHalf34_165878 (0x165878)), then becomes the matrix's third row (normalised) and its cross with up the first row
// (GetPart30_13C3C0 (0x13C3C0), GetPart10_13C350 (0x13C350)), and the frame is marked changed (ClearFlags20003_24B650
// (0x24B650), LinkIntoList731084_2264B8 (0x2264B8)). Then _121AF0 (0x121AF0) and _123480 (0x123480) run with dt, the
// two
// fades +0x1BA0 / +0x1BA8 move by their rates (+0x1BA4 / +0x1BAC) times dt up to 1, the second goes to
// SetFloat3386B0Fixed_168A90 (0x168A90), and the flicker (Flicker_133238 (0x133238)) is 1.1 times Progress150C_137508
// (0x137508) (not below 0) plus TotalFloat68_1689F0 (0x1689F0) plus the first fade, up to 1. Last, obj's method
// +0x78's
// answer goes to the handle at 0x6B44C8 (NotifyAndRelease_1FF460 (0x1FF460)), PlaceSound_130028 (0x130028) runs, and
// when
// the action entry's name (CurEntry98Plus4_1A0860 (0x1A0860)) is the one at 0x68DD28, NextStep_1269C0 (0x1269C0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x131FE8, Update_131FE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x100);
    const uint32_t facing = frame.at(0), side = frame.at(0x10), up = frame.at(0x20), msg = frame.at(0x30);
    const float one = 1.0f, zero = 0.0f;
    call(rdram, ctx, runtime, 0x126BD8u, {obj});
    g.st32(up + 0, 0);
    g.stf(up + 4, one);
    g.st32(up + 8, 0);
    if (call(rdram, ctx, runtime, 0x126878u, {obj, facing}) != 0)
    {
        if (g.ld32(obj + 0x25C) != 0)
        {
            uint32_t i = 0;
            do
            {
                const uint32_t slot = g.ld32(obj + 0x21C + 4 * i);
                if (call(rdram, ctx, runtime, 0x165730u, {g.ld32(0x338668u), slot}) == 2)
                    call(rdram, ctx, runtime, 0x165878u, {g.ld32(0x338668u), slot, 2});
                ++i;
            } while (i < g.ld32(obj + 0x25C));
        }
        call(rdram, ctx, runtime, 0x1190B0u, {facing, facing});
        ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
        float k = ctx->f[1];
        if (setCC(ctx, FPU_C_LT_S(zero, ctx->f[1])))
            k = FPU_DIV_S(one, ctx->f[1]);
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(facing + c, FPU_MUL_S(g.ldf(facing + c), k));
        // side = up x facing
        const float ux = g.ldf(up + 0), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
        const float fx = g.ldf(facing + 0), fy = g.ldf(facing + 4), fz = g.ldf(facing + 8);
        g.stf(side + 0, FPU_SUB_S(FPU_MUL_S(uy, fz), FPU_MUL_S(uz, fy)));
        g.stf(side + 8, FPU_SUB_S(FPU_MUL_S(ux, fy), FPU_MUL_S(uy, fx)));
        g.stf(side + 4, FPU_SUB_S(FPU_MUL_S(uz, fx), FPU_MUL_S(ux, fz)));
        const uint32_t row3 = call(rdram, ctx, runtime, 0x13C3C0u, {obj});
        g.stu64(row3, g.ldu64(facing));
        g.st32(row3 + 8, g.ld32(facing + 8));
        setReg(ctx, 5, g.ld32(facing + 8));
        const uint32_t row1 = call(rdram, ctx, runtime, 0x13C350u, {obj});
        g.stu64(row1, g.ldu64(side));
        g.st32(row1 + 8, g.ld32(side + 8));
        call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x40) + 0x10});
        call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
    }
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x121AF0u, {obj});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x123480u, {obj, 0});
    for (uint32_t fade : {0x1BA0u, 0x1BA8u})
    {
        const float value = FPU_ADD_S(g.ldf(obj + fade), FPU_MUL_S(g.ldf(obj + fade + 4), dt));
        g.stf(obj + fade, value);
        if (setCC(ctx, FPU_C_LT_S(one, value)))
            g.stf(obj + fade, one);
    }
    ctx->f[12] = g.ldf(obj + 0x1BA8);
    call(rdram, ctx, runtime, 0x168A90u);
    call(rdram, ctx, runtime, 0x137508u, {obj});
    float flicker = FPU_MUL_S(ctx->f[0], asFloat(0x3F8CCCCDu)); // 1.1
    if (setCC(ctx, FPU_C_LT_S(flicker, zero)))
        flicker = zero;
    call(rdram, ctx, runtime, 0x1689F0u);
    flicker = FPU_ADD_S(FPU_ADD_S(flicker, ctx->f[0]), g.ldf(obj + 0x1BA0));
    if (setCC(ctx, FPU_C_LT_S(one, flicker)))
        flicker = one;
    ctx->f[12] = flicker;
    ctx->f[13] = dt;
    call(rdram, ctx, runtime, 0x133238u, {obj});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x78));
    const uint32_t method = g.ld32(vtable + 0x7C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t handle = g.ld32(0x6B44C8u);
    g.st32(msg + 4, reg(ctx, 2));
    g.st32(msg, handle);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    call(rdram, ctx, runtime, 0x130028u, {obj});
    const uint32_t name = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    if (call(rdram, ctx, runtime, 0x31287Cu, {name, 0x68DD28u}) == 0)
        call(rdram, ctx, runtime, 0x1269C0u, {obj});
    retVoid(ctx);
}
