// 0x315650 qsort (base, count, size, compare): sorts `count` elements of `size` bytes in place. Short runs (under 7) and runs the
// partition step left untouched get an insertion sort. Longer ones pick a pivot (the middle element, or the median of
// three, or above 40 elements the median of three medians), move it to the front, and partition into equal / less /
// unknown / greater / equal parts, then move the equal parts to the middle. The left part is sorted by a recursive
// call and the right part by going round again. Elements are swapped as one 64-bit word (size 8, aligned), as 64-bit
// words (aligned, size a multiple of 8) or byte by byte. The swap loops count down after each word, so they always do
// at least one word, as the game does
#include "decomp_d.h"

PS2X_DECOMP(0x315650, qsort, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t base = arg(ctx, 0), count = arg(ctx, 1);
    const uint32_t size = arg(ctx, 2), compare = arg(ctx, 3);
    const Frame frame(ctx, 0xF0);
    // PS2RECOMP-QUIRK: the tests of compare's result (bgtz / bgez / bltz / slt) see only the low 32 bits of v0 in
    // PS2Recomp (all 64 on the PS2); the same for a sign-extended v0
    auto cmp = [&](uint32_t p, uint32_t q) { return static_cast<int32_t>(jal(rdram, ctx, runtime, compare, {p, q})); };
    for (;;)
    {
        // 0: one 64-bit word, 1: size / 8 words, 2: size bytes
        const uint32_t kind = ((base & 7) != 0 || (size & 7) != 0) ? 2 : (size != 8 ? 1 : 0);
        auto swapRun = [&](uint32_t p, uint32_t q, uint32_t bytes, bool words) {
            if (words)
            {
                uint64_t left = bytes >> 3;
                do
                {
                    const uint64_t t = g.ld64(q);
                    g.st64(q, g.ld64(p));
                    g.st64(p, t);
                    p += 8;
                    q += 8;
                } while (static_cast<int64_t>(--left) > 0);
            }
            else
            {
                uint64_t left = bytes;
                do
                {
                    const uint8_t t = g.ld8(q);
                    g.st8(q, g.ld8(p));
                    g.st8(p, t);
                    ++p;
                    ++q;
                } while (static_cast<int64_t>(--left) > 0);
            }
        };
        auto swap = [&](uint32_t p, uint32_t q) {
            if (kind == 0)
            {
                const uint64_t t = g.ld64(q);
                g.st64(q, g.ld64(p));
                g.st64(p, t);
            }
            else
                swapRun(p, q, size, kind == 1);
        };
        auto insertionSort = [&](uint32_t from) {
            const uint32_t end = count * size + base;
            if (!(from < end))
                return size >> 3; // what is left in v0
            for (uint32_t m = from; m < end; m += size)
                for (uint32_t p = m; base < p && cmp(p - size, p) > 0; p -= size)
                    swap(p, p - size);
            return 0u;
        };
        auto median3 = [&](uint32_t x, uint32_t y, uint32_t z) {
            if (cmp(x, y) < 0)
            {
                if (cmp(y, z) < 0)
                    return y;
                return cmp(x, z) < 0 ? z : x;
            }
            if (cmp(y, z) > 0)
                return y;
            return cmp(x, z) < 0 ? x : z;
        };
        if (count < 7)
        {
            ret(ctx, insertionSort(base + size));
            return;
        }
        // the pivot
        uint32_t mid = (count >> 1) * size + base;
        if (count >= 8)
        {
            uint32_t lo = base, hi = (count - 1) * size + base;
            if (count >= 41)
            {
                const uint32_t d = (count >> 3) * size;
                lo = median3(base, base + d, base + 2 * d);
                mid = median3(mid - d, mid, mid + d);
                hi = median3(hi - 2 * d, hi - d, hi);
            }
            mid = median3(lo, mid, hi);
        }
        swap(base, mid);
        // partition: [base, leftEq) equal, [leftEq, left) less, [right + size, rightEq + size) greater, then equal
        bool swapped = false;
        uint32_t leftEq = base + size, left = leftEq;
        uint32_t rightEq = (count - 1) * size + base, right = rightEq;
        for (;;)
        {
            int32_t r;
            while (!(right < left) && (r = cmp(left, base)) <= 0)
            {
                if (r == 0)
                {
                    swapped = true;
                    swap(leftEq, left);
                    leftEq += size;
                }
                left += size;
            }
            while (!(right < left) && (r = cmp(right, base)) >= 0)
            {
                if (r == 0)
                {
                    swapped = true;
                    swap(right, rightEq);
                    rightEq -= size;
                }
                right -= size;
            }
            if (right < left)
                break;
            swap(left, right);
            swapped = true;
            left += size;
            right -= size;
        }
        if (!swapped) // nothing moved: probably nearly sorted already
        {
            ret(ctx, insertionSort(base + size));
            return;
        }
        // bring the equal runs to the middle
        const uint32_t end = count * size + base;
        const bool words = kind < 2;
        const uint32_t lessBytes = left - leftEq, greaterBytes = rightEq - right;
        int32_t n = static_cast<int32_t>(leftEq - base) < static_cast<int32_t>(lessBytes) ? static_cast<int32_t>(leftEq - base)
                                                                                         : static_cast<int32_t>(lessBytes);
        if (n > 0)
            swapRun(base, left - static_cast<uint32_t>(n), static_cast<uint32_t>(n), words);
        uint32_t m = end - rightEq - size;
        if (greaterBytes < m) // an unsigned compare here, a signed one above
            m = greaterBytes;
        if (static_cast<int32_t>(m) > 0)
            swapRun(left, end - m, m, words);
        if (size < lessBytes)
            jal(rdram, ctx, runtime, 0x315650u, {base, lessBytes / size, size, compare}); // the left part
        if (!(size < greaterBytes))
        {
            ret(ctx, 0);
            return;
        }
        base = end - greaterBytes; // the right part: round again
        count = greaterBytes / size;
    }
}
