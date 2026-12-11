// 0x2A84D0 SweepCapsule_2A84D0(capsule, from, to, hit): moves a point from `from` toward `to` against a capsule
// standing on the z axis (half height capsule +0x40, radius +0x4C; axis the constant (0, 0, 1) at 0x6AE410, base the
// origin): up to three steps, each against the cylinder side (when the point is within the half height) or the cap
// sphere at (0, 0, +-half height) on its side, or the flat plane z = +-half height between them. hit = {+0 capsule,
// +4 position, +0x10 normal, +0x1C t (summed over the steps)}. Returns 1 when it hits the capsule (the position is
// moved there and the normal set), else 0 (the position ends where the steps left it).
// Ray tests: IntersectRaySphere_2AA9B8(out, pos, delta, centre, f12 radius), IntersectRayCylinder_2AA350(out, pos,
// delta, base, axis, f12 radius, 0, 0); out +0 / +4 are a numerator and denominator of the step fraction.
// Every vector the game keeps on the stack is kept at the same stack offsets here (the ray tests take pointers to
// them).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x2A84D0, SweepCapsule_2A84D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    float *const f = ctx->f;
    const uint32_t capsule = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), hit = arg(ctx, 3);
    const Frame frame(ctx, 0x130);
    const auto sp = [&](uint32_t off) { return frame.at(off); };
    const auto ld = [&](uint32_t at) { return g.ldf(at); };
    const auto st = [&](uint32_t at, float v) { g.stf(at, v); };
    const auto copy12 = [&](uint32_t dst, uint32_t src, int lo64, int hi32) { // ldl/ldr + lw, sdl/sdr + sw
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8u);
        setReg64(ctx, lo64, xy);
        setReg(ctx, hi32, z);
        g.stu64(dst, xy);
        g.st32(dst + 8u, z);
    };
    // PS2RECOMP-QUIRK: float math (add.s, sub.s, mul.s, div.s, neg.s and the compares) goes through the PS2 float
    // helpers, a div.s by 0 included; blez on the ray tests' answers and on the 0/1 flag tests the low word only
    // (the EE tests all 64 bits)
    const auto positive = [&](int r) { return static_cast<int32_t>(reg(ctx, r)) > 0; };
    const uint32_t pos = hit + 4u, normal = hit + 0x10u;
    const uint32_t delta = sp(0u), start = sp(0x10u), base = sp(0x20u), axis = sp(0x30u);
    const uint32_t planeHit = sp(0x40u), sphereHit = sp(0x50u), centre = sp(0x60u), sideHit = sp(0x70u);

    call(rdram, ctx, runtime, 0x3124F4u, {base, 0u, 12u, hit}); // memset(base, 0, 12)
    g.st32(hit, capsule);
    setReg(ctx, 6, 0x6AE410u);
    copy12(axis, 0x6AE410u, 3, 4); // (0, 0, 1)
    f[1] = ld(to);
    f[3] = ld(from);
    f[2] = ld(to + 4u);
    f[1] = sub_s(f[1], f[3]);
    f[4] = ld(from + 4u);
    f[0] = ld(to + 8u);
    f[3] = ld(from + 8u);
    f[2] = sub_s(f[2], f[4]);
    st(delta, f[1]);
    f[0] = sub_s(f[0], f[3]);
    st(delta + 4u, f[2]);
    st(delta + 8u, f[0]);
    const float zero = 0.0f;
    copy12(start, from, 2, 3);
    const float halfHeight = ld(capsule + 0x40u);
    f[2] = ld(start + 8u);
    f[1] = mul_s(halfHeight, halfHeight);
    f[0] = mul_s(f[2], f[2]);
    const float radius = ld(capsule + 0x4Cu);
    // which side of the slab |z| <= half height the start is on: 0 inside, else -1 / +1
    float side = zero;
    if (lt_s(f[1], f[0]))
        side = lt_s(zero, f[2]) ? 1.0f : -1.0f;
    copy12(pos, from, 6, 2);
    g.st32(hit + 0x1Cu, 0u);
    const float one = 1.0f;
    const float t0 = ld(hit + 0x1Cu); // 0
    float dz = 0.0f;

    // moves the position by the step fraction num / den of delta and adds it to t
    const auto advance = [&](float num, float den) {
        const float step = div_s(num, den);
        f[6] = step;
        f[0] = add_s(ld(hit + 0x1Cu), step);
        st(hit + 0x1Cu, f[0]);
        return step;
    };

    for (int left = 3; left != 0;)
    {
        dz = ld(delta + 8u);
        if (!eq_s(side, t0))
        {
            // the cap sphere on the start's side
            f[0] = mul_s(side, halfHeight);
            g.st32(centre, 0u);
            g.st32(centre + 4u, 0u);
            st(centre + 8u, f[0]);
            f[12] = radius;
            call(rdram, ctx, runtime, 0x2AA9B8u, {sphereHit, pos, delta, centre});
            const bool sphere = positive(2);
            f[0] = ld(sphereHit);
            if (sphere && eq_s(f[0], t0))
            {
                // already touching the sphere: the normal is from its centre
                f[3] = ld(centre);
                f[1] = ld(pos);
                f[4] = ld(centre + 4u);
                f[1] = sub_s(f[1], f[3]);
                f[2] = ld(pos + 4u);
                f[3] = ld(centre + 8u);
                f[0] = ld(pos + 8u);
                f[2] = sub_s(f[2], f[4]);
                st(normal, f[1]);
                f[0] = sub_s(f[0], f[3]);
                st(normal + 4u, f[2]);
                st(normal + 8u, f[0]);
                f[12] = side;
                call(rdram, ctx, runtime, 0x2AA760u, {normal, normal, axis}); // NormalizeOrScale
                return ret(ctx, 1u);
            }
            if (sphere)
                f[3] = ld(centre);
            // moving toward the slab: where it crosses the plane z = side * half height (fraction num / den)
            f[0] = mul_s(side, dz);
            setReg(ctx, 3, 1u);
            if (lt_s(f[0], t0))
            {
                f[0] = ld(pos + 8u);
                f[1] = neg_s(side);
                f[2] = neg_s(halfHeight);
                f[0] = sub_s(zero, f[0]);
                f[1] = mul_s(f[1], dz);
                f[0] = mul_s(side, f[0]);
                st(planeHit + 4u, f[1]);
                f[2] = sub_s(f[2], f[0]);
                const bool reaches = le_s(f[2], f[1]);
                st(planeHit, f[2]);
                if (!reaches)
                    setReg(ctx, 3, 0u);
            }
            else
                setReg(ctx, 3, 0u);
            f[3] = ld(sphereHit);
            bool sphereFirst = false;
            if (sphere)
            {
                f[2] = ld(sphereHit + 4u);
                if (!positive(3))
                    sphereFirst = true;
                else
                {
                    f[1] = ld(planeHit + 4u);
                    f[0] = ld(planeHit);
                    f[1] = mul_s(f[3], f[1]);
                    f[0] = mul_s(f[0], f[2]);
                    sphereFirst = lt_s(f[1], f[0]);
                }
            }
            if (sphereFirst)
            {
                // hits the sphere first: move there, normal = (position - centre) / radius
                const float step = advance(f[3], f[2]);
                f[2] = mul_s(ld(delta), step);
                f[5] = mul_s(ld(delta + 4u), step);
                f[0] = mul_s(ld(delta + 8u), step);
                f[4] = add_s(ld(pos), f[2]);
                f[3] = add_s(ld(pos + 4u), f[5]);
                f[1] = add_s(ld(pos + 8u), f[0]);
                st(pos, f[4]);
                st(pos + 4u, f[3]);
                st(pos + 8u, f[1]);
                f[0] = ld(centre);
                f[5] = ld(centre + 4u);
                f[4] = sub_s(f[4], f[0]);
                f[2] = ld(centre + 8u);
                f[3] = sub_s(f[3], f[5]);
                f[1] = sub_s(f[1], f[2]);
                f[0] = div_s(one, radius);
                f[1] = mul_s(f[1], f[0]);
                f[4] = mul_s(f[4], f[0]);
                f[3] = mul_s(f[3], f[0]);
                st(normal + 8u, f[1]);
                st(normal, f[4]);
                st(normal + 4u, f[3]);
                return ret(ctx, 1u);
            }
            f[2] = ld(planeHit);
            if (!positive(3))
                return ret(ctx, 0u); // misses
            side = zero; // into the slab: the cylinder next
            f[1] = ld(planeHit + 4u);
        }
        else
        {
            // the cylinder side
            f[12] = radius;
            call(rdram, ctx, runtime, 0x2AA350u, {sideHit, pos, delta, base, axis, 0u, 0u}); // IntersectRayCylinder
            const bool cylinder = positive(2);
            setReg(ctx, 6, axis);
            if (!cylinder)
                return ret(ctx, 0u);
            f[4] = ld(sideHit);
            f[0] = ld(base);
            if (eq_s(f[4], t0))
            {
                // already touching: the normal is the position's offset from the axis
                f[3] = ld(pos);
                f[5] = ld(pos + 4u);
                f[3] = sub_s(f[3], f[0]);
                f[1] = ld(base + 4u);
                f[6] = ld(pos + 8u);
                f[0] = ld(base + 8u);
                f[5] = sub_s(f[5], f[1]);
                f[6] = sub_s(f[6], f[0]);
                f[2] = ld(axis);
                f[4] = ld(axis + 4u);
                f[0] = mul_s(f[3], f[2]);
                f[8] = ld(axis + 8u);
                f[1] = mul_s(f[5], f[4]);
                f[7] = mul_s(f[6], f[8]);
                f[0] = add_s(f[0], f[1]);
                f[0] = add_s(f[0], f[7]);
                f[0] = neg_s(f[0]);
                f[0] = mul_s(f[2], f[0]);
                f[3] = add_s(f[3], f[0]);
                f[2] = mul_s(f[3], f[2]);
                st(normal, f[3]);
                f[1] = add_s(f[2], f[1]);
                f[1] = add_s(f[1], f[7]);
                f[1] = neg_s(f[1]);
                f[1] = mul_s(f[4], f[1]);
                f[5] = add_s(f[5], f[1]);
                f[4] = mul_s(f[5], f[4]);
                st(normal + 4u, f[5]);
                f[2] = add_s(f[2], f[4]);
                f[2] = add_s(f[2], f[7]);
                f[2] = neg_s(f[2]);
                f[8] = mul_s(f[8], f[2]);
                f[6] = add_s(f[6], f[8]);
                st(normal + 8u, f[6]);
                f[12] = 0.0f;
                call(rdram, ctx, runtime, 0x2AA760u, {normal, normal, axis}); // NormalizeOrScale
                return ret(ctx, 1u);
            }
            // leaving the slab: where it crosses the plane z = side * half height, side by the direction
            side = lt_s(dz, t0) ? -1.0f : 1.0f;
            f[12] = ld(pos);
            f[3] = mul_s(side, dz);
            f[11] = ld(pos + 4u);
            setReg(ctx, 2, 1u);
            f[7] = ld(axis);
            f[8] = ld(axis + 4u);
            f[0] = mul_s(f[12], f[7]);
            f[10] = ld(pos + 8u);
            f[2] = mul_s(f[11], f[8]);
            f[9] = ld(axis + 8u);
            st(planeHit + 4u, f[3]);
            f[1] = mul_s(f[10], f[9]);
            f[0] = add_s(f[0], f[2]);
            f[0] = add_s(f[0], f[1]);
            f[0] = sub_s(zero, f[0]);
            f[0] = mul_s(side, f[0]);
            f[1] = add_s(halfHeight, f[0]);
            const bool reaches = le_s(f[1], f[3]);
            st(planeHit, f[1]);
            if (!reaches)
                setReg(ctx, 2, 0u);
            f[2] = ld(sideHit + 4u);
            bool cylinderFirst = true;
            if (positive(2))
            {
                f[1] = mul_s(f[1], f[2]);
                f[0] = mul_s(f[4], f[3]);
                if (!le_s(f[0], f[1]))
                {
                    cylinderFirst = false;
                    f[2] = ld(planeHit);
                }
            }
            if (cylinderFirst)
            {
                // hits the side first: move there, normal = offset from the axis / radius
                const float step = advance(f[4], f[2]);
                f[4] = mul_s(ld(delta), step);
                f[5] = mul_s(ld(delta + 4u), step);
                f[3] = mul_s(ld(delta + 8u), step);
                f[4] = add_s(f[12], f[4]);
                f[5] = add_s(f[11], f[5]);
                f[3] = add_s(f[10], f[3]);
                st(pos, f[4]);
                st(pos + 4u, f[5]);
                st(pos + 8u, f[3]);
                f[0] = ld(base);
                f[2] = ld(base + 4u);
                f[4] = sub_s(f[4], f[0]);
                f[1] = ld(base + 8u);
                f[5] = sub_s(f[5], f[2]);
                f[3] = sub_s(f[3], f[1]);
                f[0] = mul_s(f[4], f[7]);
                f[2] = mul_s(f[5], f[8]);
                f[6] = mul_s(f[3], f[9]);
                f[0] = add_s(f[0], f[2]);
                f[0] = add_s(f[0], f[6]);
                f[0] = neg_s(f[0]);
                f[0] = mul_s(f[7], f[0]);
                f[4] = add_s(f[4], f[0]);
                f[1] = mul_s(f[4], f[7]);
                f[2] = add_s(f[1], f[2]);
                f[2] = add_s(f[2], f[6]);
                f[2] = neg_s(f[2]);
                f[2] = mul_s(f[8], f[2]);
                f[5] = add_s(f[5], f[2]);
                f[0] = mul_s(f[5], f[8]);
                f[1] = add_s(f[1], f[0]);
                f[1] = add_s(f[1], f[6]);
                f[1] = neg_s(f[1]);
                f[1] = mul_s(f[9], f[1]);
                f[3] = add_s(f[3], f[1]);
                f[0] = div_s(one, radius);
                f[3] = mul_s(f[3], f[0]);
                f[4] = mul_s(f[4], f[0]);
                f[5] = mul_s(f[5], f[0]);
                st(normal + 8u, f[3]);
                st(normal, f[4]);
                st(normal + 4u, f[5]);
                return ret(ctx, 1u);
            }
            f[1] = ld(planeHit + 4u);
        }
        // reaches the plane first: move there and go on from it toward `to`
        const float step = advance(f[2], f[1]);
        f[1] = mul_s(ld(delta), step);
        f[2] = mul_s(ld(delta + 4u), step);
        f[0] = mul_s(ld(delta + 8u), step);
        f[3] = add_s(ld(pos), f[1]);
        f[4] = add_s(ld(pos + 4u), f[2]);
        f[5] = add_s(ld(pos + 8u), f[0]);
        st(pos, f[3]);
        st(pos + 4u, f[4]);
        st(pos + 8u, f[5]);
        f[1] = sub_s(ld(to), f[3]);
        f[2] = sub_s(ld(to + 4u), f[4]);
        f[0] = sub_s(ld(to + 8u), f[5]);
        st(delta, f[1]);
        st(delta + 4u, f[2]);
        --left;
        st(delta + 8u, f[0]);
    }
    ret(ctx, 0u);
}
