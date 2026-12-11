// 0x1DE720 UpdateBillboardFrame_1DE720(frame, camera): RwFrameForAllChildren callback that turns a frame with the
// billboard plugin (data at frame + [0x33E6C8]: +0 mode, +4 offset, +0x10 scale) toward the camera (camera+0x40
// eye, +0x10 up, +0x30 where the billboard's offset lands, worked out by ModuleHook8 from the parent's LTM).
// - mode 0: LTM = modelling matrix * parent LTM (MatrixMultiply24B670), nothing else.
// - mode 1: faces the eye fully: at = normalize(eye - pos), right = up x at, up = at x right (both normalized).
// - mode 2: turns about the y axis only: at = normalize(eye - pos with y 0), up the constant (0x6A1C80),
//   right = up x at.
// - mode 3: the camera's own matrix (camera+0x00..0x3F) is used as it is.
// For modes 1 and 2 the matrix is scaled (MatrixScale24BA90 by the plugin's scale), and for 1-3 it goes into both
// the modelling matrix (frame+0x10) and the LTM, each then optimized (MatrixOptimize24B528). Any other mode leaves
// the frame alone. Then the frame's children get the same (RwFrameForAllChildren(frame, this, camera)). Returns
// the frame; a null frame or one with no parent (+4) returns at once.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1DE720, UpdateBillboardFrame_1DE720, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t frameReg = reg64(ctx, 4), cameraReg = reg64(ctx, 5);
    const uint32_t frameAt = arg(ctx, 0), camera = arg(ctx, 1);
    const Frame frame(ctx, 0x100);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0xE0}, {18, 0xD0}, {19, 0xC0}, {16, 0xF0}, {20, 0xB0}, {21, 0xA0}, {22, 0x90}, {23, 0x80}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x70u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    constexpr uint32_t kPluginOffset = 0x33E6C8u;

    setReg(ctx, 2, 0x6A0000u);
    setReg(ctx, 3, 0x6A0000u);
    setReg64(ctx, 17, cameraReg);
    setReg64(ctx, 19, frameReg);
    // two 12-byte constants kept on the stack (not used further)
    setReg(ctx, 8, 0x6A1C30u);
    setReg64(ctx, 5, g.ldu64(0x6A1C30u));
    setReg(ctx, 6, g.ld32(0x6A1C38u));
    g.stu64(sp, reg64(ctx, 5));
    g.st32(sp + 8u, g.ld32(0x6A1C38u));
    setReg(ctx, 6, 0x6A1C40u);
    setReg64(ctx, 2, g.ldu64(0x6A1C40u));
    setReg(ctx, 4, g.ld32(0x6A1C48u));
    g.stu64(sp + 0x10u, reg64(ctx, 2));
    g.st32(sp + 0x18u, g.ld32(0x6A1C48u));
    setReg(ctx, 18, camera + 0x40u);

    const auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x70u)), 8);
        retVoid(ctx);
    };
    if (frameAt == 0)
        return finish(frameReg);
    const uint32_t parent = g.ld32(frameAt + 4u);
    setReg(ctx, 4, parent);
    if (parent == 0)
        return finish(frameReg);

    setReg(ctx, 21, 0x340000u);
    const uint64_t parentLtm = callAt(0x226528u); // RwFrameGetLTM(parent)
    setReg64(ctx, 16, parentLtm);
    setReg64(ctx, 4, frameReg);
    const uint64_t ltmReg = callAt(0x226528u); // RwFrameGetLTM(frame)
    const uint32_t ltm = static_cast<uint32_t>(ltmReg);
    setReg(ctx, 23, 0x340000u);
    setReg64(ctx, 20, ltmReg);
    const uint32_t plugin = frameAt + g.ld32(kPluginOffset);
    setReg(ctx, 2, g.ld32(kPluginOffset));
    setReg(ctx, 3, 1u);
    setReg(ctx, 5, plugin);
    const uint32_t mode = g.ld32(plugin);
    setReg(ctx, 4, mode);
    const uint32_t modelling = frameAt + 0x10u;
    setReg(ctx, 22, modelling);

    // copies 32 bytes through four registers (all loads, then all stores), as the game does
    const auto copy32 = [&](uint32_t dst, uint32_t src, const int (&regs)[4]) {
        uint64_t w[4];
        for (int i = 0; i < 4; ++i)
            setReg64(ctx, regs[i], w[i] = g.ldu64(src + 8u * i));
        for (int i = 0; i < 4; ++i)
            g.stu64(dst + 8u * i, w[i]);
    };
    // the camera point for the billboard (ModuleHook8(camera+0x30, plugin+4, parent LTM))
    const auto place = [&]() {
        setReg(ctx, 5, plugin + 4u);
        setReg64(ctx, 6, parentLtm);
        setReg(ctx, 4, camera + 0x30u);
        callAt(0x24EBA8u);
    };
    const auto normalize = [&](uint32_t v) {
        setReg(ctx, 4, v);
        setReg(ctx, 5, v);
        callAt(0x24EA20u); // Vec3Normalize(v, v)
    };
    const auto scale = [&]() {
        setReg(ctx, 4, sp + 0x20u);
        setReg(ctx, 5, sp + 0x60u);
        setReg(ctx, 6, 1u);
        setReg(ctx, 2, frameAt + g.ld32(kPluginOffset));
        ctx->f[0] = g.ldf(frameAt + g.ld32(kPluginOffset) + 0x10u);
        g.stf(sp + 0x60u, ctx->f[0]);
        g.stf(sp + 0x68u, ctx->f[0]);
        g.stf(sp + 0x64u, ctx->f[0]);
        callAt(0x24BA90u); // MatrixScale24BA90(matrix, {s, s, s}, 1)
    };
    const auto optimize = [&]() {
        setReg(ctx, 4, modelling);
        setReg(ctx, 5, 0u);
        callAt(0x24B528u); // MatrixOptimize24B528(modelling, 0)
        setReg64(ctx, 4, ltmReg);
        setReg(ctx, 5, 0u);
        callAt(0x24B528u); // MatrixOptimize24B528(ltm, 0)
    };
    const auto children = [&]() {
        setReg64(ctx, 6, cameraReg);
        setReg(ctx, 5, 0x1DE720u);
        setReg64(ctx, 4, frameReg);
        callAt(0x2266F0u); // RwFrameForAllChildren(frame, UpdateBillboardFrame_1DE720, camera)
        finish(frameReg);
    };

    if (mode == 1u)
    {
        place();
        // pos (sp+0x50) and up (sp+0x30) from the camera
        setReg64(ctx, 7, g.ldu64(camera + 0x30u));
        setReg(ctx, 8, g.ld32(camera + 0x38u));
        g.stu64(sp + 0x50u, reg64(ctx, 7));
        g.st32(sp + 0x58u, g.ld32(camera + 0x38u));
        setReg64(ctx, 4, g.ldu64(camera + 0x10u));
        setReg(ctx, 5, g.ld32(camera + 0x18u));
        g.stu64(sp + 0x30u, reg64(ctx, 4));
        g.st32(sp + 0x38u, g.ld32(camera + 0x18u));
        g.stf(sp + 0x40u, sub_s(g.ldf(camera + 0x40u), g.ldf(camera + 0x30u)));
        g.stf(sp + 0x44u, sub_s(g.ldf(camera + 0x44u), g.ldf(camera + 0x34u)));
        g.stf(sp + 0x48u, sub_s(g.ldf(camera + 0x48u), g.ldf(camera + 0x38u)));
        normalize(sp + 0x40u);
        {
            const float ux = g.ldf(sp + 0x30u), uy = g.ldf(sp + 0x34u), uz = g.ldf(sp + 0x38u);
            const float ax = g.ldf(sp + 0x40u), ay = g.ldf(sp + 0x44u), az = g.ldf(sp + 0x48u);
            const float rx = sub_s(mul_s(uy, az), mul_s(uz, ay));
            const float rz = sub_s(mul_s(ux, ay), mul_s(uy, ax));
            const float ry = sub_s(mul_s(uz, ax), mul_s(ux, az));
            g.stf(sp + 0x20u, rx);
            g.stf(sp + 0x28u, rz);
            g.stf(sp + 0x24u, ry);
            g.stf(sp + 0x38u, sub_s(mul_s(ax, ry), mul_s(ay, rx)));
            g.stf(sp + 0x34u, sub_s(mul_s(az, rx), mul_s(ax, rz)));
            g.stf(sp + 0x30u, sub_s(mul_s(ay, rz), mul_s(az, ry)));
        }
        setReg(ctx, 16, sp + 0x20u);
        normalize(sp + 0x20u);
        normalize(sp + 0x30u);
        scale();
        copy32(frameAt + 0x10u, sp + 0x20u, {8, 2, 3, 4});
        copy32(frameAt + 0x30u, sp + 0x40u, {8, 2, 3, 4});
        setReg(ctx, 5, 0u);
        copy32(ltm, sp + 0x20u, {6, 7, 8, 2});
        copy32(ltm + 0x20u, sp + 0x40u, {6, 7, 8, 2});
        optimize();
        return children();
    }
    if (static_cast<int32_t>(mode) < 2)
    {
        setReg(ctx, 2, 1u);
        setReg(ctx, 5, 0x1E0000u);
        if (mode == 0)
        {
            setReg64(ctx, 4, ltmReg);
            setReg(ctx, 5, modelling);
            setReg64(ctx, 6, parentLtm);
            callAt(0x24B670u); // MatrixMultiply24B670(ltm, modelling, parent LTM)
        }
        return children();
    }
    setReg(ctx, 2, 2u);
    if (mode == 2u)
    {
        setReg(ctx, 2, 3u);
        place();
        setReg64(ctx, 4, g.ldu64(camera + 0x30u));
        setReg(ctx, 5, g.ld32(camera + 0x38u));
        g.stu64(sp + 0x50u, reg64(ctx, 4));
        g.st32(sp + 0x58u, g.ld32(camera + 0x38u));
        setReg(ctx, 3, 0x6A0000u);
        setReg(ctx, 5, 0x6A1C80u);
        setReg64(ctx, 8, g.ldu64(0x6A1C80u));
        setReg(ctx, 2, g.ld32(0x6A1C88u));
        g.stu64(sp + 0x30u, reg64(ctx, 8));
        g.st32(sp + 0x38u, g.ld32(0x6A1C88u));
        g.stf(sp + 0x40u, sub_s(g.ldf(camera + 0x40u), g.ldf(camera + 0x30u)));
        g.stf(sp + 0x48u, sub_s(g.ldf(camera + 0x48u), g.ldf(camera + 0x38u)));
        g.st32(sp + 0x44u, 0u);
        normalize(sp + 0x40u);
        {
            const float ux = g.ldf(sp + 0x30u), uy = g.ldf(sp + 0x34u), uz = g.ldf(sp + 0x38u);
            const float ax = g.ldf(sp + 0x40u), ay = g.ldf(sp + 0x44u), az = g.ldf(sp + 0x48u);
            g.stf(sp + 0x20u, sub_s(mul_s(uy, az), mul_s(uz, ay)));
            g.stf(sp + 0x28u, sub_s(mul_s(ux, ay), mul_s(uy, ax)));
            g.stf(sp + 0x24u, sub_s(mul_s(uz, ax), mul_s(ux, az)));
        }
        scale();
        copy32(frameAt + 0x10u, sp + 0x20u, {6, 7, 8, 2});
        copy32(frameAt + 0x30u, sp + 0x40u, {6, 7, 8, 2});
        setReg(ctx, 5, 0u);
        copy32(ltm, sp + 0x20u, {3, 6, 7, 8});
        copy32(ltm + 0x20u, sp + 0x40u, {3, 6, 7, 8});
        optimize();
        return children();
    }
    setReg(ctx, 2, 3u);
    setReg64(ctx, 6, parentLtm);
    if (mode == 3u)
    {
        place();
        copy32(frameAt + 0x10u, camera, {2, 3, 4, 5});
        copy32(frameAt + 0x30u, camera + 0x20u, {2, 3, 4, 5});
        copy32(ltm, camera, {6, 7, 8, 2});
        copy32(ltm + 0x20u, camera + 0x20u, {6, 7, 8, 2});
        optimize();
        return children();
    }
    setReg(ctx, 5, 0x1E0000u);
    children();
}
