// 0x1A3FC0 UpdateAttack_1A3FC0(group, target, self, outDir, f12 lead): one step of an AI (self +0x1510)
// attacking target from its spot (+0x1390; slot 3 for spot 1, 0 for spot 2, else 2 in the table *(self +0x2AA8)
// +0x50). Writes outDir: the flattened, normalized way to the target's position, led (lead > 0) by half its
// flattened facing x +0x1500 / lead. Then by the stage (+0x1394), unless the time +0x134C is above 0 (which ends
// it): 1, in range (InRangeXZ_1A27D8) and facing (Facing_1A26C0): stage 2 (slot 1.0, group +0x470 = 1.5); not in
// range ends it. 2: when the body's +0x178/+0x17C method says so, stage 3 (slot 0, +0x1370 / +0x1380 = 0 when
// +0x1330 is set on spot 2, else the facing and outDir); otherwise group +0x470 counts down by lead and ends it at
// 0. 3: ends it, as lost, once the method says no. Ending clears the slot; lost, each group member (+0xC, +8 of
// them) gets a time of at least a random one between this spot's +0x12D8 and +0x12DC (rand_316030); else, with no
// time left, RandRangeMax134C_1A2370 for spots 0..2. Then stage 0, spot -1, SetMode_1A1768(ai, 2, the target's
// position or 0) and *0x33909C = 0. No target ends it at once (SetMode_1A1768(ai, 0, 0) first). v0 and f0 are left
// as the game leaves them.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A3FC0, UpdateAttack_1A3FC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t group = arg(ctx, 0), target = arg(ctx, 1), self = arg(ctx, 2), outDir = arg(ctx, 3);
    const float lead = ctx->f[12];
    const Frame frame(ctx, 0x170);
    const uint32_t ai = self + 0x1510, body = self + 0x40;
    const uint32_t targetPos = frame.at(0), targetFacing = frame.at(0x10);
    const uint32_t myPos = frame.at(0x20), myFacing = frame.at(0x30);
    const uint32_t aim = frame.at(0x40), way = frame.at(0x50), v60 = frame.at(0x60), v70 = frame.at(0x70);
    const uint32_t v80 = frame.at(0x80), zero = frame.at(0x90), pickAt = frame.at(0x94);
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
    auto bodyMethod = [&]() { // the body's +0x178 / +0x17C method
        const uint32_t vtable = g.ld32(self + 0x74); // (the body's +0x34)
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x178));
        return call(rdram, ctx, runtime, g.ld32(vtable + 0x17C), {body + delta});
    };
    const uint32_t spot = g.ld32(ai + 0x1390);
    const uint32_t slot = spot == 1 ? 3u : spot == 2 ? 0u : 2u;
    const bool timed = setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(ai + 0x134C)));
    bool ended = timed, lost = false;
    g.st32(frame.at(0x98), outDir);
    g.st32(frame.at(0x9C), 0);
    if (target == 0)
    {
        call(rdram, ctx, runtime, 0x1A1768u, {ai, 0, 0});
        ended = true;
    }
    else
    {
        g.st32(frame.at(0xA0), body);
        copy3(targetPos, part40(target), 3, 5);
        copy3(targetFacing, part30(target), 3, 5);
        copy3(myPos, part40(body), 3, 5);
        copy3(myFacing, part30(body), 3, 4);
        g.stf(way, 0.0f);
        g.stf(way + 4, 0.0f);
        g.stf(way + 8, 0.0f);
        copy3(way, part40(target), 7, 3);
        if (setCC(ctx, FPU_C_LT_S(0.0f, lead))) // lead the target by half its (flattened) facing x its +0x1500 / lead
        {
            float k = g.ldf(target + 0x1500);
            copy3(v60, part30(target), 6, 7);
            k = FPU_MUL_S(k, FPU_DIV_S(1.0f, lead));
            const float x = FPU_MUL_S(g.ldf(v60), k), y = FPU_MUL_S(k, 0.0f), z = FPU_MUL_S(g.ldf(v60 + 8), k);
            g.stf(v60, x);
            g.stf(v60 + 4, y);
            g.stf(v60 + 8, z);
            g.stf(v80, FPU_MUL_S(x, 0.5f));
            g.stf(v80 + 8, FPU_MUL_S(z, 0.5f));
            g.stf(v80 + 4, FPU_MUL_S(y, 0.5f));
            copy3(v70, v80, 5, 6);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(way + o, FPU_ADD_S(g.ldf(way + o), g.ldf(v70 + o)));
        }
        copy3(aim, way, 3, 4);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v60 + o, FPU_SUB_S(g.ldf(aim + o), g.ldf(myPos + o)));
        copy3(way, v60, 7, 2);
        g.stf(way + 4, 0.0f);
        call(rdram, ctx, runtime, 0x1190B0u, {way, way});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(way + o, FPU_MUL_S(g.ldf(way + o), k));
        ctx->f[0] = g.ldf(way);
        setReg(ctx, 5, outDir);
        copy3(outDir, way, 6, 7);
        if (!timed)
        {
            const uint32_t stage = g.ld32(ai + 0x1394);
            const uint32_t slotAt = g.ld32(self + 0x2AA8) + 4 * slot + 0x50;
            if (stage == 2)
            {
                setReg(ctx, 5, body);
                if (bodyMethod() != 0)
                {
                    g.st32(ai + 0x1394, 3);
                    g.st32(slotAt, 0);
                    if (g.ld32(ai + 0x1390) == 2 && g.ld32(ai + 0x1330) != 0)
                    {
                        for (uint32_t o = 0; o < 12; o += 4)
                            g.st32(v60 + o, 0);
                        copy3(ai + 0x1370, v60, 6, 7);
                        copy3(ai + 0x1380, v60, 4, 5);
                        setReg(ctx, 2, g.ld32(ai + 0x1330));
                    }
                    else
                    {
                        copy3(v60, myFacing, 2, 3);
                        copy3(ai + 0x1370, v60, 6, 7);
                        copy3(v60, way, 4, 5);
                        copy3(ai + 0x1380, v60, 2, 3); // (v0 as the game leaves it)
                    }
                }
                else
                {
                    const float left = FPU_SUB_S(g.ldf(group + 0x470), lead);
                    g.stf(group + 0x470, left);
                    ctx->f[0] = left;
                    if (setCC(ctx, FPU_C_LE_S(left, 0.0f)))
                        ended = true;
                }
            }
            else if (stage == 1)
            {
                if (call(rdram, ctx, runtime, 0x1A27D8u, {ai, g.ld32(ai + 0x1390), myPos, aim}) == 0)
                    ended = true;
                else if (call(rdram, ctx, runtime, 0x1A26C0u, {ai, g.ld32(ai + 0x1390), myPos, myFacing, aim}) != 0)
                {
                    g.st32(ai + 0x1394, 2);
                    g.stf(slotAt, 1.0f);
                    ctx->f[0] = 1.5f;
                    g.stf(group + 0x470, 1.5f);
                    setReg(ctx, 2, slotAt - 0x50);
                }
            }
            else if (stage == 3)
            {
                setReg(ctx, 6, body);
                if (bodyMethod() == 0)
                {
                    ended = lost = true;
                    g.st32(frame.at(0x9C), 1);
                }
            }
            else
                setReg(ctx, 2, static_cast<int32_t>(stage) < 3 ? 1u : 3u); // (left by the stage tests)
        }
    }
    if (!ended)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t slotAt = g.ld32(self + 0x2AA8) + 0x50 + 4 * slot;
    g.st32(slotAt, 0);
    if (lost) // every member of the group waits a random time between this spot's two
    {
        for (uint32_t i = 0; i < g.ld32(group + 8); ++i)
        {
            const uint32_t member = g.ld32(group + 0xC + 4 * i);
            if (member == 0)
                continue;
            const uint32_t entry = ai + 0x1C * g.ld32(ai + 0x1390);
            const float hi = g.ldf(entry + 0x12DC), lo = g.ldf(entry + 0x12D8);
            const float r = static_cast<float>(static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {})));
            g.st32(zero, 0);
            const float span = FPU_SUB_S(hi, lo);
            const float pick = FPU_ADD_S(lo, FPU_MUL_S(FPU_MUL_S(r, asFloat(0x30000000u)), span)); // r / 2^31
            g.stf(pickAt, pick);
            g.st32(pickAt, g.ld32(setCC(ctx, FPU_C_LT_S(g.ldf(zero), pick)) ? pickAt : zero));
            const uint32_t timeAt = member + 0x1510 + 0x134C;
            g.st32(timeAt, g.ld32(setCC(ctx, FPU_C_LT_S(g.ldf(timeAt), g.ldf(pickAt))) ? pickAt : timeAt));
        }
    }
    else if (!setCC(ctx, FPU_C_LT_S(g.ldf(slotAt), g.ldf(ai + 0x134C))) && g.ld32(ai + 0x1390) < 3)
    {
        const uint32_t entry = ai + 0x1C * g.ld32(ai + 0x1390);
        ctx->f[13] = g.ldf(entry + 0x12DC);
        ctx->f[12] = g.ldf(entry + 0x12D8);
        call(rdram, ctx, runtime, 0x1A2370u, {ai});
    }
    g.st32(ai + 0x1394, 0);
    g.st32(ai + 0x1390, 0xFFFFFFFFu);
    const uint32_t at = target != 0 ? call(rdram, ctx, runtime, 0x13C330u, {target}) : 0u;
    call(rdram, ctx, runtime, 0x1A1768u, {ai, 2, at});
    g.st32(0x33909Cu, 0);
    retVoid(ctx);
}
