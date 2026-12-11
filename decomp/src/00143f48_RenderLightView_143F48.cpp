// 0x143F48 RenderLightView_143F48(light): draws the world as the light (a torch / projector, +0x12C its frame
// matrix, +0x174 its fov) sees it into a texture and post-processes it with GS packets. Only with +0x1A0 and
// *0x3384B0. Render states set through the device's RwRenderStateSet (*0x730FE8), SetGlobal33E970_1F3018 (3),
// SetDisplayParam247F70 (0xFF000000), SetGlobals33E974_1F3028. Pass 1: from the light's matrix nudged 0.005 along
// its at, flattened onto a plane (_2977F0 with the projection at sp+0xC0), the world is drawn (WorldForAllWithStats
// _25EA78, 3) into the raster *0x33848C (render state 1), whose CLUT is uploaded (GetPairAt6B416C_247788,
// PacketUploadClut247CF8, 0x6B51C0). Pass 2: with a perspective 1 / tan(fov / 2 style) (TanF_26C680) and the
// (-0.5, 0.5) bias matrix the world is drawn again and DrawWithState_1451B0 into +0x110. Then three GS packet
// passes over 16 strips of 0x200 (PacketBegin_1E73E8, PacketAddQword_1E7438 to the GS registers, FlushPacket
// _1E7280, PacketClearStrips247AA8) built from the frame registers at 0x6B34C0 / 0x6B34C8 / 0x6B34D8 / 0x6B34E0 /
// 0x6B3500, the states put back and *0x338480 = light.PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's
// FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x143F48, RenderLightView_143F48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t light = arg(ctx, 0);
    const Frame frame(ctx, 0x200);
    const uint32_t view = frame.at(0), matrix = frame.at(0x40), bias = frame.at(0x80), project = frame.at(0xC0);
    const uint32_t lightFrame = frame.at(0x100), clut = frame.at(0x140);
    if (g.ld32(light + 0x1A0) == 0 || g.ld32(0x3384B0u) == 0)
    {
        setReg(ctx, 2, 0x340000u);
        retVoid(ctx);
        return;
    }
    const uint32_t device = 0x730FD8u;
    auto renderState = [&](uint32_t state, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(device + 0x10), {state, value}); // RwRenderStateSet
    };
    // one GS register write: a1 holds the 64-bit data
    auto qword = [&](uint32_t reg, uint64_t data) {
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    auto put = [&](uint32_t at, std::initializer_list<float> values) {
        for (float v : values)
        {
            g.stf(at, v);
            at += 4;
        }
    };
    const uint64_t kTop = 0xFF00000000000000ull;

    call(rdram, ctx, runtime, 0x1F3018u, {3});
    call(rdram, ctx, runtime, 0x247F70u, {0xFF000000u});
    renderState(6, 1);
    renderState(8, 1);
    renderState(2, 3);
    renderState(10, 5);
    renderState(11, 6);
    renderState(9, 2);
    renderState(1, g.ld32(0x338494u));
    call(rdram, ctx, runtime, 0x1F3028u, {view, 0});

    // pass 1: the light's matrix, nudged 0.005 along its at
    const uint32_t source = g.ld32(light + 0x12C);
    for (uint32_t o = 0; o < 0x40; o += 8)
        g.stu64(lightFrame + o, g.ldu64(source + o));
    const float k = asFloat(0x3BA3D70Au);
    const float ax = FPU_MUL_S(g.ldf(lightFrame + 0x20), k), ay = FPU_MUL_S(g.ldf(lightFrame + 0x24), k);
    const float az = FPU_MUL_S(g.ldf(lightFrame + 0x28), k);
    g.stf(lightFrame + 0x30, FPU_ADD_S(g.ldf(lightFrame + 0x30), ax));
    g.stf(lightFrame + 0x34, FPU_ADD_S(g.ldf(lightFrame + 0x34), ay));
    g.stf(lightFrame + 0x38, FPU_ADD_S(g.ldf(lightFrame + 0x38), az));
    call(rdram, ctx, runtime, 0x24B9F0u, {matrix, lightFrame});
    g.st32(frame.at(0x14C), 0x200);
    g.stf(matrix + 0x2C, 0.0f);
    g.stf(matrix + 0x1C, 0.0f);
    g.stf(matrix + 0x0C, 0.0f);
    g.stf(matrix + 0x3C, 1.0f);
    put(project, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f});
    g.st32(frame.at(0x148), 0x208);
    call(rdram, ctx, runtime, 0x2977F0u, {view, project, matrix});
    call(rdram, ctx, runtime, 0x25EA78u, {g.ld32(light + 0xF0), 3, 0});
    renderState(9, 1);
    renderState(1, g.ld32(0x33848Cu));
    call(rdram, ctx, runtime, 0x2312A8u, {2, 0x42});
    call(rdram, ctx, runtime, 0x247788u, {g.ld32(0x33848Cu), clut, clut + 4});
    call(rdram, ctx, runtime, 0x247CF8u, {0x6B51C0u, g.ld32(clut) >> 5 & 0x3FFF, 0x100});

    // pass 2: the perspective and the texture bias
    call(rdram, ctx, runtime, 0x24B9F0u, {matrix, g.ld32(light + 0x12C)});
    ctx->f[12] = g.ldf(light + 0x174);
    g.stf(matrix + 0x2C, 0.0f);
    g.stf(matrix + 0x1C, 0.0f);
    g.stf(matrix + 0x0C, 0.0f);
    g.stf(matrix + 0x3C, 1.0f);
    put(bias, {-0.5f, 0.0f, 0.0f, 0.0f, 0.0f, -0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 0.5f, 1.0f, 0.0f});
    call(rdram, ctx, runtime, 0x26C680u); // TanF
    const float scale = FPU_DIV_S(1.0f, ctx->f[0]);
    ctx->f[0] = scale;
    put(project, {scale, 0.0f, 0.0f, 0.0f, 0.0f, scale, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f});
    call(rdram, ctx, runtime, 0x2977F0u, {view, project, matrix});
    call(rdram, ctx, runtime, 0x2977F0u, {view, bias, view});
    call(rdram, ctx, runtime, 0x25EA78u, {g.ld32(light + 0xF0), 3, 0});
    const uint32_t drawn = call(rdram, ctx, runtime, 0x1451B0u, {light});
    g.st32(light + 0x110, drawn);

    // GS pass 1 over 16 strips
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    qword(0x4C, static_cast<uint64_t>(g.ld32(0x6B34C8u)) | kTop); // lwu: zero-extended
    qword(0x18, 0);
    qword(0x40, 0x01C0000002000000ull);
    qword(0x4E, g.ldu64(0x6B34C0u) | 0x100000000ull);
    qword(0x06, (g.ldu64(0x6B34C8u) & 0x1FF) << 5 | 0x1E64020000ull);
    qword(0x14, 0x261);
    qword(0x47, 0x30009);
    qword(0x00, 0x116);
    qword(0x01, 0x80000000ull);
    for (uint32_t i = 0; i < 16; ++i)
    {
        qword(0x03, 8 + 0x200 * i | 0x80000);
        qword(0x05, i << 9);
        const uint32_t a = g.ld32(frame.at(0x148));
        g.st32(frame.at(0x148), a + 0x200);
        qword(0x03, a | 0x1C080000u);
        const uint32_t b = g.ld32(frame.at(0x14C));
        g.st32(frame.at(0x14C), b + 0x200);
        qword(0x05, b | 0x1C000000u);
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    call(rdram, ctx, runtime, 0x247AA8u, {0});

    // GS pass 2
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    qword(0x4C, static_cast<uint64_t>(g.ld32(0x6B34C8u)) | kTop);
    qword(0x18, 0);
    qword(0x40, 0x01C0000002000000ull);
    qword(0x4E, g.ldu64(0x6B34C0u) | 0x100000000ull);
    qword(0x47, 0x30002);
    qword(0x00, 0x106);
    qword(0x01, 0x80808080ull);
    for (uint32_t i = 0; i < 16; ++i)
    {
        qword(0x05, i << 9);
        qword(0x05, (0x200 + 0x200 * i) | 0x1C000000u);
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0});

    // GS pass 3
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    qword(0x06, (g.ldu64(0x6B34C8u) & 0x1FF) << 5 | 0x664020000ull);
    qword(0x14, 0x261);
    qword(0x47, 0x3000D);
    qword(0x00, 0x116);
    qword(0x01, 0x80000000ull);
    for (uint32_t i = 0; i < 16; ++i)
    {
        qword(0x03, (8 + 0x200 * i) | 0x80000);
        qword(0x05, i << 9);
        qword(0x03, (0x208 + 0x200 * i) | 0x1C080000u);
        qword(0x05, (0x200 + 0x200 * i) | 0x1C000000u);
    }
    qword(0x4A, 0);
    qword(0x4C, g.ld32(0x6B34C8u));
    qword(0x4E, g.ldu64(0x6B34C0u));
    qword(0x42, g.ldu64(0x6B3500u));
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    call(rdram, ctx, runtime, 0x247AA8u, {0});

    // put the frame back
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    qword(0x4A, 0);
    qword(0x4C, static_cast<uint64_t>(g.ld32(0x6B34C8u)) | 0xFF000000ull);
    qword(0x4E, g.ldu64(0x6B34C0u));
    qword(0x42, g.ldu64(0x6B3500u));
    qword(0x18, g.ldu64(0x6B34D8u));
    qword(0x40, g.ldu64(0x6B34E0u));
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    renderState(1, g.ld32(0x338494u));
    renderState(1, 0);
    call(rdram, ctx, runtime, 0x1F3028u, {0, 0});
    renderState(2, 1);
    renderState(9, 2);
    g.st32(0x338480u, light);
    retVoid(ctx);
}
