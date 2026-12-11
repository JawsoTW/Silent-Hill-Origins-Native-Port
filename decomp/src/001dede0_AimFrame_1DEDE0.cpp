// 0x1DEDE0 AimFrame(frame, target): sets a frame's matrix from a target frame, then updates its children. When
// [0x33E6CC] is set it first resets the matrix 0x6F8CC0 to the four rows 0x6A1C70 / 80 / 90 / A0 and clears the flag.
// Nothing without frame or target (v0 is 0x6F8CC0 when the reset ran, else 0). The target's LTM (RwFrameGetLTM
// 0x226528), its position replaced by 0x6A1C50, is multiplied by 0x6F8CC0 into a stack matrix (MatrixMultiply24B670)
// and scaled by the frame's mode block's scale (block at frame + [0x33E6C8]: +0 mode, +4 position, +0x10 scale;
// MatrixScale24BA90). By mode: 0 copies the frame's own matrix (+0x10) to its LTM; 1 looks from the block's position
// at the target's, the up vector from the stack matrix (two crosses, Vec3Normalize 0x24EA20); 2 does the same level
// (no height) with the up vector 0x6A1C80 and one cross; 3 takes the stack matrix with the block's position. Modes
// 1-3 store the result in the frame's matrix and LTM (MatrixOptimize24B528 on both). Then the children are updated
// (RwFrameForAllChildren 0x2266F0 with 0x1DE720 and the stack matrix); other modes only do that.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1DEDE0, AimFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t frameObj = arg(ctx, 0), target = arg(ctx, 1);
    const Frame frame(ctx, 0x180);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{16, 0x170}, {19, 0x140}, {17, 0x160}, {18, 0x150}, {20, 0x130},
                              {21, 0x120}, {22, 0x110}, {23, 0x100}, {30, 0xF0},  {31, 0xE0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    enum { V0 = 2, V1 = 3, A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8, T1 = 9, T2 = 10 };
    // a 12-byte vector copy through two registers (ldl / ldr, lw), as the game does it
    const auto mv12 = [&](uint32_t to, uint32_t from, int rq, int rw) {
        const uint64_t q = g.ldu64(from);
        const uint32_t w = g.ld32(from + 8u);
        setReg64(ctx, rq, q);
        setReg(ctx, rw, w);
        g.stu64(to, q);
        g.st32(to + 8u, w);
    };
    // a 64-byte matrix copy through four registers, two rounds of four doublewords
    const auto mv64 = [&](uint32_t to, uint32_t from, const int (&r)[4]) {
        for (uint32_t half = 0; half < 0x40u; half += 0x20u)
        {
            uint64_t q[4];
            for (uint32_t k = 0; k < 4u; ++k)
                q[k] = g.ldu64(from + half + 8u * k);
            for (uint32_t k = 0; k < 4u; ++k)
            {
                setReg64(ctx, r[k], q[k]);
                g.stu64(to + half + 8u * k, q[k]);
            }
        }
    };
    // the scale of the mode block into sp+0xD0 (x, z, y as the game stores them)
    const auto scaleVec = [&]() {
        const float s = g.ldf(frameObj + g.ld32(0x33E6C8u) + 0x10u);
        ctx->f[0] = s;
        g.stf(sp + 0xD0u, s);
        g.stf(sp + 0xD8u, s);
        g.stf(sp + 0xD4u, s);
    };
    // PS2RECOMP-QUIRK: sub.s / mul.s with host float rules
    // the direction from the block's position (sp+0x70 / sp+0xB0) to the target's (sp+0xC0) into sp+0x60
    const auto direction = [&]() {
        for (uint32_t k = 0; k < 12u; k += 4u)
        {
            ctx->f[0] = sub_s(g.ldf(sp + 0xC0u + k), g.ldf(sp + 0xB0u + k));
            g.stf(sp + 0x60u + k, ctx->f[0]);
        }
    };
    // r = u x d (x: uy dz - uz dy, y: uz dx - ux dz, z: ux dy - uy dx)
    const auto cross = [&](uint32_t to, uint32_t u, uint32_t d) {
        const float ux = g.ldf(u), uy = g.ldf(u + 4u), uz = g.ldf(u + 8u);
        const float dx = g.ldf(d), dy = g.ldf(d + 4u), dz = g.ldf(d + 8u);
        const float x = sub_s(mul_s(uy, dz), mul_s(uz, dy));
        const float z = sub_s(mul_s(ux, dy), mul_s(uy, dx));
        const float y = sub_s(mul_s(uz, dx), mul_s(ux, dz));
        g.stf(to, x);
        g.stf(to + 8u, z);
        g.stf(to + 4u, y);
    };

    if (g.ld32(0x33E6CCu) != 0)
    {
        mv12(0x6F8CC0u, 0x6A1C70u, A2, T0);
        mv12(0x6F8CD0u, 0x6A1C80u, V1, A0);
        mv12(0x6F8CE0u, 0x6A1C90u, T2, A0);
        g.st32(0x33E6CCu, 0u);
        mv12(0x6F8CF0u, 0x6A1CA0u, T1, T2);
        setReg(ctx, V0, 0x6F8CC0u);
        setReg(ctx, V1, 0x6A0000u);
        setReg(ctx, A1, 0x6A1CA0u);
        setReg(ctx, A2, 0x6A0000u);
        setReg(ctx, T0, 0x6A1C90u);
    }
    else
        setReg(ctx, V0, 0u);
    setReg(ctx, A3, 0x340000u);
    if (frameObj == 0 || target == 0)
        return finish();
    args({frameObj});
    const uint32_t ltm = callAt(0x226528u); // RwFrameGetLTM
    args({target});
    const uint32_t targetLtm = callAt(0x226528u);
    const uint32_t m = sp + 0x80u;
    mv12(sp + 0x30u, 0x6A1C50u, A2, A3);
    setReg(ctx, T1, 0x6A1C50u);
    mv12(sp + 0x20u, targetLtm + 0x20u, T2, V0);
    mv12(sp + 0x00u, targetLtm, A1, A3);
    mv12(sp + 0x10u, targetLtm + 0x10u, T2, V0);
    args({m, sp, 0x6F8CC0u});
    callAt(0x24B670u); // MatrixMultiply24B670
    mv12(sp + 0xC0u, targetLtm + 0x30u, T0, T1);
    scaleVec();
    args({m, sp + 0xD0u, 1u});
    callAt(0x24BA90u); // MatrixScale24BA90
    const uint32_t block = frameObj + g.ld32(0x33E6C8u);
    const int32_t mode = static_cast<int32_t>(g.ld32(block));
    if (mode == 0)
        mv64(ltm, frameObj + 0x10u, {A0, A1, A2, A3});
    else if (mode == 1)
    {
        mv12(sp + 0xB0u, block + 4u, T0, T1);
        mv12(sp + 0x70u, sp + 0xB0u, V1, A0);
        mv12(sp + 0x50u, sp + 0x90u, A3, T0);
        direction();
        args({sp + 0x60u, sp + 0x60u});
        callAt(0x24EA20u); // Vec3Normalize
        cross(sp + 0x40u, sp + 0x50u, sp + 0x60u);
        const float rx = g.ldf(sp + 0x40u), ry = g.ldf(sp + 0x44u), rz = g.ldf(sp + 0x48u);
        const float dx = g.ldf(sp + 0x60u), dy = g.ldf(sp + 0x64u), dz = g.ldf(sp + 0x68u);
        const float ux = sub_s(mul_s(dy, rz), mul_s(dz, ry));
        const float uy = sub_s(mul_s(dz, rx), mul_s(dx, rz));
        const float uz = sub_s(mul_s(dx, ry), mul_s(dy, rx));
        g.stf(sp + 0x58u, uz);
        g.stf(sp + 0x54u, uy);
        g.stf(sp + 0x50u, ux);
        args({sp + 0x40u, sp + 0x40u});
        callAt(0x24EA20u);
        args({sp + 0x50u, sp + 0x50u});
        callAt(0x24EA20u);
        scaleVec();
        args({sp + 0x40u, sp + 0xD0u, 1u});
        callAt(0x24BA90u);
        mv64(frameObj + 0x10u, sp + 0x40u, {A0, A1, A2, A3});
        mv64(ltm, sp + 0x40u, {T0, T1, T2, V0});
    }
    else if (mode == 2)
    {
        mv12(sp + 0xB0u, block + 4u, V1, A1);
        mv12(sp + 0x70u, sp + 0xB0u, T0, T1);
        mv12(sp + 0x50u, 0x6A1C80u, A0, A1);
        setReg(ctx, A3, 0x6A1C80u);
        direction();
        g.st32(sp + 0x64u, 0u);
        args({sp + 0x60u, sp + 0x60u});
        callAt(0x24EA20u); // Vec3Normalize
        cross(sp + 0x40u, sp + 0x50u, sp + 0x60u);
        scaleVec();
        args({sp + 0x40u, sp + 0xD0u, 1u});
        callAt(0x24BA90u);
        mv64(frameObj + 0x10u, sp + 0x40u, {T0, T1, T2, V0});
        mv64(ltm, sp + 0x40u, {V1, A2, A3, T0});
    }
    else if (mode == 3)
    {
        mv12(sp + 0xB0u, block + 4u, T1, T2);
        mv64(frameObj + 0x10u, m, {A1, A2, A3, T0});
        mv64(ltm, m, {T1, T2, V0, V1});
    }
    if (mode >= 1 && mode <= 3)
    {
        args({frameObj + 0x10u, 0u});
        callAt(0x24B528u); // MatrixOptimize24B528
        args({ltm, 0u});
        callAt(0x24B528u);
    }
    args({frameObj, 0x1DE720u, m});
    callAt(0x2266F0u); // RwFrameForAllChildren
    return finish();
}
