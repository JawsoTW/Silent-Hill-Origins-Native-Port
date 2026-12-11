// 0x115C08 SlideAgainstWalls_115C08(cam, pos, target, want, ring): moves the camera position pos toward want on the
// flat
// (x, z) against the walls (+0x204 planes at +0x208, 0x3C apart: normal, distance, then an edge direction with its
// range +0x1C..+0x20), at most 4 times: the nearest wall crossed on the way (along the move, 1e-5 in front, the
// crossing
// inside the wall's range) stops the move just short of it (0.01 back along the way), and what is left slides along
// the
// wall (the part into it taken away) while it still heads the same way as the first move. With ring set it also stops
// once the distance to target is inside +0x8C..+0x90 (Vec3Length_24EAA0 (0x24EAA0), Vec3Normalize_24EA20 (0x24EA20)).
// pos gets where it ends up.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never
// ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x115C08, SlideAgainstWalls_115C08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), pos = arg(ctx, 1), target = arg(ctx, 2), want = arg(ctx, 3), ring = arg(ctx, 4);
    const Frame frame(ctx, 0x100);
    const uint32_t unit = frame.at(0), move = frame.at(0x10), toTarget = frame.at(0x20), first = frame.at(0x30);
    const uint32_t at = frame.at(0x40), best = frame.at(0x50), tmp = frame.at(0x60), off = frame.at(0x70);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    // the flat move
    g.stf(move + 0, FPU_SUB_S(g.ldf(want + 0), g.ldf(pos + 0)));
    g.stf(move + 8, FPU_SUB_S(g.ldf(want + 8), g.ldf(pos + 8)));
    g.stf(toTarget + 0, FPU_SUB_S(g.ldf(want + 0), g.ldf(target + 0)));
    g.stf(toTarget + 8, FPU_SUB_S(g.ldf(want + 8), g.ldf(target + 8)));
    g.st32(move + 4, 0);
    g.st32(toTarget + 4, 0);
    copy3(first, move);
    const float mx = g.ldf(move + 0), my = g.ldf(move + 4), mz = g.ldf(move + 8);
    const float lenSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(mx, mx), FPU_MUL_S(my, my)), FPU_MUL_S(mz, mz));
    float left; // how far is still to go
    if (setCC(ctx, FPU_C_LT_S(lenSq, asFloat(0x00800000u))))
    {
        g.st32(unit + 8, 0);
        g.st32(unit + 4, 0);
        g.st32(unit + 0, 0);
        left = g.ldf(unit + 8);
    }
    else
    {
        call(rdram, ctx, runtime, 0x24EA20u, {unit, move});
        left = ctx->f[0];
    }
    copy3(at, pos);
    if (setCC(ctx, FPU_C_LT_S(left, asFloat(0x3C23D70Au))))
        left = 0.0f;
    else
    {
        setReg64(ctx, 6, g.ld64(pos)); // a2 / a3: left by the copy
        setReg(ctx, 7, g.ld32(pos + 8));
        call(rdram, ctx, runtime, 0x24EA20u, {unit, move}); // its answer is not used
    }
    ctx->f[0] = 1.0f; // f0: left
    float before = FPU_ADD_S(left, 1.0f);
    bool going = setCC(ctx, FPU_C_LT_S(0.0f, left)) && setCC(ctx, FPU_C_LT_S(left, before));
    bool stop = false;
    for (int32_t tries = 4; going;)
    {
        --tries;
        g.stf(best + 8, 0.0f);
        before = left;
        g.stf(best + 4, 0.0f);
        g.stf(best + 0, 0.0f);
        // the nearest wall crossed
        uint32_t wall = 0;
        float nearest = asFloat(0x3F800001u);
        uint32_t plane = g.ld32(cam + 0x208);
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(cam + 0x204)); ++i, plane += 0x3C)
        {
            const float nx = g.ldf(plane + 0), ny = g.ldf(plane + 4), nz = g.ldf(plane + 8);
            const float ix = FPU_MUL_S(nx, g.ldf(move + 0)), iy = FPU_MUL_S(ny, g.ldf(move + 4));
            const float iz = FPU_MUL_S(nz, g.ldf(move + 8));
            const float into = FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(ix, iy), iz));
            const float px = FPU_MUL_S(nx, g.ldf(at + 0)), py = FPU_MUL_S(ny, g.ldf(at + 4));
            const float pz = FPU_MUL_S(nz, g.ldf(at + 8));
            const float side = FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(px, py), pz), g.ldf(plane + 0xC));
            if (!setCC(ctx, FPU_C_LT_S(asFloat(0x3727C5ACu), into)) || !setCC(ctx, FPU_C_LT_S(0.0f, side)))
                continue;
            const float t = FPU_DIV_S(side, into);
            if (!setCC(ctx, FPU_C_LT_S(t, nearest)))
                continue;
            copy3(tmp, at);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(tmp + o, FPU_ADD_S(g.ldf(tmp + o), FPU_MUL_S(g.ldf(move + o), t)));
            const float ex = FPU_MUL_S(g.ldf(plane + 0x10), g.ldf(tmp + 0));
            const float ey = FPU_MUL_S(g.ldf(plane + 0x14), g.ldf(tmp + 4));
            const float ez = FPU_MUL_S(g.ldf(plane + 0x18), g.ldf(tmp + 8));
            const float along = FPU_ADD_S(FPU_ADD_S(ex, ey), ez);
            const float lo = g.ldf(plane + 0x1C);
            if (!setCC(ctx, FPU_C_LE_S(lo, along)) || !setCC(ctx, FPU_C_LE_S(along, g.ldf(plane + 0x20))))
                continue;
            copy3(best, tmp);
            nearest = t;
            wall = plane;
        }
        if (wall == 0)
        {
            // nothing in the way
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(at + o, FPU_ADD_S(g.ldf(at + o), g.ldf(move + o)));
            ctx->f[0] = g.ldf(at + 0);
        }
        else
        {
            // stop just short of the wall
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(tmp + o, FPU_SUB_S(g.ldf(best + o), g.ldf(at + o)));
            copy3(at, best);
            const float ux = g.ldf(unit + 0), uy = g.ldf(unit + 4), uz = g.ldf(unit + 8);
            const float dx = FPU_MUL_S(ux, g.ldf(wall + 0)), dy = FPU_MUL_S(uy, g.ldf(wall + 4));
            const float dz = FPU_MUL_S(uz, g.ldf(wall + 8));
            const float facing = FPU_ADD_S(FPU_ADD_S(dx, dy), dz);
            if (facing == 0.0f)
                ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
            const float back = FPU_DIV_S(asFloat(0x3C23D70Au), facing);
            g.stf(at + 0, FPU_ADD_S(g.ldf(at + 0), FPU_MUL_S(ux, back)));
            g.stf(at + 4, FPU_ADD_S(g.ldf(at + 4), FPU_MUL_S(uy, back)));
            g.stf(at + 8, FPU_ADD_S(g.ldf(at + 8), FPU_MUL_S(uz, back)));
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(off + o, FPU_SUB_S(g.ldf(at + o), g.ldf(target + o)));
            call(rdram, ctx, runtime, 0x24EAA0u, {move}); // its answer is not used
            // slide: take away the part of the move into the wall
            const float sx = FPU_MUL_S(g.ldf(move + 0), g.ldf(wall + 0));
            const float sy = FPU_MUL_S(g.ldf(move + 4), g.ldf(wall + 4));
            const float sz = FPU_MUL_S(g.ldf(move + 8), g.ldf(wall + 8));
            const float k = FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(sx, sy), sz));
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(move + o, FPU_ADD_S(g.ldf(move + o), FPU_MUL_S(g.ldf(wall + o), k)));
            call(rdram, ctx, runtime, 0x24EA20u, {unit, move});
            left = ctx->f[0];
            const float vx = g.ldf(unit + 0), vy = g.ldf(unit + 4), vz = g.ldf(unit + 8);
            const float fxy = FPU_ADD_S(FPU_MUL_S(g.ldf(first + 0), vx), FPU_MUL_S(g.ldf(first + 4), vy));
            ctx->f[0] = FPU_MUL_S(g.ldf(first + 8), vz);
            const float same = FPU_ADD_S(fxy, ctx->f[0]);
            // still the same way as the first move?
            const bool keep = setCC(ctx, FPU_C_LT_S(left, 0.0f)) ? setCC(ctx, FPU_C_LT_S(same, 0.0f))
                                                                : setCC(ctx, FPU_C_LT_S(0.0f, same));
            if (!keep)
            {
                stop = true;
                break;
            }
            ctx->f[0] = FPU_MUL_S(vx, left);
            g.stf(move + 0, ctx->f[0]);
            g.stf(move + 4, FPU_MUL_S(vy, left));
            g.stf(move + 8, FPU_MUL_S(vz, left));
        }
        if (ring != 0)
        {
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(tmp + o, FPU_SUB_S(g.ldf(target + o), g.ldf(at + o)));
            call(rdram, ctx, runtime, 0x24EAA0u, {tmp});
            const float dist = ctx->f[0];
            ctx->f[0] = g.ldf(cam + 0x8C);
            if (setCC(ctx, FPU_C_LT_S(ctx->f[0], dist)))
            {
                ctx->f[0] = g.ldf(cam + 0x90);
                if (setCC(ctx, FPU_C_LT_S(dist, ctx->f[0])))
                {
                    stop = true;
                    break;
                }
            }
        }
        going = setCC(ctx, FPU_C_LT_S(0.0f, left)) && setCC(ctx, FPU_C_LT_S(left, before)) && tries > 0;
    }
    copy3(pos, at);
    if (!stop)
        setReg64(ctx, 2, g.ld64(at)); // v0: left by the copy
    retVoid(ctx);
}
