// 0x210678 UpdateBox(cinfo, box): libjpeg jquant2 update_box. Shrinks the box {c0min, c0max, c1min, c1max, c2min,
// c2max (words), volume, colorcount (64-bit)} to the cells of the histogram (cquantize +0x18: one row pointer per
// c0, rows of 64 bytes per c1, 16-bit counts per c2) that are in use, one bound at a time (a min bound only moves
// when the box is wider than one value). Then volume = (16 dc0)^2 + (12 dc1)^2 + (8 dc2)^2 (muldi3) and colorcount =
// the number of non-empty cells. The search loops are kept as the game runs them, since what they leave in the
// argument registers reaches the first muldi3.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x210678, UpdateBox, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), box = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    const int saves[9][2] = {{23, 0x40}, {16, 0xB0}, {17, 0xA0}, {18, 0x90}, {19, 0x80},
                             {20, 0x70}, {21, 0x60}, {22, 0x50}, {30, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));

    const auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };
    const uint32_t hist = g.ld32(g.ld32(cinfo + 0x1CCu) + 0x18u);
    uint32_t c0min = g.ld32(box), c0max = g.ld32(box + 4u), c1min = g.ld32(box + 8u), c1max = g.ld32(box + 0xCu);
    uint32_t c2min = g.ld32(box + 0x10u), c2max = g.ld32(box + 0x14u);
    // the argument registers as the loops leave them
    uint32_t a1 = arg(ctx, 1), a2 = arg(ctx, 2), a3 = arg(ctx, 3);
    uint32_t t0 = static_cast<uint32_t>(reg64(ctx, 8)), t1 = static_cast<uint32_t>(reg64(ctx, 9));
    uint32_t t2 = static_cast<uint32_t>(reg64(ctx, 10)), t3 = static_cast<uint32_t>(reg64(ctx, 11));
    const uint64_t a2in = reg64(ctx, 6), a3in = reg64(ctx, 7), t0in = reg64(ctx, 8), t1in = reg64(ctx, 9);
    const uint64_t t2in = reg64(ctx, 10), t3in = reg64(ctx, 11), a1in = reg64(ctx, 5);
    bool setA1 = false, setA2 = false, setA3 = false, setT0 = false, setT1 = false, setT2 = false, setT3 = false;

    // c0 bounds: scan c0 planes (each c1 row, each c2 cell)
    const auto planeUsed = [&](uint32_t plane) { // t2 = plane pointer slot; true when a cell is used
        t2 = plane;
        t1 = c2min * 2u;
        setT1 = setT2 = true;
        for (;;)
        {
            a2 = c2min;
            a1 = g.ld32(t2) + (a3 << 6) + t1;
            setA1 = setA2 = true;
            if (!lt(c2max, a2))
                for (;;)
                {
                    const uint32_t v = g.ld16(a1);
                    a1 += 2u;
                    if (v != 0)
                        return true;
                    ++a2;
                    if (lt(c2max, a2))
                        break;
                }
            ++a3;
            if (lt(c1max, a3))
                return false;
        }
    };
    if (lt(c0min, c0max))
    {
        t0 = c0min;
        setT0 = setT3 = setA3 = true;
        if (!lt(c0max, t0))
        {
            t3 = hist + t0 * 4u;
            for (;;)
            {
                a3 = c1min;
                if (!lt(c1max, a3) && planeUsed(t3))
                {
                    c0min = t0;
                    g.st32(box, c0min);
                    break;
                }
                ++t0;
                t3 += 4u;
                if (lt(c0max, t0))
                    break;
            }
        }
        if (lt(c0min, c0max))
        {
            t0 = c0max;
            t3 = hist + t0 * 4u;
            for (;;)
            {
                a3 = c1min;
                if (!lt(c1max, a3) && planeUsed(t3))
                {
                    c0max = t0;
                    g.st32(box + 4u, c0max);
                    break;
                }
                --t0;
                t3 -= 4u;
                if (lt(t0, c0min))
                    break;
            }
        }
    }

    // c1 bounds: for each c1, every c0 plane's row
    const auto rowUsed = [&]() { // c1 = a3, over c0 from c0min; true when a cell is used
        t3 = a3 << 6;
        t2 = c2min * 2u;
        t1 = c0min * 4u + hist;
        setT1 = setT2 = setT3 = true;
        for (;;)
        {
            a2 = c2min;
            a1 = g.ld32(t1) + t3 + t2;
            setA1 = setA2 = true;
            if (!lt(c2max, a2))
                for (;;)
                {
                    const uint32_t v = g.ld16(a1);
                    a1 += 2u;
                    if (v != 0)
                        return true;
                    ++a2;
                    if (lt(c2max, a2))
                        break;
                }
            ++t0;
            t1 += 4u;
            if (lt(c0max, t0))
                return false;
        }
    };
    const bool c2Wide = lt(c2min, c2max);
    if (lt(c1min, c1max))
    {
        a3 = c1min;
        t0 = c0min;
        setA3 = setT0 = true;
        for (;;)
        {
            if (!lt(c0max, t0) && rowUsed())
            {
                c1min = a3;
                g.st32(box + 8u, c1min);
                break;
            }
            ++a3;
            if (lt(c1max, a3))
                break;
            t0 = c0min;
        }
        if (lt(c1min, c1max))
        {
            a3 = c1max;
            t0 = c0min;
            for (;;)
            {
                if (!lt(c0max, t0) && rowUsed())
                {
                    c1max = a3;
                    g.st32(box + 0xCu, c1max);
                    break;
                }
                --a3;
                if (lt(a3, c1min))
                    break;
                t0 = c0min;
            }
        }
    }

    // c2 bounds: for each c2, every c0 plane's column (c1 steps of 64 bytes)
    const auto columnUsed = [&](bool stepFirst) { // c2 = a2; true when a cell is used
        t3 = c1min << 6;
        t2 = a2 * 2u;
        t1 = c0min * 4u + hist;
        setT1 = setT2 = setT3 = true;
        for (;;)
        {
            a3 = c1min;
            a1 = g.ld32(t1) + t3 + t2;
            setA1 = true;
            if (!lt(c1max, a3))
                for (;;)
                {
                    const uint32_t v = g.ld16(a1);
                    if (stepFirst) // the c2max search counts the row before testing (a branch delay slot)
                        ++a3;
                    if (v != 0)
                        return true;
                    if (!stepFirst)
                        ++a3;
                    const bool past = lt(c1max, a3);
                    a1 += 0x40u;
                    if (past)
                        break;
                }
            ++t0;
            t1 += 4u;
            if (lt(c0max, t0))
                return false;
        }
    };
    if (c2Wide)
    {
        a2 = c2min;
        t0 = c0min;
        setA2 = setT0 = true;
        for (;;)
        {
            if (!lt(c0max, t0) && columnUsed(false))
            {
                c2min = a2;
                g.st32(box + 0x10u, c2min);
                break;
            }
            ++a2;
            if (lt(c2max, a2))
                break;
            t0 = c0min;
        }
        if (lt(c2min, c2max))
        {
            a2 = c2max;
            t0 = c0min;
            for (;;)
            {
                if (!lt(c0max, t0) && columnUsed(true))
                {
                    c2max = a2;
                    g.st32(box + 0x14u, c2max);
                    break;
                }
                --a2;
                const bool past = lt(a2, c2min);
                t0 = c0min;
                if (past)
                    break;
            }
        }
    }

    // volume
    const uint32_t dist0 = (c0max - c0min) << 4, dist1 = (c1max - c1min) * 12u, dist2 = (c2max - c2min) * 8u;
    setReg64(ctx, 5, setA1 ? sext(a1) : a1in);
    setReg64(ctx, 6, setA2 ? sext(a2) : a2in);
    setReg64(ctx, 7, setA3 ? sext(a3) : a3in);
    setReg64(ctx, 8, setT0 ? sext(t0) : t0in);
    setReg64(ctx, 9, setT1 ? sext(t1) : t1in);
    setReg64(ctx, 10, setT2 ? sext(t2) : t2in);
    setReg64(ctx, 11, setT3 ? sext(t3) : t3in);
    const auto square = [&](uint32_t d) {
        setReg(ctx, 4, d);
        setReg(ctx, 5, d);
        call(rdram, ctx, runtime, 0x1F9390u, {}); // muldi3
        return reg64(ctx, 2);
    };
    uint64_t volume = square(dist0);
    volume += square(dist1);
    volume += square(dist2);
    g.st64(box + 0x18u, volume);

    // colorcount
    uint64_t count = 0;
    for (uint32_t c0 = c0min; !lt(c0max, c0); ++c0)
    {
        const uint32_t plane = g.ld32(hist + c0 * 4u);
        for (uint32_t c1 = c1min; !lt(c1max, c1); ++c1)
            for (uint32_t c2 = c2min; !lt(c2max, c2); ++c2)
                if (g.ld16(plane + (c1 << 6) + c2 * 2u) != 0)
                    ++count;
    }
    g.st64(box + 0x20u, count);
    ret(ctx, 1u);
}
