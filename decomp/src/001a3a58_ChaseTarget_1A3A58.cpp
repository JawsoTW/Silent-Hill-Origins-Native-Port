// 0x1A3A58 ChaseTarget_1A3A58(unused, target, self, outDir, outSpeed, f12 lead): one step of the AI (self
// +0x1510) chasing target. No target: SetMode_1A1768(ai, 0, 0). Else aims at the target's position (GetPart40),
// led (lead > 0) by half its flattened facing x +0x1500 / lead; with no spot picked (+0x1390 = -1) and no time
// left (+0x134C not > 0) picks one (ChooseSpawnPoint_1A1898 with the target's +0x178/+0x17C method's answer;
// +0x13A0 = self +0x27F0 + 0x1C x spot). While no one has done it yet (*0x33909C), a spot in range
// (InRangeXZ_1A27D8) the way to which is clear (IsBlocked_1A4F68, or self +0x2D84 = 0) starts mode 3 (+0x1394 = 1,
// *0x33909C = 1). Otherwise: within the two GetFloat4C_125D68 radii + 0.25, stops (Reset_1A2698, outDir = the way
// to the target normalized, outSpeed 0); else MoveTo_1A25A8 the target's position and, when
// GetChaseDirection_1A1DF8 gives a way, outSpeed 1. Last, a spot whose +0x12E0 is above 0 is given up when +0x13A0
// is not (RandRangeMax134C_1A2370 for spots 0..2, +0x1394 = 0, +0x1390 = -1). v0 and f0 are left as the game
// leaves them.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A3A58, ChaseTarget_1A3A58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t target = arg(ctx, 1), self = arg(ctx, 2), outDir = arg(ctx, 3), outSpeed = arg(ctx, 4);
    const float lead = ctx->f[12];
    const Frame frame(ctx, 0x140);
    const uint32_t ai = self + 0x1510, body = self + 0x40;
    const uint32_t targetPos = frame.at(0), myPos = frame.at(0x10), myFacing = frame.at(0x20), spotAim = frame.at(0x30);
    const uint32_t aim = frame.at(0x40), v50 = frame.at(0x50), v60 = frame.at(0x60), v70 = frame.at(0x70);
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    auto part40 = [&](uint32_t obj) { return call(rdram, ctx, runtime, 0x13C330u, {obj}); };
    auto part30 = [&](uint32_t obj) { return call(rdram, ctx, runtime, 0x13C3C0u, {obj}); };
    auto mode = [&]() { return g.ld32(ai + 0x1390); };
    // the end: a picked spot with a time (+0x12E0) is given up once +0x13A0 runs out
    auto finish = [&]() {
        const uint32_t spot = mode();
        if (spot == 0xFFFFFFFFu)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t entry = ai + 0x1C * spot;
        ctx->f[0] = g.ldf(entry + 0x12E0);
        if (!setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[0])))
        {
            ret(ctx, entry);
            return;
        }
        ctx->f[0] = g.ldf(ai + 0x13A0);
        if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[0])))
        {
            ret(ctx, 1);
            return;
        }
        if (spot < 3)
        {
            ctx->f[13] = g.ldf(entry + 0x12DC);
            ctx->f[12] = g.ldf(entry + 0x12D8);
            call(rdram, ctx, runtime, 0x1A2370u, {ai});
        }
        g.st32(ai + 0x1394, 0);
        g.st32(ai + 0x1390, 0xFFFFFFFFu);
        ret(ctx, 0xFFFFFFFFu);
    };

    if (target == 0)
    {
        call(rdram, ctx, runtime, 0x1A1768u, {ai, 0, 0});
        finish();
        return;
    }
    copy3(targetPos, part40(target), 3, 5);
    copy3(myPos, part40(body), 8, 3);
    copy3(myFacing, part30(body), 7, 8);
    g.stf(aim, 0.0f);
    g.stf(aim + 4, 0.0f);
    g.stf(aim + 8, 0.0f);
    copy3(aim, part40(target), 5, 6);
    if (setCC(ctx, FPU_C_LT_S(0.0f, lead))) // lead the target by half its (flattened) facing x its +0x1500 / lead
    {
        float k = g.ldf(target + 0x1500);
        copy3(v50, part30(target), 3, 4);
        k = FPU_MUL_S(k, FPU_DIV_S(1.0f, lead));
        const float x = FPU_MUL_S(g.ldf(v50), k), y = FPU_MUL_S(k, 0.0f), z = FPU_MUL_S(g.ldf(v50 + 8), k);
        g.stf(v50, x);
        g.stf(v50 + 4, y);
        g.stf(v50 + 8, z);
        g.stf(v70, FPU_MUL_S(x, 0.5f));
        g.stf(v70 + 8, FPU_MUL_S(z, 0.5f));
        g.stf(v70 + 4, FPU_MUL_S(y, 0.5f));
        copy3(v60, v70, 7, 8);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(aim + o, FPU_ADD_S(g.ldf(aim + o), g.ldf(v60 + o)));
    }
    copy3(spotAim, aim, 4, 5);
    if (mode() == 0xFFFFFFFFu && !setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(ai + 0x134C))))
    {
        const uint32_t vtable = g.ld32(target + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x178));
        const uint32_t picked = call(rdram, ctx, runtime, g.ld32(vtable + 0x17C), {target + delta});
        call(rdram, ctx, runtime, 0x1A1898u, {ai, myPos, myFacing, spotAim, picked});
        g.stf(ai + 0x13A0, g.ldf(self + 0x27F0 + 0x1C * mode()));
    }
    if (g.ld32(0x33909Cu) == 0 && call(rdram, ctx, runtime, 0x1A27D8u, {ai, mode(), myPos, spotAim}) != 0)
    {
        bool clear = true; // (no check when self +0x2D84 is 0)
        if (g.ld32(self + 0x2D84) != 0)
        {
            copy3(aim, part40(target), 5, 6);
            copy3(v50, part40(body), 3, 6);
            ctx->f[12] = 1.0f;
            clear = call(rdram, ctx, runtime, 0x1A4F68u, {aim, v50}) != 0;
        }
        if (clear)
        {
            call(rdram, ctx, runtime, 0x1A1768u, {ai, 3, spotAim});
            g.st32(ai + 0x1394, 1);
            g.st32(0x33909Cu, 1);
            finish();
            return;
        }
    }
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(v50 + o, FPU_SUB_S(g.ldf(targetPos + o), g.ldf(myPos + o)));
    copy3(aim, v50, 2, 3);
    const float x = g.ldf(aim), y = g.ldf(aim + 4), z = g.ldf(aim + 8);
    const float distSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
    call(rdram, ctx, runtime, 0x125D68u, {body});
    float reach = ctx->f[0];
    call(rdram, ctx, runtime, 0x125D68u, {target});
    reach = FPU_ADD_S(FPU_ADD_S(reach, ctx->f[0]), 0.25f);
    reach = FPU_MUL_S(reach, reach);
    if (setCC(ctx, FPU_C_LE_S(distSq, reach))) // close enough: stop, facing the target
    {
        call(rdram, ctx, runtime, 0x1A2698u, {ai});
        call(rdram, ctx, runtime, 0x1190B0u, {aim, aim});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(aim + o, FPU_MUL_S(g.ldf(aim + o), k));
        ctx->f[0] = g.ldf(aim);
        copy3(outDir, aim, 6, 7);
        g.st32(outSpeed, 0);
    }
    else
    {
        copy3(v50, targetPos, 3, 6);
        call(rdram, ctx, runtime, 0x1A25A8u, {ai, v50});
        ctx->f[12] = lead;
        if (call(rdram, ctx, runtime, 0x1A1DF8u, {ai, self, outDir}) != 0)
        {
            ctx->f[0] = 1.0f;
            g.stf(outSpeed, 1.0f);
        }
    }
    finish();
}
