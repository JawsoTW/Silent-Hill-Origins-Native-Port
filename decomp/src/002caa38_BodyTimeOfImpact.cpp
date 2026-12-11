// 0x2CAA38 BodyTimeOfImpact(world, pair, timeA, timeB): finds when the two bodies of a contact pair first touch
// within the step (conservative advancement). pair +0 / +4 are the two bodies: body +0 its system, u16 +4 its
// index there (system +0x10 records of 0xC bytes, +4 the rigid body), +8 the object (+0x4C its skin, +0x5C its
// class: +0x24 the radius function, +0x40 flags), +0x10 its transform. A rigid body has +0 the solver (+0x10 the
// arrays: +0 matrices of 0x40 bytes, +8 velocities of 0x20 (linear, angular), +0x10 orientations), +4 its index
// and +8 its centre of mass. A body without a time (timeA / timeB 0) is fixed: its bounding sphere is from
// 0x2A9E80 and it does not move. The spheres (0x2B1820) give the gap; with no time to close it the answer is
// 0. Then up to 5 rounds: each moving body is stepped to the time (0x2BE220), its matrix built from its
// orientation (centre of mass 0x24BCD0, 0x24BE90 unless the class flag 2) and put back; 0x2C6388 finds the
// closest features (world +0x37C) and 0x2CCF40 their contact points, whose approach speeds give the next safe
// step (at most the radius bound). Returns 1 with the time stored (only where earlier than what is there), or 0
// when the bodies don't meet within the step.
// 0x3C0-byte frame: the stack arguments +0 / +8, 0x2B4830's input +0x10 / +0x20, the relative velocity +0x30,
// the point velocity difference +0x40, the spheres +0x50 / +0x60, the contact points +0x70, the two bodies' saved
// orientation / position / -centre / matrix parts (+0x170..+0x1D8, +0x1E0..+0x248), the point velocities +0x250 /
// +0x260 and offsets +0x270 / +0x280, the 0x2CCF40 outputs +0x290..+0x298, the arguments +0x29C..+0x2A4, +0x2A8
// the skin difference, +0x2AC the angular bound, +0x2B0 the relative speed, +0x2B4 the index then the round,
// +0x2B8 world + 0x37C, +0x2BC the points; ra +0x2C0, fp / s7..s0 +0x2D0..+0x350, f20..f31 +0x360..+0x3B8.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"

namespace
{
void copy12(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from)
{
    const uint64_t xy = g.ld64(from);
    const uint32_t z = g.ld32(from + 8u);
    g.st64(to, xy);
    g.st32(to + 8u, z);
}
void copy16(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from)
{
    const uint64_t lo = g.ld64(from), hi = g.ld64(from + 8u);
    g.st64(to, lo);
    g.st64(to + 8u, hi);
}
}

