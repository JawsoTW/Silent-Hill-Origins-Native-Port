// 0x1291D0 OnMessage_1291D0(obj, msg): the player wrapper's message handler (the player at +0x40); msg = {id,
// data}. After the player's own (OnMessage_120F98 (0x120F98)): 0x6B45E8 answers obj into data; IGCStart (0x6CBCF0)
// and
// IGCEnd (0x6CBCF8) clear / set +0x284C and the player's +0xD10; 0x6F8188 puts the player at the target the script
// names (+0x28C4 / +0x28C8, GetGlobal_1A47B0 (0x1A47B0), FindAndApply_1A4B50 (0x1A4B50); GetPart40_13C330 (0x13C330),
// GetPart30_13C3C0 (0x13C3C0), SetPose_1296B8 (0x1296B8)); at IGCEnd the cutscene's last rotation (a quaternion in
// the
// motion record, CallFindIndex16_101A20 (0x101A20)) turns the frame (+0x80) upright: its "at" flattened and made unit
// length (Dot3_1190B0 (0x1190B0)), up = y, right = up x at (ClearFlags20003_24B650 (0x24B650)). 0x6F8888 drops the
// player from 1000 when it fell below -750 (the vtable +0x34 slot 0x2A0 method) and, with +0xC4 and a camera
// (Addr6F8948_1D8030 (0x1D8030) +0xC), fades by the camera's distance (FadeByDistance_12B3F0 (0x12B3F0)); 0x6B45F8
// sets
// the light slot +0x29B4 on or off (SetMode_1A1768 (0x1A1768) when off, GetOrAddNamedSlot1_19FF28 (0x19FF28)); the id
// at +0x2D74 shows / hides the children (ForEachChild_13BBC0 (0x13BBC0)). Leaves v0 as the original.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1291D0, OnMessage_1291D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    const uint32_t player = obj + 0x40;
    call(rdram, ctx, runtime, 0x120F98u, {player, msg});
    const uint32_t id = g.ld32(msg + 0);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    if (id == g.ld32(0x6B45E8u))
    {
        g.st32(msg + 4, obj);
        ret(ctx, 0x6D0000u); // v0: left from a lui
        return;
    }
    if (id == g.ld32(0x6CBCF0u)) // IGCStart
    {
        g.st32(obj + 0x284C, 0);
        g.st32(player + 0xD10, 0);
        ret(ctx, 0x700000u);
        return;
    }
    if (id == g.ld32(0x6F8188u))
    {
        const uint32_t scripts = call(rdram, ctx, runtime, 0x1A47B0u);
        const uint32_t scriptA = g.ld32(obj + 0x28C4), scriptB = g.ld32(obj + 0x28C8);
        const uint32_t target = call(rdram, ctx, runtime, 0x1A4B50u, {scripts, scriptA, scriptB});
        if (target == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t where = frame.at(0), facing = frame.at(0x10);
        copy3(where, call(rdram, ctx, runtime, 0x13C330u, {target}));
        setReg(ctx, 5, g.ld32(where + 8)); // a1: left by the copy
        copy3(facing, call(rdram, ctx, runtime, 0x13C3C0u, {target}));
        setReg64(ctx, 8, g.ld64(facing)); // t0 / t1: left by the copy
        setReg(ctx, 9, g.ld32(facing + 8));
        call(rdram, ctx, runtime, 0x1296B8u, {obj, where, facing});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6CBCF8u)) // IGCEnd
    {
        g.st32(obj + 0x284C, 1);
        g.st32(player + 0xD10, 1);
        // the cutscene motion's last rotation
        uint32_t rot = 0;
        if (g.ld32(player + 0x198) != 0)
        {
            const uint32_t index = call(rdram, ctx, runtime, 0x101A20u, {player, 0});
            if (index != 0xFFFFFFFFu)
            {
                const uint32_t motion = g.ld32(player + 0x198);
                rot = motion + index * g.ld32(motion + 0x24) + 0x4C;
            }
        }
        if (rot == 0)
        {
            ret(ctx, 3); // v0: left
            return;
        }
        // the quaternion (+8 x, +0xC y, +0x10 z, +0x14 w) as a matrix on the stack
        const uint32_t m = frame.at(0x20), sq = frame.at(0x60), scaled = frame.at(0);
        const float x = g.ldf(rot + 0x8), y = g.ldf(rot + 0xC), z = g.ldf(rot + 0x10), w = g.ldf(rot + 0x14);
        const float xyz = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
        const float lenSq = FPU_ADD_S(FPU_MUL_S(w, w), xyz);
        if (lenSq == 0.0f)
            ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
        const float s = FPU_DIV_S(2.0f, lenSq);
        const float xs = FPU_MUL_S(x, s), ys = FPU_MUL_S(y, s), zs = FPU_MUL_S(z, s);
        g.stf(scaled + 0, xs);
        g.stf(scaled + 4, ys);
        g.stf(scaled + 8, zs);
        const float wx = FPU_MUL_S(xs, g.ldf(rot + 0x14)), wy = FPU_MUL_S(ys, g.ldf(rot + 0x14));
        const float wz = FPU_MUL_S(zs, g.ldf(rot + 0x14));
        g.stf(scaled + 0x10, wx);
        g.stf(scaled + 0x14, wy);
        g.stf(scaled + 0x18, wz);
        const float xx = FPU_MUL_S(g.ldf(rot + 0x8), xs), yy = FPU_MUL_S(g.ldf(rot + 0xC), ys);
        const float zz = FPU_MUL_S(g.ldf(rot + 0x10), zs);
        const float yz = FPU_MUL_S(g.ldf(rot + 0xC), zs), xz = FPU_MUL_S(g.ldf(rot + 0x10), xs);
        const float xy = FPU_MUL_S(g.ldf(rot + 0x8), ys);
        g.stf(sq + 0x0, xx);
        g.stf(sq + 0x4, yy);
        g.stf(sq + 0x8, zz);
        g.stf(sq + 0x10, yz);
        g.stf(sq + 0x14, xz);
        g.stf(sq + 0x18, xy);
        g.stf(m + 0x00, FPU_SUB_S(1.0f, FPU_ADD_S(yy, zz)));
        g.stf(m + 0x04, FPU_ADD_S(xy, wz));
        g.stf(m + 0x08, FPU_SUB_S(xz, wy));
        g.st32(m + 0x0C, 3);
        g.stf(m + 0x10, FPU_SUB_S(xy, wz));
        g.stf(m + 0x14, FPU_SUB_S(1.0f, FPU_ADD_S(zz, xx)));
        g.stf(m + 0x18, FPU_ADD_S(yz, wx));
        g.stf(m + 0x20, FPU_ADD_S(xz, wy));
        g.stf(m + 0x24, FPU_SUB_S(yz, wx));
        g.stf(m + 0x28, FPU_SUB_S(1.0f, FPU_ADD_S(xx, yy)));
        for (uint32_t o = 0x30; o < 0x3C; o += 4)
            g.st32(m + o, 0);
        // its "at", flat and unit length
        const uint32_t at = frame.at(0x60);
        copy3(at, m + 0x20);
        setReg64(ctx, 8, g.ld64(at)); // t0 / t1: left by the copy
        setReg(ctx, 9, g.ld32(at + 8));
        g.st32(at + 4, 0);
        call(rdram, ctx, runtime, 0x1190B0u, {at, at});
        const float len = FPU_SQRT_S(ctx->f[0]);
        float k = len;
        if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
            k = FPU_DIV_S(1.0f, len);
        const float ax = FPU_MUL_S(g.ldf(at + 0), k);
        const float ay = FPU_MUL_S(g.ldf(at + 4), k);
        const float az = FPU_MUL_S(g.ldf(at + 8), k);
        g.stf(at + 0, ax);
        g.stf(at + 4, ay);
        g.stf(at + 8, az);
        // up = y, right = up x at
        const uint32_t up = frame.at(0), right = frame.at(0x10);
        g.st32(up + 8, 0);
        g.st32(up + 0, 0);
        g.stf(up + 4, 1.0f);
        const float zero = g.ldf(up + 8);
        g.stf(right + 8, FPU_SUB_S(FPU_MUL_S(ay, zero), ax));
        g.stf(right + 4, FPU_SUB_S(FPU_MUL_S(ax, zero), FPU_MUL_S(az, zero)));
        g.stf(right + 0, FPU_SUB_S(az, FPU_MUL_S(ay, zero)));
        const uint32_t mat = g.ld32(obj + 0x80) + 0x10;
        copy3(mat + 0x00, right);
        copy3(mat + 0x10, up);
        copy3(mat + 0x20, at);
        setReg(ctx, 5, g.ld32(right + 8)); // a1 / a2 / a3 / t0 / t1: left by the copies
        setReg64(ctx, 6, g.ld64(at));
        setReg(ctx, 7, g.ld32(at + 8));
        setReg64(ctx, 8, g.ld64(up));
        setReg(ctx, 9, g.ld32(up + 8));
        call(rdram, ctx, runtime, 0x24B650u, {mat});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6F8888u))
    {
        const uint32_t where = frame.at(0), camPos = frame.at(0x10), camCopy = frame.at(0x20);
        call(rdram, ctx, runtime, 0x13C308u, {player, where});
        ctx->f[1] = g.ldf(where + 4); // f1 / f0: left by the compare
        ctx->f[0] = asFloat(0xC43B8000u);
        if (setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0]))) // fell below -750
        {
            ctx->f[12] = 1000.0f;
            const uint32_t vtable = g.ld32(player + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x2A0));
            const uint32_t method = g.ld32(vtable + 0x2A4);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {player + delta});
        }
        if (g.ld32(player + 0xC4) == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t view = call(rdram, ctx, runtime, 0x1D8030u);
        if (g.ld32(view + 0xC) == 0)
        {
            ret(ctx, view);
            return;
        }
        const uint32_t camFrame = g.ld32(g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0xC) + 4);
        if (camFrame == 0)
        {
            ret(ctx, 0);
            return;
        }
        copy3(camPos, camFrame + 0x40);
        copy3(camCopy, camPos);
        setReg64(ctx, 7, g.ld64(camCopy)); // a3 / t0: left by the copy
        setReg(ctx, 8, g.ld32(camCopy + 8));
        call(rdram, ctx, runtime, 0x12B3F0u, {obj, camCopy});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B45F8u))
    {
        const bool on = g.ld32(msg + 4) != 0;
        if (!on)
            call(rdram, ctx, runtime, 0x1A1768u, {obj + 0x1510, 0, 0});
        call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x360, obj + 0x29B4, on ? 1u : 0u});
        retVoid(ctx);
        return;
    }
    if (id != g.ld32(obj + 0x2D74))
    {
        ret(ctx, g.ld32(obj + 0x2D74));
        return;
    }
    call(rdram, ctx, runtime, 0x13BBC0u, {player, g.ld32(player + 0xC4), g.ld32(msg + 4) == 0 ? 1u : 0u});
    retVoid(ctx);
}
