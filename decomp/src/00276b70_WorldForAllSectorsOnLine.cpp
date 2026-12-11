// 0x276B70 WorldForAllSectorsOnLine(world, line, callback, data): calls callback(line, sector, data) for every world
// sector the line {start +0, end +0xC} passes through. On the stack: the start (+0), the line's direction end - start
// (+0xC), its reciprocal per axis (+0x18, 0 for a 0 component), and a tolerance per axis (+0x24: the larger of
// |start| and |end| times the constant at gp-0x7FF0). A stack of entries {node +0, from +4, to +8 (the line
// parameters of the piece still to test)} from +0x30 (top pointer kept in memory at +0x33C) starts with world[0x1C]
// over 0..1. A plane node {axis offset +0 (negative for a leaf sector), left +8, right +0xC, right value +0x10, left
// value +0x14} sends the piece left when it lies wholly below left value - tolerance, right when wholly above right
// value + tolerance, else splits it: the near side goes on top with its end cut where the line leaves the near side's
// band, the far side keeps the entry with its start cut the same way. A callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: sub.s / div.s / abs.s / max.s / mul.s / add.s / c.lt.s / c.eq.s as in the game (f0-f7).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x276B70, WorldForAllSectorsOnLine, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x390);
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x380, 16}, {0x370, 17}, {0x360, 18}, {0x350, 19}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x340, 31, false);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x340, 31, false);
        return ret(ctx, 0);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7];
    setReg(ctx, 16, line);
    setReg(ctx, 17, callback);
    setReg(ctx, 18, data);

    const uint32_t start = stackFrame.at(0), direction = stackFrame.at(0xC), inverse = stackFrame.at(0x18);
    const uint32_t tolerance = stackFrame.at(0x24);
    for (uint32_t b = 0; b < 0xCu; ++b)
        g.st8(start + b, g.ld8(line + b));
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
    f0 = ldf(reg(ctx, 28) - 0x7FF0u);
    f1 = mul_s(f1, f0);
    f3 = mul_s(f3, f0);
    f2 = mul_s(f2, f0);
    stf(tolerance + 8u, f1);
    stf(tolerance, f3);
    stf(tolerance + 4u, f2);

    const uint32_t bottom = stackFrame.at(0x30), topAt = stackFrame.at(0x33C);
    g.st32(bottom, g.ld32(world + 0x1Cu));
    f0 = 1.0f;
    stf(bottom + 8u, f0);
    g.st32(bottom + 4u, 0);
    setReg(ctx, 19, bottom);
    g.st32(topAt, bottom + 0xCu);
    while (bottom < g.ld32(topAt))
    {
        g.st32(topAt, g.ld32(topAt) - 0xCu); // pop
        if (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0)
        {
            f7 = 0.0f;
            do
            {
                const uint32_t entry = g.ld32(topAt), node = g.ld32(entry), axis = g.ld32(node);
                const uint32_t onAxis = stackFrame.at(0) + axis; // start / direction / inverse / tolerance + axis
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
                        g.st32(topAt, pushed);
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
                        g.st32(topAt, pushed);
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
            } while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0);
        }
        if (call(rdram, ctx, runtime, callback, {line, g.ld32(g.ld32(topAt)), data}) == 0)
            return finish();
    }
    return finish();
}
