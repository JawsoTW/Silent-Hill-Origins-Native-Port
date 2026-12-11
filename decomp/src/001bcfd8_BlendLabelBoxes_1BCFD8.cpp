// 0x1BCFD8 BlendLabelBoxes(boxes, f12 dt): moves the five label boxes of a menu between layouts. Each box is a row of
// 0x2C bytes (8 floats, then +0x20 the layout it comes from and +0x28 the one it goes to, -1 for none); each float is
// stepped by StepClampLerp 0x1B4078 (a0 = a stack word holding the time +0xE4, a1 = the float, f12 dt, f13 / f14
// +0xE8 / +0xEC, f15 / f16 the same float of the from / to layout in the 0x2C-byte table at 0x339330). +0xDC records
// whether the last float stepped still moves. When nothing moves the first 0xDC bytes are reset from the table's
// first layout. Either way the time +0xE4 moves on by dt. Returns +0xDC (f0 the new time).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1BCFD8, BlendLabelBoxes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t boxes = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xD0);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{17, 0xA0}, {20, 0x70}, {19, 0x80}, {21, 0x60}, {22, 0x50},
                              {23, 0x40}, {30, 0x30}, {16, 0xB0}, {18, 0x90}, {31, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xC0u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0xC0u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    constexpr uint32_t kLayouts = 0x339330u, kStep = 0x1B4078u;
    // madd rd = lo after (hi:lo) += x * y, with lo set to base first (mtlo), as the recompiler does it
    const auto madd = [&](uint32_t base, uint32_t x, uint32_t y) {
        ctx->lo = base;
        const uint64_t acc = static_cast<uint64_t>(static_cast<uint32_t>(ctx->hi)) << 32 | static_cast<uint32_t>(ctx->lo);
        const int64_t r = static_cast<int64_t>(acc) + static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(r));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(r) >> 32));
        return static_cast<uint32_t>(r);
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };

    // the stack: +4 rows left, +8 / +0xC / +0x10 / +0x14 the row's floats 7 6 5 4, +0x18 the row's offset
    g.st32(sp + 8u, boxes + 0x1Cu);
    g.st32(sp + 0xCu, boxes + 0x18u);
    g.st32(sp + 0x10u, boxes + 0x14u);
    g.st32(sp + 0x14u, boxes + 0x10u);
    g.st32(sp + 0x18u, 0u);
    g.st32(sp + 4u, 4u);
    setReg(ctx, 4, boxes + 0x18u);
    setReg(ctx, 5, boxes + 0x14u);
    setReg(ctx, 6, boxes + 0x10u);
    setReg(ctx, 7, 4u);
    for (uint32_t row = boxes;; row += 0x2Cu)
    {
        const uint32_t off = g.ld32(sp + 0x18u);
        setReg(ctx, 8, off);
        const uint32_t toAt = boxes + 0x28u + off, fromAt = boxes + 0x20u + off;
        if (g.ld32(toAt) != 0xFFFFFFFFu)
        {
            for (uint32_t k = 0; k < 8u; ++k)
            {
                uint32_t fromEntry, toEntry;
                if (k == 0)
                {
                    toEntry = mult(g.ld32(toAt), 0x2Cu) + kLayouts;
                    fromEntry = mult(g.ld32(fromAt), 0x2Cu) + kLayouts;
                }
                else
                {
                    fromEntry = madd(kLayouts + 4u * k, g.ld32(fromAt), 0x2Cu);
                    toEntry = madd(kLayouts + 4u * k, g.ld32(toAt), 0x2Cu);
                }
                const uint32_t field = k < 4u ? row + 4u * k : g.ld32(sp + 0x14u - 4u * (k - 4u));
                g.stf(sp, g.ldf(boxes + 0xE4u));
                ctx->f[0] = g.ldf(boxes + 0xE4u);
                ctx->f[12] = dt;
                ctx->f[13] = g.ldf(boxes + 0xE8u);
                ctx->f[14] = g.ldf(boxes + 0xECu);
                ctx->f[15] = g.ldf(fromEntry);
                ctx->f[16] = g.ldf(toEntry);
                setReg(ctx, 4, sp);
                setReg(ctx, 5, field);
                const uint32_t moving = callAt(kStep); // StepClampLerp
                if (k == 7u)
                    g.st32(boxes + 0xDCu, moving != 0 ? 1u : 0u);
            }
        }
        // the next row
        const uint32_t f7 = g.ld32(sp + 8u) + 0x2Cu, f6 = g.ld32(sp + 0xCu) + 0x2Cu, f5 = g.ld32(sp + 0x10u) + 0x2Cu;
        const uint32_t f4 = g.ld32(sp + 0x14u) + 0x2Cu, next = g.ld32(sp + 0x18u) + 0x2Cu, left = g.ld32(sp + 4u) - 1u;
        setReg(ctx, 6, f7);
        setReg(ctx, 7, f6);
        setReg(ctx, 8, f5);
        setReg(ctx, 4, next);
        setReg(ctx, 5, left);
        g.st32(sp + 8u, f7);
        g.st32(sp + 0xCu, f6);
        g.st32(sp + 0x10u, f5);
        g.st32(sp + 0x14u, f4);
        g.st32(sp + 0x18u, next);
        g.st32(sp + 4u, left);
        if (static_cast<int32_t>(left) < 0)
            break;
    }
    const uint32_t moving = g.ld32(boxes + 0xDCu);
    if (moving == 0) // settled: back to the first layout
        for (uint32_t k = 0; k < 0xDCu; k += 4u)
            g.st32(boxes + k, g.ld32(kLayouts + k));
    // PS2RECOMP-QUIRK: add.s with host float rules
    const float t = add_s(g.ldf(boxes + 0xE4u), dt);
    g.stf(boxes + 0xE4u, t);
    ctx->f[0] = t;
    return finish(moving);
}
