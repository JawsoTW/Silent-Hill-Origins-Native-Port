// 0x13ABE8 AimAtPlayer_13ABE8(obj): an enemy's aiming blend. Unless +0x2DB8 holds it, the player (the answer of the
// handle at 0x6B45E0, NotifyAndRelease_1FF460 (0x1FF460)) is compared with obj's part +0x40 (GetPart40Vec40_13C308
// (0x13C308)): the flat direction to the player against the part's side row (GetPart10_13C350 (0x13C350)) gives the
// side +0x2DC0 (1 when on the left), and the angle off its facing (GetPart30_13C3C0 (0x13C3C0), Acosf26CC80_26CC80
// (0x26CC80), in degrees over 50, kept to 0..1) the blend +0x2DB0. The aim motion +0x2DB4 is the side's aim motion of
// whichever of three named motions is playing (FindEntry60ByName_101BA0 (0x101BA0); -1, and nothing more, with none).
// Both element arrays +0x2D98 / +0x2D9C take their motions' records (GetRecord60Word24_101CF8 (0x101CF8), _275570
// (0x275570)), step on (GetFloatOf198_102530 (0x102530), StepTowards_276498 (0x276498)) and are blended by +0x2DB0
// (BlendElementArrays_2764E0 (0x2764E0)), then BlendMotions_102040 (0x102040) and CallIfFieldC70_125E90 (0x125E90).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13ABE8, AimAtPlayer_13ABE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    const uint32_t msg = frame.at(0), theirs = frame.at(0x10), mine = frame.at(0x20), dir = frame.at(0x30);
    const uint32_t low = frame.at(0x40), high = frame.at(0x44);
    const uint32_t part = obj + 0x40;
    if (g.ld32(obj + 0x2DB8) == 0)
    {
        const uint32_t handle = g.ld32(0x6B45E0u);
        g.st32(msg, handle);
        g.st32(msg + 4, 0);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {msg});
        call(rdram, ctx, runtime, 0x13C308u, {g.ld32(msg + 4), theirs});
        call(rdram, ctx, runtime, 0x13C308u, {part, mine});
        g.stu64(dir, g.ldu64(theirs));
        g.st32(dir + 8, g.ld32(theirs + 8));
        g.stf(dir + 0, FPU_SUB_S(g.ldf(dir + 0), g.ldf(mine + 0)));
        g.stf(dir + 8, FPU_SUB_S(g.ldf(dir + 8), g.ldf(mine + 8)));
        g.st32(dir + 4, 0);
        call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
        ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
        float k = ctx->f[1];
        if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[1])))
            k = FPU_DIV_S(1.0f, ctx->f[1]);
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(dir + c, FPU_MUL_S(g.ldf(dir + c), k));
        auto dot = [&](uint32_t row) {
            const float x = FPU_MUL_S(g.ldf(dir + 0), g.ldf(row + 0)), y = FPU_MUL_S(g.ldf(dir + 4), g.ldf(row + 4));
            return FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(dir + 8), g.ldf(row + 8)));
        };
        const uint32_t sideRow = call(rdram, ctx, runtime, 0x13C350u, {part});
        g.st32(obj + 0x2DC0, setCC(ctx, FPU_C_LT_S(dot(sideRow), 0.0f)) ? 1u : 0u);
        const uint32_t facing = call(rdram, ctx, runtime, 0x13C3C0u, {obj + 0x40});
        ctx->f[12] = dot(facing);
        g.stf(obj + 0x2DB0, ctx->f[12]);
        call(rdram, ctx, runtime, 0x26CC80u);
        const float most = 50.0f;
        const float blend = FPU_DIV_S(FPU_DIV_S(FPU_MUL_S(ctx->f[0], 180.0f), asFloat(0x40490FD8u)), most); // pi
        g.stf(low, 0.0f);
        g.stf(obj + 0x2DB0, blend);
        // kept to 0..1 by picking the bound's address, as std::max / std::min do
        const uint32_t atLeast = setCC(ctx, FPU_C_LT_S(blend, 0.0f)) ? low : obj + 0x2DB0;
        const float b1 = g.ldf(atLeast);
        g.stf(obj + 0x2DB0, b1);
        g.stf(high, 1.0f);
        const uint32_t atMost = setCC(ctx, FPU_C_LT_S(1.0f, b1)) ? high : obj + 0x2DB0;
        ctx->f[0] = g.ldf(atMost);
        g.stf(obj + 0x2DB0, ctx->f[0]);
    }
    g.st32(obj + 0x2DB4, 0xFFFFFFFFu);
    // each motion name, then its aim motions for the left and the right side
    static const uint32_t kNames[3][3] = {{0x68EE00u, 0x68EE18u, 0x68EE30u},
                                          {0x68EE48u, 0x68EE60u, 0x68EE78u},
                                          {0x68EE90u, 0x68EEA0u, 0x68EEB8u}};
    for (const auto &names : kNames)
    {
        const uint32_t current = g.ld32(part + 0x1A0);
        if (call(rdram, ctx, runtime, 0x101BA0u, {part, names[0]}) == current)
        {
            const uint32_t aim = g.ld32(obj + 0x2DC0) != 0 ? names[1] : names[2];
            g.st32(obj + 0x2DB4, call(rdram, ctx, runtime, 0x101BA0u, {part, aim}));
        }
    }
    if (g.ld32(obj + 0x2DB4) == 0xFFFFFFFFu)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t r1 = call(rdram, ctx, runtime, 0x101CF8u, {part, g.ld32(part + 0x1A0)});
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(obj + 0x2D98), r1});
    const uint32_t r2 = call(rdram, ctx, runtime, 0x101CF8u, {part, g.ld32(obj + 0x2DB4)});
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(obj + 0x2D9C), r2});
    for (uint32_t array : {0x2D98u, 0x2D9Cu})
    {
        call(rdram, ctx, runtime, 0x102530u, {part});
        ctx->f[12] = ctx->f[0];
        call(rdram, ctx, runtime, 0x276498u, {g.ld32(obj + array)});
    }
    ctx->f[12] = g.ldf(obj + 0x2DB0);
    const uint32_t elements = g.ld32(g.ld32(part + 0xEC) + 0x20);
    call(rdram, ctx, runtime, 0x2764E0u, {elements, g.ld32(obj + 0x2D98), g.ld32(obj + 0x2D9C)});
    call(rdram, ctx, runtime, 0x102040u, {part});
    call(rdram, ctx, runtime, 0x125E90u, {part});
    retVoid(ctx);
}
