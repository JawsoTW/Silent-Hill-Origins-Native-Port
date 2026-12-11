// 0x1D8BB8 PickVideoMode_1D8BB8(width*, height*, depth, kind, t0 = flag): with flag 0x20 it first calls
// 0x231570(1). It walks every display (0x225800 count, 0x225890 select) and each of its modes (0x2258C8 count,
// 0x225908 into a 0x18-byte record: width, height, depth, kind, ...) and keeps the best one by score: +1 for the
// wanted depth, +2 each for a width / height above the wanted one, +4 each for an exact width / height, +16 for the
// wanted kind; a tie goes to the smaller area. With a best mode it selects it (0x225890 display, 0x225990 mode),
// writes its size back when bit 0 of its kind is set, reads the display info (0x225840 into the stack) and returns
// 1; with no mode at all it returns 0.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8BB8, PickVideoMode_1D8BB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t widthPtr = arg(ctx, 0), heightPtr = arg(ctx, 1), depth = arg(ctx, 2), kind = arg(ctx, 3);
    const uint64_t flag = reg64(ctx, 8);
    Frame f(ctx, 0x140);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t slots[8] = {0x130u, 0x120u, 0x110u, 0x100u, 0xF0u, 0xE0u, 0xD0u, 0xC0u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0xB0u), q[16]);
        g.st64(f.at(0xB8u), q[17]);
        g.st64(f.at(0xA0u), reg64(ctx, 31));
    }
    const uint32_t best = f.at(0x0u), mode = f.at(0x20u), locals = f.at(0x90u);
    g.st32(locals + 0x0u, widthPtr);
    g.st32(locals + 0x4u, heightPtr);
    g.st32(locals + 0x8u, 0); // the result
    if (flag == 0x20u)
        call(rdram, ctx, runtime, 0x231570u, {1});
    g.st32(locals + 0xCu, call(rdram, ctx, runtime, 0x225800u, {}));
    int32_t bestMode = -1, bestDisplay = -1;
    for (int32_t display = 0; display < static_cast<int32_t>(g.ld32(locals + 0xCu)); ++display)
    {
        call(rdram, ctx, runtime, 0x225890u, {static_cast<uint32_t>(display)});
        const int32_t modes = static_cast<int32_t>(call(rdram, ctx, runtime, 0x2258C8u, {}));
        for (int32_t m = 0; m < modes; ++m)
        {
            call(rdram, ctx, runtime, 0x225908u, {mode, static_cast<uint32_t>(m)});
            bool take = bestMode < 0;
            if (!take)
            {
                const uint32_t wantW = g.ld32(g.ld32(locals + 0x0u)), wantH = g.ld32(g.ld32(locals + 0x4u));
                const uint32_t newW = g.ld32(mode + 0x0u), newH = g.ld32(mode + 0x4u);
                const uint32_t oldW = g.ld32(best + 0x0u), oldH = g.ld32(best + 0x4u);
                auto score = [&](uint32_t rec, uint32_t w, uint32_t h)
                {
                    uint32_t s = g.ld32(rec + 0x8u) == depth ? 1u : 0u;
                    if (static_cast<int32_t>(wantW) < static_cast<int32_t>(w)) s += 2;
                    if (static_cast<int32_t>(wantH) < static_cast<int32_t>(h)) s += 2;
                    if (w == wantW) s += 4;
                    if (h == wantH) s += 4;
                    if (g.ld32(rec + 0xCu) == kind) s += 16;
                    return s;
                };
                const uint32_t newScore = score(mode, newW, newH), oldScore = score(best, oldW, oldH);
                // a1 .. t3 keep the comparison's working values
                setReg(ctx, 5, g.ld32(mode + 0xCu) ^ kind);
                setReg(ctx, 6, newH ^ wantH);
                setReg(ctx, 7, oldW ^ wantW);
                setReg(ctx, 8, oldH ^ wantH);
                setReg(ctx, 9, oldScore);
                setReg(ctx, 10, newScore);
                setReg(ctx, 11, oldH);
                if (oldScore < newScore)
                    take = true;
                else if (oldScore == newScore &&
                         static_cast<int32_t>(newW * newH) < static_cast<int32_t>(oldW * oldH))
                    take = true;
                if (take && oldScore < newScore)
                {
                    for (uint32_t k = 0; k < 0x18u; k += 8)
                        g.st64(best + k, g.ld64(mode + k));
                    setReg64(ctx, 5, g.ld64(mode + 0x10u)); // a1 keeps the record's last 8 bytes
                    bestDisplay = display;
                    bestMode = m;
                    continue;
                }
            }
            if (take)
            {
                for (uint32_t k = 0; k < 0x18u; k += 8)
                    g.st64(best + k, g.ld64(mode + k));
                bestDisplay = display;
                bestMode = m;
            }
        }
    }
    if (bestMode < 0)
    {
        ret(ctx, g.ld32(locals + 0x8u));
        return;
    }
    call(rdram, ctx, runtime, 0x225890u, {static_cast<uint32_t>(bestDisplay)});
    call(rdram, ctx, runtime, 0x225990u, {static_cast<uint32_t>(bestMode)});
    if ((g.ld32(best + 0xCu) & 1u) != 0)
    {
        const uint32_t w = g.ld32(best + 0x0u), h = g.ld32(best + 0x4u);
        g.st32(g.ld32(locals + 0x0u), w);
        g.st32(g.ld32(locals + 0x4u), h);
    }
    call(rdram, ctx, runtime, 0x225840u, {f.at(0x40u), static_cast<uint32_t>(bestDisplay)});
    g.st32(locals + 0x8u, 1);
    ret(ctx, g.ld32(locals + 0x8u));
}
