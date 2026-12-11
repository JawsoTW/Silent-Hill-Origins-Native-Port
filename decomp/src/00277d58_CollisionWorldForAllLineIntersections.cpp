// 0x277D58 CollisionWorldForAllLineIntersections(world, line, callback, data): the line {start +0, end +0xC} against
// the triangles of every world sector it passes through. The world's plane tree is walked exactly as in 0x276B70
// (start +0, direction +0xC, inverse direction +0x18, epsilons +0x24 from gp-0x7FE8; {node, tmin, tmax} entries from
// +0x30, the top at +0x33C). A sector with collision data (plugin offset gp-0x7828) has its collision tree walked
// over the piece of the line inside the sector, exactly as in 0x27A030 (copies of the four vectors at +0x344..+0x368,
// {branch, tmin, tmax} entries from +0x37C, the top at +0x508), its triangles (sector[4], vertices sector[8], through
// the remap) intersected the Moller-Trumbore way (determinant above gp-0x7FE4, bounds widened by gp-0x7FE0); a hit
// fills a record (+0x520: unit normal, v0 +0xC, triangle index +0x18, vertex pointers +0x1C..+0x24) and calls
// callback(line, sector, record, data) with f12 = t / det; a callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: c.eq.s / c.lt.s / c.le.s, abs.s / max.s / neg.s, sub.s / mul.s / add.s / sqrt.s / div.s as in the
// game (f0-f12, f20-f23).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x277D58, CollisionWorldForAllLineIntersections, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x6C0);
    const uint32_t world = arg(ctx, 0), line = arg(ctx, 1), callback = arg(ctx, 2), data = arg(ctx, 3);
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
    auto copyBytes = [&](uint32_t to, uint32_t from, uint32_t size) { // ldl / ldr + lw
        for (uint32_t b = 0; b < size; ++b)
            g.st8(to + b, g.ld8(from + b));
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x680, 17}, {0x690, 16}, {0x670, 18}, {0x660, 19},
                                                             {0x650, 20}, {0x640, 21}, {0x630, 22}, {0x620, 23},
                                                             {0x610, 30}};
    setReg(ctx, 15, callback); // t7
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x600, 31, false);
    stf(stackFrame.at(0x6B8), ctx->f[23]);
    stf(stackFrame.at(0x6B0), ctx->f[22]);
    stf(stackFrame.at(0x6A8), ctx->f[21]);
    stf(stackFrame.at(0x6A0), ctx->f[20]);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x600, 31, false);
        ctx->f[23] = ldf(stackFrame.at(0x6B8));
        ctx->f[22] = ldf(stackFrame.at(0x6B0));
        ctx->f[21] = ldf(stackFrame.at(0x6A8));
        ctx->f[20] = ldf(stackFrame.at(0x6A0));
        return ret(ctx, 0);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7], &f8 = ctx->f[8], &f9 = ctx->f[9], &f10 = ctx->f[10], &f11 = ctx->f[11];
    setReg(ctx, 17, line);
    setReg(ctx, 25, data); // t9

    // start (+0), direction (+0xC), inverse direction (+0x18, 0 for a 0 component), epsilons (+0x24)
    const uint32_t start = stackFrame.at(0), direction = stackFrame.at(0xC), inverse = stackFrame.at(0x18);
    const uint32_t epsilon = stackFrame.at(0x24);
    copyBytes(start, line, 0xCu);
    f4 = sub_s(ldf(line + 0xCu), ldf(line));
    f1 = sub_s(ldf(line + 0x10u), ldf(line + 4u));
    stf(direction, f4);
    f0 = sub_s(ldf(line + 0x14u), ldf(line + 8u));
    stf(direction + 4u, f1);
    stf(direction + 8u, f0);
    f0 = 0.0f;
    if (!eq_s(f4, f0))
        f0 = div_s(1.0f, f4);
    f1 = ldf(direction + 4u);
    f2 = 0.0f;
    stf(inverse, f0);
    f0 = eq_s(f1, f2) ? f2 : div_s(1.0f, f1);
    f1 = ldf(direction + 8u);
    f2 = 0.0f;
    stf(inverse + 4u, f0);
    f6 = eq_s(f1, f2) ? f2 : div_s(1.0f, f1);
    f0 = abs_s(ldf(line + 0xCu));
    f3 = abs_s(ldf(line));
    f5 = abs_s(ldf(line + 0x10u));
    f2 = abs_s(ldf(line + 4u));
    f4 = abs_s(ldf(line + 0x14u));
    f3 = max_s(f3, f0);
    f1 = abs_s(ldf(line + 8u));
    stf(inverse + 8u, f6);
    f2 = max_s(f2, f5);
    f1 = max_s(f1, f4);
    f0 = ldf(reg(ctx, 28) - 0x7FE8u);
    f1 = mul_s(f1, f0);
    f3 = mul_s(f3, f0);
    f2 = mul_s(f2, f0);
    stf(epsilon + 8u, f1);
    stf(epsilon, f3);
    stf(epsilon + 4u, f2);

    // the plane tree: {node, tmin, tmax} entries from +0x30, the root over [0, 1]
    const uint32_t planes = stackFrame.at(0x30), planeTopAt = stackFrame.at(0x33C);
    g.st32(planes, g.ld32(world + 0x1Cu));
    f0 = 1.0f;
    stf(planes + 8u, f0);
    g.st32(planes + 4u, 0);
    g.st32(planeTopAt, planes + 0xCu);
    const uint32_t bottomAt = stackFrame.at(0x5C0), root = stackFrame.at(0x374), bottom = stackFrame.at(0x37C);
    const uint32_t topAt = stackFrame.at(0x508), rangeAt = stackFrame.at(0x510);
    setReg(ctx, 8, bottom);   // t0
    setReg(ctx, 14, root);    // t6
    g.st32(bottomAt, bottom);
    setReg(ctx, 23, stackFrame.at(0x388));
    const uint32_t copyStart = stackFrame.at(0x344), copyDelta = stackFrame.at(0x350);
    const uint32_t copyInverse = stackFrame.at(0x35C), copyEpsilon = stackFrame.at(0x368);
    const uint32_t record = stackFrame.at(0x520), edge1 = stackFrame.at(0x550), edge2 = stackFrame.at(0x560);
    const uint32_t toStart = stackFrame.at(0x570), pVector = stackFrame.at(0x580), qVector = stackFrame.at(0x590);
    const uint32_t normalEdge1 = stackFrame.at(0x5A0), normalEdge2 = stackFrame.at(0x5B0);
    do
    {
        g.st32(planeTopAt, g.ld32(planeTopAt) - 0xCu); // pop
        if (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(planeTopAt)))) >= 0)
        {
            f7 = 0.0f;
            do
            {
                const uint32_t entry = g.ld32(planeTopAt), node = g.ld32(entry), axis = g.ld32(node);
                const uint32_t onAxis = stackFrame.at(0) + axis; // start / direction / inverse / epsilon + axis
                f0 = ldf(onAxis + 0xCu);
                f2 = mul_s(ldf(entry + 8u), f0);
                f5 = ldf(onAxis);
                f4 = mul_s(ldf(entry + 4u), f0);
                f3 = ldf(onAxis + 0x24u);
                const bool forward = lt_s(f7, f0);
                f1 = sub_s(ldf(node + 0x14u), f3); // left value - tolerance
                f0 = ldf(node + 0x10u);
                f2 = add_s(f5, f2);                 // the piece's end on this axis
                f3 = add_s(f0, f3);                 // right value + tolerance
                f5 = add_s(f5, f4);                 // the piece's start
                const uint32_t left = g.ld32(node + 8u), right = g.ld32(node + 0xCu);
                const uint32_t pushed = entry + 0xCu;
                if (forward)
                {
                    if (lt_s(f2, f1))
                        g.st32(entry, left);
                    else if (lt_s(f3, f5))
                        g.st32(entry, right);
                    else
                    {
                        f0 = ldf(entry + 4u);
                        const bool cut = lt_s(f3, f2);
                        f6 = ldf(onAxis + 0x18u);
                        f4 = ldf(entry + 8u);
                        g.st32(pushed, left);
                        stf(pushed + 4u, f0);
                        g.st32(planeTopAt, pushed);
                        stf(pushed + 8u, f4);
                        if (cut)
                        {
                            f0 = add_s(f4, mul_s(f6, sub_s(f3, f2)));
                            stf(pushed + 8u, f0);
                        }
                        g.st32(entry, right);
                        if (lt_s(f5, f1))
                        {
                            f0 = mul_s(f6, sub_s(f1, f5));
                            f1 = add_s(ldf(entry + 4u), f0);
                            stf(entry + 4u, f1);
                        }
                    }
                }
                else
                {
                    if (lt_s(f3, f2))
                        g.st32(entry, right);
                    else if (lt_s(f5, f1))
                        g.st32(entry, left);
                    else
                    {
                        f0 = ldf(entry + 4u);
                        const bool cut = lt_s(f2, f1);
                        f6 = ldf(onAxis + 0x18u);
                        f4 = ldf(entry + 8u);
                        g.st32(pushed, right);
                        stf(pushed + 4u, f0);
                        g.st32(planeTopAt, pushed);
                        stf(pushed + 8u, f4);
                        if (cut)
                        {
                            f0 = add_s(f4, mul_s(f6, sub_s(f1, f2)));
                            stf(pushed + 8u, f0);
                        }
                        g.st32(entry, left);
                        if (lt_s(f3, f5))
                        {
                            f0 = mul_s(f6, sub_s(f3, f5));
                            f1 = add_s(ldf(entry + 4u), f0);
                            stf(entry + 4u, f1);
                        }
                    }
                }
            } while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(planeTopAt)))) >= 0);
        }

        // a sector: its collision tree over the piece of the line in it
        const uint32_t sector = g.ld32(g.ld32(planeTopAt));
        setReg(ctx, 20, sector);
        const uint32_t collision = g.ld32(sector + g.ld32(reg(ctx, 28) - 0x7828u));
        setReg(ctx, 18, collision);
        setReg(ctx, 9, 0xFF); // t1
        if (collision == 0)
            continue;
        const uint32_t triangles = g.ld32(sector + 4u), vertices = g.ld32(sector + 8u);
        setReg(ctx, 22, triangles);
        setReg(ctx, 19, vertices);
        g.st32(stackFrame.at(0x340), collision);
        g.st16(root + 2u, 0);
        g.st8(root + 1u, 0xFF);
        if (g.ld16(collision + 0x1Eu) == 0)
            g.st8(root + 1u, g.ld8(collision + 0x1Cu));
        copyBytes(copyStart, start, 0xCu);
        copyBytes(copyDelta, direction, 0xCu);
        copyBytes(copyInverse, inverse, 0xCu);
        copyBytes(copyEpsilon, epsilon, 0xCu);
        // t0 / t1 keep the last copy's doubleword (ldl / ldr) and word (lw, sign-extended)
        setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(epsilon + 4u)) << 32 | g.ld32(epsilon));
        setReg64(ctx, 9, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(epsilon + 8u)))));
        g.st32(bottom, root);
        const uint32_t piece = g.ld32(planeTopAt);
        g.st32(topAt, stackFrame.at(0x388));
        f0 = ldf(piece + 4u);
        stf(bottom + 4u, f0);
        f1 = ldf(piece + 8u);
        stf(bottom + 8u, f1);
        setReg(ctx, 30, bottom);
        do
        {
            uint32_t entry = g.ld32(topAt) - 0xCu; // pop
            g.st32(topAt, entry);
            if (g.ld8(g.ld32(entry) + 1u) == 0xFFu)
            {
                const uint32_t nodes = g.ld32(g.ld32(stackFrame.at(0x340)) + 0x20u);
                setReg(ctx, 11, copyDelta);   // t3
                ctx->f[7] = 0.0f;
                setReg(ctx, 10, copyStart);   // t2
                setReg(ctx, 12, nodes);       // t4
                setReg(ctx, 9, copyEpsilon);  // t1
                setReg(ctx, 8, copyInverse);  // t0
                setReg(ctx, 13, 0xFF);        // t5
                do
                {
                    entry = g.ld32(topAt);
                    const uint32_t node = nodes + 16u * g.ld16(g.ld32(entry) + 2u);
                    const uint32_t axis = g.ld8(node) & 0xCu;
                    f0 = ldf(copyDelta + axis);
                    f3 = ldf(entry + 8u);
                    f4 = ldf(entry + 4u);
                    const bool forward = lt_s(f7, f0);
                    f3 = mul_s(f3, f0);
                    f5 = ldf(copyStart + axis);
                    f4 = mul_s(f4, f0);
                    f2 = ldf(copyEpsilon + axis);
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
                            f6 = ldf(copyInverse + axis);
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
                            f6 = ldf(copyInverse + axis);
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
                ctx->f[23] = ldf(reg(ctx, 28) - 0x7FE4u);
                setReg(ctx, 21, 0xC);
                ctx->f[22] = ldf(reg(ctx, 28) - 0x7FE0u);
                ctx->f[21] = 0.0f;
                ctx->f[20] = 1.0f;
            }
            for (; inRange(); index = (index + 1u) & 0xFFFFu)
            {
                setReg(ctx, 16, index);
                const uint32_t remap = g.ld32(collision + 0x24u);
                const uint32_t triangleIndex = remap != 0 ? g.ld16(remap + index * 2u) : index;
                setReg(ctx, 7, triangleIndex); // a3
                const uint32_t triangle = triangles + triangleIndex * 8u;
                const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices;
                const uint32_t p0 = g.ld16(triangle) * 0xCu + vertices;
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
                f2 = sub_s(ldf(start), f0 = ldf(p0));
                f3 = ldf(start + 4u);
                f1 = ldf(start + 8u);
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
                saveRegister(0x5D0, 14, true); // t6
                saveRegister(0x5E0, 15, true); // t7
                saveRegister(0x5F0, 25, true); // t9
                const uint32_t keep = call(rdram, ctx, runtime, callback, {line, sector, record, data});
                loadRegister(0x5D0, 14, true);
                loadRegister(0x5E0, 15, true);
                loadRegister(0x5F0, 25, true);
                if (keep == 0)
                    return finish();
            }
        } while (bottom < g.ld32(topAt));
    } while (planes < g.ld32(planeTopAt));
    return finish();
}
