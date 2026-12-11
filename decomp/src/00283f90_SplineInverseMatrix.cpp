// 0x283F90 SplineInverseMatrix(n): makes the n x n float matrix (RwMalloc through RwEngineInstance +0x108, hint
// 0x30102, zeroed with memset 0x3124F4) that inverts the cubic-spline system 4 on the diagonal, 1 beside it, from two
// integer recurrences x[k] = 4 x[k-1] - x[k-2]: A (n-1 entries, 1, 4, ...; only A[n-2] = the determinant is kept)
// and B (n entries, 1, 2, ...; then every second entry from B[n-2] down is negated). Row i gets B[n-1-i] / det at
// column 0 and B[j] * B[n-1-i] * (n odd ? 2 : -2) / det at columns 1..i; the last element is set to the first, and
// the upper part is mirrored (row i, columns n-1 down to i+1, from row n-1-i, columns 0 up). A failed allocation
// reports error 0x80000013 with its size (0x24A120 / 0x24A068, plugin 0x102) and gives 0 (freeing the matrix when
// it was made). Returns the matrix.
// The game unrolls every loop (by 4, the negation by 8): the registers it leaves for the (RwEngineInstance) free
// calls are kept, and so is its order of loads and stores where the scratch arrays might overlap the matrix.
// PS2RECOMP-QUIRK: cvt.s.w / div.s as in the game (f0 at each exit).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x283F90, SplineInverseMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xD0); // the game's stack frame: the error records at +0 / +0x10 / +0x20
    constexpr uint32_t kMalloc = 0x7310D0u, kFree = 0x7310D4u; // RwEngineInstance (0x730FC8) +0x108 / +0x10C
    constexpr uint32_t kHint = 0x30102u;
    const int64_t nWide = static_cast<int64_t>(reg64(ctx, 4)); // the game compares the whole register
    const uint32_t n = arg(ctx, 0);
    const uint32_t last = n - 1u; // s6
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int r, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int r, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[r], q, 16);
    };
    constexpr struct { uint32_t offset; int r; } kSaved[] = {{0xA0, 18}, {0xC0, 16}, {0x90, 19}, {0x70, 21}, {0x40, 30},
                                                             {0xB0, 17}, {0x80, 20}, {0x60, 22}, {0x50, 23}};
    for (const auto &s : kSaved)
        saveRegister(s.offset, s.r, true);
    saveRegister(0x30, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &s : kSaved)
            loadRegister(s.offset, s.r, true);
        loadRegister(0x30, 31, false);
        return ret(ctx, value);
    };
    auto fail = [&](uint32_t record, uint32_t size) { // plugin 0x102, error 0x80000013 (out of memory) with the size
        g.st32(record, 0x102u);
        const uint32_t code = call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size});
        g.st32(record + 4u, code);
        call(rdram, ctx, runtime, 0x24A068u, {record});
    };
    auto at = [](uint32_t base, uint32_t index) { return base + 4u * index; };

    // the matrix, zeroed
    const uint32_t matrixBytes = n * (n << 2);
    const uint32_t matrix = call(rdram, ctx, runtime, g.ld32(kMalloc), {matrixBytes, kHint});
    setReg(ctx, 6, n * n);
    if (matrix == 0)
    {
        fail(stackFrame.at(0), matrixBytes);
        return finish(0);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {matrix, 0, (n * n) << 2});

    // A: 1, 4, 15, ... (n - 1 entries); only its last one (the determinant) is used
    const uint32_t aBytes = last << 2;
    const uint32_t a = call(rdram, ctx, runtime, g.ld32(kMalloc), {aBytes, kHint});
    if (a == 0)
    {
        fail(stackFrame.at(0x10), aBytes);
        call(rdram, ctx, runtime, g.ld32(kFree), {matrix});
        return finish(0);
    }
    g.st32(a, 1);
    g.st32(a + 4u, 4);
    setReg(ctx, 8, 2); // t0
    if (2 < static_cast<int32_t>(last))
    {
        const uint32_t count = n - 3u;
        for (uint32_t k = 2; k < 2u + count; ++k)
            g.st32(at(a, k), (g.ld32(at(a, k - 1u)) << 2) - g.ld32(at(a, k - 2u)));
        setReg(ctx, 8, 0);
        setReg(ctx, 5, at(a, 2u + count)); // the game's pointers after its unrolled loop
        if (count >= 4u)
        {
            setReg(ctx, 6, at(a, 2u + count));
            setReg(ctx, 7, at(a, 2u + count));
        }
        else
            setReg(ctx, 6, a + 8u);
    }
    const uint32_t determinant = g.ld32(at(a, n) - 8u); // A[n - 2]
    call(rdram, ctx, runtime, g.ld32(kFree), {a});

    // B: 1, 2, 7, ... (n entries), every second one from B[n - 2] down negated
    const uint32_t bBytes = n << 2;
    const uint32_t b = call(rdram, ctx, runtime, g.ld32(kMalloc), {bBytes, kHint});
    setReg(ctx, 8, b); // t0
    if (b == 0)
    {
        fail(stackFrame.at(0x20), bBytes);
        setReg(ctx, 9, n - 2u); // t1
        call(rdram, ctx, runtime, g.ld32(kFree), {matrix});
        return finish(0);
    }
    g.st32(b, 1);
    g.st32(b + 4u, 2);
    setReg(ctx, 7, 2); // a3
    if (2 < nWide)
    {
        const uint32_t count = n - 2u;
        for (uint32_t k = 2; k < 2u + count; ++k)
            g.st32(at(b, k), (g.ld32(at(b, k - 1u)) << 2) - g.ld32(at(b, k - 2u)));
        setReg(ctx, 7, 0);
    }
    setReg(ctx, 9, n - 2u);
    for (int32_t k = static_cast<int32_t>(n - 2u); k >= 0; k -= 2)
        g.st32(at(b, static_cast<uint32_t>(k)), 0u - g.ld32(at(b, static_cast<uint32_t>(k))));
    setReg(ctx, 7, n & 1u);
    const uint32_t sign = (n & 1u) != 0 ? 2u : 0xFFFFFFFEu; // t3
    setReg(ctx, 11, sign);

    // the lower part: row i, columns 0..i
    if (nWide > 0)
    {
        const float det = cvtsw(static_cast<int32_t>(determinant));
        for (uint32_t i = 0; static_cast<int64_t>(static_cast<int32_t>(i)) < nWide; ++i)
        {
            const uint32_t row = at(matrix, n * i);
            const uint32_t factor = g.ld32(at(b, n - (i + 1u)));
            g.st32(row, std::bit_cast<uint32_t>(div_s(cvtsw(static_cast<int32_t>(factor)), det)));
            auto element = [&](uint32_t bj) {
                return std::bit_cast<uint32_t>(div_s(cvtsw(static_cast<int32_t>(bj * factor * sign)), det));
            };
            uint32_t j = 1;
            for (uint32_t prefix = i & 3u; prefix > 0; --prefix, ++j) // one at a time first
                g.st32(at(row, j), element(g.ld32(at(b, j))));
            for (; j <= i; j += 4) // then four loads before four stores
            {
                const uint32_t b0 = g.ld32(at(b, j)), b1 = g.ld32(at(b, j + 1u)), b2 = g.ld32(at(b, j + 2u)),
                               b3 = g.ld32(at(b, j + 3u));
                const uint32_t e0 = element(b0), e1 = element(b1), e2 = element(b2), e3 = element(b3);
                g.st32(at(row, j), e0);
                g.st32(at(row, j + 1u), e1);
                g.st32(at(row, j + 2u), e2);
                g.st32(at(row, j + 3u), e3);
            }
        }
    }

    // the last element is the first; then the upper part mirrored
    uint32_t f0 = g.ld32(matrix);
    g.st32(at(matrix, n * n) - 4u, f0);
    setReg(ctx, 9, 0);
    if (nWide > 0)
    {
        setReg(ctx, 11, last << 2);
        setReg(ctx, 10, ~last);
        for (uint32_t i = 0; static_cast<int64_t>(static_cast<int32_t>(i)) < nWide; ++i)
        {
            setReg(ctx, 9, i + 1u);
            if (static_cast<int32_t>(i) >= static_cast<int32_t>(last))
                continue;
            const uint32_t to = at(matrix, i * n + last), from = at(matrix, n * (n - i) + ~last);
            for (uint32_t k = 0; k < last - i; ++k)
            {
                f0 = g.ld32(from + 4u * k);
                g.st32(to - 4u * k, f0);
            }
            setReg(ctx, 4, from + 4u * (last - i)); // the game's pointers after its last copy (one element)
            setReg(ctx, 5, 0);
            setReg(ctx, 6, to);
            setReg(ctx, 8, from);
        }
        setReg(ctx, 7, last);
    }
    ctx->f[0] = std::bit_cast<float>(f0);
    call(rdram, ctx, runtime, g.ld32(kFree), {b});
    return finish(matrix);
}
