// 0x1132F0 RenderView_1132F0(obj, msg): draws obj's camera view for the render messages 0x6F8978 / 0x6F8980
// (msg = {id, view}; others leave). Picks obj's track +0x198 when it changed (0x338310, PickTrack_1B24A0 (0x1B24A0));
// if
// the current camera animation (+0xD8 + 4 * +8) is gone it falls back to the first (+8 = 0, its vtable +0x34 slot
// 0x58
// method), and leaves when there is none or the view has no camera (+0xC). The camera frame takes the attached
// object's
// matrix (+0x1A8) or the blended pose (GetBlendedPose_112FB8 (0x112FB8)) (RwFrameTransform_2267A0 (0x2267A0)), the
// view window (ScaleAspect_225158_1DA998 (0x1DA998)) gets the animation's +0x5C and its +0x54 (or the attached one's,
// or
// blended with +0x80 by +0x28 when +0x2C is set). Then RwCameraClear_225070 (0x225070) with obj's colour +0x10 (rgb 0
// when +0x14 is set, alpha 0; flags 7, or 6 when +0x1A0 is 0), the frame matrix made orthonormal when it is out of
// limits (InLimits2B4740_2B4740 (0x2B4740), OrthonormalizeMatrixCall_24B6F0 (0x24B6F0), MatrixOptimize24B528_24B528
// (0x24B528)), a notice through 0x6F8910, and the world drawn from the frame set to identity (the matrix kept on the
// stack, RwFrameSetIdentity_226810 (0x226810), LinkIntoList731084_2264B8 (0x2264B8)) between
// RwCameraBeginUpdate_224E88
// (0x224E88) / RwCameraEndUpdate_224E68 (0x224E68) (a notice through 0x6F8918, NotifyAll_1AE420 (0x1AE420)); the
// matrix
// goes back after.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1132F0, RenderView_1132F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x110);
    const uint32_t clearColour = frame.at(0x40), saved = frame.at(0x50), notice = frame.at(0xA0);
    const uint32_t id = g.ld32(msg + 0), view = g.ld32(msg + 4);
    if (id != g.ld32(0x6F8978u) && id != g.ld32(0x6F8980u))
    {
        ret(ctx, 0x700000u); // v0: left from a lui
        return;
    }
    const uint32_t track = g.ld32(obj + 0x198);
    if (track != g.ld32(0x338310u))
    {
        g.st32(0x338310u, track);
        call(rdram, ctx, runtime, 0x1B24A0u, {g.ld32(0x339168u)});
    }
    const uint32_t index = g.ld32(obj + 0x8);
    if (g.ld32(obj + 0xD8 + 4 * index) == 0)
    {
        const uint32_t first = g.ld32(obj + 0xD8);
        g.st32(obj + 0x8, 0);
        if (first == 0)
        {
            ret(ctx, index << 2);
            return;
        }
        const uint32_t vtable = g.ld32(first + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
        const uint32_t method = g.ld32(vtable + 0x5C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {first + delta, first});
    }
    const uint32_t camera = g.ld32(view + 0xC);
    if (camera == 0)
    {
        ret(ctx, 0);
        return;
    }
    // the camera frame's matrix: the attached object's, or the blended pose
    const uint32_t attached = g.ld32(obj + 0x1A8);
    const uint32_t holder = attached != 0 ? g.ld32(attached) : 0u;
    uint32_t pose;
    if (holder != 0)
        pose = g.ld32(holder + 0x40) + 0x10;
    else
        pose = call(rdram, ctx, runtime, 0x112FB8u, {obj, frame.at(0)});
    call(rdram, ctx, runtime, 0x2267A0u, {g.ld32(g.ld32(view + 0xC) + 4), pose, 0});
    const uint32_t anim = g.ld32(obj + 0xD8 + 4 * g.ld32(obj + 0x8));
    ctx->f[13] = g.ldf(anim + 0x5C);
    const uint32_t holderNow = g.ld32(obj + 0x1A8) != 0 ? g.ld32(g.ld32(obj + 0x1A8)) : 0u;
    if (holderNow != 0)
    {
        ctx->f[12] = g.ldf(holderNow + 0x54);
    }
    else if (g.ld32(obj + 0x2C) == 0)
    {
        ctx->f[12] = g.ldf(anim + 0x54);
    }
    else
    {
        // blended: from +0x80 toward the animation's by +0x28
        const float base = g.ldf(obj + 0x80);
        ctx->f[2] = base;
        ctx->f[1] = g.ldf(obj + 0x28);
        ctx->f[0] = FPU_MUL_S(FPU_SUB_S(g.ldf(anim + 0x54), base), ctx->f[1]);
        ctx->f[12] = FPU_ADD_S(ctx->f[0], base);
    }
    call(rdram, ctx, runtime, 0x1DA998u, {g.ld32(obj + 0x198), g.ld32(view + 0xC)});
    // the clear colour: obj's, rgb 0 when +0x14 is set, alpha 0
    g.st32(clearColour, g.ld32(obj + 0x10));
    if (g.ld32(obj + 0x14) != 0)
        for (uint32_t b = 0; b < 3; ++b)
            g.st8(clearColour + b, 0);
    g.st8(clearColour + 3, 0);
    const uint32_t clearFlags = g.ld32(obj + 0x1A0) == 0 ? 6u : 7u;
    call(rdram, ctx, runtime, 0x225070u, {g.ld32(view + 0xC), clearColour, clearFlags});
    g.st32(g.ld32(g.ld32(view + 0xC) + 4) + 0x1C, 3);
    const uint32_t camFrame = g.ld32(g.ld32(view + 0xC) + 4);
    // copies the frame matrix (+0x10, 0x40 bytes) to or from the stack
    auto saveMatrix = [&](uint32_t from) {
        for (uint32_t o = 0; o < 0x40; o += 4)
            g.st32(saved + o, g.ld32(from + 0x10 + o));
    };
    if (call(rdram, ctx, runtime, 0x2B4740u, {camFrame + 0x10}) == 0)
    {
        saveMatrix(camFrame);
        setReg64(ctx, 6, g.ld64(camFrame + 0x40)); // a2 / a3: left by the copy
        setReg64(ctx, 7, g.ld64(camFrame + 0x48));
        call(rdram, ctx, runtime, 0x24B6F0u, {camFrame + 0x10, saved});
    }
    call(rdram, ctx, runtime, 0x24B528u, {g.ld32(g.ld32(view + 0xC) + 4) + 0x10, 0});
    const uint32_t kNone = 0x701A70u; // the empty handle
    const uint32_t before = g.ld32(0x6F8910u), viewNow = g.ld32(msg + 4);
    setReg(ctx, 5, before);
    setReg(ctx, 6, viewNow);
    if (before != g.ld32(kNone) && g.ld32(before) != 0)
    {
        g.st32(saved + 0, before);
        g.st32(saved + 4, viewNow);
        call(rdram, ctx, runtime, 0x1FF460u, {saved});
    }
    // draw with the frame at identity, the matrix kept on the stack
    const uint32_t drawFrame = g.ld32(g.ld32(view + 0xC) + 4);
    saveMatrix(drawFrame);
    setReg64(ctx, 5, g.ld64(drawFrame + 0x40)); // a1 / a2: left by the copy
    setReg64(ctx, 6, g.ld64(drawFrame + 0x48));
    call(rdram, ctx, runtime, 0x226810u, {drawFrame});
    call(rdram, ctx, runtime, 0x2264B8u, {drawFrame});
    if (call(rdram, ctx, runtime, 0x224E88u, {g.ld32(view + 0xC)}) != 0)
    {
        const uint32_t during = g.ld32(0x6F8918u), viewAgain = g.ld32(msg + 4);
        setReg(ctx, 5, viewAgain);
        setReg(ctx, 6, during);
        if (during != g.ld32(kNone) && g.ld32(during) != 0)
        {
            g.st32(notice + 0, during);
            g.st32(notice + 4, viewAgain);
            call(rdram, ctx, runtime, 0x1FF460u, {notice});
        }
        call(rdram, ctx, runtime, 0x1AE420u, {g.ld32(view + 0xC)});
        call(rdram, ctx, runtime, 0x224E68u, {g.ld32(view + 0xC)});
    }
    for (uint32_t o = 0; o < 0x40; o += 4)
        g.st32(drawFrame + 0x10 + o, g.ld32(saved + o));
    setReg64(ctx, 5, g.ld64(saved + 0x38)); // a1 / a3: left by the copy back
    setReg64(ctx, 7, g.ld64(saved + 0x20));
    call(rdram, ctx, runtime, 0x2264B8u, {drawFrame});
    retVoid(ctx);
}
