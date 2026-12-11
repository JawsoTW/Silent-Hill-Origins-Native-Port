// 0x27A030 CollisionGeometryForAllLineIntersections(geometry, line, context, callback, data): the line {start +0,
// end +0xC} against a geometry's triangles through its collision tree (the collision data at the plugin offset
// gp-0x782C, laid out as for 0x27AB90; without one it is 0x279968(geometry, line, context, callback, data)). The line
// is clipped to the data's box grown by an epsilon per axis (gp-0x7FD0 times the larger |start| / |end| on that axis)
// as a parameter range [tmin, tmax] within [0, 1]; a stack of {branch, tmin, tmax} entries (12 bytes, +0x4C on the
// stack, the top at +0x1D8) then splits the range at each node (its two planes +4 / +0xC, grown by the epsilon, on
// axis byte & 0xC) into the branches it reaches. Each triangle of a leaf (vertices of the first morph target, 12
// bytes, through the remap) is intersected the Moller-Trumbore way: determinant above gp-0x7FCC, u, v, u + v and t
// within [-det * k, det + det * k] (k = gp-0x7FC8); a hit fills a record (+0x260: unit normal, v0 +0xC, triangle
// index +0x18, vertex pointers +0x1C..+0x24) and calls callback(context, record, data) with f12 = t / det; a callback
// returning 0 stops. Returns 0 if the line misses the box or a callback stops it, else the stack bottom less 0xC.
// PS2RECOMP-QUIRK: c.eq.s / c.lt.s / c.le.s, abs.s / max.s / neg.s, sub.s / mul.s / add.s / sqrt.s / div.s as in the
// game (f0-f12, f20-f23).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x27A030, CollisionGeometryForAllLineIntersections, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x380);
    const uint32_t geometry = arg(ctx, 0), line = arg(ctx, 1);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x350, 16}, {0x2F0, 22}, {0x2E0, 23}, {0x2D0, 30},
                                                             {0x340, 17}, {0x320, 19}, {0x310, 20}, {0x300, 21},
                                                             {0x330, 18}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x2C0, 31, false);
    stf(stackFrame.at(0x378), ctx->f[23]);
    stf(stackFrame.at(0x370), ctx->f[22]);
    stf(stackFrame.at(0x368), ctx->f[21]);
    stf(stackFrame.at(0x360), ctx->f[20]);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x2C0, 31, false);
        ctx->f[23] = ldf(stackFrame.at(0x378));
        ctx->f[22] = ldf(stackFrame.at(0x370));
        ctx->f[21] = ldf(stackFrame.at(0x368));
        ctx->f[20] = ldf(stackFrame.at(0x360));
        return ret(ctx, value);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7], &f8 = ctx->f[8], &f9 = ctx->f[9], &f10 = ctx->f[10], &f11 = ctx->f[11];
    const uint32_t context = arg(ctx, 2), callback = arg(ctx, 3), data = arg(ctx, 4);
    setReg(ctx, 16, line);
    setReg(ctx, 22, context);
    setReg(ctx, 23, callback);
    setReg(ctx, 30, data);

    const uint32_t collision = g.ld32(geometry + g.ld32(reg(ctx, 28) - 0x782Cu));
    setReg(ctx, 18, collision);
    if (collision == 0)
        return finish(call(rdram, ctx, runtime, 0x279968u, {geometry, line, context, callback, data}));

    // the line's direction (+0), its start (+0x14) and direction again (+0x20), the inverse direction (+0x2C, 0 for
    // a 0 component) and the epsilons (+0x38)
    const uint32_t direction = stackFrame.at(0), start = stackFrame.at(0x14), delta = stackFrame.at(0x20);
    const uint32_t inverse = stackFrame.at(0x2C), epsilon = stackFrame.at(0x38);
    for (uint32_t k = 0; k < 3u; ++k)
        stf(direction + 4u * k, sub_s(ldf(line + 0xCu + 4u * k), ldf(line + 4u * k)));
    f0 = sub_s(ldf(line + 0x14u), ldf(line + 8u));
    const uint32_t vertices = g.ld32(g.ld32(geometry + 0x5Cu) + 0x14u);
    setReg(ctx, 21, vertices);
    const uint32_t trianglesAt = stackFrame.at(0x2B0);
    g.st32(trianglesAt, g.ld32(geometry + 0x2Cu));
    g.st32(stackFrame.at(0x10), collision);
    const uint32_t root = stackFrame.at(0x44);
    g.st8(root + 1u, 0xFF);
    g.st16(root + 2u, 0);
    if (g.ld16(collision + 0x1Eu) == 0)
        g.st8(root + 1u, g.ld8(collision + 0x1Cu));
    for (uint32_t b = 0; b < 0xCu; ++b) // ldl / ldr + lw
        g.st8(start + b, g.ld8(line + b));
    f4 = sub_s(ldf(line + 0xCu), ldf(line));
    f2 = sub_s(ldf(line + 0x10u), ldf(line + 4u));
    stf(delta, f4);
    f0 = sub_s(ldf(line + 0x14u), ldf(line + 8u));
    stf(delta + 4u, f2);
    stf(delta + 8u, f0);
    f0 = 0.0f;
    if (!eq_s(f4, f0))
        f0 = div_s(1.0f, f4);
    f1 = ldf(delta + 4u);
    f2 = 0.0f;
    stf(inverse, f0);
    f0 = eq_s(f1, f2) ? f2 : div_s(1.0f, f1);
    f1 = ldf(delta + 8u);
    f2 = 0.0f;
    stf(inverse + 4u, f0);
    f6 = eq_s(f1, f2) ? f2 : div_s(1.0f, f1);
    f0 = abs_s(ldf(line + 0xCu));
    f3 = abs_s(ldf(line));
    f5 = abs_s(ldf(line + 0x10u));
    f4 = abs_s(ldf(line + 4u));
    f1 = abs_s(ldf(line + 0x14u));
    f3 = max_s(f3, f0);
    f2 = abs_s(ldf(line + 8u));
    stf(inverse + 8u, f6);
    f4 = max_s(f4, f5);
    f2 = max_s(f2, f1);
    f0 = ldf(reg(ctx, 28) - 0x7FD0u);
    f2 = mul_s(f2, f0);
    f3 = mul_s(f3, f0);
    f4 = mul_s(f4, f0);
    stf(epsilon + 8u, f2);
    stf(epsilon, f3);
    stf(epsilon + 4u, f4);

    // the first entry: the root over [0, 1]
    const uint32_t bottom = stackFrame.at(0x4C), topAt = stackFrame.at(0x1D8);
    const uint32_t tMinAt = bottom + 4u, tMaxAt = bottom + 8u;
    f6 = 1.0f;
    g.st32(tMinAt, 0);
    stf(tMaxAt, f6);
    g.st32(bottom, root);
    g.st32(topAt, stackFrame.at(0x58));
    // the data's box grown by the epsilons: low corner +0x1EC, high corner +0x1E0
    const uint32_t low = stackFrame.at(0x1EC), high = stackFrame.at(0x1E0);
    f5 = sub_s(ldf(collision + 0x10u), f3);
    stf(low, f5);
    f0 = sub_s(ldf(collision + 0x14u), f4);
    stf(low + 4u, f0);
    f1 = sub_s(ldf(collision + 0x18u), f2);
    stf(low + 8u, f1);
    f3 = add_s(ldf(collision + 4u), f3);
    stf(high, f3);
    f0 = add_s(ldf(collision + 8u), f4);
    stf(high + 4u, f0);
    f1 = add_s(ldf(collision + 0xCu), f2);
    stf(high + 8u, f1);

    // clip [tmin, tmax] to the box, axis by axis
    bool hits;
    f2 = ldf(inverse);
    f4 = ldf(tMinAt);
    f0 = ldf(start);
    if (eq_s(f2, f4))
    {
        hits = le_s(f5, f0) && le_s(f0, f3);
    }
    else
    {
        f1 = sub_s(f3, f0);
        f0 = sub_s(f5, f0);
        f1 = mul_s(f2, f1);
        f2 = mul_s(f2, f0);
        f0 = f2;
        if (lt_s(f1, f2))
        {
            f2 = f1; // the near one
            f1 = f0; // the far one
        }
        hits = le_s(f4, f1) && le_s(f2, f6);
        if (hits)
        {
            f0 = f2;
            if (le_s(f2, f4))
                f0 = f4;
            f3 = ldf(tMaxAt);
            f2 = f1;
            stf(tMinAt, f0);
            if (le_s(f3, f1))
                f2 = f3;
            stf(tMaxAt, f2);
        }
    }
    for (uint32_t k = 1; k < 3u && hits; ++k)
    {
        f3 = ldf(inverse + 4u * k);
        f0 = 0.0f;
        f1 = ldf(start + 4u * k);
        if (eq_s(f3, f0))
        {
            f0 = ldf(low + 4u * k);
            hits = false;
            if (le_s(f0, f1))
            {
                f0 = ldf(high + 4u * k);
                hits = le_s(f1, f0);
            }
            continue;
        }
        f0 = f1;
        f1 = sub_s(ldf(low + 4u * k), f0);
        f2 = sub_s(ldf(high + 4u * k), f0);
        f1 = mul_s(f3, f1);
        f3 = mul_s(f3, f2);
        f0 = f1;
        if (lt_s(f3, f1))
        {
            f1 = f3; // the near one
            f3 = f0; // the far one
        }
        f0 = ldf(tMinAt);
        f4 = f0;
        hits = false;
        if (le_s(f0, f3))
        {
            f0 = ldf(tMaxAt);
            hits = le_s(f1, f0);
        }
        if (!hits)
            break;
        f0 = f1;
        if (le_s(f1, f4))
            f0 = f4;
        f2 = ldf(tMaxAt);
        f1 = f3;
        stf(tMinAt, f0);
        if (le_s(f2, f3))
            f1 = f2;
        stf(tMaxAt, f1);
    }
    setReg(ctx, 19, bottom);
    if (!hits)
        g.st32(topAt, bottom);

    const uint32_t rangeAt = stackFrame.at(0x200), record = stackFrame.at(0x260);
    const uint32_t edge1 = stackFrame.at(0x210), edge2 = stackFrame.at(0x220), toStart = stackFrame.at(0x230);
    const uint32_t pVector = stackFrame.at(0x240), qVector = stackFrame.at(0x250);
    const uint32_t normalEdge1 = stackFrame.at(0x290), normalEdge2 = stackFrame.at(0x2A0);
    if (!(bottom < g.ld32(topAt)))
        return finish(0);
    do
    {
        uint32_t entry = g.ld32(topAt) - 0xCu; // pop
        g.st32(topAt, entry);
        setReg(ctx, 8, 0xFF);
        if (g.ld8(g.ld32(entry) + 1u) == 0xFFu)
        {
            const uint32_t nodes = g.ld32(g.ld32(stackFrame.at(0x10)) + 0x20u);
            setReg(ctx, 11, delta);   // t3
            ctx->f[7] = 0.0f;
            setReg(ctx, 10, start);   // t2
            setReg(ctx, 12, nodes);   // t4
            setReg(ctx, 9, epsilon);  // t1
            setReg(ctx, 8, inverse);  // t0
            setReg(ctx, 13, 0xFF);    // t5
            do
            {
                entry = g.ld32(topAt);
                const uint32_t node = nodes + 16u * g.ld16(g.ld32(entry) + 2u);
                const uint32_t axis = g.ld8(node) & 0xCu;
                f0 = ldf(delta + axis);
                f3 = ldf(entry + 8u);
                f4 = ldf(entry + 4u);
                const bool forward = lt_s(f7, f0);
                f3 = mul_s(f3, f0);
                f5 = ldf(start + axis);
                f4 = mul_s(f4, f0);
                f2 = ldf(epsilon + axis);
                f1 = ldf(node + 0xCu);
                f0 = ldf(node + 4u);
                f3 = add_s(f5, f3);          // the position at tmax
                f1 = sub_s(f1, f2);          // the plane at +0xC, less the epsilon
                f2 = add_s(f0, f2);          // the plane at +4, plus the epsilon
                f5 = add_s(f5, f4);          // the position at tmin
                const uint32_t pushed = entry + 0xCu;
                if (forward)
                {
                    if (lt_s(f3, f1))
                        g.st32(entry, node);                  // the first branch only
                    else if (lt_s(f2, f5))
                        g.st32(entry, node + 8u);             // the second branch only
                    else
                    {
                        // both: the first branch pushed on top up to the +4 plane, the second from the +0xC plane
                        f0 = ldf(entry + 4u);
                        const bool cut = lt_s(f2, f3);
                        f6 = ldf(inverse + axis);
                        f4 = ldf(entry + 8u);
                        g.st32(pushed, node);
                        stf(pushed + 4u, f0);
                        g.st32(topAt, pushed);
                        stf(pushed + 8u, f4);
                        if (cut)
                        {
                            f0 = sub_s(f2, f3);
                            f0 = mul_s(f6, f0);
                            f0 = add_s(f4, f0);
                            stf(pushed + 8u, f0);
                        }
                        g.st32(entry, node + 8u);
                        if (lt_s(f5, f1))
                        {
                            f0 = sub_s(f1, f5);
                            f1 = ldf(entry + 4u);
                            f0 = mul_s(f6, f0);
                            f1 = add_s(f1, f0);
                            stf(entry + 4u, f1);
                        }
                    }
                }
                else
                {
                    if (lt_s(f2, f3))
                        g.st32(entry, node + 8u);             // the second branch only
                    else if (lt_s(f5, f1))
                        g.st32(entry, node);                  // the first branch only
                    else
                    {
                        // both: the second branch pushed on top up to the +0xC plane, the first from the +4 plane
                        f0 = ldf(entry + 4u);
                        f6 = ldf(inverse + axis);
                        const bool cut = lt_s(f3, f1);
                        f4 = ldf(entry + 8u);
                        g.st32(pushed, node + 8u);
                        stf(pushed + 4u, f0);
                        g.st32(topAt, pushed);
                        stf(pushed + 8u, f4);
                        if (cut)
                        {
                            f0 = sub_s(f1, f3);
                            f0 = mul_s(f6, f0);
                            f0 = add_s(f4, f0);
                            stf(pushed + 8u, f0);
                        }
                        g.st32(entry, node);
                        if (lt_s(f2, f5))
                        {
                            f0 = sub_s(f2, f5);
                            f1 = ldf(entry + 4u);
                            f0 = mul_s(f6, f0);
                            f1 = add_s(f1, f0);
                            stf(entry + 4u, f1);
                        }
                    }
                }
            } while (g.ld8(g.ld32(g.ld32(topAt)) + 1u) == 0xFFu);
        }

        // a leaf: its triangles
        const uint32_t leaf = g.ld32(g.ld32(topAt));
        g.st16(rangeAt, g.ld16(leaf + 2u));
        g.st16(rangeAt + 2u, g.ld8(leaf + 1u));
        uint32_t index = g.ld16(rangeAt);
        auto inRange = [&]() {
            return static_cast<int32_t>(index) < static_cast<int32_t>(g.ld16(rangeAt) + g.ld16(rangeAt + 2u));
        };
        if (inRange())
        {
            ctx->f[23] = ldf(reg(ctx, 28) - 0x7FCCu);
            setReg(ctx, 20, 0xC);
            ctx->f[22] = ldf(reg(ctx, 28) - 0x7FC8u);
            ctx->f[21] = 0.0f;
            ctx->f[20] = 1.0f;
        }
        for (; inRange(); index = (index + 1u) & 0xFFFFu)
        {
            setReg(ctx, 17, index);
            const uint32_t remap = g.ld32(collision + 0x24u);
            const uint32_t triangleIndex = remap != 0 ? g.ld16(remap + index * 2u) : index;
            setReg(ctx, 7, triangleIndex); // a3
            setReg(ctx, 9, g.ld32(trianglesAt)); // t1
            const uint32_t triangle = g.ld32(trianglesAt) + triangleIndex * 8u;
            const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices, p0 = g.ld16(triangle) * 0xCu + vertices;
            const uint32_t p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
            // the edges, P = direction x edge2 and the determinant
            f7 = sub_s(ldf(p1), f0 = ldf(p0));
            stf(edge1, f7);
            f10 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
            stf(edge1 + 4u, f10);
            f8 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
            stf(edge1 + 8u, f8);
            f4 = sub_s(ldf(p2), f0 = ldf(p0));
            stf(edge2, f4);
            f6 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
            stf(edge2 + 4u, f6);
            f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
            stf(edge2 + 8u, f1);
            f5 = ldf(direction + 4u);
            f2 = ldf(direction + 8u);
            f9 = mul_s(f5, f4);
            f0 = ldf(direction);
            f5 = mul_s(f5, f1);
            f4 = mul_s(f2, f4);
            f3 = mul_s(f0, f6);
            f2 = mul_s(f2, f6);
            f0 = mul_s(f0, f1);
            f6 = sub_s(f3, f9);
            f5 = sub_s(f5, f2);
            f4 = sub_s(f4, f0);
            stf(pVector + 8u, f6);
            stf(pVector, f5);
            stf(pVector + 4u, f4);
            f7 = mul_s(f7, f5);
            f10 = mul_s(f10, f4);
            f8 = mul_s(f8, f6);
            f7 = add_s(f7, f10);
            f10 = add_s(f7, f8); // the determinant
            if (!lt_s(ctx->f[23], f10))
                continue;
            f0 = neg_s(f10);
            f9 = mul_s(f0, ctx->f[22]); // the lower bound
            f11 = sub_s(f10, f9);       // the upper bound
            // u from T = start - v0
            f2 = sub_s(ldf(line), f0 = ldf(p0));
            f3 = ldf(line + 4u);
            f1 = ldf(line + 8u);
            stf(toStart, f2);
            f3 = sub_s(f3, f0 = ldf(p0 + 4u));
            stf(toStart + 4u, f3);
            f1 = sub_s(f1, f0 = ldf(p0 + 8u));
            stf(toStart + 8u, f1);
            f2 = mul_s(f2, f5);
            f3 = mul_s(f3, f4);
            f1 = mul_s(f1, f6);
            f2 = add_s(f2, f3);
            f8 = add_s(f2, f1); // u
            const bool uInside = le_s(f9, f8) && le_s(f8, f11);
            f3 = ldf(toStart + 8u);
            if (!uInside)
                continue;
            // v from Q = T x edge1
            f4 = ldf(edge1 + 4u);
            f2 = ldf(toStart + 4u);
            f7 = ldf(edge1 + 8u);
            f5 = mul_s(f3, f4);
            f0 = ldf(toStart);
            f1 = ldf(edge1);
            f6 = mul_s(f2, f7);
            f4 = mul_s(f0, f4);
            f2 = mul_s(f2, f1);
            f3 = mul_s(f3, f1);
            f0 = mul_s(f0, f7);
            f6 = sub_s(f6, f5);
            f4 = sub_s(f4, f2);
            f3 = sub_s(f3, f0);
            stf(qVector, f6);
            stf(qVector + 8u, f4);
            stf(qVector + 4u, f3);
            f2 = mul_s(ldf(direction), f6);
            f1 = mul_s(ldf(direction + 4u), f3);
            f0 = mul_s(ldf(direction + 8u), f4);
            f2 = add_s(f2, f1);
            f0 = add_s(f2, f0); // v
            bool vInside = false;
            if (le_s(f9, f0))
            {
                f0 = add_s(f8, f0); // u + v
                vInside = le_s(f0, f11);
            }
            f0 = ldf(qVector);
            if (!vInside)
                continue;
            // t from edge2 . Q
            f3 = ldf(edge2);
            f2 = ldf(edge2 + 4u);
            f4 = ldf(qVector + 4u);
            f3 = mul_s(f3, f0);
            f1 = ldf(edge2 + 8u);
            f2 = mul_s(f2, f4);
            f0 = ldf(qVector + 8u);
            f1 = mul_s(f1, f0);
            f3 = add_s(f3, f2);
            f3 = add_s(f3, f1);
            ctx->f[12] = f3;
            if (!(le_s(f9, f3) && le_s(f3, f11)))
                continue;
            ctx->f[12] = div_s(ctx->f[12], f10);

            // the hit record
            for (uint32_t b = 0; b < 0xCu; ++b) // ldl / ldr + lw
                g.st8(record + 0xCu + b, g.ld8(p0 + b));
            setReg(ctx, 8, g.ld32(p0 + 8u)); // t0
            g.st32(record + 0x18u, triangleIndex);
            g.st32(record + 0x1Cu, p0);
            g.st32(record + 0x20u, p1);
            g.st32(record + 0x24u, p2);
            f7 = sub_s(ldf(p1), f0 = ldf(p0));
            stf(normalEdge1, f7);
            f6 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
            stf(normalEdge1 + 4u, f6);
            f5 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
            stf(normalEdge1 + 8u, f5);
            f2 = sub_s(ldf(p2), f0 = ldf(p0));
            stf(normalEdge2, f2);
            f4 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
            stf(normalEdge2 + 4u, f4);
            f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
            stf(normalEdge2 + 8u, f1);
            f0 = mul_s(f6, f1);
            f6 = mul_s(f6, f2);
            f3 = mul_s(f7, f4);
            f2 = mul_s(f5, f2);
            f7 = mul_s(f7, f1);
            f5 = mul_s(f5, f4);
            f3 = sub_s(f3, f6);
            f2 = sub_s(f2, f7);
            f0 = sub_s(f0, f5);
            stf(record + 8u, f3);
            stf(record + 4u, f2);
            stf(record, f0);
            f0 = mul_s(f0, f0);
            f2 = mul_s(f2, f2);
            f3 = mul_s(f3, f3);
            f0 = add_s(add_s(f0, f2), f3);
            f0 = sqrt_s(f0);
            f4 = f0;
            if (lt_s(ctx->f[21], f0))
                f4 = div_s(ctx->f[20], f0);
            f0 = mul_s(ldf(record), f4);
            f1 = mul_s(ldf(record + 4u), f4);
            f2 = mul_s(ldf(record + 8u), f4);
            stf(record, f0);
            stf(record + 4u, f1);
            stf(record + 8u, f2);
            setReg(ctx, 6, data);
            if (call(rdram, ctx, runtime, callback, {context, record}) == 0)
                return finish(0);
        }
    } while (bottom < g.ld32(topAt));
    return finish(g.ld32(topAt) - 0xCu); // the game's v0 is left at the popped entry's address
}
