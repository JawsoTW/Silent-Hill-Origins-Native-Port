// 0x134718 Footstep_134718(obj, right): one footstep of the player (obj); right = 0 takes the left foot (bone 0x1D,
// counter +0x19C8), else the right (bone 0x18, counter +0x19C4). Finds the bone (CallFindIndex16_101A20 (0x101A20),
// Entry64AtEC_101A60 (0x101A60)) and its world matrix (0x24B670, frame +0x40 +0x10; the world at +0xC), then casts a
// ray
// from 0.5 above the foot to 2.5 below (Call218558OnItem_17BB18 (0x17BB18)). On a hit the matrix is rebuilt on the
// floor:
// the hit point, up = the hit normal, side = (old at x normal) made unit length (Dot3_1190B0 (0x1190B0)), at = normal
// x
// side, and the floor kind comes from the world's table +0x74 by the hit's +0x24 (0x22 with no hit). Standing near a
// marker
// (Global33861C_1586D8 (0x1586D8), NearAnyMarker_157FD8 (0x157FD8)) loads the foot's counter with the marker count
// 0x734FD8 and leaves a full print (Call158100WithPoint735048_1587D0 (0x1587D0), 1.0) with a step sound
// (GetPart40_13C330 (0x13C330), CallOnMain3_10F1F0 (0x10F1F0) on +0x310 with +0x14E8); otherwise a running counter
// leaves a
// print faded by counter / count, counts down (not below 0) and plays the step sound; a counter at 0 plays the
// floor's
// step (Global338300_10EF68 (0x10EF68), CallForPair_10F0B8 (0x10F0B8)).PS2RECOMP-QUIRK: the compares follow IEEE
// rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x134718, Footstep_134718, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), right = arg(ctx, 1);
    const Frame frame(ctx, 0x180);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    const uint32_t sp = frame.at(0);
    const uint32_t index = call(rdram, ctx, runtime, 0x101A20u, {obj, right == 0 ? 0x1Du : 0x18u});
    const uint32_t bone = call(rdram, ctx, runtime, 0x101A60u, {obj, index});
    const uint32_t world = g.ld32(obj + 0xC);
    if (bone == 0 || world == 0)
    {
        ret(ctx, bone);
        return;
    }
    // the foot's world matrix: rows at sp+0 (side), +0x10 (up), +0x20 (at), +0x30 (position)
    call(rdram, ctx, runtime, 0x24B670u, {sp, bone, g.ld32(obj + 0x40) + 0x10});
    const uint32_t pos = frame.at(0x40), at = frame.at(0x50), up = frame.at(0x60), side = frame.at(0x70);
    copy3(pos, sp + 0x30);
    copy3(at, sp + 0x20);
    copy3(up, sp + 0x10);
    copy3(side, sp + 0x00);
    uint32_t kind = 0x22;
    // a ray from 0.5 above the foot to 2.5 below
    const uint32_t top = frame.at(0xB0), bottom = frame.at(0xC0), from = frame.at(0xD0), to = frame.at(0xE0);
    const uint32_t hit = frame.at(0x80);
    copy3(top, pos);
    copy3(bottom, pos);
    g.stf(top + 4, FPU_ADD_S(g.ldf(top + 4), 0.5f));
    g.stf(bottom + 4, FPU_SUB_S(g.ldf(bottom + 4), 2.5f));
    copy3(from, top);
    copy3(to, bottom);
    setReg64(ctx, 8, g.ld64(bottom)); // t0 / t1: left by the copy
    setReg(ctx, 9, g.ld32(bottom + 8));
    if (call(rdram, ctx, runtime, 0x17BB18u, {world, from, to, hit}) != 0)
    {
        // on the floor: the hit point, and the hit normal as up
        copy3(pos, hit + 0x00);
        copy3(up, hit + 0x10);
        {
            const float ux = g.ldf(at + 0), uy = g.ldf(at + 4), uz = g.ldf(at + 8);
            const float nx = g.ldf(up + 0), ny = g.ldf(up + 4), nz = g.ldf(up + 8);
            const float sx = FPU_SUB_S(FPU_MUL_S(uy, nz), FPU_MUL_S(uz, ny));
            const float sz = FPU_SUB_S(FPU_MUL_S(ux, ny), FPU_MUL_S(uy, nx));
            const float sy = FPU_SUB_S(FPU_MUL_S(uz, nx), FPU_MUL_S(ux, nz));
            g.stf(side + 0, sx);
            g.stf(side + 8, sz);
            g.stf(side + 4, sy);
        }
        setReg64(ctx, 8, g.ld64(up)); // t0 / t1: left by the copy
        setReg(ctx, 9, g.ld32(up + 8));
        call(rdram, ctx, runtime, 0x1190B0u, {side, side});
        const float len = FPU_SQRT_S(ctx->f[0]);
        float k = len;
        if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
            k = FPU_DIV_S(1.0f, len);
        const float vx = FPU_MUL_S(g.ldf(side + 0), k);
        const float vy = FPU_MUL_S(g.ldf(side + 4), k);
        const float vz = FPU_MUL_S(g.ldf(side + 8), k);
        g.stf(side + 0, vx);
        g.stf(side + 4, vy);
        g.stf(side + 8, vz);
        // at = up x side
        const float nx = g.ldf(up + 0), ny = g.ldf(up + 4), nz = g.ldf(up + 8);
        const float ax = FPU_SUB_S(FPU_MUL_S(ny, vz), FPU_MUL_S(nz, vy));
        const float ay = FPU_SUB_S(FPU_MUL_S(nz, vx), FPU_MUL_S(nx, vz));
        const float az = FPU_SUB_S(FPU_MUL_S(nx, vy), FPU_MUL_S(ny, vx));
        g.stf(at + 8, az);
        g.stf(at + 4, ay);
        g.stf(at + 0, ax);
        kind = g.ld32(g.ld32(world + 0x74) + g.ld32(hit + 0x24) * 4);
        copy3(sp + 0x10, up);
        copy3(sp + 0x20, at);
        copy3(sp + 0x00, side);
        copy3(sp + 0x30, pos);
        setReg64(ctx, 8, g.ld64(pos)); // t0 / t1: left by the copy
        setReg(ctx, 9, g.ld32(pos + 8));
    }
    copy3(from, pos);
    setReg64(ctx, 4, g.ld64(pos)); // a0 / a1: left by the copy
    setReg(ctx, 5, g.ld32(pos + 8));
    const int32_t count = static_cast<int32_t>(g.ld32(0x734FD8u));
    const uint32_t counter = obj + (right != 0 ? 0x19C4u : 0x19C8u);
    const uint32_t markers = call(rdram, ctx, runtime, 0x1586D8u);
    if (call(rdram, ctx, runtime, 0x157FD8u, {markers, from}) != 0)
    {
        // near a marker: a full print
        g.st32(counter, static_cast<uint32_t>(count));
        const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {obj});
        call(rdram, ctx, runtime, 0x10F1F0u, {obj + 0x310, g.ld32(obj + 0x14E8), where});
        const uint32_t prints = call(rdram, ctx, runtime, 0x1586D8u);
        ctx->f[12] = 1.0f;
        call(rdram, ctx, runtime, 0x1587D0u, {prints, sp});
        retVoid(ctx);
        return;
    }
    const int32_t left = static_cast<int32_t>(g.ld32(counter));
    if (left == 0)
    {
        // the floor's own step
        copy3(from, pos);
        setReg64(ctx, 8, g.ld64(pos)); // t0 / t1: left by the copy
        setReg(ctx, 9, g.ld32(pos + 8));
        const uint32_t steps = call(rdram, ctx, runtime, 0x10EF68u);
        call(rdram, ctx, runtime, 0x10F0B8u, {steps, from, kind});
        retVoid(ctx);
        return;
    }
    // a fading print, counting down
    const float n = FPU_CVT_S_W(count);
    const float m = FPU_CVT_S_W(left);
    if (n == 0.0f)
        ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
    const float fade = FPU_DIV_S(m, n);
    const uint32_t prints = call(rdram, ctx, runtime, 0x1586D8u);
    ctx->f[12] = fade;
    call(rdram, ctx, runtime, 0x1587D0u, {prints, sp});
    // the new count goes through the stack: max(counter - 1, 0)
    const uint32_t slot = frame.at(right != 0 ? 0xF0 : 0xF8);
    const int32_t next = static_cast<int32_t>(g.ld32(counter)) - 1;
    g.st32(slot + 4, 0);
    g.st32(slot, static_cast<uint32_t>(next));
    g.st32(counter, g.ld32(next < 0 ? slot + 4 : slot));
    setReg(ctx, 5, next < 0 ? 1u : 0u); // a1 / a2: left
    setReg(ctx, 6, slot);
    const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {obj});
    call(rdram, ctx, runtime, 0x10F1F0u, {obj + 0x310, g.ld32(obj + 0x14E8), where});
    retVoid(ctx);
}
