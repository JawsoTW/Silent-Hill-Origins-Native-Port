// 0x1B4718 DrawModelView(view, model, clearAll, scale f12, fade f13): renders a model into a view's camera. With a
// model: the camera frame (+0xC) copies the model frame's matrix (CopyMatrixFast 0x24B9F0) and is reset to the
// identity (flags | 0x20003); without a light (+0x18) the colour at 0x69C3E0 is applied (SetRangeAllSame 0x257128 on
// +4). The camera (+8) is cleared (RwCameraClear with 0x69C398, 7 when clearAll else 2) and begun; the clump (+0x14)
// is made once (CallIfField64_18C978, WorldAddClump25E578 into the world +0). With a light the clump's frame copies
// the model matrix and turns by +0x30 * 3 (axis 0x69C3B0), +0x34 * 20 (0x69C3C0) and +0x30 * 1.5 (0x69C3D0), moves up
// by +0x2C * 0.006, and, with +0x1C, by its +0x48 / 3 and turns back by 3; a non-zero scale scales it. The world is
// rendered (ForCurrentCamera25B950) and, with fade below 1, a full-screen quad of alpha ~(fade * 255) is drawn over it
// (device states 1/0, 0xC/1, 0xA/5, 0xB/6; SetSpriteQuad_1B38A8, CallHook730FF8_4). The camera update ends.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1B4718, DrawModelView, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0), model = arg(ctx, 1), clearAll = arg(ctx, 2);
    const Frame frame(ctx, 0x1A0);
    const int saves[6][2] = {{18, 0x160}, {19, 0x150}, {20, 0x140}, {16, 0x180}, {17, 0x170}, {31, 0x130}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x198u), ctx->f[21]);
    g.stf(frame.at(0x190u), ctx->f[20]);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[21] = g.ldf(frame.at(0x198u));
        ctx->f[20] = g.ldf(frame.at(0x190u));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto with3 = [&](uint32_t fn, uint32_t a0, uint32_t a1, uint32_t a2) {
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        setReg(ctx, 6, a2);
        return callAt(fn);
    };
    const auto rotate = [&](uint32_t matrix, uint32_t axis, float angle, uint32_t mode) {
        ctx->f[12] = angle;
        with3(0x24B8C8u, matrix, axis, mode); // MatrixRotate24B8C8
    };
    setReg(ctx, 18, model);
    setReg(ctx, 19, clearAll);
    setReg(ctx, 20, view);
    ctx->f[21] = ctx->f[13];
    ctx->f[20] = ctx->f[12];
    if (model == 0)
        return finish();

    const uint32_t camFrame = g.ld32(view + 0xCu), m = camFrame + 0x10u;
    setReg(ctx, 17, camFrame);
    setReg(ctx, 16, m);
    setReg(ctx, 4, m);
    setReg(ctx, 5, g.ld32(model + 0x40u) + 0x10u);
    callAt(0x24B9F0u); // CopyMatrixFast
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    setReg(ctx, 3, 0x20003u);
    for (uint32_t off : {0x28u, 0x14u, 0u})
        g.stf(m + off, 1.0f);
    for (uint32_t off : {0x30u, 0x10u, 8u, 4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(m + off, 0.0f);
    const uint32_t flags = g.ld32(m + 0xCu) | 0x20003u;
    setReg(ctx, 2, flags);
    g.st32(m + 0xCu, flags);
    const uint32_t local = frame.at(0x10u);
    setReg(ctx, 2, 0x6A0000u);
    if (g.ld32(view + 0x18u) == 0)
    {
        setReg(ctx, 3, 0x69C3E0u);
        for (uint32_t k = 0; k < 4u; ++k)
            g.stf(local + 4u * k, g.ldf(0x69C3E0u + 4u * k));
        setReg(ctx, 4, g.ld32(view + 4u));
        setReg(ctx, 5, local);
        callAt(0x257128u); // SetRangeAllSame
    }
    setReg(ctx, 4, g.ld32(view + 0xCu));
    callAt(0x2264B8u); // LinkIntoList731084
    with3(0x225070u, g.ld32(view + 8u), 0x69C398u, clearAll != 0 ? 7u : 2u); // RwCameraClear
    setReg(ctx, 4, g.ld32(view + 8u));
    callAt(0x224E88u); // RwCameraBeginUpdate
    setReg(ctx, 3, g.ld32(view + 0x14u));
    if (g.ld32(view + 0x14u) == 0)
    {
        setReg(ctx, 4, model);
        const uint32_t clump = callAt(0x18C978u); // CallIfField64_18C978
        g.st32(view + 0x14u, clump);
        setReg(ctx, 4, g.ld32(view));
        setReg(ctx, 5, clump);
        callAt(0x25E578u); // WorldAddClump25E578
    }
    setReg(ctx, 2, 0x6A0000u);
    if (g.ld32(view + 0x18u) != 0)
    {
        const uint32_t source = g.ld32(model + 0x40u);
        const uint32_t clumpFrame = g.ld32(g.ld32(view + 0x14u) + 4u);
        setReg(ctx, 3, g.ld32(view + 0x14u));
        setReg(ctx, 19, 0x69C3B0u);
        setReg(ctx, 18, clumpFrame);
        uint64_t last[4] = {};
        for (uint32_t k = 0; k < 0x40u; k += 0x20u)
            for (uint32_t w = 0; w < 4u; ++w)
            {
                last[w] = g.ldu64(source + 0x10u + k + 8u * w);
                g.stu64(clumpFrame + 0x10u + k + 8u * w, last[w]);
            }
        setReg64(ctx, 2, last[0]);
        setReg64(ctx, 3, last[1]);
        setReg64(ctx, 7, last[2]);
        setReg64(ctx, 8, last[3]);
        const uint32_t cm = clumpFrame + 0x10u;
        setReg(ctx, 16, cm);
        ctx->f[0] = 3.0f;
        rotate(cm, 0x69C3B0u, mul_s(g.ldf(view + 0x30u), 3.0f), 1u);
        ctx->f[0] = g.ldf(view + 0x34u);
        rotate(cm, 0x69C3C0u, mul_s(ctx->f[0], 20.0f), 1u);
        ctx->f[0] = g.ldf(view + 0x30u);
        rotate(cm, 0x69C3D0u, mul_s(ctx->f[0], 1.5f), 1u);
        const uint32_t move = frame.at(0x20u);
        setReg(ctx, 17, move);
        with3(0x3124F4u, move, 0u, 0xCu); // memset(move, 0, 12)
        ctx->f[1] = 0.006f;
        ctx->f[0] = mul_s(g.ldf(view + 0x2Cu), 0.006f);
        g.stf(move + 4u, ctx->f[0]);
        const uint64_t xy = g.ldu64(move);
        const uint32_t z = g.ld32(move + 8u);
        setReg64(ctx, 2, xy);
        setReg(ctx, 3, z);
        g.stu64(local, xy);
        g.st32(local + 8u, z);
        with3(0x24BCD0u, cm, local, 2u); // MatrixTranslate24BCD0
        setReg(ctx, 3, g.ld32(view + 0x1Cu));
        setReg(ctx, 4, move);
        if (g.ld32(view + 0x1Cu) != 0)
        {
            with3(0x3124F4u, move, 0u, 0xCu);
            ctx->f[1] = 0.33333f;
            ctx->f[0] = mul_s(g.ldf(clumpFrame + 0x48u), ctx->f[1]);
            g.stf(move + 8u, ctx->f[0]);
            with3(0x24BCD0u, cm, move, 2u);
            rotate(cm, 0x69C3B0u, -3.0f, 2u);
        }
        ctx->f[0] = 0.0f;
        setReg(ctx, 4, move);
        if (!eq_s(ctx->f[20], 0.0f))
        {
            with3(0x3124F4u, move, 0u, 0xCu);
            g.stf(move + 8u, ctx->f[20]);
            g.stf(move, ctx->f[20]);
            g.stf(move + 4u, ctx->f[20]);
            with3(0x24BA90u, cm, move, 1u); // MatrixScale24BA90
        }
        setReg(ctx, 4, clumpFrame);
        callAt(0x2264B8u); // LinkIntoList731084
    }
    ctx->f[20] = 1.0f;
    setReg(ctx, 4, g.ld32(view));
    callAt(0x25C6F0u); // ForCurrentCamera25B950
    setReg(ctx, 17, 0x730000u);
    if (lt_s(ctx->f[21], 1.0f))
    {
        setReg(ctx, 17, 0x730FD8u);
        const uint32_t states[4][2] = {{1u, 0u}, {0xCu, 1u}, {0xAu, 5u}, {0xBu, 6u}};
        for (const auto &st : states)
        {
            setReg(ctx, 2, g.ld32(0x730FE8u));
            setReg(ctx, 4, st[0]);
            setReg(ctx, 5, st[1]);
            callAt(g.ld32(0x730FE8u));
        }
        const uint32_t colour = frame.at(0x10u);
        setReg(ctx, 18, colour);
        ctx->f[0] = mul_s(ctx->f[21], 255.0f);
        const int32_t alpha = cvtws(ctx->f[0]);
        std::memcpy(&ctx->f[1], &alpha, 4);
        setReg(ctx, 16, static_cast<uint32_t>(alpha));
        with3(0x3124F4u, colour, 0u, 4u); // memset(colour, 0, 4)
        ctx->f[16] = g.ldf(0x730FE0u);
        const uint32_t quad = frame.at(0x30u);
        setReg(ctx, 19, quad);
        setReg64(ctx, 16, ~reg64(ctx, 16));
        g.st8(colour + 3u, static_cast<uint8_t>(reg64(ctx, 16)));
        ctx->f[12] = 0.0f;
        ctx->f[14] = 512.0f;
        const uint32_t camera = g.ld32(view + 8u);
        setReg(ctx, 2, camera);
        ctx->f[15] = 448.0f;
        ctx->f[13] = 0.0f;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(frame.at(0u), ctx->f[20]);
        ctx->f[17] = div_s(ctx->f[20], g.ldf(camera + 0x80u));
        g.stf(frame.at(8u), ctx->f[20]);
        with3(0x1B38A8u, quad, colour, 0u); // SetSpriteQuad_1B38A8
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4
    }
    setReg(ctx, 4, g.ld32(view + 8u));
    callAt(0x224E68u); // RwCameraEndUpdate
    finish();
}
