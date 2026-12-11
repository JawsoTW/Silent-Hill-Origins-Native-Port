// 0x10BCA8 Construct_10BCA8(obj): builds the audio event handler. Sets +0 = 1 and the vtable 0x68A198, clears the
// 64 voice slots at +0x20 (0x2C bytes each, words +0x14 and +0x1C = 1.0) and the 64 transforms at +0xB20 (0x1C bytes
// each,
// ResetTransform18_10E278 (0x10E278), then +0x14 = 1.0 again), sets +8/+0xC = 0 and +0x10..+0x1C = 1.0, and calls
// InitOnce_180DA8 (0x180DA8) with f12 = 1.0. Clears the three queues (+0x1248 / +0x12D0 / +0x1358) and the state
// words,
// sets +0x1224 = +0x1240 = 1, +0x123C = 4, +0x1238 = 8. Then names the nine audio messages (RefSetString_1FE690
// (0x1FE690): AudioVoicesDestroyed .. AudioStopAllSFX at 0x6B4318..0x6B4358, the type string "") and registers obj
// for
// seven of them plus 0x6F8880, 0x6F8898, 0x6BF8B8 and 0x6BF8C0 (Call1FECD8IfNot701A70_1FF260 (0x1FF260), flags
// 0x8000),
// then names IGCStart / IGCEnd (0x6CBCF0 / 0x6CBCF8, type "IGCInfo*") and registers for both. Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10BCA8, Construct_10BCA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const float one = 1.0f;
    g.st32(obj + 0x0, 1);
    g.st32(obj + 0x4, 0x68A198u);
    for (uint32_t i = 0; i < 64; ++i)
    {
        const uint32_t voice = obj + 0x20 + 0x2C * i;
        for (uint32_t o = 0; o < 0x2C; o += 4)
            g.st32(voice + o, 0);
        g.stf(voice + 0x14, one);
        g.stf(voice + 0x1C, one);
    }
    for (uint32_t i = 0; i < 64; ++i)
    {
        const uint32_t xform = obj + 0xB20 + 0x1C * i;
        call(rdram, ctx, runtime, 0x10E278u, {xform});
        g.st32(xform + 0x0, 0);
        g.st32(xform + 0x4, 0);
        g.stf(xform + 0x14, one);
    }
    g.st32(obj + 0x8, 0);
    g.st32(obj + 0xC, 0);
    for (uint32_t o = 0x10; o <= 0x1C; o += 4)
        g.stf(obj + o, one);
    ctx->f[12] = one;
    call(rdram, ctx, runtime, 0x180DA8u); // a0 is left over from the loop above
    for (uint32_t queue : {0x1248u, 0x12D0u, 0x1358u})
    {
        g.st8(obj + queue, 0);
        g.st32(obj + queue + 0x84, 0);
        g.st32(obj + queue + 0x80, 0);
    }
    for (uint32_t o : {0x122Cu, 0x1230u, 0x1228u, 0x1234u, 0x1244u})
        g.st32(obj + o, 0);
    for (uint32_t o = 0x13E0; o <= 0x13F4; o += 4)
        g.st32(obj + o, 0);
    g.st32(obj + 0x123C, 4);
    g.st32(obj + 0x1240, 1);
    g.st32(obj + 0x1224, 1);
    g.st32(obj + 0x1238, 8);
    // the nine audio messages and their names
    static const uint32_t kNames[9] = {0x68A000u, 0x68A020u, 0x68A038u, 0x68A048u, 0x68A060u,
                                       0x68A070u, 0x68A080u, 0x68A090u, 0x68A0A8u};
    const uint32_t noType = 0x68A018u; // ""
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B4318u, kNames[0], noType, 8});
    for (uint32_t i = 1; i < 9; ++i)
        call(rdram, ctx, runtime, 0x1FE690u, {0x6B4318u + 8 * i, kNames[i], noType});
    // listen for all but VoicesDestroyed / VoicesRecreated, and four more
    static const uint32_t kListen[11] = {0x6B4328u, 0x6B4330u, 0x6B4338u, 0x6B4340u, 0x6B4348u, 0x6B4350u,
                                         0x6B4358u, 0x6F8880u, 0x6F8898u, 0x6BF8B8u, 0x6BF8C0u};
    for (uint32_t msg : kListen)
        call(rdram, ctx, runtime, 0x1FF260u, {obj, msg, 0, 0x8000});
    const uint32_t igcType = 0x68A0C8u; // "IGCInfo*"
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCF0u, 0x68A0B8u, igcType}); // IGCStart
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCF8u, 0x68A0D8u, igcType}); // IGCEnd
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6CBCF0u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6CBCF8u, 0, 0x8000});
    ret(ctx, obj);
}
