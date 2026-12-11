// 0x159B60 UpdateClothParticles(obj, dt f12): steps a hanging cloth / rope of particles. Nothing happens while
// obj+0x26C is set. Otherwise the wave phases at +0x2D0..+0x2D8 and the timer +0x2A4 move on by dt; with +0x39C set
// the frame at +0x220 is reset to identity at the anchor (+0x1D0) and the particles (+0x280 of them, 0x38 bytes
// each from +0x35C) re-placed (ModuleHook8 0x24EBA8: pinned ones from their rest spot +0xC through the frame, the
// others from themselves through +0x1A0, with their velocity cleared). Then the frame is aimed from the anchor at the
// target (+0x360, its +0x18), and eight wind vectors (+0x2DC, 16 bytes apart) are put through it (ModuleHook10
// 0x24EC28) from sines and cosines of the phases, stepping by an eighth of the +0x370..+0x37C deltas. The anchor's
// movement since +0x190, damped by +0x2C8 / clamped at +0x2CC, becomes the drift; moving more than 2 resets the frame
// and particles as above and stops there. Else the animation (+0x27C) is advanced, the springs (+0x298 pairs of
// particle pointers from +0x364) pull each pair back to rest length +0x2A8 * +0x2C0 (+0x2B4 on the position, +0x2B0
// on the velocities), and with the geometry +0x274 locked every particle is either placed by its pin or integrated
// (position += velocity + drift + its force (+0x34), velocity *= 1 - +0x2BC, then += gravity +0x2B8 on y), its world
// spot (plus +0x210) written to the vertex array +0x278, and the mesh rebuilt (0x256670).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x159B60, UpdateClothParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xF0);
    const uint32_t sp = frame.at(0);
    const int saves[7][2] = {{16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {20, 0x50}, {21, 0x40}, {31, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    for (int k = 20; k <= 28; ++k)
        g.stf(frame.at(0xA0u + static_cast<uint32_t>(k - 20) * 8u), ctx->f[k]);
    const auto finish = [&](uint64_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        for (int k = 20; k <= 28; ++k)
            ctx->f[k] = g.ldf(frame.at(0xA0u + static_cast<uint32_t>(k - 20) * 8u));
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    if (g.ld32(obj + 0x26Cu) != 0)
        return finish(sext(g.ld32(obj + 0x26Cu)));

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
    };
    reload();
    constexpr uint32_t kHook8 = 0x24EBA8u, kHook10 = 0x24EC28u, kNormalize = 0x24EA20u, kLength = 0x24EAA0u;
    const uint32_t mat = obj + 0x220u; // the frame: right +0x220, forward +0x230, up +0x240, position +0x250
    const auto ldf = [&](uint32_t off) { return g.ldf(obj + off); };
    const auto stf = [&](uint32_t off, float v) { g.stf(obj + off, v); };
    const auto count = [&]() { return static_cast<int32_t>(g.ld32(obj + 0x280u)); };
    const auto copyAnchor = [&]() {
        const uint64_t xy = g.ldu64(obj + 0x1D0u);
        const uint32_t z = g.ld32(obj + 0x1D8u);
        g.stu64(obj + 0x250u, xy);
        g.st32(obj + 0x258u, z);
    };
    // the frame back to identity at the anchor, and every particle re-placed; leaves v0 as the game does
    const auto resetParticles = [&]() {
        ctx->f[0] = 1.0f;
        stf(0x248u, 1.0f);
        stf(0x234u, 1.0f);
        stf(0x220u, 1.0f);
        for (uint32_t off : {0x230u, 0x228u, 0x224u, 0x244u, 0x240u, 0x238u, 0x258u, 0x254u, 0x250u})
            g.st32(obj + off, 0u);
        g.st32(obj + 0x22Cu, g.ld32(obj + 0x22Cu) | 0x20003u);
        copyAnchor();
        uint32_t p = g.ld32(obj + 0x35Cu);
        int32_t n = count();
        if (n <= 0)
            return sext(static_cast<uint32_t>(n));
        for (int32_t i = 0;; p += 0x38u)
        {
            a0 = sext(p + 0x18u);
            if (g.ld32(p + 0x30u) != 0) // pinned: from its rest spot through the frame
            {
                a1 = sext(p + 0xCu);
                a2 = sext(mat);
            }
            else
            {
                g.st32(p + 0x24u, 0u);
                g.st32(p + 0x28u, 0u);
                g.st32(p + 0x2Cu, 0u);
                a1 = sext(p);
                a2 = sext(obj + 0x1A0u);
            }
            callAt(kHook8);
            ++i;
            if (!(i < count()))
                return uint64_t{0};
        }
    };

    // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / div.s / neg.s / c.lt.s with host float rules
    const float stepX = mul_s(dt, ldf(0x380u)), stepY = mul_s(dt, ldf(0x384u)), stepZ = mul_s(dt, ldf(0x388u));
    const float timer = add_s(ldf(0x2A4u), dt);
    const float phaseX = add_s(ldf(0x2D0u), stepX), phaseY = add_s(ldf(0x2D4u), stepY);
    const float phaseZ = add_s(ldf(0x2D8u), stepZ);
    float animTime = mul_s(dt, ldf(0x38Cu));
    const bool reset = g.ld32(obj + 0x39Cu) != 0;
    stf(0x2A4u, timer);
    stf(0x2D0u, phaseX);
    stf(0x2D4u, phaseY);
    stf(0x2D8u, phaseZ);
    if (reset)
        resetParticles();

    // aim the frame from the anchor at the target
    const float restLength = mul_s(ldf(0x2A8u), ldf(0x2C0u));
    copyAnchor();
    const uint32_t target = g.ld32(obj + 0x360u);
    {
        const float px = ldf(0x250u), py = ldf(0x254u), pz = ldf(0x258u);
        stf(0x230u, sub_s(g.ldf(target + 0x18u), px));
        stf(0x234u, sub_s(g.ldf(target + 0x1Cu), py));
        stf(0x238u, sub_s(g.ldf(target + 0x20u), pz));
    }
    a0 = sext(obj + 0x230u);
    a1 = a0;
    callAt(kNormalize);
    {
        const float fy = ldf(0x234u), uz = ldf(0x248u), fz = ldf(0x238u), uy = ldf(0x244u), ux = ldf(0x240u);
        const float fx = ldf(0x230u);
        const float rx = sub_s(mul_s(fy, uz), mul_s(fz, uy));
        const float rz = sub_s(mul_s(fx, uy), mul_s(fy, ux));
        const float ry = sub_s(mul_s(fz, ux), mul_s(fx, uz));
        stf(0x220u, rx);
        stf(0x228u, rz);
        stf(0x224u, ry);
        stf(0x248u, sub_s(mul_s(rx, fy), mul_s(ry, fx)));
        stf(0x244u, sub_s(mul_s(rz, fx), mul_s(rx, fz)));
        stf(0x240u, sub_s(mul_s(ry, fz), mul_s(rz, fy)));
    }
    a0 = sext(mat);
    a1 = a0;
    callAt(kNormalize);
    a0 = sext(obj + 0x240u);
    a1 = a0;
    callAt(kNormalize);

    // eight wind vectors from the phases, through the frame
    float wx = ldf(0x2D0u), wy = ldf(0x2D4u), wz = ldf(0x2D8u), strength = ldf(0x36Cu);
    uint32_t wind = obj + 0x2DCu;
    for (int k = 7; k >= 0; --k)
    {
        const auto trig = [&](uint32_t fn, float x) {
            ctx->f[12] = x;
            callAt(fn);
            return ctx->f[0];
        };
        float s = trig(0x26C590u, wx);
        s = mul_s(add_s(s, trig(0x26C590u, wy)), strength);
        g.stf(sp, s);
        g.stf(sp + 4u, mul_s(trig(0x26C590u, wz), strength));
        float c = trig(0x26C3A0u, wx);
        c = mul_s(add_s(c, trig(0x26C3A0u, wy)), strength);
        g.stf(sp + 8u, c);
        a0 = sext(wind);
        a1 = sext(sp);
        a2 = sext(mat);
        wind += 0x10u;
        callAt(kHook10);
        const float dStrength = sub_s(ldf(0x370u), ldf(0x36Cu));
        wx = add_s(wx, mul_s(ldf(0x374u), 0.125f));
        wy = add_s(wy, mul_s(ldf(0x378u), 0.125f));
        wz = add_s(wz, mul_s(ldf(0x37Cu), 0.125f));
        strength = add_s(strength, mul_s(dStrength, 0.125f));
    }

    // the anchor's movement since last time becomes the drift at sp
    g.stf(sp, sub_s(ldf(0x1D0u), ldf(0x190u)));
    g.stf(sp + 4u, sub_s(ldf(0x1D4u), ldf(0x194u)));
    g.stf(sp + 8u, sub_s(ldf(0x1D8u), ldf(0x198u)));
    a0 = sext(sp);
    callAt(kLength);
    const float moved = ctx->f[0];
    ctx->f[0] = 0.0f;
    if (lt_s(0.0f, moved))
    {
        float keep = mul_s(moved, ldf(0x2C8u));
        if (lt_s(ldf(0x2CCu), keep))
            keep = ldf(0x2CCu);
        keep = div_s(keep, moved);
        const float factor = sub_s(1.0f, keep);
        const float dx = g.ldf(sp), dy = g.ldf(sp + 4u), dz = g.ldf(sp + 8u);
        g.stf(sp + 8u, mul_s(dz, factor));
        g.stf(sp, mul_s(dx, factor));
        g.stf(sp + 4u, mul_s(dy, factor));
        ctx->f[0] = factor;
    }
    ctx->f[0] = 2.0f;
    if (lt_s(2.0f, moved)) // jumped: start over
        return finish(resetParticles());

    animTime = add_s(animTime, mul_s(mul_s(dt, moved), ldf(0x390u)));
    if (g.ld32(obj + 0x27Cu) != 0)
    {
        a0 = sext(g.ld32(obj + 0x27Cu));
        ctx->f[12] = animTime;
        callAt(0x1DE3E0u); // ForEachSetTime_1DE3E0
        a0 = sext(g.ld32(obj + 0x27Cu));
        callAt(0x1DE450u); // ForEach_1DE450
    }

    // springs: pull each pair back to the rest length
    const uint32_t diff = sp + 0x10u;
    uint32_t pair = g.ld32(obj + 0x364u);
    for (int32_t n = static_cast<int32_t>(g.ld32(obj + 0x298u)); n > 0; --n, pair += 8u)
    {
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(diff + c * 4u, sub_s(g.ldf(g.ld32(pair) + 0x18u + c * 4u), g.ldf(g.ld32(pair + 4u) + 0x18u + c * 4u)));
        a0 = sext(diff);
        callAt(kLength);
        const float stretch = sub_s(ctx->f[0], restLength);
        const float velPull = mul_s(stretch, ldf(0x2B0u));
        const float posPull = mul_s(stretch, ldf(0x2B4u));
        ctx->f[0] = posPull;
        for (uint32_t c = 0; c < 3; ++c) // the second one's position
        {
            const uint32_t b = g.ld32(pair + 4u);
            const float d = mul_s(g.ldf(diff + c * 4u), posPull);
            g.stf(b + 0x18u + c * 4u, add_s(g.ldf(b + 0x18u + c * 4u), d));
        }
        const float back = neg_s(velPull);
        for (uint32_t c = 0; c < 3; ++c) // the first one's velocity
        {
            const uint32_t a = g.ld32(pair);
            const float d = mul_s(g.ldf(diff + c * 4u), back);
            g.stf(a + 0x24u + c * 4u, add_s(g.ldf(a + 0x24u + c * 4u), d));
        }
        for (uint32_t c = 0; c < 3; ++c) // the second one's velocity
        {
            const uint32_t b = g.ld32(pair + 4u);
            const float d = mul_s(g.ldf(diff + c * 4u), velPull);
            g.stf(b + 0x24u + c * 4u, add_s(g.ldf(b + 0x24u + c * 4u), d));
        }
    }

    a0 = sext(g.ld32(obj + 0x274u));
    a1 = 2;
    callAt(0x256620u); // RpGeometryLock
    const float damping = sub_s(1.0f, ldf(0x2BCu));
    uint32_t vertex = g.ld32(obj + 0x278u);
    uint32_t p = g.ld32(obj + 0x35Cu);
    if (count() > 0)
    {
        const uint32_t next = sp + 0x10u, old = sp + 0x20u;
        for (int32_t i = 0;;)
        {
            a0 = sext(p + 0x18u);
            float z;
            if (g.ld32(p + 0x30u) != 0) // pinned
            {
                a1 = sext(p + 0xCu);
                a2 = sext(mat);
                callAt(kHook8);
                g.stf(vertex, add_s(g.ldf(p + 0x18u), ldf(0x210u)));
                g.stf(vertex + 4u, add_s(g.ldf(p + 0x1Cu), ldf(0x214u)));
                z = g.ldf(p + 0x20u);
            }
            else
            {
                g.stu64(old, g.ldu64(p + 0x18u));
                g.st32(old + 8u, g.ld32(p + 0x20u));
                float x = add_s(g.ldf(p + 0x18u), g.ldf(p + 0x24u));
                g.stf(next, x);
                float y = add_s(g.ldf(p + 0x1Cu), g.ldf(p + 0x28u));
                g.stf(next + 4u, y);
                z = add_s(g.ldf(p + 0x20u), g.ldf(p + 0x2Cu));
                x = add_s(x, g.ldf(sp));
                y = add_s(y, g.ldf(sp + 4u));
                z = add_s(z, g.ldf(sp + 8u));
                g.stf(next, x);
                g.stf(next + 4u, y);
                g.stf(next + 8u, z);
                x = add_s(x, g.ldf(g.ld32(p + 0x34u)));
                g.stf(next, x);
                y = add_s(y, g.ldf(g.ld32(p + 0x34u) + 4u));
                g.stf(next + 4u, y);
                z = add_s(z, g.ldf(g.ld32(p + 0x34u) + 8u));
                g.stf(next + 8u, z);
                const float vx = mul_s(g.ldf(p + 0x24u), damping), vy = mul_s(g.ldf(p + 0x28u), damping);
                const float vz = mul_s(g.ldf(p + 0x2Cu), damping);
                g.stf(p + 0x24u, vx);
                g.stf(p + 0x28u, vy);
                g.stf(p + 0x2Cu, vz);
                g.stf(p + 0x28u, add_s(vy, ldf(0x2B8u))); // gravity
                g.stu64(p + 0x18u, g.ldu64(next));
                g.st32(p + 0x20u, g.ld32(next + 8u));
                g.stf(vertex, add_s(g.ldf(next), ldf(0x210u)));
                g.stf(vertex + 4u, add_s(g.ldf(next + 4u), ldf(0x214u)));
                z = g.ldf(next + 8u);
            }
            g.stf(vertex + 8u, add_s(z, ldf(0x218u)));
            ++i;
            vertex += 0xCu;
            p += 0x38u;
            if (!(i < count()))
                break;
        }
    }
    a0 = sext(g.ld32(obj + 0x274u));
    callAt(0x256670u); // BuildGeometryMesh
    finish(reg64(ctx, 2));
}
