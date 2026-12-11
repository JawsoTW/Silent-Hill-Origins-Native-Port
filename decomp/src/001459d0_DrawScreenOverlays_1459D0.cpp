// 0x1459D0 DrawScreenOverlays_1459D0(fx, camera): draws the screen-space overlays as RwIm2D quads (0x40-byte
// vertices on the stack: x, y, z = the camera's near plane +0x80, u, v, 1/z, r, g, b, a). 1. The lens flare, while
// +0x18C > 0: each of its 8 elements (+0x68 + 0x10 i: offset, texture slot, size, alpha) with alpha * 255 * +0x18C
// over 0 is a quad along the line from the screen centre (256, 224) through the light's screen point +0x194 /
// +0x198, its size * 50 * 1.647 high and 0.857 (0.643 when the camera manager *0x33830C +0x198) of that wide, the
// slot picking a quarter of the texture, its alpha clamped to 255. They are drawn twice by RwIm2DRenderIndexed
// Primitive (*0x730FFC, triangles): first as a mask (texture *0x33E730 via Global33E730_1E4788, each vertex given
// v = (+0x10C + 0.5) / 8, 0.5 and black) and then with the texture +0x1C0 (SetDisplayParam247F70 0xFF000000 around
// it). 2. With *0x3384A8 the full-screen 256 x 256 quad of the raster *0x33848C (its CLUT uploaded first:
// GetPairAt6B416C_247788, PacketUploadClut247CF8). 3. With *0x3384AC the 128 x 64 quad at (16, 32) of
// *0x33E730. Each sets its render states through RwRenderStateSet (*0x730FE8) and draws with RwIm2DRender
// Primitive (*0x730FF8, a strip of 4).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN
// never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1459D0, DrawScreenOverlays_1459D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0), camera = arg(ctx, 1);
    const Frame frame(ctx, 0x1130);
    const uint32_t quads = frame.at(0), copy = frame.at(0x800), indices = frame.at(0x1000), clut = frame.at(0x1060);
    const uint32_t device = 0x730FD8u;
    auto renderState = [&](uint32_t state, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(device + 0x10), {state, value}); // RwRenderStateSet
    };
    // one vertex: x, y, z, u, v, 1/z, the colour (r = g = b) and a
    auto vertex = [&](uint32_t at, float x, float y, float z, float u, float v, float rz, float c, float a) {
        g.stf(at + 0, x);
        g.stf(at + 4, y);
        g.stf(at + 8, z);
        g.stf(at + 0x10, u);
        g.stf(at + 0x14, v);
        g.stf(at + 0x18, rz);
        g.stf(at + 0x20, c);
        g.stf(at + 0x24, c);
        g.stf(at + 0x28, c);
        g.stf(at + 0x2C, a);
    };
    auto commonStates = [&]() {
        renderState(6, 0);
        renderState(8, 0);
        renderState(7, 2);
        renderState(9, 2);
        renderState(12, 1);
        renderState(20, 1);
    };

    // 1. the lens flare
    ctx->f[0] = 0.0f;
    const float strength = g.ldf(fx + 0x18C);
    if (setCC(ctx, FPU_C_LT_S(0.0f, strength)))
    {
        const float nearZ = g.ldf(g.ld32(camera + 0xC) + 0x80);
        const float alphaScale = FPU_MUL_S(strength, 255.0f);
        const float rz = FPU_DIV_S(1.0f, nearZ);
        const float cx = 256.0f, cy = 224.0f;
        const float aspect = g.ld32(g.ld32(0x33830Cu) + 0x198) != 0 ? asFloat(0x3F24924Au) : asFloat(0x3F5B6DB7u);
        const float height = asFloat(0x3FD2D2D3u);
        // the game leaves these in f11..f19 for the render state calls
        ctx->f[12] = 0.25f;
        ctx->f[13] = 1.0f;
        ctx->f[14] = cy;
        ctx->f[15] = cx;
        ctx->f[16] = aspect;
        ctx->f[17] = alphaScale;
        ctx->f[18] = height;
        ctx->f[19] = 50.0f;
        uint32_t count = 0, at = quads, index = indices, first = 0;
        for (uint32_t i = 0; i < 8; ++i)
        {
            const uint32_t e = fx + 0x68 + 0x10 * i;
            ctx->f[0] = FPU_MUL_S(alphaScale, g.ldf(e + 0xC));
            int32_t alpha = cvtWS(ctx->f[0]);
            if (alpha <= 0)
                continue;
            if (alpha >= 0x100)
                alpha = 0xFF;
            const float along = FPU_NEG_S(g.ldf(e));
            const float slot = FPU_CVT_S_W(static_cast<int32_t>(g.ld32(e + 4)));
            const float x = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(g.ldf(fx + 0x194), cx), along), cx);
            const float y = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(g.ldf(fx + 0x198), cy), along), cy);
            const float h = FPU_MUL_S(FPU_MUL_S(g.ldf(e + 8), 50.0f), height);
            const float w = FPU_MUL_S(h, aspect);
            const float u0 = FPU_MUL_S(slot, 0.25f), u1 = FPU_ADD_S(u0, 0.25f);
            const float top = FPU_SUB_S(y, h), left = FPU_SUB_S(x, w);
            const float right = FPU_ADD_S(x, w), bottom = FPU_ADD_S(y, h);
            const float c = FPU_CVT_S_W(alpha);
            ctx->f[0] = c;
            // u runs 0..1 across, v picks the slot (a quarter of the texture)
            vertex(at + 0x00, left, top, nearZ, 0.0f, u0, rz, c, 255.0f);
            vertex(at + 0x40, right, top, nearZ, 1.0f, u0, rz, c, 255.0f);
            vertex(at + 0x80, right, bottom, nearZ, 1.0f, u1, rz, c, 255.0f);
            vertex(at + 0xC0, left, bottom, nearZ, 0.0f, u1, rz, c, 255.0f);
            at += 0x100;
            const uint16_t ix[6] = {0, 1, 2, 0, 2, 3};
            for (uint32_t k = 0; k < 6; ++k)
                g.st16(index + 2 * k, static_cast<uint16_t>(first + ix[k]));
            index += 0xC;
            first += 4;
            ++count;
        }
        // registers the loop leaves for the first render state call
        setReg(ctx, 6, index);
        setReg(ctx, 7, fx + 0xF0);
        setReg(ctx, 8, first);
        setReg(ctx, 9, fx + 0xEC);
        setReg(ctx, 10, fx + 0xF4);
        setReg(ctx, 11, 8);
        if (count != 0)
        {
            const uint32_t vertices = count * 4, triangles = count * 6;
            commonStates();
            renderState(10, 2);
            renderState(11, 2);
            renderState(1, call(rdram, ctx, runtime, 0x1E4788u));
            for (uint32_t o = 0; o < 0x800; o += 8)
                g.stu64(copy + o, g.ldu64(quads + o));
            // the mask pass: black, v from +0x10C
            const float v = FPU_MUL_S(FPU_ADD_S(FPU_CVT_S_W(static_cast<int32_t>(g.ld32(fx + 0x10C))), 0.5f), 0.125f);
            ctx->f[0] = v;
            for (uint32_t k = 0; k < vertices; ++k)
            {
                const uint32_t p = copy + 0x40 * k;
                g.stf(p + 0x10, v);
                g.stf(p + 0x14, 0.5f);
                g.st32(p + 0x20, 0);
                g.st32(p + 0x24, 0);
                g.st32(p + 0x28, 0);
                g.stf(p + 0x2C, 255.0f);
            }
            setReg64(ctx, 6, g.ldu64(quads + 0x7F0)); // a2: the last 16-byte copy leaves the vertices' end there
            renderState(10, 5);
            call(rdram, ctx, runtime, g.ld32(device + 0x24), {3, copy, vertices, indices, triangles});
            call(rdram, ctx, runtime, 0x247F70u, {0xFF000000u});
            renderState(10, 7);
            renderState(11, 2);
            renderState(1, g.ld32(fx + 0x1C0));
            call(rdram, ctx, runtime, g.ld32(device + 0x24), {3, quads, vertices, indices, triangles});
            call(rdram, ctx, runtime, 0x247F70u, {0});
        }
    }

    // 2. the full-screen raster
    if (g.ld32(0x3384A8u) != 0)
    {
        const float nearZ = g.ldf(g.ld32(camera + 0xC) + 0x80);
        call(rdram, ctx, runtime, 0x247788u, {g.ld32(0x33848Cu), clut, clut + 4});
        const float rz = FPU_DIV_S(1.0f, nearZ);
        call(rdram, ctx, runtime, 0x247CF8u, {0x6B51C0u, g.ld32(clut) >> 5 & 0x3FFF, 0x100});
        vertex(quads + 0x00, 0.0f, 0.0f, nearZ, 0.0f, 0.0f, rz, 256.0f, 255.0f);
        vertex(quads + 0x40, 256.0f, 0.0f, nearZ, 1.0f, 0.0f, rz, 256.0f, 255.0f);
        vertex(quads + 0x80, 256.0f, 256.0f, nearZ, 1.0f, 1.0f, rz, 256.0f, 255.0f);
        vertex(quads + 0xC0, 0.0f, 256.0f, nearZ, 0.0f, 1.0f, rz, 256.0f, 255.0f);
        commonStates();
        renderState(10, 5);
        renderState(11, 6);
        renderState(1, g.ld32(0x33848Cu));
        call(rdram, ctx, runtime, g.ld32(device + 0x20), {5, quads, 4});
    }

    // 3. the small quad of *0x33E730
    if (g.ld32(0x3384ACu) == 0)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    const float nearZ = g.ldf(g.ld32(camera + 0xC) + 0x80);
    const float rz = FPU_DIV_S(1.0f, nearZ);
    vertex(quads + 0x00, 16.0f, 32.0f, nearZ, 0.0f, 0.0f, rz, 256.0f, 255.0f);
    vertex(quads + 0x40, 144.0f, 32.0f, nearZ, 1.0f, 0.0f, rz, 256.0f, 255.0f);
    vertex(quads + 0x80, 144.0f, 96.0f, nearZ, 1.0f, 1.0f, rz, 256.0f, 255.0f);
    vertex(quads + 0xC0, 16.0f, 96.0f, nearZ, 0.0f, 1.0f, rz, 256.0f, 255.0f);
    commonStates();
    renderState(10, 5);
    renderState(11, 6);
    renderState(1, call(rdram, ctx, runtime, 0x1E4788u));
    call(rdram, ctx, runtime, g.ld32(device + 0x20), {5, quads, 4});
    retVoid(ctx);
}
