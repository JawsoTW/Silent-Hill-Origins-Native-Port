// 0x12F858 UpdateControlAxes_12F858(player, f12 = dt): keeps the stick's forward / side axes steady when the
// camera cuts. The camera's flat forward and side (GetViewAxes_125D90, y cleared, normalised) are compared with the
// view in use (the first override of the camera manager *0x33830C, else its view +8; nothing to do without one):
// when the view changed (+0x1924) the old forward +0x1910 against the new view's axis (GetPart30_13C3C0, or
// GetPart20_13C388 when that is within 0.7 of straight up / down) under +0x1934 means a cut (+0x1920 = 0); with
// the same view a dot under -0.2 means the camera turned round (+0x1920 = 1). The state +0x18DC: 0 takes the axes
// (+0x18F0 forward, +0x1900 side) and goes to 1; 1 follows the camera until a cut; a cut keeps the axes for the
// hold time (+0x18E0 = the view's +0x7C, 0 after a turn round) and remembers the stick +0x1938/+0x193C (state 2);
// 2 runs the hold down while the stick stays within +0x1940 of that (FacingWithin192C_136EE8; leaving it goes back
// to 0) and then blends (3): forward moves toward the camera's by the view's rate +0x80 (1 without a view) each
// frame, side = up x forward, and back to 0 within 0.98 of it. The forward is kept at +0x1910 for next
// time.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not
// 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x12F858, UpdateControlAxes_12F858, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xD0);
    const uint32_t forward = frame.at(0), side = frame.at(0x10), stick = frame.at(0x20), aim = frame.at(0x30);
    const uint32_t was = frame.at(0x40), wasToo = frame.at(0x50), keep = frame.at(0x60);
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    // v normalised in place (a zero one stays zero); f0 is left as the new x
    auto normalise = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float length = FPU_SQRT_S(ctx->f[0]);
        const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), scale));
        ctx->f[0] = g.ldf(v);
    };
    auto dot3 = [&](uint32_t a, uint32_t b) {
        const float x = FPU_MUL_S(g.ldf(a), g.ldf(b)), y = FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4));
        const float z = FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 8));
        return FPU_ADD_S(FPU_ADD_S(x, y), z);
    };

    call(rdram, ctx, runtime, 0x125D90u, {player, forward, side});
    g.st32(forward + 4, 0);
    g.st32(side + 4, 0);
    normalise(forward);
    normalise(side);

    // the view in use
    const uint32_t manager = g.ld32(0x33830Cu);
    const uint32_t overrides = g.ld32(manager + 0x1A8);
    uint32_t view = overrides != 0 ? g.ld32(overrides) : 0u;
    if (view == 0)
    {
        const uint32_t slot = manager + g.ld32(manager + 8) * 4;
        view = g.ld32(slot + 0xD8);
        if (view == 0)
        {
            setReg(ctx, 2, slot);
            retVoid(ctx);
            return;
        }
    }

    // a cut (a new view and a different axis), or the camera turned round
    const uint32_t last = g.ld32(player + 0x1924);
    const bool newView = last != 0 && last != view;
    copy3(stick, player + 0x1910);
    uint32_t part = call(rdram, ctx, runtime, 0x13C3C0u, {view});
    copy3(aim, part);
    setReg64(ctx, 7, g.ldu64(part)); // a3, t0: left by the copy
    setReg(ctx, 8, g.ld32(part + 8));
    const float up = g.ldf(aim + 4);
    if (setCC(ctx, FPU_C_LT_S(up, asFloat(0xBF333333u))) || setCC(ctx, FPU_C_LT_S(asFloat(0x3F333333u), up)))
    {
        part = call(rdram, ctx, runtime, 0x13C388u, {view});
        copy3(aim, part);
    }
    const float along = dot3(aim, stick);
    ctx->f[0] = along;
    bool cut = false;
    if (setCC(ctx, FPU_C_LT_S(along, newView ? g.ldf(player + 0x1934) : asFloat(0xBE4CCCCDu))))
    {
        cut = true;
        g.st32(player + 0x1920, newView ? 0u : 1u);
    }

    auto done = [&]() {
        g.st32(player + 0x1924, view);
        copy3(player + 0x1910, forward);
        retVoid(ctx);
    };
    auto hold = [&]() {
        // keep the axes for the hold time and remember the stick
        float time = 0.0f;
        if (g.ld32(player + 0x1920) == 0)
            time = g.ldf(view + 0x7C);
        ctx->f[0] = g.ldf(player + 0x1938);
        g.stf(player + 0x18E0, time);
        g.stf(player + 0x18E4, ctx->f[0]);
        g.stf(player + 0x18E8, g.ldf(player + 0x193C));
        g.st32(player + 0x18DC, 2);
        setReg(ctx, 2, 2);
        done();
    };
    // the stick still where it was when the hold began (+0x18E4) within +0x1940
    auto stickHeld = [&](uint32_t before) {
        g.stf(stick, g.ldf(player + 0x1938));
        g.stf(stick + 4, g.ldf(player + 0x193C));
        g.stu64(aim, g.ldu64(stick));
        g.stu64(before, g.ldu64(player + 0x18E4));
        ctx->f[12] = g.ldf(player + 0x1940);
        return call(rdram, ctx, runtime, 0x136EE8u, {player, aim, before});
    };

    const int32_t state = static_cast<int32_t>(g.ld32(player + 0x18DC));
    if (state == 1)
    {
        if (cut)
        {
            hold();
            return;
        }
        copy3(player + 0x18F0, forward);
        copy3(player + 0x1900, side);
        setReg64(ctx, 2, g.ldu64(forward));
        done();
        return;
    }
    if (state == 0)
    {
        copy3(player + 0x18F0, forward);
        copy3(player + 0x1910, forward);
        copy3(player + 0x1900, side);
        g.st32(player + 0x18DC, 1);
        setReg64(ctx, 2, g.ldu64(forward));
        done();
        return;
    }
    if (state == 2)
    {
        const uint32_t blends = g.ld32(player + 0x1920) == 0 ? g.ld32(view + 0x78) : 0u;
        const uint32_t moved = stickHeld(was);
        if (moved != 0)
        {
            g.st32(player + 0x18DC, 0);
            done();
            return;
        }
        if (cut)
        {
            hold();
            return;
        }
        if (blends != 0)
        {
            // run the hold time down
            const float time = FPU_SUB_S(g.ldf(player + 0x18E0), dt);
            g.stf(player + 0x18E0, time);
            ctx->f[0] = time;
            if (setCC(ctx, FPU_C_LE_S(time, 0.0f)))
            {
                g.stf(player + 0x18E0, 0.0f);
                g.st32(player + 0x18DC, 3);
                setReg(ctx, 2, 3);
            }
        }
        done();
        return;
    }
    if (state != 3)
    {
        setReg(ctx, 2, state < 2 ? 2u : 3u);
        done();
        return;
    }

    // 3: blend the forward toward the camera's
    ctx->f[0] = g.ldf(player + 0x1938);
    const uint32_t moved = stickHeld(wasToo);
    if (moved != 0)
    {
        g.st32(player + 0x18DC, 0);
        done();
        return;
    }
    const float rate = view != 0 ? g.ldf(view + 0x80) : 1.0f;
    copy3(aim, forward);
    g.stf(aim + 0, FPU_MUL_S(g.ldf(aim + 0), rate));
    g.stf(aim + 4, FPU_MUL_S(g.ldf(aim + 4), rate));
    g.stf(aim + 8, FPU_MUL_S(g.ldf(aim + 8), rate));
    const float rest = FPU_SUB_S(1.0f, rate);
    const uint32_t axes = player + 0x18F0;
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(keep + o, FPU_MUL_S(g.ldf(axes + o), rest));
    copy3(was, keep);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(aim + o, FPU_ADD_S(g.ldf(aim + o), g.ldf(was + o)));
    const float x = g.ldf(aim), y = g.ldf(aim + 4), z = g.ldf(aim + 8);
    const float lengthSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
    if (setCC(ctx, FPU_C_LT_S(asFloat(0x38D1B717u), lengthSq))) // 0.0001
        normalise(aim);
    else
        copy3(aim, forward);
    copy3(axes, aim);
    // side = up x forward
    g.st32(was + 0, 0);
    g.stf(was + 4, 1.0f);
    g.st32(was + 8, 0);
    const float ux = g.ldf(was), uy = g.ldf(was + 4), uz = g.ldf(was + 8);
    g.stf(player + 0x1900, FPU_SUB_S(FPU_MUL_S(uy, g.ldf(axes + 8)), FPU_MUL_S(g.ldf(axes + 4), uz)));
    g.stf(player + 0x1904, FPU_SUB_S(FPU_MUL_S(g.ldf(axes), uz), FPU_MUL_S(ux, g.ldf(axes + 8))));
    g.stf(player + 0x1908, FPU_SUB_S(FPU_MUL_S(ux, g.ldf(axes + 4)), FPU_MUL_S(uy, g.ldf(axes))));
    const float close = dot3(axes, forward);
    ctx->f[0] = close;
    if (setCC(ctx, FPU_C_LT_S(asFloat(0x3F7AE148u), close))) // 0.98: caught up
        g.st32(player + 0x18DC, 0);
    setReg(ctx, 2, axes);
    done();
}
