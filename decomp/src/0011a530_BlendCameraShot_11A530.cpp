// 0x11A530 BlendCameraShot_11A530(cam, f12 = dt): moves a camera between two shots, from +0xA8 to +0xAC. While the
// delay +0xB0
// runs down (and +0xF0 is set) it eases its eye +0xF8 and target +0x104 (by +0xF4 a step) toward the first shot's
// matrix. Then the time +0xC4 runs to +0xC0 at the first shot's speed +0x60 (blended toward the second's): the FOV
// blends between their +0x64 (SetFov_111B18), the matrix rotation by slerp of the quaternions +0xC8 and +0xD8
// (angle +0xE8, 1 / sin +0xEC), and with +0xF0 the eye and target follow a Hermite curve between the shots' points
// (tangents +0x68 / +0x74 and +0x80 / +0x8C) and the matrix is rebuilt to look along them; without +0xF0 the eye
// moves from the first shot's point at the velocity +0xB4. The matrix is relinked (func_2264B8); at the end of the
// time the second shot starts (StartShot_11B380), and with no shot left the message +0x98 is queued
// (func_1FF098 on +0x38). v0 and f0 are left as the game leaves them.PS2RECOMP-QUIRK: the compares follow IEEE rules
// as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11A530, BlendCameraShot_11A530, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xE0);
    const uint32_t a = frame.at(0), b = frame.at(0x10), c = frame.at(0x20), d = frame.at(0x30);
    // eye +0xF8 and target +0x104 eased toward these, by +0xF4 (the target's gap kept at `gapAt`)
    auto ease = [&](float px, float py, float pz, float tx, float ty, float tz, uint32_t gapAt) {
        const float rate = g.ldf(cam + 0xF4);
        const float ex = g.ldf(cam + 0xF8), ey = g.ldf(cam + 0xFC), ez = g.ldf(cam + 0x100);
        g.stf(cam + 0xF8, FPU_ADD_S(ex, FPU_MUL_S(FPU_SUB_S(px, ex), rate)));
        g.stf(cam + 0xFC, FPU_ADD_S(ey, FPU_MUL_S(FPU_SUB_S(py, ey), rate)));
        g.stf(cam + 0x100, FPU_ADD_S(ez, FPU_MUL_S(FPU_SUB_S(pz, ez), rate)));
        const float ax = g.ldf(cam + 0x104), ay = g.ldf(cam + 0x108), az = g.ldf(cam + 0x10C);
        const float gx = FPU_SUB_S(tx, ax), gy = FPU_SUB_S(ty, ay), gz = FPU_SUB_S(tz, az);
        g.stf(gapAt, gx);
        g.stf(gapAt + 4, gy);
        g.stf(gapAt + 8, gz);
        g.stf(cam + 0x104, FPU_ADD_S(ax, FPU_MUL_S(gx, rate)));
        g.stf(cam + 0x10C, FPU_ADD_S(az, FPU_MUL_S(gz, rate)));
        g.stf(cam + 0x108, FPU_ADD_S(ay, FPU_MUL_S(gy, rate)));
    };
    auto copy3 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    // eye and target into the frame, then its matrix rebuilt to look along at (+0x30) with right (+0x10) and up (+0x20)
    auto look = [&]() {
        copy3(call(rdram, ctx, runtime, 0x13C330u, {cam}), cam + 0xF8);
        copy3(call(rdram, ctx, runtime, 0x13C3C0u, {cam}), cam + 0x104);
        const uint32_t m = g.ld32(cam + 0x40);
        const uint32_t right = m + 0x10, up = m + 0x20, at = m + 0x30;
        call(rdram, ctx, runtime, 0x24EA20u, {at, at});
        g.stf(right, FPU_SUB_S(FPU_MUL_S(g.ldf(up + 4), g.ldf(at + 8)), FPU_MUL_S(g.ldf(up + 8), g.ldf(at + 4))));
        {
            const float ux = g.ldf(up), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
            const float tx = g.ldf(at), ty = g.ldf(at + 4), tz = g.ldf(at + 8);
            g.stf(right + 4, FPU_SUB_S(FPU_MUL_S(uz, tx), FPU_MUL_S(ux, tz)));
            g.stf(right + 8, FPU_SUB_S(FPU_MUL_S(ux, ty), FPU_MUL_S(uy, tx)));
        }
        call(rdram, ctx, runtime, 0x24EA20u, {right, right});
        const float tx = g.ldf(at), ty = g.ldf(at + 4), tz = g.ldf(at + 8);
        const float ry = g.ldf(right + 4), rz = g.ldf(right + 8);
        g.stf(up, FPU_SUB_S(FPU_MUL_S(ty, rz), FPU_MUL_S(tz, ry)));
        const float rx = g.ldf(right);
        g.stf(up + 8, FPU_SUB_S(FPU_MUL_S(tx, ry), FPU_MUL_S(ty, rx)));
        g.stf(up + 4, FPU_SUB_S(FPU_MUL_S(tz, rx), FPU_MUL_S(tx, rz)));
    };

    const uint32_t from = g.ld32(cam + 0xA8);
    if (from == 0)
    {
        ret(ctx, frame.at(0x70));
        return;
    }
    // the delay first
    g.stf(frame.at(0x70), 0.0f);
    g.stf(frame.at(0x74), FPU_SUB_S(g.ldf(cam + 0xB0), dt));
    const uint32_t pick = setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(frame.at(0x74)))) ? frame.at(0x74) : frame.at(0x70);
    ctx->f[0] = g.ldf(pick);
    g.stf(cam + 0xB0, ctx->f[0]);
    if (!setCC(ctx, FPU_C_EQ_S(ctx->f[0], 0.0f)))
    {
        if (g.ld32(cam + 0xF0) == 0)
        {
            ret(ctx, 0);
            return;
        }
        // waiting: ease toward the first shot
        copy3(a, g.ld32(from + 0x40) + 0x40);
        copy3(b, g.ld32(from + 0x40) + 0x30);
        ease(g.ldf(a), g.ldf(a + 4), g.ldf(a + 8), g.ldf(b), g.ldf(b + 4), g.ldf(b + 8), c);
        look();
        call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(cam + 0x40)});
        retVoid(ctx);
        return;
    }

    // the time runs on at the shot's speed
    const uint32_t to = g.ld32(cam + 0xAC);
    {
        float speed = g.ldf(from + 0x60);
        const float time = g.ldf(cam + 0xC4);
        if (g.ld32(cam + 0xF0) != 0 && to != 0)
            speed = FPU_ADD_S(speed, FPU_MUL_S(FPU_DIV_S(time, g.ldf(cam + 0xC0)), FPU_SUB_S(g.ldf(to + 0x60), speed)));
        g.stf(cam + 0xC4, FPU_ADD_S(time, FPU_MUL_S(speed, dt)));
        if (setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0xC0), g.ldf(cam + 0xC4))))
            g.stf(cam + 0xC4, g.ldf(cam + 0xC0));
    }
    const float length = g.ldf(cam + 0xC0);
    if (!setCC(ctx, FPU_C_EQ_S(length, 0.0f)) && to != 0)
    {
        // the FOV, then the rotation by slerp
        const float t = FPU_DIV_S(g.ldf(cam + 0xC4), length);
        const float fov = g.ldf(g.ld32(cam + 0xA8) + 0x64);
        ctx->f[12] = FPU_ADD_S(fov, FPU_MUL_S(t, FPU_SUB_S(g.ldf(to + 0x64), fov)));
        call(rdram, ctx, runtime, 0x111B18u, {cam});
        const float angle = g.ldf(cam + 0xE8);
        if (!setCC(ctx, FPU_C_EQ_S(angle, 0.0f)))
        {
            ctx->f[12] = FPU_MUL_S(angle, t);
            call(rdram, ctx, runtime, 0x26C590u, {});
            const float sinA = ctx->f[0];
            ctx->f[12] = FPU_MUL_S(g.ldf(cam + 0xE8), FPU_SUB_S(1.0f, t));
            call(rdram, ctx, runtime, 0x26C590u, {});
            const float sinB = ctx->f[0];
            const float inv = g.ldf(cam + 0xEC);
            float q[4];
            for (uint32_t k = 0; k < 4; ++k)
            {
                const float p0 = FPU_MUL_S(g.ldf(cam + 0xC8 + 4 * k), sinB);
                const float p1 = FPU_MUL_S(g.ldf(cam + 0xD8 + 4 * k), sinA);
                g.stf(a + 4 * k, p0);
                g.stf(b + 4 * k, p1);
                q[k] = FPU_MUL_S(FPU_ADD_S(p0, p1), inv);
                g.stf(c + 4 * k, q[k]);
            }
            const float x = q[0], y = q[1], z = q[2], w = q[3];
            const float squares = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
            const float norm = FPU_ADD_S(FPU_MUL_S(w, w), squares);
            const float s = FPU_DIV_S(2.0f, norm);
            const float xs = FPU_MUL_S(x, s), ys = FPU_MUL_S(y, s), zs = FPU_MUL_S(z, s);
            const float wx = FPU_MUL_S(xs, w), wy = FPU_MUL_S(ys, w), wz = FPU_MUL_S(zs, w);
            const float xx = FPU_MUL_S(x, xs), yy = FPU_MUL_S(y, ys), zz = FPU_MUL_S(z, zs);
            const float yz = FPU_MUL_S(y, zs), xz = FPU_MUL_S(z, xs), xy = FPU_MUL_S(x, ys);
            const float slots[] = {xs, ys, zs, 0, wx, wy, wz, 0, xx, yy, zz, 0, yz, xz, xy};
            for (uint32_t k = 0; k < 15; ++k)
                if (k % 4 != 3)
                    g.stf(d + 4 * k, slots[k]);
            const uint32_t m = g.ld32(cam + 0x40);
            g.stf(m + 0x10, FPU_SUB_S(1.0f, FPU_ADD_S(yy, zz)));
            g.stf(m + 0x14, FPU_ADD_S(xy, wz));
            g.stf(m + 0x18, FPU_SUB_S(xz, wy));
            g.stf(m + 0x20, FPU_SUB_S(xy, wz));
            g.stf(m + 0x24, FPU_SUB_S(1.0f, FPU_ADD_S(zz, xx)));
            g.stf(m + 0x28, FPU_ADD_S(yz, wx));
            g.stf(m + 0x30, FPU_ADD_S(xz, wy));
            g.stf(m + 0x34, FPU_SUB_S(yz, wx));
            g.stf(m + 0x38, FPU_SUB_S(1.0f, FPU_ADD_S(xx, yy)));
            g.stf(m + 0x40, 0.0f);
            g.stf(m + 0x44, 0.0f);
            g.stf(m + 0x48, 0.0f);
            g.st32(m + 0x1C, 3);
        }
    }

    if (g.ld32(cam + 0xF0) != 0)
    {
        const uint32_t first = g.ld32(cam + 0xA8), second = g.ld32(cam + 0xAC);
        if (first != 0 && second != 0)
        {
            // the Hermite curve between the shots' points
            const float t = FPU_DIV_S(g.ldf(cam + 0xC4), g.ldf(cam + 0xC0));
            const float t2 = FPU_MUL_S(t, t), t3 = FPU_MUL_S(t2, t);
            const float three = FPU_MUL_S(t2, 3.0f);
            const float h1 = FPU_ADD_S(FPU_SUB_S(FPU_ADD_S(t3, t3), three), 1.0f);
            const float h2 = FPU_ADD_S(FPU_MUL_S(t3, -2.0f), three);
            const float h3 = FPU_ADD_S(FPU_SUB_S(t3, FPU_ADD_S(t2, t2)), t);
            const float h4 = FPU_SUB_S(t3, t2);
            g.stf(c + 4, h2);
            g.stf(c + 8, h3);
            g.stf(c, h1);
            g.stf(c + 0xC, h4);
            auto curve = [&](uint32_t out, uint32_t p1, uint32_t p2, uint32_t t2At, uint32_t t1At) {
                float v[3];
                for (uint32_t k = 0; k < 3; ++k)
                    g.stf(out + 4 * k, v[k] = FPU_MUL_S(g.ldf(p1 + 4 * k), h1));
                for (uint32_t k = 0; k < 3; ++k)
                    g.stf(out + 4 * k, v[k] = FPU_ADD_S(v[k], FPU_MUL_S(g.ldf(p2 + 4 * k), h2)));
                for (uint32_t k = 0; k < 3; ++k)
                    g.stf(out + 4 * k, v[k] = FPU_ADD_S(v[k], FPU_MUL_S(g.ldf(t2At + 4 * k), h4)));
                for (uint32_t k = 0; k < 3; ++k)
                    g.stf(out + 4 * k, v[k] = FPU_ADD_S(v[k], FPU_MUL_S(g.ldf(t1At + 4 * k), h3)));
            };
            curve(a, g.ld32(first + 0x40) + 0x40, g.ld32(second + 0x40) + 0x40, second + 0x68, first + 0x74);
            curve(b, g.ld32(first + 0x40) + 0x30, g.ld32(second + 0x40) + 0x30, second + 0x80, first + 0x8C);
            ease(g.ldf(a), g.ldf(a + 4), g.ldf(a + 8), g.ldf(b), g.ldf(b + 4), g.ldf(b + 8), d);
            look();
        }
    }
    else
    {
        // no curve: the first shot's point moved at the velocity +0xB4 for the time
        const float time = g.ldf(cam + 0xC4);
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(a + k, FPU_MUL_S(g.ldf(cam + 0xB4 + k), time));
        for (uint32_t k = 0; k < 12; k += 4)
        {
            const uint32_t point = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(cam + 0xA8)});
            g.stf(b + k, FPU_ADD_S(g.ldf(point + k), g.ldf(a + k)));
        }
        copy3(call(rdram, ctx, runtime, 0x13C330u, {cam}), b);
    }

    // relinked; at the end of the time the next shot starts
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(cam + 0x40)});
    ctx->f[0] = g.ldf(cam + 0xC0);
    if (!setCC(ctx, FPU_C_EQ_S(g.ldf(cam + 0xC4), ctx->f[0])))
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x11B380u, {cam, g.ld32(cam + 0xAC)});
    setReg(ctx, 2, g.ld32(cam + 0xA8));
    if (reg(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(a, g.ld32(cam + 0x98));
    g.st32(a + 4, 0);
    call(rdram, ctx, runtime, 0x1FF098u, {cam + 0x38, a, 0});
    retVoid(ctx);
}