PS2X_DECOMP(0x2CAA38, BodyTimeOfImpact, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0), pair = arg(ctx, 1);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x3C0);
    const uint32_t sp = f.at(0);
    g.st32(sp + 0x29Cu, world);
    const int savedRegs[9] = {30, 16, 17, 18, 19, 20, 21, 22, 23};
    const uint32_t savedAt[9] = {0x2D0u, 0x350u, 0x340u, 0x330u, 0x320u, 0x310u, 0x300u, 0x2F0u, 0x2E0u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x2C0u, reg64(ctx, 31));
    for (int i = 20; i <= 31; ++i)
        g.stf(sp + 0x360u + (i - 20) * 8u, ctx->f[i]);
    const uint64_t pairReg = reg64(ctx, 5);
    g.st32(sp + 0x2B8u, world + 0x37Cu);
    g.st32(sp + 0x2A0u, arg(ctx, 2));
    g.st32(sp + 0x2A4u, arg(ctx, 3));
    const auto restore = [&]() {
        for (int i = 0; i < 9; ++i)
        {
            const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
            std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
        }
        setReg64(ctx, 31, g.ld64(sp + 0x2C0u));
        for (int i = 20; i <= 31; ++i)
            ctx->f[i] = g.ldf(sp + 0x360u + (i - 20) * 8u);
        retVoid(ctx); // v0 set
    };
    const auto len2 = [&](uint32_t v) {
        return add_s(add_s(mul_s(g.ldf(v), g.ldf(v)), mul_s(g.ldf(v + 4u), g.ldf(v + 4u))), mul_s(g.ldf(v + 8u), g.ldf(v + 8u)));
    };
    const auto radiusFn = [&](uint32_t obj) { return g.ld32(g.ld32(obj + 0x5Cu) + 0x24u); };

    // The radius bound: both objects' radii plus twice their skins, times world +0x28.
    setReg(ctx, 4, g.ld32(g.ld32(pair) + 8u));
    call(rdram, ctx, runtime, radiusFn(reg(ctx, 4)));
    {
        const uint32_t objA = g.ld32(g.ld32(pair) + 8u), objB = g.ld32(g.ld32(pair + 4u) + 8u);
        setReg(ctx, 5, objA);
        setReg(ctx, 4, objB);
    }
    float bound = add_s(ctx->f[0], add_s(g.ldf(reg(ctx, 5) + 0x4Cu), g.ldf(reg(ctx, 5) + 0x4Cu)));
    call(rdram, ctx, runtime, radiusFn(reg(ctx, 4)));
    const float skinB2 = add_s(g.ldf(g.ld32(g.ld32(pair + 4u) + 8u) + 0x4Cu), g.ldf(g.ld32(g.ld32(pair + 4u) + 8u) + 0x4Cu));
    const float minStep = mul_s(g.ldf(world + 0x24u), g.ldf(world));
    bound = mul_s(add_s(bound, add_s(ctx->f[0], skinB2)), g.ldf(world + 0x28u));

    // Each body's rigid body and velocity record (none when fixed), its speed and its bounding sphere.
    uint32_t rbA = 0, velA = 0, rbB = 0, velB = 0;
    float speedA = 0.0f, speedB = 0.0f, limit = 0.0f;
    const auto movingBody = [&](uint32_t body, uint32_t sphereAt, uint32_t &rb, uint32_t &vel, float &speed) {
        g.st32(sp + 0x2B4u, g.ld16(body + 4u));
        const uint32_t system = g.ld32(body);
        rb = g.ld32(g.ld32(system + 0x10u) + g.ld32(sp + 0x2B4u) * 0xCu + 4u);
        vel = g.ld32(g.ld32(g.ld32(rb) + 0x10u) + 8u) + g.ld32(rb + 4u) * 0x20u;
        speed = sqrt_s(len2(vel + 0x10u));
        setReg(ctx, 4, system);
        setReg(ctx, 5, g.ld32(sp + 0x2B4u));
        setReg(ctx, 6, sp + sphereAt);
        call(rdram, ctx, runtime, 0x2B1820u);
    };
    const auto fixedBody = [&](uint32_t body, uint32_t sphereAt) {
        setReg(ctx, 6, sp + sphereAt);
        setReg(ctx, 5, g.ld32(body + 0x10u));
        setReg(ctx, 4, g.ld32(body + 8u));
        call(rdram, ctx, runtime, 0x2A9E80u);
    };
    if (g.ld32(sp + 0x2A0u) != 0)
        movingBody(g.ld32(pair), 0x50u, rbA, velA, speedA);
    else
    {
        fixedBody(g.ld32(pair), 0x50u);
        limit = g.ldf(g.ld32(sp + 0x2A4u));
    }
    if (g.ld32(sp + 0x2A4u) != 0)
    {
        movingBody(g.ld32(pair + 4u), 0x60u, rbB, velB, speedB);
        const uint32_t timeA = g.ld32(sp + 0x2A0u), timeB = g.ld32(sp + 0x2A4u);
        if (timeA == 0)
        {
            g.stf(sp + 0x30u, neg_s(g.ldf(velB)));
            g.stf(sp + 0x34u, neg_s(g.ldf(velB + 4u)));
            g.stf(sp + 0x38u, neg_s(g.ldf(velB + 8u)));
        }
        else
        {
            limit = min_s(g.ldf(timeA), g.ldf(timeB));
            g.stf(sp + 0x30u, sub_s(g.ldf(velA), g.ldf(velB)));
            g.stf(sp + 0x34u, sub_s(g.ldf(velA + 4u), g.ldf(velB + 4u)));
            g.stf(sp + 0x38u, sub_s(g.ldf(velA + 8u), g.ldf(velB + 8u)));
        }
    }
    else
    {
        fixedBody(g.ld32(pair + 4u), 0x60u);
        limit = g.ldf(g.ld32(sp + 0x2A0u));
        copy12(g, sp + 0x30u, velA);
    }

    // The gap between the spheres and when the relative velocity closes it.
    g.stf(sp + 0x20u, sub_s(g.ldf(sp + 0x50u), g.ldf(sp + 0x60u)));
    g.stf(sp + 0x24u, sub_s(g.ldf(sp + 0x54u), g.ldf(sp + 0x64u)));
    g.stf(sp + 0x28u, sub_s(g.ldf(sp + 0x58u), g.ldf(sp + 0x68u)));
    float reach = add_s(g.ldf(sp + 0x5Cu), g.ldf(sp + 0x6Cu));
    setReg(ctx, 4, sp + 0x10u);
    setReg(ctx, 5, sp + 0x20u);
    call(rdram, ctx, runtime, 0x2B4830u);
    const float dist = ctx->f[0];
    const float vx = g.ldf(sp + 0x30u), vy = g.ldf(sp + 0x34u), vz = g.ldf(sp + 0x38u);
    const float vv = add_s(add_s(mul_s(vx, vx), mul_s(vy, vy)), mul_s(vz, vz));
    ctx->f[15] = vv;
    g.stf(sp + 0x2B0u, sqrt_s(vv));
    reach = add_s(reach, add_s(bound, bound));
    float time = 0.0f;
    const auto fail = [&](float f0) {
        ctx->f[0] = f0;
        setReg(ctx, 2, 0);
        restore();
    };
    if (lt_s(reach, dist))
    {
        const float dx = g.ldf(sp + 0x20u), dy = g.ldf(sp + 0x24u), dz = g.ldf(sp + 0x28u);
        const float near = sub_s(dist, reach), far = add_s(dist, reach);
        const float dzv = mul_s(dz, vz);
        const float dv = add_s(add_s(mul_s(dx, vx), mul_s(dy, vy)), dzv);
        const float gg = mul_s(far, near);
        if (lt_s(g.ldf(gp - 0x7DDCu), dv))
            return fail(dzv);
        const float c = mul_s(vv, gg), dv2 = mul_s(dv, dv);
        if (lt_s(dv2, c))
            return fail(c);
        time = div_s(sub_s(neg_s(dv), sqrt_s(sub_s(dv2, c))), vv);
    }
    if (lt_s(time, minStep))
        time = minStep;
    ctx->f[15] = add_s(speedA, speedB);
    float maxStep;
    {
        const float tiny = fbits(0x00800000u);
        float f0 = tiny;
        if (lt_s(tiny, ctx->f[15]))
        {
            f0 = g.ldf(gp - 0x7DD8u);
            maxStep = div_s(f0, ctx->f[15]);
        }
        else
            maxStep = g.ldf(0x6B3B58u);
        if (le_s(limit, time))
            return fail(f0);
    }

    // Conservative advancement, up to 5 rounds.
    g.st32(sp + 0x2B4u, 0);
    g.st32(sp + 0x2BCu, sp + 0x70u);
    float skinSum;
    {
        const float angular = add_s(mul_s(g.ldf(sp + 0x5Cu), speedA), mul_s(g.ldf(sp + 0x6Cu), speedB));
        const uint32_t objB = g.ld32(g.ld32(pair + 4u) + 8u), objA = g.ld32(g.ld32(pair) + 8u);
        const float skinA = g.ldf(objA + 0x4Cu);
        g.stf(sp + 0x2ACu, angular);
        g.stf(sp + 0x2A8u, sub_s(g.ldf(objB + 0x4Cu), skinA));
        skinSum = add_s(g.ldf(objB + 0x4Cu), skinA);
    }
    // Steps a moving body to the time and sets its matrix from its orientation, then puts the orientation and
    // position back. at: the frame block for its saved state (orientation +0, position +0x10, -centre +0x20,
    // matrix parts +0x30..+0x68); sphereAt: where its stepped position goes.
    const auto stepBody = [&](uint32_t rb, uint32_t body, uint32_t at, uint32_t sphereAt) {
        const uint32_t solver = g.ld32(g.ld32(rb) + 0x10u), index = g.ld32(rb + 4u);
        setReg(ctx, 6, index << 4);
        const uint32_t quat = g.ld32(solver + 0x10u) + (index << 4);
        const uint32_t out = g.ld32(body + 0x10u);
        const uint32_t mat = g.ld32(solver) + (index << 6);
        copy16(g, sp + at, quat);
        copy12(g, sp + at + 0x10u, mat + 0x30u);
        ctx->f[12] = time;
        if (lt_s(0.0f, time))
        {
            setReg(ctx, 5, g.ld32(rb + 4u));
            setReg(ctx, 4, g.ld32(g.ld32(rb) + 0x10u));
            call(rdram, ctx, runtime, 0x2BE220u);
        }
        copy12(g, sp + sphereAt, mat + 0x30u);
        const float w = g.ldf(quat + 0xCu), x = g.ldf(quat), y = g.ldf(quat + 4u), z = g.ldf(quat + 8u);
        const float s = div_s(2.0f, add_s(mul_s(w, w), add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z))));
        const float x2 = mul_s(x, s), y2 = mul_s(g.ldf(quat + 4u), s), z2 = mul_s(g.ldf(quat + 8u), s);
        const uint32_t m = sp + at + 0x30u; // x2 y2 z2 _, wx wy wz _, xx yy zz _, yz xz xy
        g.stf(m, x2);
        g.stf(m + 4u, y2);
        g.stf(m + 8u, z2);
        g.stf(m + 0x10u, mul_s(x2, g.ldf(quat + 0xCu)));
        g.stf(m + 0x14u, mul_s(y2, g.ldf(quat + 0xCu)));
        g.stf(m + 0x18u, mul_s(z2, g.ldf(quat + 0xCu)));
        g.stf(m + 0x20u, mul_s(g.ldf(quat), x2));
        const float yy = mul_s(g.ldf(quat + 4u), y2);
        g.stf(m + 0x24u, yy);
        const float zz = mul_s(g.ldf(quat + 8u), z2);
        g.stf(m + 0x28u, zz);
        const float one = 1.0f;
        const float m00 = sub_s(one, add_s(yy, zz));
        g.stf(m + 0x30u, mul_s(g.ldf(quat + 4u), z2));
        g.stf(m + 0x34u, mul_s(g.ldf(quat + 8u), x2));
        g.stf(m + 0x38u, mul_s(g.ldf(quat), y2));
        const auto M = [&](uint32_t o) { return g.ldf(m + o); };
        g.stf(out, m00);
        g.stf(out + 4u, add_s(M(0x38u), M(0x18u)));
        g.stf(out + 8u, sub_s(M(0x34u), M(0x14u)));
        g.stf(out + 0x10u, sub_s(M(0x38u), M(0x18u)));
        g.stf(out + 0x14u, sub_s(one, add_s(M(0x28u), M(0x20u))));
        g.stf(out + 0x18u, add_s(M(0x30u), M(0x10u)));
        g.stf(out + 0x20u, add_s(M(0x34u), M(0x14u)));
        g.stf(out + 0x24u, sub_s(M(0x30u), M(0x10u)));
        ctx->f[0] = sub_s(one, add_s(M(0x20u), M(0x24u)));
        g.stf(out + 0x28u, ctx->f[0]);
        g.st32(out + 0x30u, 0);
        g.st32(out + 0x34u, 0);
        g.st32(out + 0x38u, 0);
        g.st32(out + 0xCu, 3);
        copy12(g, out + 0x30u, mat + 0x30u);
        const uint32_t centre = sp + at + 0x20u;
        g.stf(centre, neg_s(g.ldf(rb + 8u)));
        g.stf(centre + 4u, neg_s(g.ldf(rb + 0xCu)));
        ctx->f[0] = neg_s(g.ldf(rb + 0x10u));
        g.stf(centre + 8u, ctx->f[0]);
        setReg(ctx, 4, out);
        setReg(ctx, 5, centre);
        setReg(ctx, 6, 1);
        call(rdram, ctx, runtime, 0x24BCD0u);
        const uint32_t obj = g.ld32(body + 8u);
        setReg(ctx, 5, obj);
        setReg(ctx, 4, out);
        if ((g.ld32(g.ld32(obj + 0x5Cu) + 0x40u) & 2u) == 0)
        {
            setReg(ctx, 6, 1);
            call(rdram, ctx, runtime, 0x24BE90u);
        }
        copy16(g, quat, sp + at);
        copy12(g, mat + 0x30u, sp + at + 0x10u);
    };

    bool hit = false;
    for (;;)
    {
        if (rbA != 0)
            stepBody(rbA, g.ld32(pair), 0x170u, 0x50u);
        if (rbB != 0)
            stepBody(rbB, g.ld32(pair + 4u), 0x1E0u, 0x60u);
        const uint32_t closest = g.ld32(sp + 0x2B8u);
        g.st32(closest + 0x30u, 0);
        g.st32(closest + 0x3Cu, 0);
        ctx->f[12] = mul_s(sub_s(limit, time), add_s(g.ldf(sp + 0x2ACu), g.ldf(sp + 0x2B0u)));
        setReg(ctx, 4, g.ld32(sp + 0x2B8u));
        setReg(ctx, 5, g.ld32(sp + 0x29Cu));
        setReg64(ctx, 6, pairReg);
        call(rdram, ctx, runtime, 0x2C6388u);
        if (reg(ctx, 2) == 0)
        {
            setReg(ctx, 2, 0);
            break;
        }
        // The contact points of the closest features (feature record c: +0 / +0x80 the two planes, +0x100 the
        // normal).
        const uint32_t c = g.ld32(g.ld32(sp + 0x2B8u) + 0x2Cu);
        setReg(ctx, 9, sp + 0x290u);
        setReg(ctx, 10, sp + 0x294u);
        setReg(ctx, 11, sp + 0x298u);
        ctx->f[12] = g.ldf(sp + 0x2A8u);
        setReg(ctx, 8, c + 0x100u);
        setReg(ctx, 5, g.ld16(c + 0x54u));
        setReg(ctx, 7, g.ld16(c + 0xD4u));
        g.st32(sp, c);
        g.st32(sp + 8u, g.ld32(sp + 0x2BCu));
        g.stf(sp + 0x290u, add_s(g.ldf(c + 0x110u), skinSum));
        setReg(ctx, 6, g.ld32(c + 0xD0u));
        setReg(ctx, 4, g.ld32(c + 0x50u));
        ctx->f[13] = g.ldf(c + 0x10Cu);
        call(rdram, ctx, runtime, 0x2CCF40u);
        const uint32_t points = reg(ctx, 2);
        float step = limit;
        const float floor = sub_s(g.ldf(sp + 0x290u), skinSum);
        if (points != 0)
        {
            const float ax = g.ldf(sp + 0x50u), ay = g.ldf(sp + 0x54u), az = g.ldf(sp + 0x58u);
            const float bx = g.ldf(sp + 0x60u), by = g.ldf(sp + 0x64u), bz = g.ldf(sp + 0x68u);
            // the velocity at the point p of a body at (ox, oy, oz) with velocity record v (0 when fixed)
            const auto pointVelocity = [&](uint32_t v, uint32_t p, float ox, float oy, float oz, uint32_t velAt, uint32_t offAt) {
                if (v == 0)
                {
                    g.st32(sp + velAt + 8u, 0);
                    g.st32(sp + velAt + 4u, 0);
                    g.st32(sp + velAt, 0);
                    return;
                }
                const float rx = sub_s(g.ldf(p), ox);
                g.stf(sp + offAt, rx);
                const float ry = sub_s(g.ldf(p + 4u), oy);
                g.stf(sp + offAt + 4u, ry);
                const float rz = sub_s(g.ldf(p + 8u), oz);
                g.stf(sp + offAt + 8u, rz);
                const float cx = sub_s(mul_s(g.ldf(v + 0x14u), rz), mul_s(g.ldf(v + 0x18u), ry));
                g.stf(sp + velAt, cx);
                const float cy = sub_s(mul_s(g.ldf(v + 0x18u), rx), mul_s(g.ldf(v + 0x10u), rz));
                g.stf(sp + velAt + 4u, cy);
                const float cz = sub_s(mul_s(g.ldf(v + 0x10u), ry), mul_s(g.ldf(v + 0x14u), rx));
                g.stf(sp + velAt + 8u, cz);
                g.stf(sp + velAt, add_s(cx, g.ldf(v)));
                g.stf(sp + velAt + 4u, add_s(cy, g.ldf(v + 4u)));
                g.stf(sp + velAt + 8u, add_s(cz, g.ldf(v + 8u)));
            };
            uint32_t p = sp + 0x70u;
            for (uint32_t i = 0; i < points; ++i, p += 0x10u)
            {
                pointVelocity(velA, p, ax, ay, az, 0x250u, 0x270u);
                pointVelocity(velB, p, bx, by, bz, 0x260u, 0x280u);
                const float dx = sub_s(g.ldf(sp + 0x250u), g.ldf(sp + 0x260u));
                const float dy = sub_s(g.ldf(sp + 0x254u), g.ldf(sp + 0x264u));
                const float dz = sub_s(g.ldf(sp + 0x258u), g.ldf(sp + 0x268u));
                g.stf(sp + 0x40u, dx);
                g.stf(sp + 0x44u, dy);
                g.stf(sp + 0x48u, dz);
                const float nx = g.ldf(c + 0x100u), ny = g.ldf(c + 0x104u), nz = g.ldf(c + 0x108u);
                ctx->f[13] = ny;
                ctx->f[14] = nz;
                const float approach = add_s(add_s(mul_s(dx, nx), mul_s(dy, ny)), mul_s(dz, nz));
                ctx->f[15] = approach;
                if (!lt_s(approach, 0.0f))
                    continue;
                // the gap at p between the two planes along the normal
                const float px = g.ldf(p), py = g.ldf(p + 4u), pz = g.ldf(p + 8u);
                const float bnx = mul_s(g.ldf(c + 0x80u), nx);
                ctx->f[12] = mul_s(g.ldf(c + 0x84u), ny);
                const float bp = add_s(add_s(mul_s(g.ldf(c + 0x80u), px), mul_s(g.ldf(c + 0x84u), py)), mul_s(g.ldf(c + 0x88u), pz));
                const float ap = add_s(add_s(mul_s(g.ldf(c), px), mul_s(g.ldf(c + 4u), py)), mul_s(g.ldf(c + 8u), pz));
                const float bn = add_s(add_s(bnx, ctx->f[12]), mul_s(g.ldf(c + 0x88u), nz));
                const float an = add_s(add_s(mul_s(g.ldf(c), nx), mul_s(g.ldf(c + 4u), ny)), mul_s(g.ldf(c + 8u), nz));
                const float gap = sub_s(sub_s(div_s(sub_s(bp, g.ldf(c + 0x8Cu)), bn), div_s(sub_s(ap, g.ldf(c + 0xCu)), an)), skinSum);
                g.stf(sp + 0x290u, lt_s(gap, floor) ? floor : gap);
                const float d = g.ldf(sp + 0x290u);
                if (le_s(d, bound))
                {
                    step = -1.0f;
                    break;
                }
                const float left = add_s(d, mul_s(bound, -2.0f));
                const float t = div_s(neg_s(left), approach);
                g.stf(sp + 0x290u, left);
                if (lt_s(t, step))
                    step = t;
            }
        }
        ctx->f[0] = 0.0f;
        if (le_s(step, 0.0f))
        {
            hit = true;
            break;
        }
        if (lt_s(maxStep, step))
            step = maxStep;
        time = add_s(time, step);
        if (lt_s(limit, time))
        {
            setReg(ctx, 2, 0);
            break;
        }
        g.st32(sp + 0x2B4u, g.ld32(sp + 0x2B4u) + 1u);
        if (g.ld32(sp + 0x2B4u) >= 5u)
        {
            hit = true;
            break;
        }
    }
    if (hit)
    {
        const uint32_t timeA = g.ld32(sp + 0x2A0u);
        if (timeA != 0)
        {
            ctx->f[0] = g.ldf(timeA);
            if (lt_s(time, ctx->f[0]))
                g.stf(timeA, time);
        }
        const uint32_t timeB = g.ld32(sp + 0x2A4u);
        if (timeB != 0)
        {
            ctx->f[0] = g.ldf(timeB);
            if (lt_s(time, ctx->f[0]))
                g.stf(timeB, time);
        }
        setReg(ctx, 2, 1);
    }
    restore();
}
