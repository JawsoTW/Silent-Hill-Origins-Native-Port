// 0x142130 Construct_142130(obj): builds the shadow/spot-light camera object. After the base (Construct_13C168
// (0x13C168)) it takes its vtables (0x690F60 / 0x690F80 / 0x690F48), clears four refs (+0x48..+0x60, ClearRef_1FEF98
// (0x1FEF98)) and sets +0x38 from 0x6F8880 (Call1FECD8IfNot701A70_1FF260 (0x1FF260)). It makes a spot light (+0x114)
// and
// an ambient light (+0x118) (LightCreate257830_257830 (0x257830)), a camera (+0x11C, CreateObject225270_225270
// (0x225270)) and two frames (+0x120 / +0x124, NewImageObject_226248 (0x226248), RwFrameSetIdentity_226810
// (0x226810)),
// joins them (RwObjectHasFrameSetFrame_22B5A8 (0x22B5A8)), sets the camera up (parallel projection, near clip +0x180
// =
// +0x17C = 0.25 but at least 0.1, far clip 200, the raster at 0x33848C) and the spot (cone 1 radian, radius 200),
// turns
// both lights off, and adds them to the world of the scene at 0x33870C (AttachToCAtGp7A08_25E440 (0x25E440),
// AddChild_25E7F8 (0x25E7F8); +0x108 = 1 when the scene has a 2nd world). The state words are cleared, +0x68 zeroed
// (0x80 bytes), and the four 256-entry tables at 0x6B48C0 (255 - i), 0x6B49C0 (i as 5:6:5 bits), 0x6B4DC0 (i in all
// four bytes) and 0x6B51C0 (grey i, alpha 0x80) filled. Last obj takes the first id (+0x10C) no other object in the
// list at 0x33847C has and is put at the list's head (+0xEC). Returns obj.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x142130, Construct_142130, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    g.st32(obj + 0x3C, 0x690F60u);
    g.st32(obj + 0x34, 0x690F80u);
    g.st32(obj + 0x44, 0x690F48u);
    setReg(ctx, 5, 0x690F80u);
    for (uint32_t ref : {0x48u, 0x50u, 0x58u, 0x60u})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + ref});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    g.st32(obj + 0x100, 0);
    g.st32(obj + 0x114, call(rdram, ctx, runtime, 0x257830u, {0x82}));
    g.st32(obj + 0x118, call(rdram, ctx, runtime, 0x257830u, {2}));
    g.st32(obj + 0x11C, call(rdram, ctx, runtime, 0x225270u));
    ctx->f[0] = asFloat(0x3E800000u); // 0.25
    g.stf(obj + 0x17C, ctx->f[0]);
    g.st32(obj + 0x120, call(rdram, ctx, runtime, 0x226248u));
    g.st32(obj + 0x124, call(rdram, ctx, runtime, 0x226248u));
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(obj + 0x120)});
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(obj + 0x124)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x114), g.ld32(obj + 0x120)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x11C), g.ld32(obj + 0x124)});
    call(rdram, ctx, runtime, 0x2250D8u, {g.ld32(obj + 0x11C), 1});
    const float nearest = asFloat(0x3DCCCCCDu); // 0.1
    g.stf(obj + 0x180, g.ldf(obj + 0x17C));
    if (setCC(ctx, FPU_C_LT_S(g.ldf(obj + 0x17C), nearest)))
        g.stf(obj + 0x180, nearest);
    const float range = 200.0f, one = 1.0f;
    ctx->f[12] = g.ldf(obj + 0x180);
    call(rdram, ctx, runtime, 0x224EF0u, {g.ld32(obj + 0x11C)});
    ctx->f[12] = range;
    call(rdram, ctx, runtime, 0x224F30u, {g.ld32(obj + 0x11C)});
    call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t camera = g.ld32(obj + 0x11C);
    g.st32(camera + 0x60, g.ld32(0x33848Cu));
    g.st32(obj + 0x128, g.ld32(obj + 0x120) + 0x10);
    g.st32(obj + 0x12C, g.ld32(obj + 0x124) + 0x10);
    g.st8(g.ld32(obj + 0x114) + 2, 0);
    g.st8(g.ld32(obj + 0x118) + 2, 0);
    setReg(ctx, 5, camera);
    ctx->f[12] = one;
    call(rdram, ctx, runtime, 0x257550u, {g.ld32(obj + 0x114)});
    ctx->f[12] = range;
    call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(obj + 0x114)});
    ctx->f[0] = 45.0f;
    g.stf(obj + 0x170, ctx->f[0]);
    g.stf(obj + 0x174, asFloat(0x3F490FDAu)); // pi / 4
    g.stf(obj + 0x178, one);
    g.st32(obj + 0x184, 0);
    g.st32(obj + 0x1C4, 1);
    const uint32_t world = g.ld32(g.ld32(g.ld32(0x33870Cu) + 0xC) + 0x58);
    g.st32(obj + 0xF4, world);
    const uint32_t second = g.ld32(g.ld32(g.ld32(0x33870Cu) + 0xC) + 0x5C);
    g.st32(obj + 0xF0, second);
    if (second == 0)
    {
        g.st32(obj + 0xF0, world);
        g.st32(obj + 0x108, 0);
    }
    else
    {
        g.st32(obj + 0x108, 1);
    }
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x25E440u, {g.ld32(obj + 0xF0), g.ld32(obj + 0x11C)});
    call(rdram, ctx, runtime, 0x25E7F8u, {g.ld32(obj + 0xF4), g.ld32(obj + 0x114)});
    if (g.ld32(obj + 0x108) != 0)
        call(rdram, ctx, runtime, 0x25E7F8u, {g.ld32(obj + 0xF0), g.ld32(obj + 0x118)});
    for (uint32_t o : {0x1ACu, 0x1B0u, 0x1B4u, 0x1B8u, 0x1BCu, 0x1C0u, 0xE8u, 0x18Cu, 0x190u, 0x1A0u, 0x1A4u})
        g.st32(obj + o, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x68, 0, 0x80});
    for (uint32_t i = 0; i < 0x100; ++i)
    {
        const uint32_t pair = i << 8 | i, all = i << 24 | i << 16 | i << 8 | i;
        const uint32_t rgb565 = (pair & 0x1F) << 3 | (pair << 5 & 0xFC00) | ((pair >> 11) & 0x1F) << 19;
        g.st32(0x6B4DC0u + 4 * i, all);
        g.st32(0x6B49C0u + 4 * i, rgb565);
        const uint32_t grey = 0x6B51C0u + 4 * i;
        g.st8(grey + 0, static_cast<uint8_t>(all));
        g.st8(grey + 1, static_cast<uint8_t>(all));
        g.st8(grey + 2, static_cast<uint8_t>(all));
        g.st8(grey + 3, 0x80);
        g.st8(0x6B48C0u + i, static_cast<uint8_t>(~i));
    }
    // the first id no other object in the list has
    g.st32(obj + 0x10C, 0);
    for (;;)
    {
        bool unique = true;
        const uint32_t id = g.ld32(obj + 0x10C);
        for (uint32_t other = g.ld32(0x33847Cu); other != 0; other = g.ld32(other + 0xEC))
            if (g.ld32(other + 0x10C) == id)
                unique = false;
        if (unique)
            break;
        g.st32(obj + 0x10C, id + 1);
    }
    g.st32(obj + 0xEC, g.ld32(0x33847Cu));
    g.st32(0x33847Cu, obj);
    ret(ctx, obj);
}
