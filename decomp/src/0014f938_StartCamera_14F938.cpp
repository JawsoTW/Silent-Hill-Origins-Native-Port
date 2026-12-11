// 0x14F938 StartCamera_14F938(pool, params): starts a camera from params. It takes the pool's first free one
// (+8 list, +0xC count; next/prev at +0x180/+0x184) onto the active list (+0x10, +0x14; +0x1C counts down), or with
// none
// free reuses the active one with the largest +0x14 (Finish_14E2B8). Then InitCamera14EFA0_14EFA0, a list request for
// params +0 and +0x70 with the three callbacks 0x150270, 0x150298, 0x1502F0 (StartOrGetList_165AB8 on *0x338668, 3)
// and its frame (GetField4IfField0_165850); it copies the settings (+0xE4, +0x7C point, +0x18, +0x104 .. +0x110,
// +0x134,
// +0x1C (10 when 0)). With an angle limit (+0x84 and +0x44, or +0x48) it aims up at asin(9.81 * +0x40 / +0x3C^2) / 2
// held
// to +0x44 .. +0x48 degrees (Asinf26CD80, Cosf26C3A0, Sinf26C590) at distance +0x3C along the flat of +0x20; else it
// faces +0x20 normalised (Dot3_1190B0, sqrt), with +0x8C held below the pitch *0x3384F8 (its cosine cached at
// *0x6BEFA8 / *0x6BEFAC; TanF_26C680, Vec3Normalize_24EA20) (SetFacing14D5F0_14D5F0). Then the rate (+0x88:
// SetFieldA0AndRate_14F138, SetFieldBC_14F130 with +0x80 or +0xB8 = +0x7C), its matrix (Call24BCD0Ex_14F080,
// RwFrameTransform_2267A0), more settings, the mode +0x100 / +0xA8 from +0x74, +0xA4, SetFieldE0_14F240, +0xB0,
// +0xB4,
// Start_14E050, CopyFloatTo94_14F220 (+0x4C), and the sound handle *0x6BEFC0 is told (NotifyAndRelease_1FF460 with
// {handle, camera}, unless it is *0x701A70 or empty). Gives back what the code leaves in v0.PS2RECOMP-QUIRK: the
// compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x14F938, StartCamera_14F938, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), params = arg(ctx, 1);
    const Frame frame(ctx, 0x130);
    const uint32_t request = frame.at(0), facing = frame.at(0x20), flat = frame.at(0x30), matrix = frame.at(0x40);
    const float deg = asFloat(0x3C8EFA35u); // pi / 180
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };

    // a free camera onto the active list
    uint32_t cam = g.ld32(pool + 8);
    if (cam != 0)
    {
        const uint32_t prev = g.ld32(cam + 0x184);
        if (prev != 0)
            g.st32(prev + 0x180, g.ld32(cam + 0x180));
        const uint32_t next = g.ld32(cam + 0x180);
        if (next != 0)
            g.st32(next + 0x184, g.ld32(cam + 0x184));
        if (g.ld32(pool + 8) == cam)
            g.st32(pool + 8, g.ld32(cam + 0x180));
        g.st32(pool + 0xC, g.ld32(pool + 0xC) - 1);
        if (g.ld32(pool + 0x10) != 0)
            g.st32(g.ld32(pool + 0x10) + 0x184, cam);
        g.st32(cam + 0x184, 0);
        g.st32(cam + 0x180, g.ld32(pool + 0x10));
        g.st32(pool + 0x10, cam);
        g.st32(pool + 0x14, g.ld32(pool + 0x14) + 1);
        g.st32(pool + 0x1C, g.ld32(pool + 0x1C) - 1);
    }
    else
    {
        // none free: the active one with the largest +0x14
        float most = 0.0f;
        uint32_t oldest = 0;
        for (uint32_t c = g.ld32(pool + 0x10); c != 0; c = g.ld32(c + 0x180))
        {
            ctx->f[0] = g.ldf(c + 0x14);
            if (setCC(ctx, FPU_C_LT_S(most, ctx->f[0])))
            {
                most = ctx->f[0];
                oldest = c;
            }
        }
        if (oldest == 0)
        {
            retVoid(ctx);
            return;
        }
        call(rdram, ctx, runtime, 0x14E2B8u, {oldest, 0u});
        cam = oldest;
    }
    call(rdram, ctx, runtime, 0x14EFA0u, {cam});
    if (g.ld32(params + 0x80) != 0)
        g.st32(cam + 0x10, 1);

    // its frame, from a list request
    call(rdram, ctx, runtime, 0x3124F4u, {request, 0u, 0x20u});
    const uint32_t lists = g.ld32(0x338668u);
    g.st32(request + 4, 0x150298u);
    g.st32(request + 0, 0x150270u);
    g.st32(request + 0xC, 0x1502F0u);
    g.st32(request + 0x1C, cam);
    const uint32_t found =
        call(rdram, ctx, runtime, 0x165AB8u, {lists, g.ld32(params + 0), g.ld32(params + 0x70), request, 3u, 0u});
    if (g.ld32(found + 0x20) == 0)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t entry = g.ld32(found + 0);
    const uint32_t frameObj = call(rdram, ctx, runtime, 0x165850u, {lists, entry});
    g.st32(cam + 0xD8, entry);
    if (frameObj == 0)
    {
        retVoid(ctx);
        return;
    }

    // the settings
    g.st32(cam + 0xE4, g.ld32(params + 0x70));
    g.stu64(cam + 0x7C, g.ldu64(params + 0x10));
    g.st32(cam + 0x84, g.ld32(params + 0x18));
    g.stf(cam + 0x18, g.ldf(params + 0x38));
    g.st32(cam + 0x104, g.ld32(params + 0x94));
    g.st32(cam + 0x108, g.ld32(params + 0x98));
    g.st32(cam + 0x10C, g.ld32(params + 0x9C));
    g.st32(cam + 0x110, g.ld32(params + 0xA0));
    g.st32(cam + 0x134, g.ld32(params + 0x78));
    const float wide = g.ldf(params + 0x30);
    g.stf(cam + 0x1C, setCC(ctx, FPU_C_EQ_S(wide, 0.0f)) ? 10.0f : wide);

    bool aimUp;
    if (g.ld32(params + 0x84) != 0 && !setCC(ctx, FPU_C_EQ_S(g.ldf(params + 0x44), 0.0f)))
        aimUp = true;
    else
        aimUp = !setCC(ctx, FPU_C_EQ_S(g.ldf(params + 0x48), 0.0f));
    if (aimUp)
    {
        // aim up as a throw would: asin(g * height / distance^2) / 2, held to the angle limits
        const float dist = g.ldf(params + 0x3C);
        const float square = FPU_MUL_S(dist, dist);
        if (square == 0.0f)
            ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
        const float ratio = FPU_DIV_S(FPU_MUL_S(g.ldf(params + 0x40), asFloat(0x411CF5C3u)), square); // 9.81
        g.stf(frame.at(0x80), -1.0f);
        g.stf(frame.at(0x88), 1.0f);
        g.stf(frame.at(0x84), ratio);
        float s = setCC(ctx, FPU_C_LT_S(-1.0f, ratio)) ? ratio : -1.0f;
        s = setCC(ctx, FPU_C_LT_S(s, 1.0f)) ? s : 1.0f;
        ctx->f[12] = s;
        call(rdram, ctx, runtime, 0x26CD80u);
        const float lowest = FPU_MUL_S(g.ldf(params + 0x44), deg);
        const float half = FPU_MUL_S(ctx->f[0], 0.5f);
        g.stf(frame.at(0x90), lowest);
        g.stf(frame.at(0x8C), half);
        float angle = setCC(ctx, FPU_C_LT_S(half, lowest)) ? lowest : half;
        g.stf(frame.at(0x8C), angle);
        const float highest = FPU_MUL_S(g.ldf(params + 0x48), deg);
        g.stf(frame.at(0x94), highest);
        if (setCC(ctx, FPU_C_LT_S(highest, angle)))
            angle = highest;
        g.stf(frame.at(0x8C), angle);
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C3A0u);
        const float across = FPU_MUL_S(dist, ctx->f[0]);
        ctx->f[12] = g.ldf(frame.at(0x8C));
        call(rdram, ctx, runtime, 0x26C590u);
        const float height = FPU_MUL_S(dist, ctx->f[0]);
        copy3(facing, params + 0x20);
        g.st32(facing + 4, 0);
        call(rdram, ctx, runtime, 0x14D5F0u, {cam, facing});
        g.stf(cam + 0x74, height);
        g.stf(cam + 0x130, across);
        g.st32(cam + 0x9C, 1);
        g.st32(cam + 0x70, 0);
        g.stf(cam + 0x78, across);
    }
    else
    {
        // face +0x20, normalised (zero stays zero)
        copy3(facing, params + 0x20);
        call(rdram, ctx, runtime, 0x1190B0u, {facing, facing});
        const float length = FPU_SQRT_S(ctx->f[0]);
        const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(facing + o, FPU_MUL_S(g.ldf(facing + o), scale));
        if (g.ld32(params + 0x8C) != 0)
        {
            // not steeper than the pitch limit
            copy3(flat, facing);
            g.st32(flat + 4, 0);
            call(rdram, ctx, runtime, 0x24EA20u, {flat, flat});
            const float fx = FPU_MUL_S(g.ldf(flat + 0), g.ldf(facing + 0));
            const float fy = FPU_MUL_S(g.ldf(flat + 4), g.ldf(facing + 4));
            const float level = FPU_ADD_S(FPU_ADD_S(fx, fy), FPU_MUL_S(g.ldf(flat + 8), g.ldf(facing + 8)));
            if (g.ld32(0x6BEFACu) == 0)
            {
                ctx->f[12] = g.ldf(0x3384F8u);
                call(rdram, ctx, runtime, 0x26C3A0u);
                g.stf(0x6BEFA8u, ctx->f[0]);
                g.st32(0x6BEFACu, 1);
            }
            if (setCC(ctx, FPU_C_LT_S(level, g.ldf(0x6BEFA8u))))
            {
                const bool upward = setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(params + 0x24)));
                ctx->f[12] = g.ldf(0x3384F8u);
                call(rdram, ctx, runtime, 0x26C680u);
                g.stf(flat + 4, upward ? ctx->f[0] : FPU_NEG_S(ctx->f[0]));
                call(rdram, ctx, runtime, 0x24EA20u, {facing, flat});
            }
        }
        call(rdram, ctx, runtime, 0x14D5F0u, {cam, facing});
        const float dist = g.ldf(params + 0x3C);
        g.st32(cam + 0x70, 0);
        g.stf(cam + 0x130, dist);
        g.st32(cam + 0x74, 0);
        g.stf(cam + 0x78, dist);
        g.st32(cam + 0x9C, 0);
    }

    // the rate and its matrix
    if (g.ld32(params + 0x88) != 0)
    {
        call(rdram, ctx, runtime, 0x14F138u, {cam, 1u});
        if (g.ld32(params + 0x80) != 0)
            call(rdram, ctx, runtime, 0x14F130u, {cam, g.ld32(params + 0x7C)});
        else
            g.st32(cam + 0xB8, g.ld32(params + 0x7C));
    }
    const uint32_t rwFrame = g.ld32(frameObj + 4);
    call(rdram, ctx, runtime, 0x14F080u, {cam, matrix});
    call(rdram, ctx, runtime, 0x2267A0u, {rwFrame, matrix, 0u});
    g.stf(cam + 0x98, g.ldf(params + 0x5C));
    g.st32(cam + 0xDC, g.ld32(params + 4));
    g.stf(cam + 0xEC, g.ldf(params + 0x50));
    g.stf(cam + 0xF0, g.ldf(params + 0x54));
    g.stf(cam + 0xF4, g.ldf(params + 0x58));
    g.stf(cam + 0xF8, g.ldf(params + 0x34));
    g.stf(cam + 0xFC, g.ldf(params + 0x60));
    // the mode: +0x74 below 3 as it is, else 0 (and +0xA8 when +0xEC is above 0)
    if (g.ld32(params + 0x80) != 0 && g.ld32(params + 0x88) == 0)
        g.st32(cam + 0xA8, 0);
    else
    {
        const uint32_t mode = g.ld32(params + 0x74);
        if (mode < 3)
        {
            g.st32(cam + 0x100, mode);
            g.st32(cam + 0xA8, 0);
        }
        else
        {
            g.st32(cam + 0x100, 0);
            g.st32(cam + 0xA8, setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(cam + 0xEC))) ? 1u : 0u);
        }
    }
    g.st32(cam + 0xA4, g.ld32(params + 0x90));
    call(rdram, ctx, runtime, 0x14F240u, {cam, g.ld32(params + 0x6C)});
    g.st32(cam + 0xB0, g.ld32(params + 0x64));
    g.st32(cam + 0xB4, g.ld32(params + 0x68));
    call(rdram, ctx, runtime, 0x14E050u, {cam});
    call(rdram, ctx, runtime, 0x14F220u, {cam, params + 0x4C});

    // tell the sound handle
    const uint32_t handle = g.ld32(0x6BEFC0u);
    if (handle == g.ld32(0x701A70u))
        setReg(ctx, 2, handle);
    else if (g.ld32(handle) == 0)
        setReg(ctx, 2, 0);
    else
    {
        g.st32(facing + 0, handle);
        g.st32(facing + 4, cam);
        call(rdram, ctx, runtime, 0x1FF460u, {facing});
    }
    retVoid(ctx);
}
