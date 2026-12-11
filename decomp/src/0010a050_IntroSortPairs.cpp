// 0x10A050 IntroSortPairs(first, last, unused, depth): the quicksort loop of std::sort on 8-byte pairs
// keyed by their first word (unsigned): while more than 16 pairs are left, partitions around the median of the
// first, middle and last keys, sorts the upper part by calling itself and goes on with the lower one; when depth
// runs out the rest is heap-sorted (PartialSortPairs (0x109E78)(first, last, last)); returns 1 (or what that
// returned)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10A050, IntroSortPairs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t first = arg(ctx, 0);
    uint64_t lastWhole = reg64(ctx, 5);
    uint32_t depth = arg(ctx, 3);
    auto key = [&](uint32_t at) { return g.ld32(at); };
    const Frame frame(ctx, 0x60);
    const uint32_t pivotCopy = frame.at(0), swapTmp = frame.at(0x10);
    while (true)
    {
        uint32_t last = static_cast<uint32_t>(lastWhole);
        const int32_t span = static_cast<int32_t>(last - first);
        if ((span >> 3) < 0x11)
        {
            ret(ctx, 1);
            return;
        }
        if (depth == 0)
        {
            setReg64(ctx, 4, static_cast<uint64_t>(sext(first)));
            setReg64(ctx, 5, lastWhole);
            setReg64(ctx, 6, lastWhole);
            setReg64(ctx, 7, 0);
            call(rdram, ctx, runtime, 0x109E78u);
            retVoid(ctx);
            return;
        }
        --depth;
        const int32_t pairs = span >> 3;
        const uint32_t mid = first + static_cast<uint32_t>(pairs / 2) * 8;
        const uint32_t a = key(first), b = key(mid);
        uint32_t pivot;
        if (a < b)
        {
            const uint32_t c = key(last - 8);
            pivot = b < c ? mid : (a < c ? last - 8 : first);
        }
        else
        {
            const uint32_t c = key(last - 8);
            pivot = a < c ? first : (b < c ? last - 8 : mid);
        }
        // t0 keeps the game's candidate (the last pair unless the first or middle was picked by the final test)
        if (a < b)
            setReg(ctx, 8, b < key(last - 8) ? last - 8 : pivot);
        else
            setReg(ctx, 8, a < key(last - 8) ? last - 8 : pivot);
        g.stu64(pivotCopy, g.ldu64(pivot));
        uint32_t lo = first, hi = last;
        while (true)
        {
            const uint32_t pv = g.ld32(pivotCopy);
            hi -= 8;
            while (key(lo) < pv)
                lo += 8;
            while (pv < key(hi))
                hi -= 8;
            if (!(lo < hi))
                break;
            g.stu64(swapTmp, g.ldu64(lo));
            g.stu64(lo, g.ldu64(hi));
            g.stu64(hi, g.ldu64(swapTmp));
            lo += 8;
        }
        setReg64(ctx, 4, static_cast<uint64_t>(sext(lo)));
        setReg64(ctx, 5, lastWhole);
        setReg64(ctx, 6, 0);
        setReg64(ctx, 7, static_cast<uint64_t>(sext(depth)));
        call(rdram, ctx, runtime, 0x10A050u);
        lastWhole = static_cast<uint64_t>(sext(lo));
    }
}
