// 0x2B4B68 RunSolverRows_2B4B68(pointA, pointB, out, pair, rows, v0, v1, v2; stack: v3, v4, solver, shape, fn):
// builds fn's parameter block on the stack: the 0x88-byte rows block at sp +0 (and again at +0x160), the 12-byte
// vectors v0-v4 at +0x90.. +0xD0, shape's 0x38 bytes at +0xE0, the points at +0x120 / +0x12C, pair's two vectors
// at +0x140 / +0x14C, copies of v1-v4 and solver +0x64 at +0x1E8.. +0x218, shape's +4, 1 / +0, +0x1C, +0x20 at
// +0x254.. +0x260. The solver's +0xFC rows share shape +0x14 (each at most 3, the rest kept back; with weights at
// solver +0x108 the rest is shared by them over solver +0x104). For each row: the share by shape +0x10 (0: as
// above, 1: shape +0x18, else as left) at +0x264, the row's index (solver +0xDC, / 4) into the block's index
// words, its +0xE8 and the rows block's +0x4C entries; fn(sp +0x120, sp +0x140, sp +0x160, +0xE8 entry); then the
// block's pointers move on by the row (+0x60 per +0x4C entry, and so on), pointA +4 and pointB +4 by the index,
// solver +0x104 down by the row's +0xD0 weight, the answer (sp +0x138) to out's list and off the rest. Returns the
// row count (also to out +4). The argument registers fn sees are left as the game leaves them.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: with no rows the game divides by 0 and runs break 7, which PS2Recomp lets pass; the EE traps
// (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2B4B68, RunSolverRows_2B4B68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp0 = reg(ctx, 29);
    const uint32_t pointA = arg(ctx, 0), pointB = arg(ctx, 1), outAt = arg(ctx, 2), pair = arg(ctx, 3);
    const uint32_t rows = arg(ctx, 4);
    const uint32_t v0At = arg(ctx, 5), v1At = arg(ctx, 6), v2At = arg(ctx, 7);
    const uint32_t v3At = g.ld32(sp0), v4At = g.ld32(sp0 + 8), solver = g.ld32(sp0 + 0x10), shape = g.ld32(sp0 + 0x18);
    const uint32_t fn = g.ld32(sp0 + 0x20);
    uint64_t t9High;
    std::memcpy(&t9High, reinterpret_cast<const uint8_t *>(&ctx->r[25]) + 8, 8);
    const Frame frame(ctx, 0x330);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto local = [&](uint32_t o) { return g.ld32(at(o)); };
    auto setLoHi = [&](uint64_t v) {
        ctx->lo = sext(static_cast<uint32_t>(v));
        ctx->hi = sext(static_cast<uint32_t>(v >> 32));
    };
    auto mult = [&](uint32_t a, uint32_t b) {
        setLoHi(static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b)));
        return static_cast<uint32_t>(ctx->lo);
    };
    auto divu = [&](uint32_t a, uint32_t b) { // b != 0
        ctx->lo = sext(a / b);
        ctx->hi = sext(a % b);
        return a / b;
    };
    auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t lo = g.ldu64(from);
        const uint32_t hi = g.ld32(from + 8);
        g.stu64(to, lo);
        g.st32(to + 8, hi);
    };
    // 32 bytes at a time (ld / sd when aligned, else ldl / ldr), 4 blocks, then 8 bytes
    auto copy88 = [&](uint32_t to, uint32_t from) {
        const bool aligned = (from & 7) == 0;
        for (uint32_t o = 0; o != 0x80; o += 0x20)
        {
            uint64_t w[4];
            for (uint32_t k = 0; k < 4; ++k)
                w[k] = aligned ? g.ld64(from + o + 8 * k) : g.ldu64(from + o + 8 * k);
            for (uint32_t k = 0; k < 4; ++k)
                g.st64(to + o + 8 * k, w[k]);
        }
        g.stu64(to + 0x80, g.ldu64(from + 0x80));
    };
    g.st32(at(0x270), outAt);
    copy88(at(0), rows);
    g.st32(at(0x274), at(0x160));
    copy12(at(0x90), v0At);
    copy12(at(0xA0), v1At);
    copy12(at(0xB0), v2At);
    copy12(at(0xC0), v3At);
    copy12(at(0xD0), v4At);
    uint32_t weightLeft = g.ld32(solver + 0x104);
    for (uint32_t o = 0; o < 0x20; o += 8) // shape's 0x38 bytes: 4 words, then 3
        g.stu64(at(0xE0) + o, g.ldu64(shape + o));
    for (uint32_t o = 0x20; o < 0x38; o += 8)
        g.stu64(at(0xE0) + o, g.ldu64(shape + o));
    copy88(at(0x160), at(0));
    copy12(at(0x1E8), at(0xA0));
    const uint32_t count = g.ld32(solver + 0xFC);
    copy12(at(0x1F4), at(0xB0));
    copy12(at(0x200), solver + 0x64);
    copy12(at(0x20C), at(0xC0));
    g.stf(at(0x254), g.ldf(at(0xE4)));
    ctx->f[2] = FPU_DIV_S(1.0f, g.ldf(at(0xE0)));
    g.stf(at(0x258), ctx->f[2]);
    ctx->f[0] = g.ldf(at(0xFC));
    g.stf(at(0x25C), ctx->f[0]);
    ctx->f[1] = g.ldf(at(0x100));
    g.stf(at(0x260), ctx->f[1]);
    copy12(at(0x218), at(0xD0));
    copy12(at(0x140), pair);
    copy12(at(0x14C), pair + 0xC);
    copy12(at(0x120), pointA);
    copy12(at(0x12C), pointB);
    // t2 / t3 as the first call sees them
    setReg64(ctx, 10, g.ldu64(solver + 0x64));
    setReg64(ctx, 11, g.ldu64(pair));
    // each row's share of shape +0x14: at most 3, the rest kept back
    // PS2RECOMP-QUIRK: with no rows, the divu by 0 and the break 7 that PS2Recomp lets pass
    const uint32_t total = g.ld32(at(0xF4)), each = count != 0 ? total / count : 0xFFFFFFFFu;
    const uint32_t per = each < 3 ? each : 3;
    uint32_t rest = total - mult(per, count);
    if (count != 0)
    {
        uint32_t i = 0;
        do
        {
            const uint32_t o = 4 * i;
            const uint32_t mode = local(0xF0);
            if (mode == 0)
            {
                const uint32_t weights = g.ld32(solver + 0x108);
                rest += per;
                if (weights == 0)
                    g.st32(at(0x264), 0);
                else if (weightLeft == 0)
                    g.st32(at(0x264), rest);
                else
                {
                    const uint32_t w = mult(rest - per, g.ld32(g.ld32(solver + 0xD0) + o));
                    g.st32(at(0x264), per + divu(w, weightLeft));
                }
            }
            else if (mode == 1)
                g.st32(at(0x264), local(0xF8));
            ++i;
            const uint32_t indexAt = g.ld32(solver + 0xDC) + o, extraAt = g.ld32(solver + 0xE8) + o;
            const uint32_t entryAt = local(0x1AC) + o;
            auto index = [&]() { return g.ld32(indexAt) >> 2; };
            for (const uint32_t w : {0x1ECu, 0x1F8u, 0x204u, 0x210u, 0x21Cu})
                g.st32(at(w), index());
            g.st32(at(0x1DC), g.ld32(extraAt));
            g.st32(at(0x1E0), g.ld32(entryAt));
            g.st32(at(0x1E4), index());
            g.st32(at(0x180), g.ld32(entryAt));
            const uint32_t extra = g.ld32(extraAt);
            g.st32(at(0x168), extra);
            for (const uint32_t w : {0x144u, 0x150u, 0x124u, 0x130u})
                g.st32(at(w), index());
            g.st32(at(0x268), local(0x114));
            g.st64(at(0x280), sext(i));
            g.st64(at(0x288), t9High);
            setReg(ctx, 2, local(0x114));
            setReg(ctx, 3, index());
            call(rdram, ctx, runtime, fn, {at(0x120), at(0x140), local(0x274), extra, fn, extraAt});
            // move the block on by the row
            const uint32_t x = g.ld32(g.ld32(solver + 0xDC) + o) >> 2;
            const uint32_t pointA4 = g.ld32(pointA + 4);
            const uint32_t y = g.ld32(local(0x1AC) + o), weight = g.ld32(g.ld32(solver + 0xD0) + o);
            const uint32_t w = g.ld32(g.ld32(solver + 0xE8) + o);
            const uint32_t rowBytes = mult(y, 0x60);
            g.st32(pointA + 4, pointA4 + x);
            weightLeft -= weight;
            const uint32_t step = g.ld32(g.ld32(solver + 0xDC) + o) >> 2;
            auto add = [&](uint32_t off, uint32_t by) { return std::pair<uint32_t, uint32_t>{off, local(off) + by}; };
            const std::pair<uint32_t, uint32_t> moved[] = {
                add(0x1C4, x << 3), add(0x164, w << 2), add(0x218, x << 4), add(0x160, rowBytes), add(0x17C, y << 2),
                add(0x1D0, x << 3), add(0x1E8, x << 4), add(0x1F4, x << 4), add(0x200, x << 4), add(0x20C, x << 4),
                add(0x120, x << 4)};
            const uint32_t pointB4 = g.ld32(pointB + 4);
            for (const auto &[off, value] : moved)
                g.st32(at(off), value);
            const uint32_t answer = local(0x138);
            g.st32(pointB + 4, pointB4 + step);
            rest -= answer;
            if (!(static_cast<int32_t>(rest) > -1))
                rest = 0;
            setReg(ctx, 11, 0xFFFFFFFFu); // t3
            setReg(ctx, 10, local(0x270)); // t2
            g.st32(g.ld32(local(0x270)) + o, answer);
        } while (i != g.ld32(solver + 0xFC));
    }
    const uint32_t rowCount = g.ld32(solver + 0xFC);
    g.st32(local(0x270) + 4, rowCount);
    ret(ctx, rowCount);
}
