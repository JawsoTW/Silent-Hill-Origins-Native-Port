// 0x277170 WorldForAllAtomicsOnLine(world, line, callback, data): calls callback(line, sector, atomic, data) once for
// every atomic whose bounding sphere (0x254CF0) the line {start +0, end +0xC} passes through, with f12 = the line
// parameter of the point nearest the centre. The sectors come from the same walk as 0x276B70 (a stack of {node, from,
// to} entries from +0x40, top pointer kept in memory at +0x34C; start / direction / reciprocal / tolerance at +0x10 /
// +0x1C / +0x28 / +0x34, the tolerance scale at gp-0x7FEC); the direction d = end - start is also at +0, |d|^2 in f20.
// A sector's atomics are a ring of links {next +0, atomic +8} from sector + 0x38 (current / head kept at +0x350 /
// +0x354); an atomic is skipped when it is 0, already marked with this search's number (counter at
// RwEngineInstance(gp-0x7834) + 0x730FC8, bumped on entry; mark at the plugin offset gp-0x7830) or its collision flag
// (byte +2 bit 0) is clear. With c = centre - start (+0x360) and k = c . d, the line hits when r^2 |d|^2 - |c |d|^2 - d
// k|^2 . c (the perpendicular part, +0x370) is 0 or more and, for k below 0, k^2 is within it, for k above |d|^2,
// (k - |d|^2)^2 is. A callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: sub.s / mul.s / add.s / div.s / abs.s / max.s / neg.s / c.lt.s / c.le.s / c.eq.s as in the game
// (f0-f12, f20).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x277170, WorldForAllAtomicsOnLine, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x410);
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x3E0, 17}, {0x3B0, 20}, {0x3A0, 21}, {0x3F0, 16},
                                                             {0x3D0, 18}, {0x3C0, 19}, {0x390, 22}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x380, 31, false);
    stf(stackFrame.at(0x400), ctx->f[20]);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x380, 31, false);
        ctx->f[20] = ldf(stackFrame.at(0x400));
        return ret(ctx, 0);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7], &f8 = ctx->f[8], &f9 = ctx->f[9], &f10 = ctx->f[10];
    float &f20 = ctx->f[20];
    setReg(ctx, 17, line);
    setReg(ctx, 20, data);
    setReg(ctx, 21, callback);

    const uint32_t delta = stackFrame.at(0), start = stackFrame.at(0x10), direction = stackFrame.at(0x1C);
    const uint32_t inverse = stackFrame.at(0x28), tolerance = stackFrame.at(0x34);
    f5 = sub_s(ldf(line + 0xCu), f0 = ldf(line));
    f3 = sub_s(ldf(line + 0x10u), f2 = ldf(line + 4u));
    f1 = sub_s(ldf(line + 0x14u), f0 = ldf(line + 8u));
    stf(delta, f5);
    stf(delta + 4u, f3);
    stf(delta + 8u, f1);
    f0 = mul_s(f5, f5);
    f2 = mul_s(f3, f3);
    f4 = mul_s(f1, f1);
    // this search's number
    const uint32_t counter = g.ld32(reg(ctx, 28) - 0x7834u) + 0x730FC8u;
    const uint32_t search = g.ld32(counter) + 1u;
    f0 = add_s(f0, f2);
    setReg(ctx, 19, search);
    g.st32(counter, search);
    f20 = add_s(f0, f4);
    for (uint32_t b = 0; b < 0xCu; ++b)
        g.st8(start + b, g.ld8(line + b));
    stf(direction, f5);
    stf(direction + 4u, f3);
    stf(direction + 8u, f1);
    f0 = 0.0f;
    if (!eq_s(f5, f0))
        f0 = div_s(1.0f, f5);
    f1 = ldf(direction + 4u);
    f2 = 0.0f;
    stf(inverse, f0);
    f0 = eq_s(f1, f2) ? f2 : div_s(1.0f, f1);
    f1 = ldf(direction + 8u);
    stf(inverse + 4u, f0);
    f6 = eq_s(f1, f2) ? f2 : div_s(1.0f, f1);
    f0 = abs_s(ldf(line + 0xCu));
    f3 = abs_s(ldf(line));
    f5 = abs_s(ldf(line + 0x10u));
    f2 = abs_s(ldf(line + 4u));
    f4 = abs_s(ldf(line + 0x14u));
    f1 = abs_s(ldf(line + 8u));
    stf(inverse + 8u, f6);
    f3 = max_s(f3, f0);
    f2 = max_s(f2, f5);
    f1 = max_s(f1, f4);
    f0 = ldf(reg(ctx, 28) - 0x7FECu);
    f1 = mul_s(f1, f0);
    f3 = mul_s(f3, f0);
    f2 = mul_s(f2, f0);
    stf(tolerance + 8u, f1);
    stf(tolerance, f3);
    stf(tolerance + 4u, f2);

    const uint32_t bottom = stackFrame.at(0x40), topAt = stackFrame.at(0x34C);
    const uint32_t currentAt = stackFrame.at(0x350), headAt = stackFrame.at(0x354);
    const uint32_t centre = stackFrame.at(0x360), perpendicular = stackFrame.at(0x370);
    g.st32(bottom, g.ld32(world + 0x1Cu));
    f0 = 1.0f;
    stf(bottom + 8u, f0);
    g.st32(bottom + 4u, 0);
    setReg(ctx, 22, bottom);
    g.st32(topAt, bottom + 0xCu);
    while (bottom < g.ld32(topAt))
    {
        g.st32(topAt, g.ld32(topAt) - 0xCu); // pop
        if (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0)
        {
            f7 = 0.0f;
            setReg(ctx, 11, direction); // t3 / t2 / t1 / t0: the per-axis tables, left for the callback
            setReg(ctx, 10, start);
            setReg(ctx, 9, tolerance);
            setReg(ctx, 8, inverse);
            do
            {
                const uint32_t entry = g.ld32(topAt), node = g.ld32(entry), axis = g.ld32(node);
                f0 = ldf(direction + axis);
                f3 = mul_s(ldf(entry + 8u), f0);
                f5 = ldf(start + axis);
                f4 = mul_s(ldf(entry + 4u), f0);
                f2 = ldf(tolerance + axis);
                const bool forward = lt_s(f7, f0);
                f1 = sub_s(ldf(node + 0x14u), f2); // left value - tolerance
                f0 = ldf(node + 0x10u);
                f3 = add_s(f5, f3);                 // the piece's end on this axis
                f2 = add_s(f0, f2);                 // right value + tolerance
                f5 = add_s(f5, f4);                 // the piece's start
                const uint32_t left = g.ld32(node + 8u), right = g.ld32(node + 0xCu);
                const uint32_t pushed = entry + 0xCu;
                if (forward)
                {
                    if (lt_s(f3, f1))
                        g.st32(entry, left);
                    else if (lt_s(f2, f5))
                        g.st32(entry, right);
                    else
                    {
                        f0 = ldf(entry + 4u);
                        f6 = ldf(inverse + axis);
                        const bool cut = lt_s(f2, f3);
                        f4 = ldf(entry + 8u);
                        g.st32(pushed, left);
                        stf(pushed + 4u, f0);
                        g.st32(topAt, pushed);
                        stf(pushed + 8u, f4);
                        if (cut)
                        {
                            f0 = add_s(f4, mul_s(f6, sub_s(f2, f3)));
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
                    if (lt_s(f2, f3))
                        g.st32(entry, right);
                    else if (lt_s(f5, f1))
                        g.st32(entry, left);
                    else
                    {
                        f0 = ldf(entry + 4u);
                        f6 = ldf(inverse + axis);
                        const bool cut = lt_s(f3, f1);
                        f4 = ldf(entry + 8u);
                        g.st32(pushed, right);
                        stf(pushed + 4u, f0);
                        g.st32(topAt, pushed);
                        stf(pushed + 8u, f4);
                        if (cut)
                        {
                            f0 = add_s(f4, mul_s(f6, sub_s(f1, f3)));
                            stf(pushed + 8u, f0);
                        }
                        g.st32(entry, left);
                        if (lt_s(f2, f5))
                        {
                            f0 = mul_s(f6, sub_s(f2, f5));
                            f1 = add_s(ldf(entry + 4u), f0);
                            stf(entry + 4u, f1);
                        }
                    }
                }
            } while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0);
        }
        const uint32_t sector = g.ld32(g.ld32(topAt));
        setReg(ctx, 18, sector);
        g.st32(headAt, sector + 0x38u);
        g.st32(currentAt, g.ld32(sector + 0x38u));
        if (g.ld32(currentAt) == g.ld32(headAt))
            continue;
        do
        {
            const uint32_t link = g.ld32(currentAt);
            const uint32_t atomic = g.ld32(link + 8u);
            g.st32(currentAt, g.ld32(link));
            setReg(ctx, 16, atomic);
            if (atomic == 0)
                continue;
            const uint32_t mark = atomic + g.ld32(reg(ctx, 28) - 0x7830u);
            if (g.ld32(mark) == search || (g.ld8(atomic + 2u) & 1u) == 0)
                continue;
            g.st32(mark, search);
            const uint32_t sphere = call(rdram, ctx, runtime, 0x254CF0u, {atomic});
            f9 = sub_s(ldf(sphere), f0 = ldf(line));
            f1 = ldf(line + 4u);
            f2 = ldf(line + 8u);
            stf(centre, f9);
            f6 = sub_s(ldf(sphere + 4u), f1);
            stf(centre + 4u, f6);
            f5 = sub_s(ldf(sphere + 8u), f2);
            stf(centre + 8u, f5);
            f7 = ldf(delta);
            f8 = ldf(delta + 4u);
            f0 = mul_s(f9, f7);
            f4 = ldf(delta + 8u);
            f1 = mul_s(f6, f8);
            f2 = mul_s(f5, f4);
            f0 = add_s(f0, f1);
            f10 = add_s(f0, f2); // k = c . d
            f1 = mul_s(f9, f20);
            f2 = mul_s(f6, f20);
            f3 = mul_s(f5, f20);
            f0 = neg_s(f10);
            f4 = mul_s(f4, f0);
            f7 = mul_s(f7, f0);
            f8 = mul_s(f8, f0);
            f3 = add_s(f3, f4);
            f1 = add_s(f1, f7);
            f2 = add_s(f2, f8);
            stf(perpendicular + 8u, f3);
            stf(perpendicular, f1);
            stf(perpendicular + 4u, f2);
            f1 = mul_s(f1, f9);
            f4 = 0.0f;
            f2 = mul_s(f2, f6);
            f0 = ldf(sphere + 0xCu);
            f3 = mul_s(f3, f5);
            f0 = mul_s(f0, f0);
            f1 = add_s(f1, f2);
            f0 = mul_s(f0, f20);
            f1 = add_s(f1, f3);
            f1 = sub_s(f0, f1);
            ctx->f[12] = f10;
            bool hit = false;
            if (le_s(f4, f1))
            {
                if (lt_s(f10, f4))
                {
                    f0 = mul_s(f10, f10);
                    hit = le_s(f0, f1);
                }
                else if (lt_s(f20, f10))
                {
                    f0 = sub_s(f10, f20);
                    f0 = mul_s(f0, f0);
                    hit = le_s(f0, f1);
                }
                else
                    hit = true;
            }
            if (!hit)
                continue;
            ctx->f[12] = div_s(ctx->f[12], f20);
            if (call(rdram, ctx, runtime, callback, {line, sector, atomic, data}) == 0)
                return finish();
        } while (g.ld32(currentAt) != g.ld32(headAt));
    }
    return finish();
}
