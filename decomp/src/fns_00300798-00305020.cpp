// Hand-written game functions 0x300798 to 0x305020 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x300798 MpegAddBlocks
//   0x300888 MpegClampBlocks
//   0x300948 StartToSprChain
//   0x300AC8 MpegPutLuma
//   0x300B40 MpegPutChroma
//   0x300BD8 MpegPutLumaY
//   0x300C90 MpegPutChromaY
//   0x300D60 MpegPutLumaX
//   0x300E10 MpegPutChromaX
//   0x300EC8 MpegPutLumaXY
//   0x300FC0 MpegPutChromaXY
//   0x3010C0 MpegAvgLuma
//   0x301160 MpegAvgChroma
//   0x301210 MpegAvgLumaY
//   0x3012F0 MpegAvgChromaY
//   0x3013D8 MpegAvgLumaX
//   0x3014B0 MpegAvgChromaX
//   0x301580 MpegAvgLumaXY
//   0x3016A0 MpegAvgChromaXY
//   0x3017B8 StartFromIpuDma
//   0x301858 MpegReadSliceHeader
//   0x3019F8 MpegSetupFrameBuffers
//   0x301D10 ReadSequenceHeader
//   0x301FC0 StartPicture
//   0x302060 ReadPictureHeader
//   0x3021A8 ReadSequenceExtension
//   0x3022E8 ReadQuantMatrixExtension
//   0x3023D0 SequenceScalableExtension
//   0x3023E0 UnknownExtension
//   0x3023F0 ReadPictureCodingExtension
//   0x3025D8 Jump2FDD70With6B0A68
//   0x3025F8 ReadSequenceHeaders
//   0x3027C8 IpuSyncIfBusy2
//   0x302800 Jump300600_302800
//   0x302808 ReadHeadersToPicture
//   0x302960 Jump302800With20
//   0x302968 IpuAlignByte
//   0x3029B8 ReadHeaderFields154
//   0x302A48 SkipHeaderFields
//   0x302AE0 ReadQuantMatrices
//   0x302BD8 SetFromIpuChcr
//   0x302C50 SetToIpuChcr
//   0x302CC8 SaveIpuState
//   0x302DB0 RestoreIpuState
//   0x302F00 IpuSyncMode
//   0x302F68 SetToIpuChcr2
//   0x302FE0 IpuResetAndLoadTables
//   0x303218 Call24DB70On5C02D0
//   0x303250 LoadObjectFromStream
//   0x303370 StackAllocTop
//   0x3033E8 StackAllocBottom
//   0x303470 CountDistinctIds
//   0x303520 ResizeGeometryBlock
//   0x303698 CopyBatchList
//   0x3039A8 TotalSize28
//   0x3039E8 BlockSize3039E8
//   0x303A88 SetupBatchRecord
//   0x303C60 CountReferences
//   0x303D30 SortNodeVisit
//   0x3040D0 IndexOf28_3040D0
//   0x304120 CheckStreamsIdle
//   0x304258 WordArrayAt
//   0x304290 NonEmpty304290
//   0x3042B0 ResizeWorkBuffer
//   0x304358 GetField20_304358
//   0x304360 CompileBatch
//   0x304878 PrepareGeometryBlock
//   0x304A18 FindNamedEntry
//   0x304B30 AddSlotsChained
//   0x304D90 IndexOf304D90
//   0x304E28 NewTable304E28
//   0x304EA0 FindEntry24
//   0x304EE0 FindOrAddEntry24
//   0x304FA0 SwapRemove24
//   0x305020 IndexOfEntryC

// ===== 0x300798 MpegAddBlocks (was 00300798_MpegAddBlocks.cpp) =====
// 0x300798 MpegAddBlocks (pixels, residual, prediction): six 8x8 blocks: each halfword of the prediction plus the residual,
// clamped to 0..255 (the 0x00FF halfwords kept in the code at 0x300930), packed to bytes
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00300798 {
PS2X_DECOMP(0x300798, MpegAddBlocks, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    uint32_t out = arg(ctx, 0), residual = arg(ctx, 1), prediction = arg(ctx, 2);
    const Quad max = lq(g, 0x300930u), zero;
    for (int left = 0x18; left != 0; left -= 4)
    {
        Quad v[8];
        for (int i = 0; i < 8; ++i)
            v[i] = pmaxh(pminh(paddh(lq(g, prediction + i * 0x10), lq(g, residual + i * 0x10)), max), zero);
        for (int i = 0; i < 4; ++i)
            sq(g, out + i * 0x10, ppacb(v[2 * i + 1], v[2 * i]));
        residual += 0x80;
        out += 0x40;
        prediction += 0x80;
    }
    retVoid(ctx);
}
} // namespace fn_00300798

// ===== 0x300888 MpegClampBlocks (was 00300888_MpegClampBlocks.cpp) =====
// 0x300888 MpegClampBlocks (pixels, values): six 8x8 blocks of halfwords clamped to 0..255 (the 0x00FF halfwords kept in the code at
// 0x300930) and packed to bytes (the loop runs on through those data words, harmless as code, to the jr at 0x300940)
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00300888 {
PS2X_DECOMP(0x300888, MpegClampBlocks, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    uint32_t out = arg(ctx, 0), values = arg(ctx, 1);
    const Quad max = lq(g, 0x300930u), zero;
    for (int left = 0x18; left != 0; left -= 4)
    {
        Quad v[8];
        for (int i = 0; i < 8; ++i)
            v[i] = pmaxh(pminh(lq(g, values + i * 0x10), max), zero);
        values += 0x80;
        for (int i = 0; i < 4; ++i)
            sq(g, out + i * 0x10, ppacb(v[2 * i + 1], v[2 * i]));
        out += 0x40;
    }
    retVoid(ctx);
}
} // namespace fn_00300888

// ===== 0x300948 StartToSprChain (was 00300948_StartToSprChain.cpp) =====
// 0x300948 StartToSprChain (dec): unless +0x87C is set: for the current frame's (+0x820, 0x140 bytes each) block count (+0x6CC)
// writes a DMA chain at 0x728D40 (uncached): per block two REF tags of 0x30 quadwords (the addresses at +0x5A8 / +0x5B8
// + 4 * block), the last block's second one REFE; then with interrupts off starts the to-scratchpad channel (SADR the
// frame's +0x5A0, TADR the chain, QWC 0, CHCR 0x105), interrupts back on (tail jump to 0x326EE0) when they were
#include "decomp_d.h"
namespace fn_00300948 {
PS2X_DECOMP(0x300948, StartToSprChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const uint32_t busy = g.ld32(dec + 0x87C);
    if (busy != 0)
    {
        setReg(ctx, 2, busy);
        retVoid(ctx);
        return;
    }
    const uint32_t chain = 0x728D40u;
    uint64_t wasOn;
    {
        const Frame frame(ctx, 0x40);
        const uint32_t frameOff = g.ld32(dec + 0x820) * 0x140;
        const int32_t blocks = static_cast<int32_t>(g.ld32(frameOff + dec + 0x6CC));
        uint32_t tag = (chain & 0x0FFFFFFFu) | 0x20000000u;
        if (blocks <= 0)
        {
            setReg(ctx, 4, frameOff + dec);
            setReg(ctx, 5, 0x20000000u);
            setReg(ctx, 10, 0);
            setReg(ctx, 11, tag);
        }
        else
        {
            for (int32_t i = 0; i < blocks; ++i, tag += 0x20)
            {
                const uint32_t off = i * 4 + frameOff;
                const uint64_t last = i == blocks - 1 ? 0 : 3;
                const uint64_t a = g.ld32(dec + 0x5A8 + off) & 0x0FFFFFFFu, b = g.ld32(dec + 0x5B8 + off) & 0x0FFFFFFFu;
                g.st64(tag, (a << 32) | 0x30000000u | 0x30);        // REF 0x30
                g.st64(tag + 0x10, (b << 32) | (last << 28) | 0x30); // REF 0x30, the last REFE
                setReg(ctx, 4, dec + 0x5B8 + off);
                setReg64(ctx, 5, last << 28);
            }
            setReg(ctx, 6, 0x0FFFFFFFu);
            setReg(ctx, 7, 0x30);
            setReg(ctx, 8, 0);
            setReg(ctx, 9, 0x30000000u);
            setReg(ctx, 10, blocks);
            setReg(ctx, 11, tag);
        }
        jal(rdram, ctx, runtime, 0x326E90u);
        wasOn = reg64(ctx, 2);
        // sync
        const uint32_t entry = g.ld32(dec + 0x820) * 0x140 + dec + 0x5A0;
        const uint32_t sadr = g.ld32(entry);
        g.st32(0x1000D480u, sadr);  // D9_SADR
        g.st32(0x1000D430u, chain); // D9_TADR
        g.st32(0x1000D420u, 0);     // D9_QWC
        g.st32(0x1000D400u, 0x105); // D9_CHCR: chain, start
        setReg(ctx, 3, 0x1000D420u);
        setReg(ctx, 4, 0x1000D400u);
        setReg(ctx, 5, sadr);
        setReg(ctx, 6, entry);
        setReg(ctx, 7, 0x1000D480u);
        setReg(ctx, 8, 0x1000D430u);
        setReg(ctx, 9, 0x105);
        setReg(ctx, 10, chain);
    }
    if (wasOn != 0)
    {
        tailJump(ctx, 0x326EE0u);
        return;
    }
    retVoid(ctx);
}
} // namespace fn_00300948

// ===== 0x300AC8 MpegPutLuma (was 00300ac8_MpegPutLuma.cpp) =====
// 0x300AC8 MpegPutLuma (motion): copies 16-pixel luma rows (from offset bytes into src, running on into next) to the
// destination as halfwords, the +8 rows, then (sources 0x80 on) the +0xC rows
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00300ac8 {
PS2X_DECOMP(0x300AC8, MpegPutLuma, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = mo.rows;
    const uint32_t shift = mtsab(ctx, mo.offset);
    auto pass = [&] {
        do
        {
            const Quad row = qfsrv(lq(g, next), lq(g, src), shift);
            --rows;
            src += stride;
            next += stride;
            sq(g, out, pextlb(row));
            sq(g, out + 0x10, pextub(row));
            out += stride * 2;
        } while (rows > 0);
    };
    pass();
    for (bool first = true;; first = false)
    {
        src += 0x80;
        next += 0x80;
        rows = static_cast<int32_t>(g.ld32(m + 0xC));
        if (!first || rows == 0)
            break;
        pass();
    }
    retVoid(ctx);
}
} // namespace fn_00300ac8

// ===== 0x300B40 MpegPutChroma (was 00300b40_MpegPutChroma.cpp) =====
// 0x300B40 MpegPutChroma (motion): copies 8-pixel chroma rows (offset bytes into the 16 at src and next, wrapping round) to
// the destination as halfwords
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00300b40 {
PS2X_DECOMP(0x300B40, MpegPutChroma, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = 0;
    const uint32_t shift = mtsab(ctx, mo.offset);
    auto pass = [&] {
        do
        {
            const Quad pair = ldPair(g, src, next);
            sq(g, out, pextlb(qfsrv(pair, pair, shift)));
            --rows;
            src += stride;
            out += stride * 2;
            next += stride;
        } while (rows > 0);
    };
    for (bool firstHalf = true;; firstHalf = false)
    {
        rows = static_cast<int32_t>(g.ld32(m + 8));
        pass();
        for (bool firstPart = true;; firstPart = false)
        {
            src += 0x140;
            next += 0x140;
            rows = static_cast<int32_t>(g.ld32(m + 0xC));
            if (!firstPart || rows == 0)
                break;
            pass();
        }
        out = g.ld32(m) + 0x80;
        src = g.ld32(m + 0x14) + 0x40;
        next = g.ld32(m + 0x18) + 0x40;
        if (!firstHalf)
            break;
    }
    retVoid(ctx);
}
} // namespace fn_00300b40

// ===== 0x300BD8 MpegPutLumaY (was 00300bd8_MpegPutLumaY.cpp) =====
// 0x300BD8 MpegPutLumaY (motion): luma with a half-pixel step down: each row the rounded average of a source row and the one
// below it; the +8 rows (none when 0), then (sources 0x80 on) the +0xC rows, carrying on from the last row read
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00300bd8 {
PS2X_DECOMP(0x300BD8, MpegPutLumaY, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = mo.rows;
    const Quad one = halves(1);
    const Quad a = lq(g, src), b = lq(g, next);
    const uint32_t shift = mtsab(ctx, mo.offset);
    const Quad first = qfsrv(b, a, shift);
    Quad lo = pextlb(first), hi = pextub(first); // the row above
    auto pass = [&] {
        do
        {
            src += stride;
            next += stride;
            const Quad row = qfsrv(lq(g, next), lq(g, src), shift);
            const Quad rowLo = pextlb(row), rowHi = pextub(row);
            --rows;
            const Quad sumLo = paddh(lo, rowLo), sumHi = paddh(hi, rowHi);
            lo = rowLo;
            hi = rowHi;
            sq(g, out, psrlh(paddh(sumLo, one), 1));
            sq(g, out + 0x10, psrlh(paddh(sumHi, one), 1));
            out += stride * 2;
        } while (rows > 0);
    };
    if (rows != 0)
        pass();
    for (bool first = true;; first = false)
    {
        src += 0x80;
        next += 0x80;
        rows = static_cast<int32_t>(g.ld32(m + 0xC));
        if (!first || rows == 0)
            break;
        pass();
    }
    retVoid(ctx);
}
} // namespace fn_00300bd8

// ===== 0x300C90 MpegPutChromaY (was 00300c90_MpegPutChromaY.cpp) =====
// 0x300C90 MpegPutChromaY (motion): chroma with a half-pixel step down (the rounded average of a row and the one below); the
// second part runs when the low 16 bits of its count are not 0
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00300c90 {
PS2X_DECOMP(0x300C90, MpegPutChromaY, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = 0;
    const Quad one = halves(1);
    const uint32_t shift = mtsab(ctx, mo.offset);
    uint32_t flags = 1; // bit 0: the second half is still to do; bit 15: in a half's first part
    Quad above;
    auto readRow = [&] {
        const Quad pair = ldPair(g, src, next);
        return pextlb(qfsrv(pair, pair, shift));
    };
    auto pass = [&] {
        do
        {
            src += stride;
            next += stride;
            const Quad row = readRow();
            --rows;
            const Quad sum = paddh(row, above);
            above = row;
            sq(g, out, psrlh(paddh(sum, one), 1));
            out += stride * 2;
        } while (rows > 0);
    };
    for (;;)
    {
        rows = static_cast<int32_t>(g.ld32(m + 8));
        above = readRow();
        flags |= 0x8000;
        if (rows != 0)
            pass();
        for (;;)
        {
            src += 0x140;
            rows = static_cast<int32_t>(g.ld32(m + 0xC));
            next += 0x140;
            const bool more = (flags & 0x8000) != 0 && (rows & 0xFFFF) != 0;
            flags &= 0x7FFF;
            if (!more)
                break;
            pass();
        }
        out = g.ld32(m) + 0x80;
        src = g.ld32(m + 0x14) + 0x40;
        next = g.ld32(m + 0x18) + 0x40;
        const bool again = (flags & 1) != 0;
        flags &= 0xFFFE;
        if (!again)
            break;
    }
    retVoid(ctx);
}
} // namespace fn_00300c90

// ===== 0x300D60 MpegPutLumaX (was 00300d60_MpegPutLumaX.cpp) =====
// 0x300D60 MpegPutLumaX (motion): luma with a half-pixel step right: each pixel the rounded average of a source pixel and the
// next one; the +8 rows, then (sources 0x80 on) the +0xC rows
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00300d60 {
PS2X_DECOMP(0x300D60, MpegPutLumaX, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = mo.rows;
    const Quad one = halves(1);
    auto pass = [&] {
        do
        {
            const Quad a = lq(g, src), b = lq(g, next);
            const uint32_t shift = mtsab(ctx, mo.offset);
            const Quad row = qfsrv(b, a, shift), after = qfsrv(a, b, shift);
            Quad lo = pextlb(row);
            --rows;
            Quad hi = pextub(row);
            mtsab(ctx, 1);
            const Quad right = qfsrv(after, row, 1); // the row one pixel on
            lo = paddh(lo, pextlb(right));
            hi = paddh(hi, pextub(right));
            sq(g, out, psrlh(paddh(lo, one), 1));
            sq(g, out + 0x10, psrlh(paddh(hi, one), 1));
            src += stride;
            next += stride;
            out += stride * 2;
        } while (rows > 0);
    };
    pass();
    for (bool first = true;; first = false)
    {
        src += 0x80;
        next += 0x80;
        rows = static_cast<int32_t>(g.ld32(m + 0xC));
        if (!first || rows == 0)
            break;
        pass();
    }
    retVoid(ctx);
}
} // namespace fn_00300d60

// ===== 0x300E10 MpegPutChromaX (was 00300e10_MpegPutChromaX.cpp) =====
// 0x300E10 MpegPutChromaX (motion): chroma with a half-pixel step right (the rounded average of a pixel and the next one)
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00300e10 {
PS2X_DECOMP(0x300E10, MpegPutChromaX, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = 0;
    const Quad one = halves(1), zero;
    auto pass = [&] {
        do
        {
            const Quad pair = ldPair(g, src, next);
            const Quad row = qfsrv(pair, pair, mtsab(ctx, mo.offset));
            const Quad here = pextlb(row);
            --rows;
            src += stride;
            next += stride;
            mtsab(ctx, 1);
            const Quad right = pextlb(qfsrv(zero, row, 1));
            sq(g, out, psrlh(paddh(paddh(here, right), one), 1));
            out += stride * 2;
        } while (rows > 0);
    };
    for (bool firstHalf = true;; firstHalf = false)
    {
        rows = static_cast<int32_t>(g.ld32(m + 8));
        pass();
        for (bool firstPart = true;; firstPart = false)
        {
            src += 0x140;
            next += 0x140;
            rows = static_cast<int32_t>(g.ld32(m + 0xC));
            if (!firstPart || rows == 0)
                break;
            pass();
        }
        out = g.ld32(m) + 0x80;
        src = g.ld32(m + 0x14) + 0x40;
        next = g.ld32(m + 0x18) + 0x40;
        if (!firstHalf)
            break;
    }
    retVoid(ctx);
}
} // namespace fn_00300e10

// ===== 0x300EC8 MpegPutLumaXY (was 00300ec8_MpegPutLumaXY.cpp) =====
// 0x300EC8 MpegPutLumaXY (motion): luma with a half-pixel step right and down: each pixel the rounded average of four (+2, >>2);
// the +8 rows (none when 0), then (sources 0x80 on) the +0xC rows, carrying on from the last row read
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00300ec8 {
PS2X_DECOMP(0x300EC8, MpegPutLumaXY, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = mo.rows;
    const Quad two = halves(2);
    // a source row plus itself one pixel on, as two halves of eight halfwords
    auto pairSum = [&](Quad &lo, Quad &hi) {
        const Quad a = lq(g, src), b = lq(g, next);
        const uint32_t shift = mtsab(ctx, mo.offset);
        const Quad row = qfsrv(b, a, shift), after = qfsrv(a, b, shift);
        lo = pextlb(row);
        hi = pextub(row);
        mtsab(ctx, 1);
        const Quad right = qfsrv(after, row, 1);
        lo = paddh(lo, pextlb(right));
        hi = paddh(hi, pextub(right));
    };
    Quad lo, hi; // the row above
    pairSum(lo, hi);
    auto pass = [&] {
        do
        {
            src += stride;
            next += stride;
            Quad rowLo, rowHi;
            pairSum(rowLo, rowHi);
            --rows;
            const Quad sumLo = paddh(lo, rowLo), sumHi = paddh(hi, rowHi);
            lo = rowLo;
            hi = rowHi;
            sq(g, out, psrlh(paddh(sumLo, two), 2));
            sq(g, out + 0x10, psrlh(paddh(sumHi, two), 2));
            out += stride * 2;
        } while (rows > 0);
    };
    if (rows != 0)
        pass();
    for (bool first = true;; first = false)
    {
        src += 0x80;
        next += 0x80;
        rows = static_cast<int32_t>(g.ld32(m + 0xC));
        if (!first || rows == 0)
            break;
        pass();
    }
    retVoid(ctx);
}
} // namespace fn_00300ec8

// ===== 0x300FC0 MpegPutChromaXY (was 00300fc0_MpegPutChromaXY.cpp) =====
// 0x300FC0 MpegPutChromaXY (motion): chroma with a half-pixel step right and down (the average of four, +2 >> 2); the row
// pointers step in turn (src after reading, next before); the second part runs when the low 16 bits of its count are
// not 0
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00300fc0 {
PS2X_DECOMP(0x300FC0, MpegPutChromaXY, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = 0;
    const Quad two = halves(2), zero;
    uint32_t flags = 1; // bit 0: the second half is still to do; bit 15: in a half's first part
    Quad above;
    // a source row plus itself one pixel on (eight halfwords); src steps on after the loads
    auto rowSum = [&] {
        const Quad pair = ldPair(g, src, next);
        const Quad row = qfsrv(pair, pair, mtsab(ctx, mo.offset));
        const Quad here = pextlb(row);
        src += stride;
        mtsab(ctx, 1);
        return paddh(here, pextlb(qfsrv(zero, row, 1)));
    };
    auto pass = [&] {
        do
        {
            next += stride;
            const Quad row = rowSum();
            --rows;
            const Quad sum = paddh(row, above);
            above = row;
            sq(g, out, psrlh(paddh(sum, two), 2));
            out += stride * 2;
        } while (rows > 0);
    };
    for (;;)
    {
        rows = static_cast<int32_t>(g.ld32(m + 8));
        flags |= 0x8000;
        above = rowSum();
        if (rows != 0)
            pass();
        for (;;)
        {
            src += 0x140;
            rows = static_cast<int32_t>(g.ld32(m + 0xC));
            next += 0x140;
            const bool more = (flags & 0x8000) != 0 && (rows & 0xFFFF) != 0;
            flags &= 0x7FFF;
            if (!more)
                break;
            pass();
        }
        out = g.ld32(m) + 0x80;
        src = g.ld32(m + 0x14) + 0x40;
        next = g.ld32(m + 0x18) + 0x40;
        const bool again = (flags & 1) != 0;
        flags &= 0xFFFE;
        if (!again)
            break;
    }
    retVoid(ctx);
}
} // namespace fn_00300fc0

// ===== 0x3010C0 MpegAvgLuma (was 003010c0_MpegAvgLuma.cpp) =====
// 0x3010C0 MpegAvgLuma (motion): averages 16-pixel luma rows into the destination halfwords ((old + new + 1) >> 1); the +8 rows,
// then (sources 0x80 on) the +0xC rows
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_003010c0 {
PS2X_DECOMP(0x3010C0, MpegAvgLuma, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = mo.rows;
    const uint32_t shift = mtsab(ctx, mo.offset);
    auto pass = [&] {
        do
        {
            const Quad row = qfsrv(lq(g, next), lq(g, src), shift);
            const Quad lo = paddh(lq(g, out), pextlb(row)), hi = paddh(lq(g, out + 0x10), pextub(row));
            const Quad one = halves(1);
            sq(g, out, psrlh(paddh(lo, one), 1));
            sq(g, out + 0x10, psrlh(paddh(hi, one), 1));
            --rows;
            src += stride;
            out += stride * 2;
            next += stride;
        } while (rows > 0);
    };
    pass();
    for (bool first = true;; first = false)
    {
        src += 0x80;
        next += 0x80;
        rows = static_cast<int32_t>(g.ld32(m + 0xC));
        if (!first || rows == 0)
            break;
        pass();
    }
    retVoid(ctx);
}
} // namespace fn_003010c0

// ===== 0x301160 MpegAvgChroma (was 00301160_MpegAvgChroma.cpp) =====
// 0x301160 MpegAvgChroma (motion): averages 8-pixel chroma rows into the destination halfwords, rounding up only above 0
// ((old + new + (sum > 0)) >> 1)
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00301160 {
PS2X_DECOMP(0x301160, MpegAvgChroma, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = 0;
    const uint32_t shift = mtsab(ctx, mo.offset);
    auto pass = [&] {
        do
        {
            const Quad pair = ldPair(g, src, next);
            const Quad row = pextlb(qfsrv(pair, pair, shift));
            --rows;
            src += stride;
            next += stride;
            const Quad sum = paddh(row, lq(g, out));
            sq(g, out, psrlh(paddh(sum, positiveBits(sum)), 1));
            out += stride * 2;
        } while (rows > 0);
    };
    for (bool firstHalf = true;; firstHalf = false)
    {
        rows = static_cast<int32_t>(g.ld32(m + 8));
        pass();
        for (bool firstPart = true;; firstPart = false)
        {
            src += 0x140;
            next += 0x140;
            rows = static_cast<int32_t>(g.ld32(m + 0xC));
            if (!firstPart || rows == 0)
                break;
            pass();
        }
        out = g.ld32(m) + 0x80;
        src = g.ld32(m + 0x14) + 0x40;
        next = g.ld32(m + 0x18) + 0x40;
        if (!firstHalf)
            break;
    }
    retVoid(ctx);
}
} // namespace fn_00301160

// ===== 0x301210 MpegAvgLumaY (was 00301210_MpegAvgLumaY.cpp) =====
// 0x301210 MpegAvgLumaY (motion): MpegPutLumaY's rows averaged into the destination: the low eight pixels round up ((old + new +
// 1) >> 1), the high eight round up only above 0 (as the game does it)
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00301210 {
PS2X_DECOMP(0x301210, MpegAvgLumaY, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = mo.rows;
    const Quad one = halves(1);
    const Quad a = lq(g, src), b = lq(g, next);
    const uint32_t shift = mtsab(ctx, mo.offset);
    const Quad first = qfsrv(b, a, shift);
    Quad lo = pextlb(first), hi = pextub(first); // the row above
    auto pass = [&] {
        do
        {
            src += stride;
            next += stride;
            const Quad row = qfsrv(lq(g, next), lq(g, src), shift);
            const Quad rowLo = pextlb(row), rowHi = pextub(row);
            --rows;
            Quad newLo = paddh(lo, rowLo), newHi = paddh(hi, rowHi);
            lo = rowLo;
            hi = rowHi;
            newLo = psrlh(paddh(newLo, one), 1);
            newHi = psrlh(paddh(newHi, one), 1);
            newLo = paddh(newLo, lq(g, out));
            newHi = paddh(newHi, lq(g, out + 0x10));
            sq(g, out, psrlh(paddh(newLo, one), 1));
            sq(g, out + 0x10, psrlh(paddh(newHi, positiveBits(newHi)), 1));
            out += stride * 2;
        } while (rows > 0);
    };
    if (rows != 0)
        pass();
    for (bool first = true;; first = false)
    {
        src += 0x80;
        next += 0x80;
        rows = static_cast<int32_t>(g.ld32(m + 0xC));
        if (!first || rows == 0)
            break;
        pass();
    }
    retVoid(ctx);
}
} // namespace fn_00301210

// ===== 0x3012F0 MpegAvgChromaY (was 003012f0_MpegAvgChromaY.cpp) =====
// 0x3012F0 MpegAvgChromaY (motion): MpegPutChromaY's rows averaged into the destination, rounding up only above 0
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_003012f0 {
PS2X_DECOMP(0x3012F0, MpegAvgChromaY, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = 0;
    const Quad one = halves(1);
    const uint32_t shift = mtsab(ctx, mo.offset);
    uint32_t flags = 1; // bit 0: the second half is still to do; bit 15: in a half's first part
    Quad above;
    auto readRow = [&] {
        const Quad pair = ldPair(g, src, next);
        return pextlb(qfsrv(pair, pair, shift));
    };
    auto pass = [&] {
        do
        {
            src += stride;
            next += stride;
            const Quad row = readRow();
            --rows;
            const Quad sum = paddh(row, above);
            above = row;
            const Quad v = paddh(psrlh(paddh(sum, one), 1), lq(g, out));
            sq(g, out, psrlh(paddh(v, positiveBits(v)), 1));
            out += stride * 2;
        } while (rows > 0);
    };
    for (;;)
    {
        rows = static_cast<int32_t>(g.ld32(m + 8));
        above = readRow();
        flags |= 0x8000;
        if (rows != 0)
            pass();
        for (;;)
        {
            src += 0x140;
            rows = static_cast<int32_t>(g.ld32(m + 0xC));
            next += 0x140;
            const bool more = (flags & 0x8000) != 0 && (rows & 0xFFFF) != 0;
            flags &= 0x7FFF;
            if (!more)
                break;
            pass();
        }
        out = g.ld32(m) + 0x80;
        src = g.ld32(m + 0x14) + 0x40;
        next = g.ld32(m + 0x18) + 0x40;
        const bool again = (flags & 1) != 0;
        flags &= 0xFFFE;
        if (!again)
            break;
    }
    retVoid(ctx);
}
} // namespace fn_003012f0

// ===== 0x3013D8 MpegAvgLumaX (was 003013d8_MpegAvgLumaX.cpp) =====
// 0x3013D8 MpegAvgLumaX (motion): MpegPutLumaX's rows averaged into the destination: the low eight pixels round up ((old + new +
// 1) >> 1), the high eight round up only above 0 (as the game does it)
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_003013d8 {
PS2X_DECOMP(0x3013D8, MpegAvgLumaX, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = mo.rows;
    const Quad one = halves(1);
    auto pass = [&] {
        do
        {
            const Quad a = lq(g, src), b = lq(g, next);
            const uint32_t shift = mtsab(ctx, mo.offset);
            const Quad row = qfsrv(b, a, shift), after = qfsrv(a, b, shift);
            Quad lo = pextlb(row);
            --rows;
            Quad hi = pextub(row);
            mtsab(ctx, 1);
            const Quad right = qfsrv(after, row, 1);
            lo = psrlh(paddh(paddh(lo, pextlb(right)), one), 1);
            hi = psrlh(paddh(paddh(hi, pextub(right)), one), 1);
            lo = paddh(lo, lq(g, out));
            hi = paddh(hi, lq(g, out + 0x10));
            sq(g, out, psrlh(paddh(lo, one), 1));
            sq(g, out + 0x10, psrlh(paddh(hi, positiveBits(hi)), 1));
            src += stride;
            next += stride;
            out += stride * 2;
        } while (rows > 0);
    };
    pass();
    for (bool first = true;; first = false)
    {
        src += 0x80;
        next += 0x80;
        rows = static_cast<int32_t>(g.ld32(m + 0xC));
        if (!first || rows == 0)
            break;
        pass();
    }
    retVoid(ctx);
}
} // namespace fn_003013d8

// ===== 0x3014B0 MpegAvgChromaX (was 003014b0_MpegAvgChromaX.cpp) =====
// 0x3014B0 MpegAvgChromaX (motion): MpegPutChromaX's rows averaged into the destination, rounding up only above 0
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_003014b0 {
PS2X_DECOMP(0x3014B0, MpegAvgChromaX, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = 0;
    const Quad one = halves(1), zero;
    auto pass = [&] {
        do
        {
            const Quad pair = ldPair(g, src, next);
            const Quad row = qfsrv(pair, pair, mtsab(ctx, mo.offset));
            const Quad here = pextlb(row);
            --rows;
            src += stride;
            next += stride;
            mtsab(ctx, 1);
            const Quad right = pextlb(qfsrv(zero, row, 1));
            const Quad v = paddh(psrlh(paddh(paddh(here, right), one), 1), lq(g, out));
            sq(g, out, psrlh(paddh(v, positiveBits(v)), 1));
            out += stride * 2;
        } while (rows > 0);
    };
    for (bool firstHalf = true;; firstHalf = false)
    {
        rows = static_cast<int32_t>(g.ld32(m + 8));
        pass();
        for (bool firstPart = true;; firstPart = false)
        {
            src += 0x140;
            next += 0x140;
            rows = static_cast<int32_t>(g.ld32(m + 0xC));
            if (!firstPart || rows == 0)
                break;
            pass();
        }
        out = g.ld32(m) + 0x80;
        src = g.ld32(m + 0x14) + 0x40;
        next = g.ld32(m + 0x18) + 0x40;
        if (!firstHalf)
            break;
    }
    retVoid(ctx);
}
} // namespace fn_003014b0

// ===== 0x301580 MpegAvgLumaXY (was 00301580_MpegAvgLumaXY.cpp) =====
// 0x301580 MpegAvgLumaXY (motion): MpegPutLumaXY's rows averaged into the destination ((old + new + 1) >> 1); the four-pixel
// average rounds with +2 on the first row only: the loop sets that register to 1 for the averaging and keeps it (as the
// game does it, +1 from the second row on)
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00301580 {
PS2X_DECOMP(0x301580, MpegAvgLumaXY, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = mo.rows;
    Quad round = halves(2);
    auto pairSum = [&](Quad &lo, Quad &hi) {
        const Quad a = lq(g, src), b = lq(g, next);
        const uint32_t shift = mtsab(ctx, mo.offset);
        const Quad row = qfsrv(b, a, shift), after = qfsrv(a, b, shift);
        lo = pextlb(row);
        hi = pextub(row);
        mtsab(ctx, 1);
        const Quad right = qfsrv(after, row, 1);
        lo = paddh(lo, pextlb(right));
        hi = paddh(hi, pextub(right));
    };
    Quad lo, hi; // the row above
    pairSum(lo, hi);
    auto pass = [&] {
        do
        {
            src += stride;
            next += stride;
            Quad rowLo, rowHi;
            pairSum(rowLo, rowHi);
            --rows;
            Quad newLo = paddh(lo, rowLo), newHi = paddh(hi, rowHi);
            lo = rowLo;
            hi = rowHi;
            newLo = psrlh(paddh(newLo, round), 2);
            newHi = psrlh(paddh(newHi, round), 2);
            newLo = paddh(newLo, lq(g, out));
            newHi = paddh(newHi, lq(g, out + 0x10));
            round = halves(1);
            sq(g, out, psrlh(paddh(newLo, round), 1));
            sq(g, out + 0x10, psrlh(paddh(newHi, round), 1));
            out += stride * 2;
        } while (rows > 0);
    };
    if (rows != 0)
        pass();
    for (bool first = true;; first = false)
    {
        src += 0x80;
        next += 0x80;
        rows = static_cast<int32_t>(g.ld32(m + 0xC));
        if (!first || rows == 0)
            break;
        pass();
    }
    retVoid(ctx);
}
} // namespace fn_00301580

// ===== 0x3016A0 MpegAvgChromaXY (was 003016a0_MpegAvgChromaXY.cpp) =====
// 0x3016A0 MpegAvgChromaXY (motion): MpegPutChromaXY's rows averaged into the destination, rounding up only above 0
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_003016a0 {
PS2X_DECOMP(0x3016A0, MpegAvgChromaXY, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const Motion mo(g, m);
    uint32_t out = mo.dst, src = mo.src, next = mo.src2;
    const uint32_t stride = mo.stride;
    int32_t rows = 0;
    const Quad two = halves(2), zero;
    uint32_t flags = 1; // bit 0: the second half is still to do; bit 15: in a half's first part
    Quad above;
    auto rowSum = [&] {
        const Quad pair = ldPair(g, src, next);
        const Quad row = qfsrv(pair, pair, mtsab(ctx, mo.offset));
        const Quad here = pextlb(row);
        src += stride;
        mtsab(ctx, 1);
        return paddh(here, pextlb(qfsrv(zero, row, 1)));
    };
    auto pass = [&] {
        do
        {
            next += stride;
            const Quad row = rowSum();
            --rows;
            const Quad sum = paddh(row, above);
            above = row;
            const Quad v = paddh(psrlh(paddh(sum, two), 2), lq(g, out));
            sq(g, out, psrlh(paddh(v, positiveBits(v)), 1));
            out += stride * 2;
        } while (rows > 0);
    };
    for (;;)
    {
        rows = static_cast<int32_t>(g.ld32(m + 8));
        flags |= 0x8000;
        above = rowSum();
        if (rows != 0)
            pass();
        for (;;)
        {
            src += 0x140;
            rows = static_cast<int32_t>(g.ld32(m + 0xC));
            next += 0x140;
            const bool more = (flags & 0x8000) != 0 && (rows & 0xFFFF) != 0;
            flags &= 0x7FFF;
            if (!more)
                break;
            pass();
        }
        out = g.ld32(m) + 0x80;
        src = g.ld32(m + 0x14) + 0x40;
        next = g.ld32(m + 0x18) + 0x40;
        const bool again = (flags & 1) != 0;
        flags &= 0xFFFE;
        if (!again)
            break;
    }
    retVoid(ctx);
}
} // namespace fn_003016a0

// ===== 0x3017B8 StartFromIpuDma (was 003017b8_StartFromIpuDma.cpp) =====
// 0x3017B8 StartFromIpuDma (addr, size): with interrupts off, DMA channel 8 (from IPU) gets MADR = addr's physical address (top
// nibble 7, the scratchpad, kept as bit 31), QWC = size / 16 and CHCR = 0x100 (start); interrupts back on (tail jump
// to 0x326EE0) when they were
#include "decomp_d.h"
namespace fn_003017b8 {
PS2X_DECOMP(0x3017B8, StartFromIpuDma, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t addr = arg(ctx, 0), size = arg(ctx, 1);
    uint64_t wasOn;
    {
        const Frame frame(ctx, 0x30);
        jal(rdram, ctx, runtime, 0x326E90u);
        wasOn = reg64(ctx, 2);
        const uint32_t madr = (addr >> 28) == 7 ? (addr & 0x0FFFFFFFu) | 0x80000000u : addr & 0x0FFFFFFFu;
        g.st32(0x1000B010u, madr);
        g.st32(0x1000B020u, static_cast<uint32_t>(static_cast<int32_t>(size) >> 4));
        g.st32(0x1000B000u, 0x100);
    }
    setReg(ctx, 4, static_cast<uint32_t>(static_cast<int32_t>(size) >> 4));
    setReg64(ctx, 5, wasOn);
    setReg(ctx, 2, 0x1000B000u);
    setReg(ctx, 3, 0x100);
    if (wasOn != 0)
    {
        tailJump(ctx, 0x326EE0u);
        return;
    }
    retVoid(ctx);
}
} // namespace fn_003017b8

// ===== 0x301858 MpegReadSliceHeader (was 00301858_MpegReadSliceHeader.cpp) =====
// 0x301858 MpegReadSliceHeader (dec, a1, mbAddressOut, flagOut, predictors) (_sceMpegSlice): dec +0x12C = 0, 0x302968(dec); skips bytes
// (0x302800(dec, 8)) until the next 24 bits (0x300570) are a start code prefix (1) or the data ended (+0x878); a slice code
// (32 bits) outside 0x101..0x1AF is reported (0x2FDDC8, "slice_start_code(0x%08x) out of range") and gives 2; else
// 0x302960(dec), +0x1C4 = the 5-bit quantiser scale, extra slice information bytes are skipped, the address increment
// 0x300028(dec) goes to *flagOut; when +0x12C was set meanwhile an error is reported (0x2FDD70) and 1 returned; else
// *mbAddressOut = (row - 1) * width (+0x13C) + increment - 1, *flagOut = 1, +0x1C0 = 1, the 8 predictor words are cleared
// and 0 is returned
#include "decomp_d.h"
namespace fn_00301858 {
PS2X_DECOMP(0x301858, MpegReadSliceHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t dec = arg(ctx, 0), mbAddressOut = arg(ctx, 2), flagOut = arg(ctx, 3), predictors = arg(ctx, 4);
    g.st32(dec + 0x12C, 0);
    jal(rdram, ctx, runtime, 0x302968u, {dec});
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x300570u, {dec, 0x18});
        if (reg64(ctx, 2) == 1 || g.ld32(dec + 0x878) != 0)
            break;
        jal(rdram, ctx, runtime, 0x302800u, {dec, 8});
    }
    jal(rdram, ctx, runtime, 0x300570u, {dec, 0x20});
    const uint64_t code = reg64(ctx, 2);
    if (static_cast<uint32_t>(code) - 0x101u >= 0xAFu)
    {
        setReg64(ctx, 6, code);
        jal(rdram, ctx, runtime, 0x2FDDC8u, {dec, 0x6B0918u});
        ret(ctx, 2);
        return;
    }
    jal(rdram, ctx, runtime, 0x302960u, {dec});
    g.st32(dec + 0x1C4, jal(rdram, ctx, runtime, 0x300488u, {dec, 5}));
    jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
    if (reg64(ctx, 2) != 0)
    {
        jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
        jal(rdram, ctx, runtime, 0x302800u, {dec, 7});
        for (;;)
        {
            jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
            if (reg64(ctx, 2) == 0)
                break;
            jal(rdram, ctx, runtime, 0x302800u, {dec, 8});
        }
    }
    jal(rdram, ctx, runtime, 0x300028u, {dec});
    const uint64_t increment = reg64(ctx, 2);
    g.st32(flagOut, static_cast<uint32_t>(increment));
    if (g.ld32(dec + 0x12C) != 0)
    {
        setReg64(ctx, 6, increment);
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0940u});
        ret(ctx, 1);
        return;
    }
    const uint32_t row = (static_cast<uint32_t>(code) & 0xFF) - 1;
    g.st32(mbAddressOut, row * g.ld32(dec + 0x13C) + static_cast<uint32_t>(increment) - 1);
    g.st32(flagOut, 1);
    g.st32(dec + 0x1C0, 1);
    for (uint32_t i = 0; i < 8; ++i)
        g.st32(predictors + i * 4, 0);
    ret(ctx, 0);
}
} // namespace fn_00301858

// ===== 0x3019F8 MpegSetupFrameBuffers (was 003019f8_MpegSetupFrameBuffers.cpp) =====
// 0x3019F8 MpegSetupFrameBuffers (mp) (libmpeg): the decoder (mp +0x40) gets default sequence values when it has none (+0x858 = 0); its size in
// macroblocks (+0x13C, +0x140; field pictures round the height to 32) gives width / height in pixels; nothing more when mp
// +0 / +4 already hold them; else they are stored, the buffer is reset (0x2F9C58(dec + 0x118)) and three frames of
// width * height * 1.5 bytes allocated (0x2F9C68(dec, buffer, size, 0x40): +0x10C, +0x110, +0x114); in output mode 0
// (+0x87C) their uncached addresses, in mode 1 the plain ones, go to the luma / chroma block pointers (+0x1F8 ...); every
// block gets its width, height, width / 16 and height / 16 (chroma: half height and height / 32); returns dec + 0x538
#include "decomp_d.h"
namespace fn_003019f8 {
PS2X_DECOMP(0x3019F8, MpegSetupFrameBuffers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t mp = arg(ctx, 0);
    const uint32_t dec = g.ld32(mp + 0x40);
    const uint32_t haveSeq = g.ld32(dec + 0x858);
    if (haveSeq == 0)
    {
        g.st32(dec + 0x184, 3);
        g.st32(dec + 0x18C, 1);
        g.st32(dec + 0x154, 5);
        g.st32(dec + 0x14C, 1);
        g.st32(dec + 0x150, 1);
        g.st32(dec + 0x198, 1);
    }
    g.st32(dec + 0x13C, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(dec + 0x134) + 0xF) >> 4));
    uint32_t mbHeight;
    if (haveSeq != 0 && g.ld32(dec + 0x14C) == 0)
        mbHeight = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(dec + 0x138) + 0x1F) >> 5) << 1;
    else
        mbHeight = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(dec + 0x138) + 0xF) >> 4);
    g.st32(dec + 0x140, mbHeight);
    const uint32_t height = mbHeight << 4;
    const uint32_t width = g.ld32(dec + 0x13C) << 4;
    if (width == g.ld32(mp) && height == g.ld32(mp + 4))
    {
        ret(ctx, height);
        return;
    }
    const uint32_t buffer = dec + 0x118;
    g.st32(mp, width);
    g.st32(mp + 4, height);
    const uint32_t size = (width * (height * 0x180)) >> 8;
    jal(rdram, ctx, runtime, 0x2F9C58u, {buffer});
    const uint32_t frame0 = jal(rdram, ctx, runtime, 0x2F9C68u, {dec, buffer, size, 0x40});
    g.st32(dec + 0x10C, frame0);
    const uint32_t frame1 = jal(rdram, ctx, runtime, 0x2F9C68u, {dec, buffer, size, 0x40});
    g.st32(dec + 0x110, frame1);
    const uint32_t frame2 = jal(rdram, ctx, runtime, 0x2F9C68u, {dec, buffer, size, 0x40});
    g.st32(dec + 0x114, frame2);
    const uint32_t mode = g.ld32(dec + 0x87C);
    auto chromaOffset = [&](int32_t pixels) {
        return static_cast<uint32_t>((pixels > -1 ? pixels : pixels + 0x1FF) >> 9) * 0x180u;
    };
    if (mode == 0 || mode == 1)
    {
        uint32_t a = g.ld32(dec + 0x10C), b = g.ld32(dec + 0x110), c = frame2;
        if (mode == 0)
        {
            a = (a & 0x0FFFFFFFu) | 0x20000000u; // uncached
            b = (b & 0x0FFFFFFFu) | 0x20000000u;
            c = (c & 0x0FFFFFFFu) | 0x20000000u;
        }
        const uint32_t q = chromaOffset(static_cast<int32_t>(g.ld32(mp) * g.ld32(mp + 4)));
        g.st32(dec + 0x1F8, a);
        g.st32(dec + 0x260, b);
        g.st32(dec + 0x330, a);
        g.st32(dec + 0x398, b);
        g.st32(dec + 0x2C8, c);
        g.st32(dec + 0x400, c);
        g.st32(dec + 0x468, a + q);
        g.st32(dec + 0x4D0, b + q);
        g.st32(dec + 0x538, c + q);
    }
    const uint32_t mbW = static_cast<uint32_t>(static_cast<int32_t>(width) >> 4);
    const uint32_t mbH = static_cast<uint32_t>(static_cast<int32_t>(height) >> 4);
    const int32_t rounded = static_cast<int32_t>(height + (height >> 31));
    const uint32_t halfH = static_cast<uint32_t>(rounded >> 1), chromaMbH = static_cast<uint32_t>(rounded >> 5);
    for (uint32_t block : {0x1F8u, 0x260u, 0x2C8u})
    {
        g.st32(dec + block + 4, width);
        g.st32(dec + block + 8, height);
        g.st32(dec + block + 0xC, mbW);
        g.st32(dec + block + 0x10, mbH);
    }
    for (uint32_t block : {0x330u, 0x398u, 0x400u, 0x468u, 0x4D0u, 0x538u})
    {
        g.st32(dec + block + 4, width);
        g.st32(dec + block + 8, halfH);
        g.st32(dec + block + 0xC, mbW);
        g.st32(dec + block + 0x10, chromaMbH);
    }
    ret(ctx, dec + 0x538);
}
} // namespace fn_003019f8

// ===== 0x301D10 ReadSequenceHeader (was 00301d10_ReadSequenceHeader.cpp) =====
// 0x301D10 ReadSequenceHeader (dec): +0xE8 = 0; 32 bits (0x300488): horizontal / vertical size (+0x134 / +0x138, an error 0x2FDD70 from
// 2801 lines); 30 more: bit rate (+0x144) and vbv size (+0x148); the intra and non-intra matrix flags (+0x850 / +0x854):
// set, SETIQ reads the matrix from the stream, else the default one at 0x686800 / 0x686840 goes to the IPU by DMA
// around the input callback's 2 / 3 messages (0x2F99A8); then the extensions (0x3025F8) and 0x3019F8(+0x868)
#include "decomp_d.h"
namespace fn_00301d10 {
PS2X_DECOMP(0x301D10, ReadSequenceHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t scratch = frame.at(0);
    auto loadDefault = [&](uint32_t table, uint32_t cmd) { // the default matrix: by DMA to the IPU, then SETIQ
        g.st32(scratch, 2);
        jal(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868), scratch});
        jal(rdram, ctx, runtime, 0x3027C8u, {dec});
        g.st32(0x10002000u, 0); // BCLR
        jal(rdram, ctx, runtime, 0x3027C8u, {dec});
        jal(rdram, ctx, runtime, 0x326E90u);
        const uint64_t wasOn = reg64(ctx, 2);
        g.st32(0x1000B410u, table & 0x0FFFFFFFu);
        g.st32(0x1000B420u, 4);
        g.st32(0x1000B400u, 0x101);
        setReg(ctx, 4, 0x101);
        setReg(ctx, 5, 0x1000B420u);
        if (wasOn != 0)
            jal(rdram, ctx, runtime, 0x326EE0u);
        g.st32(0x10002000u, cmd);
        g.st32(dec + 0x82C, 0x50000000u);
        g.st32(dec + 0x828, 1);
        jal(rdram, ctx, runtime, 0x3027C8u, {dec});
        g.st32(scratch, 3);
        jal(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868), scratch});
    };
    auto loadStream = [&](uint32_t cmd) { // the matrix follows in the stream: SETIQ reads it
        jal(rdram, ctx, runtime, 0x3027C8u, {dec});
        g.st32(0x10002000u, cmd);
        g.st32(dec + 0x82C, 0x50000000u);
        g.st32(dec + 0x828, 1);
        jal(rdram, ctx, runtime, 0x3027C8u, {dec, 1});
    };
    g.st32(dec + 0xE8, 0);
    const uint32_t size = jal(rdram, ctx, runtime, 0x300488u, {dec, 0x20});
    const uint32_t height = (size >> 8) & 0xFFF;
    g.st32(dec + 0x134, size >> 20);
    g.st32(dec + 0x138, height);
    if (static_cast<int32_t>(height) >= 0xAF1)
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0968u});
    const uint32_t rate = jal(rdram, ctx, runtime, 0x300488u, {dec, 0x1E});
    g.st32(dec + 0x144, rate >> 12);
    g.st32(dec + 0x148, (rate >> 1) & 0x3FF);
    jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
    uint64_t flag = reg64(ctx, 2);
    g.st32(dec + 0x850, static_cast<uint32_t>(flag));
    if (flag != 0)
        loadStream(0x50000000u);
    else
        loadDefault(0x686800u, 0x50000000u);
    jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
    flag = reg64(ctx, 2);
    g.st32(dec + 0x854, static_cast<uint32_t>(flag));
    if (flag != 0)
        loadStream(0x58000000u);
    else
        loadDefault(0x686840u, 0x58000000u);
    jal(rdram, ctx, runtime, 0x3025F8u, {dec});
    jal(rdram, ctx, runtime, 0x3019F8u, {g.ld32(dec + 0x868)});
    retVoid(ctx);
}
} // namespace fn_00301d10

// ===== 0x301FC0 StartPicture (was 00301fc0_StartPicture.cpp) =====
// 0x301FC0 StartPicture (r): +0xFC = 0, +0x864 = 1, +0x85C = +0x860 + 1; reads fields of 1, 5, 6, 1, 6, 6 bits (dropped), +0x1B4 = 1 bit,
// +0x1B8 = 1 bit (bit reader 0x300488), then goes on in 0x3025F8(r) (a tail call)
#include "decomp_d.h"
namespace fn_00301fc0 {
PS2X_DECOMP(0x301FC0, StartPicture, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = arg(ctx, 0);
    auto bits = [&](uint32_t n) { return jal(rdram, ctx, runtime, 0x300488u, {r, n}); };
    g.st32(r + 0xFC, 0);
    const uint32_t pictures = g.ld32(r + 0x860);
    g.st32(r + 0x864, 1);
    g.st32(r + 0x85C, pictures + 1);
    for (uint32_t n : {1u, 5u, 6u, 1u, 6u, 6u})
        bits(n);
    g.st32(r + 0x1B4, bits(1));
    g.st32(r + 0x1B8, bits(1));
    setReg(ctx, 4, r);
    tailJump(ctx, 0x3025F8u);
}
} // namespace fn_00301fc0

// ===== 0x302060 ReadPictureHeader (was 00302060_ReadPictureHeader.cpp) =====
// 0x302060 ReadPictureHeader (dec): MPEG picture header (0x300488 reads n bits): temporal reference (10), type (3, +0x160), vbv delay (16); for P and B
// pictures full_pel / f_code forward (+0x164, +0x168), for B backward (+0x16C, +0x170); skips the extra information
// (0x302800(dec, 8) while a 1 bit comes), then the extensions (0x3025F8); the picture's frame number +0x1BC = +0x85C +
// the reference (+0x400 when the reference is negative and +0x864 was 0 for a non-B picture; +0x864 cleared for a non-B
// picture with a reference), and the highest one so far (+0x860) is kept and returned
#include "decomp_d.h"
namespace fn_00302060 {
PS2X_DECOMP(0x302060, ReadPictureHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t dec = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x300488u, {dec, 10u});
    const uint64_t ref = reg64(ctx, 2);
    g.st32(dec + 0x160, jal(rdram, ctx, runtime, 0x300488u, {dec, 3u}));
    jal(rdram, ctx, runtime, 0x300488u, {dec, 16u});
    uint32_t type = g.ld32(dec + 0x160);
    if (type - 2 < 2)
    {
        g.st32(dec + 0x164, jal(rdram, ctx, runtime, 0x300488u, {dec, 1u}));
        g.st32(dec + 0x168, jal(rdram, ctx, runtime, 0x300488u, {dec, 3u}));
        type = g.ld32(dec + 0x160);
    }
    if (type == 3)
    {
        g.st32(dec + 0x16C, jal(rdram, ctx, runtime, 0x300488u, {dec, 1u}));
        g.st32(dec + 0x170, jal(rdram, ctx, runtime, 0x300488u, {dec, 3u}));
    }
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x300488u, {dec, 1u});
        if (reg64(ctx, 2) == 0)
            break;
        jal(rdram, ctx, runtime, 0x302800u, {dec, 8u});
    }
    jal(rdram, ctx, runtime, 0x3025F8u, {dec});
    bool wrapped = false;
    if (g.ld32(dec + 0x160) != 3 && ref != 0)
    {
        // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(ref) >= 0)
            g.st32(dec + 0x864, 0);
        else
        {
            wrapped = g.ld32(dec + 0x864) == 0;
            g.st32(dec + 0x864, 0);
        }
    }
    const uint32_t frameNo = g.ld32(dec + 0x85C) + static_cast<uint32_t>(ref);
    g.st32(dec + 0x1BC, frameNo);
    if (wrapped)
        g.st32(dec + 0x1BC, frameNo + 0x400);
    uint32_t highest = g.ld32(dec + 0x860);
    const uint32_t now = g.ld32(dec + 0x1BC);
    if (static_cast<int32_t>(highest) < static_cast<int32_t>(now))
        highest = now;
    g.st32(dec + 0x860, highest);
    ret(ctx, highest);
}
} // namespace fn_00302060

// ===== 0x3021A8 ReadSequenceExtension (was 003021a8_ReadSequenceExtension.cpp) =====
// 0x3021A8 ReadSequenceExtension (dec): +0x858 = 1 (MPEG-2), IPU_CTRL's MPEG-1 bit (23) cleared; 28 bits (0x300488): chroma format
// (+0x150, an error 0x2FDD70 unless 4:2:0), progressive (+0x14C), the size extensions to +0x134 / +0x138 (bits 12-13),
// the bit-rate extension to +0x144 (<< 18); 16 more: the vbv extension to +0x148 (<< 10); a profile/level other than
// 0x48 / 0x58 / 0x44 is an error; returns the new +0x148
#include "decomp_d.h"
namespace fn_003021a8 {
PS2X_DECOMP(0x3021A8, ReadSequenceExtension, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    g.st32(dec + 0x858, 1);
    g.st32(0x10002010u, g.ld32(0x10002010u) & 0xFF7FFFFFu);
    setReg(ctx, 6, 0x10002010u);
    const uint32_t seq = jal(rdram, ctx, runtime, 0x300488u, {dec, 0x1C});
    const uint32_t bitRateExt = (seq >> 1) & 0xFFF, vSizeExt = (seq >> 13) & 3, hSizeExt = (seq >> 15) & 3;
    const uint32_t chroma = (seq >> 17) & 3;
    g.st32(dec + 0x150, chroma);
    if (chroma != 1)
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0980u});
    g.st32(dec + 0x14C, (seq >> 19) & 1);
    const uint32_t profile = seq >> 20;
    const uint32_t vbvExt = jal(rdram, ctx, runtime, 0x300488u, {dec, 0x10}) >> 8;
    if (profile != 0x48 && profile != 0x58 && profile != 0x44)
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B09A8u});
    const uint32_t vbv = g.ld32(dec + 0x148) + (vbvExt << 10);
    g.st32(dec + 0x148, vbv);
    g.st32(dec + 0x134, (hSizeExt << 12) | (g.ld32(dec + 0x134) & 0xFFF));
    g.st32(dec + 0x138, (vSizeExt << 12) | (g.ld32(dec + 0x138) & 0xFFF));
    g.st32(dec + 0x144, g.ld32(dec + 0x144) + (bitRateExt << 18));
    ret(ctx, vbv);
}
} // namespace fn_003021a8

// ===== 0x3022E8 ReadQuantMatrixExtension (was 003022e8_ReadQuantMatrixExtension.cpp) =====
// 0x3022E8 ReadQuantMatrixExtension (dec): the quant matrix extension's four load flags (0x300488, 1 bit each): intra (+0x850) and non-intra
// (+0x854) load the IPU's tables (SETIQ 0x50000000 / 0x58000000 between two 0x3027C8 waits; +0x82C = 0x50000000 both
// times, +0x828 = 1); the chroma ones are errors (0x2FDD70, the second a tail jump)
#include "decomp_d.h"
namespace fn_003022e8 {
PS2X_DECOMP(0x3022E8, ReadQuantMatrixExtension, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    bool chromaNonIntra;
    {
        const Frame frame(ctx, 0x20);
        auto flag = [&]() {
            jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
            return reg64(ctx, 2);
        };
        auto setIq = [&](uint32_t cmd) {
            jal(rdram, ctx, runtime, 0x3027C8u, {dec});
            g.st32(0x10002000u, cmd);
            g.st32(dec + 0x82C, 0x50000000u);
            g.st32(dec + 0x828, 1);
            jal(rdram, ctx, runtime, 0x3027C8u, {dec, 1});
        };
        uint64_t v = flag();
        g.st32(dec + 0x850, static_cast<uint32_t>(v));
        if (v != 0)
            setIq(0x50000000u);
        v = flag();
        g.st32(dec + 0x854, static_cast<uint32_t>(v));
        if (v != 0)
            setIq(0x58000000u);
        if (flag() != 0)
            jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B09C8u});
        chromaNonIntra = flag() != 0;
    }
    if (chromaNonIntra)
    {
        setReg(ctx, 4, dec);
        setReg(ctx, 5, 0x6B09F0u);
        tailJump(ctx, 0x2FDD70u);
        return;
    }
    retVoid(ctx);
}
} // namespace fn_003022e8

// ===== 0x3023D0 SequenceScalableExtension (was 003023d0_SequenceScalableExtension.cpp) =====
// 0x3023D0 SequenceScalableExtension (dec): the error "_sequenceScalableExtension() is not implemented" (0x2FDD70, a tail jump)
#include "decomp_d.h"
namespace fn_003023d0 {
PS2X_DECOMP(0x3023D0, SequenceScalableExtension, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 5, 0x6B0A20u);
    tailJump(ctx, 0x2FDD70u);
}
} // namespace fn_003023d0

// ===== 0x3023E0 UnknownExtension (was 003023e0_UnknownExtension.cpp) =====
// 0x3023E0 UnknownExtension (dec): the error "Unknown Extension" (0x2FDD70, a tail jump)
#include "decomp_d.h"
namespace fn_003023e0 {
PS2X_DECOMP(0x3023E0, UnknownExtension, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 5, 0x6B0A50u);
    tailJump(ctx, 0x2FDD70u);
}
} // namespace fn_003023e0

// ===== 0x3023F0 ReadPictureCodingExtension (was 003023f0_ReadPictureCodingExtension.cpp) =====
// 0x3023F0 ReadPictureCodingExtension (dec): the picture coding extension by 0x300488: the four f_codes (+0x174..+0x180), intra DC
// precision (IPU_CTRL bits 16-17), picture structure (+0x184, and +0xE8 when that is 0), top field first (+0x188),
// frame DCT (+0x18C), concealment vectors (+0x190), q scale type / intra VLC format / alternate scan (IPU_CTRL bits 22,
// 21, 20), repeat first field (+0x194), chroma 4:2:0 type (dropped), progressive frame (+0x198); with the composite
// display flag its five fields are read and dropped
#include "decomp_d.h"
namespace fn_003023f0 {
PS2X_DECOMP(0x3023F0, ReadPictureCodingExtension, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    auto bits = [&](uint32_t n) { return jal(rdram, ctx, runtime, 0x300488u, {dec, n}); };
    for (uint32_t i = 0; i < 4; ++i)
        g.st32(dec + 0x174 + i * 4, bits(4));
    const uint32_t dc = bits(2);
    setReg64(ctx, 6, 0xFFFFFFFFFFFCFFFFull);
    setReg(ctx, 7, 0x10002010u);
    g.st32(0x10002010u, (g.ld32(0x10002010u) & 0xFFFCFFFFu) | (dc << 16));
    const uint32_t structure = bits(2);
    g.st32(dec + 0x184, structure);
    if (g.ld32(dec + 0xE8) == 0)
        g.st32(dec + 0xE8, structure);
    g.st32(dec + 0x188, bits(1));
    g.st32(dec + 0x18C, bits(1));
    g.st32(dec + 0x190, bits(1));
    uint32_t v = bits(1);
    for (uint32_t bit = 22; bit >= 20; --bit) // q scale type, intra VLC format, alternate scan
    {
        const uint32_t ctrl = (g.ld32(0x10002010u) & ~(1u << bit)) | (v << bit);
        setReg(ctx, 6, ctrl);
        setReg(ctx, 1, 0x10000000u);
        g.st32(0x10002010u, ctrl);
        v = bits(1);
    }
    g.st32(dec + 0x194, v);
    bits(1);
    g.st32(dec + 0x198, bits(1));
    jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
    if (reg64(ctx, 2) != 0)
    {
        bits(1);
        bits(3);
        bits(1);
        bits(7);
        bits(8);
    }
    retVoid(ctx);
}
} // namespace fn_003023f0

// ===== 0x3025D8 Jump2FDD70With6B0A68 (was 003025d8_Jump2FDD70With6B0A68.cpp) =====
// 0x3025D8 Jump2FDD70With6B0A68 (a, ...): tail jump to 0x2FDD70 with a1 = 0x6B0A68 (a table)
#include "decomp_d.h"
namespace fn_003025d8 {
PS2X_DECOMP(0x3025D8, Jump2FDD70With6B0A68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 5, 0x6B0A68u);
    tailJump(ctx, 0x2FDD70u);
}
} // namespace fn_003025d8

// ===== 0x3025F8 ReadSequenceHeaders (was 003025f8_ReadSequenceHeaders.cpp) =====
// 0x3025F8 ReadSequenceHeaders (dec): with the game's table of 11 extension handlers (copied from 0x6B0AD8): starts (0x302968), syncs (0x300570(dec,
// 0x18) until it gives 1 or dec+0x878 is set, stepping with 0x302800(dec, 8)), then while the next start code
// (0x300570(dec, 0x20)) is 0x1B5 (an extension: 0x302960, its 4-bit id from 0x300488(dec, 4) picks the handler, 0 above 10)
// or 0x1B2 (user data: 0x302960) handles it, restarts and syncs again
#include "decomp_d.h"
namespace fn_003025f8 {
PS2X_DECOMP(0x3025F8, ReadSequenceHeaders, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t sp = reg(ctx, 29), dec = arg(ctx, 0), table = 0x6B0AD8u;
    for (uint32_t o = 0; o < 0x28; o += 8)
        g.stu64(sp + o, g.ldu64(table + o));
    g.st32(sp + 0x28, g.ld32(table + 0x28));
    setReg64(ctx, 5, g.ldu64(table + 0x20)); // a1-a3 as the copy leaves them
    setReg(ctx, 6, g.ld32(table + 0x28));
    setReg(ctx, 7, table);
    auto sync = [&] {
        for (;;)
        {
            jal(rdram, ctx, runtime, 0x300570u, {dec, 0x18});
            if (reg64(ctx, 2) == 1 || g.ld32(dec + 0x878) != 0)
                return;
            jal(rdram, ctx, runtime, 0x302800u, {dec, 8});
        }
    };
    jal(rdram, ctx, runtime, 0x302968u, {dec});
    sync();
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x300570u, {dec, 0x20});
        const uint64_t code = reg64(ctx, 2);
        if (code == 0x1B5)
        {
            jal(rdram, ctx, runtime, 0x302960u, {dec});
            jal(rdram, ctx, runtime, 0x300488u, {dec, 4});
            uint32_t id = reg(ctx, 2);
            if (reg64(ctx, 2) > 10)
                id = 0;
            jal(rdram, ctx, runtime, g.ld32(sp + id * 4), {dec});
        }
        else if (code == 0x1B2)
            jal(rdram, ctx, runtime, 0x302960u, {dec});
        else
            break;
        jal(rdram, ctx, runtime, 0x302968u, {dec});
        sync();
    }
    retVoid(ctx);
}
} // namespace fn_003025f8

// ===== 0x3027C8 IpuSyncIfBusy2 (was 003027c8_IpuSyncIfBusy2.cpp) =====
// 0x3027C8 IpuSyncIfBusy2 (): when IPU_CTRL (0x10002010) is busy (bit 31) without an end-of-code (bit 14), a tail jump to 0x3001A0
#include "decomp_d.h"
namespace fn_003027c8 {
PS2X_DECOMP(0x3027C8, IpuSyncIfBusy2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ctrl = g.ld32(0x10002010u);
    setReg(ctx, 5, 0x80004000u);
    setReg(ctx, 3, ctrl & 0x80004000u);
    setReg(ctx, 2, 0x80000000u);
    if ((ctrl & 0x80004000u) == 0x80000000u)
    {
        tailJump(ctx, 0x3001A0u);
        return;
    }
    retVoid(ctx);
}
} // namespace fn_003027c8

// ===== 0x302800 Jump300600_302800 (was 00302800_Jump300600_302800.cpp) =====
// 0x302800 Jump300600_302800 (...): j 0x300600 with the same arguments
#include "decomp_d.h"
namespace fn_00302800 {
PS2X_DECOMP(0x302800, Jump300600_302800, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    tailJump(ctx, 0x300600u);
}
} // namespace fn_00302800

// ===== 0x302808 ReadHeadersToPicture (was 00302808_ReadHeadersToPicture.cpp) =====
// 0x302808 ReadHeadersToPicture(dec): the MPEG video reader's header loop. Until the decoder stops (+0x878 set: -1),
// it goes to the next byte (0x302968), skips bytes (0x302800(dec, 8)) until the next 24 bits (0x300570(dec, 0x18))
// are the start code prefix 1 or the decoder stops, then reads the 32-bit start code (0x300488(dec, 0x20)):
// a sequence header 0x1B3 (0x301D10) or a GOP 0x1B8 (0x301FC0) is read and the loop goes on; the sequence end 0x1B7
// returns 0; a picture 0x100 is read (0x302060), its time stamp is asked for (0x2F99A8(+0x868, {5, -1, -1}) and the
// two 64-bit stamps stored at +0x840 / +0x838), and the picture type +0x160 is returned. Other codes are skipped.
#include "ps2x_decomp.h"
namespace fn_00302808 {
PS2X_DECOMP(0x302808, ReadHeadersToPicture, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0); // the stamp request {kind, pts, dts} at +0 / +8 / +0x10
    const uint32_t dec = arg(ctx, 0);
    // the game keeps these constants in s1-s7 (put back on return)
    const uint64_t saved[7] = {reg64(ctx, 17), reg64(ctx, 18), reg64(ctx, 19), reg64(ctx, 20), reg64(ctx, 21),
                               reg64(ctx, 22), reg64(ctx, 23)};
    auto done = [&](uint32_t v0) {
        for (int i = 0; i < 7; ++i)
            setReg64(ctx, 17 + i, saved[i]);
        ret(ctx, v0);
    };
    setReg(ctx, 17, 1);
    setReg(ctx, 18, 0xFFFFFFFFu);
    setReg(ctx, 19, 0x1B8u);
    setReg(ctx, 20, 0x1B7u);
    setReg(ctx, 21, 0x100u);
    setReg(ctx, 22, 5);
    setReg(ctx, 23, 0x1B3u);
    for (;;)
    {
        if (g.ld32(dec + 0x878u) != 0)
            return done(0xFFFFFFFFu);
        call(rdram, ctx, runtime, 0x302968u, {dec}); // byte align
        while (call(rdram, ctx, runtime, 0x300570u, {dec, 0x18u}) != 1 && g.ld32(dec + 0x878u) == 0)
            call(rdram, ctx, runtime, 0x302800u, {dec, 8u}); // skip a byte
        const uint32_t code = call(rdram, ctx, runtime, 0x300488u, {dec, 0x20u});
        if (code == 0x1B3u)
            call(rdram, ctx, runtime, 0x301D10u, {dec}); // sequence header
        else if (code == 0x1B8u)
            call(rdram, ctx, runtime, 0x301FC0u, {dec}); // group of pictures
        else if (code == 0x1B7u)
            return done(0); // sequence end
        else if (code == 0x100u)
        {
            call(rdram, ctx, runtime, 0x302060u, {dec}); // picture header
            const uint32_t request = frame.at(0);
            g.st32(request, 5);
            g.st64(request + 0x10u, ~0ull);
            g.st64(request + 8u, ~0ull);
            call(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868u), request});
            const uint64_t dts = g.ld64(request + 0x10u), pts = g.ld64(request + 8u);
            g.st64(dec + 0x840u, dts);
            g.st64(dec + 0x838u, pts);
            return done(g.ld32(dec + 0x160u));
        }
    }
}
} // namespace fn_00302808

// ===== 0x302960 Jump302800With20 (was 00302960_Jump302800With20.cpp) =====
// 0x302960 Jump302800With20 (a0): j 0x302800 with a1 = 0x20
#include "decomp_d.h"
namespace fn_00302960 {
PS2X_DECOMP(0x302960, Jump302800With20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 5, 0x20);
    tailJump(ctx, 0x302800u);
}
} // namespace fn_00302960

// ===== 0x302968 IpuAlignByte (was 00302968_IpuAlignByte.cpp) =====
// 0x302968 IpuAlignByte (dec): after 0x3027C8, skips (0x302800, a tail jump) the bits up to the next byte boundary of IPU_BP
#include "decomp_d.h"
namespace fn_00302968 {
PS2X_DECOMP(0x302968, IpuAlignByte, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    uint32_t skip;
    {
        const Frame frame(ctx, 0x20);
        jal(rdram, ctx, runtime, 0x3027C8u);
        const uint32_t bp = g.ld32(0x10002020u);
        skip = (0u - (bp & 7)) & 7;
        setReg(ctx, 3, 0u - (bp & 7));
        setReg(ctx, 5, skip);
        setReg(ctx, 2, 0x10002020u);
    }
    if (skip != 0)
    {
        setReg(ctx, 4, dec);
        tailJump(ctx, 0x302800u);
        return;
    }
    retVoid(ctx);
}
} // namespace fn_00302968

// ===== 0x3029B8 ReadHeaderFields154 (was 003029b8_ReadHeaderFields154.cpp) =====
// 0x3029B8 ReadHeaderFields154 (r): skips 3 bits; when the next bit is set reads two 8-bit values (dropped) and a third into +0x154; then
// +0x158 = 14 bits, skips 1, +0x15C = 14 bits (bit reader 0x300488)
#include "decomp_d.h"
namespace fn_003029b8 {
PS2X_DECOMP(0x3029B8, ReadHeaderFields154, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = arg(ctx, 0);
    auto bits = [&](uint32_t n) { return jal(rdram, ctx, runtime, 0x300488u, {r, n}); };
    bits(3);
    bits(1);
    if (reg64(ctx, 2) != 0)
    {
        bits(8);
        bits(8);
        g.st32(r + 0x154, bits(8));
    }
    g.st32(r + 0x158, bits(14));
    bits(1);
    g.st32(r + 0x15C, bits(14));
    retVoid(ctx);
}
} // namespace fn_003029b8

// ===== 0x302A48 SkipHeaderFields (was 00302a48_SkipHeaderFields.cpp) =====
// 0x302A48 SkipHeaderFields (r): reads and drops fields of 1, 8, 1, 7, 1, 20, 1, 22, 1 and 22 bits (bit reader 0x300488); returns the last
#include "decomp_d.h"
namespace fn_00302a48 {
PS2X_DECOMP(0x302A48, SkipHeaderFields, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t r = arg(ctx, 0);
    for (uint32_t n : {1u, 8u, 1u, 7u, 1u, 20u, 1u, 22u, 1u, 22u})
        jal(rdram, ctx, runtime, 0x300488u, {r, n});
    retVoid(ctx);
}
} // namespace fn_00302a48

// ===== 0x302AE0 ReadQuantMatrices (was 00302ae0_ReadQuantMatrices.cpp) =====
// 0x302AE0 ReadQuantMatrices (dec): the number of matrices: with +0x14C set, 1 unless +0x194 is set (then 3 when +0x188 is set, else 2); without,
// 1 unless the mode (+0x184) is 3 (then 3 when +0x194 is set, else 2); for each: +0x19C[i] = 16 bits, 1 marker bit,
// +0x1A8[i] = 16 bits, 1 marker bit (0x300488 reads n bits)
#include "decomp_d.h"
namespace fn_00302ae0 {
PS2X_DECOMP(0x302AE0, ReadQuantMatrices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t dec = arg(ctx, 0);
    int32_t count;
    if (g.ld32(dec + 0x14C) != 0)
        count = g.ld32(dec + 0x194) == 0 ? 1 : (g.ld32(dec + 0x188) != 0 ? 3 : 2);
    else
    {
        const uint32_t mode = g.ld32(dec + 0x184);
        count = mode != 3 ? 1 : (g.ld32(dec + 0x194) != 0 ? 3 : 2);
    }
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t a = jal(rdram, ctx, runtime, 0x300488u, {dec, 16u});
        g.st32(dec + 0x19C + static_cast<uint32_t>(i) * 4, a);
        jal(rdram, ctx, runtime, 0x300488u, {dec, 1u});
        const uint32_t b = jal(rdram, ctx, runtime, 0x300488u, {dec, 16u});
        g.st32(dec + 0x1A8 + static_cast<uint32_t>(i) * 4, b);
        jal(rdram, ctx, runtime, 0x300488u, {dec, 1u});
    }
    retVoid(ctx);
}
} // namespace fn_00302ae0

// ===== 0x302BD8 SetFromIpuChcr (was 00302bd8_SetFromIpuChcr.cpp) =====
// 0x302BD8 SetFromIpuChcr (value): with interrupts off (0x326E90) and DMA held (D_ENABLEW = D_ENABLER | 0x10000), writes value to
// the channel's CHCR (0x1000B000), lets DMA go again, then interrupts back on (tail jump to 0x326EE0) when they were
#include "decomp_d.h"
namespace fn_00302bd8 {
PS2X_DECOMP(0x302BD8, SetFromIpuChcr, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    uint64_t wasOn;
    {
        const Frame frame(ctx, 0x20);
        jal(rdram, ctx, runtime, 0x326E90u);
        wasOn = reg64(ctx, 2);
        g.st32(0x1000F590u, g.ld32(0x1000F520u) | 0x10000u); // D_ENABLEW = D_ENABLER | suspend
        g.st32(0x1000B000u, value);
        g.st32(0x1000F590u, g.ld32(0x1000F520u) & 0xFFFEFFFFu);
    }
    setReg(ctx, 4, 0x1000B000u);
    setReg(ctx, 5, 0xFFFEFFFFu);
    setReg(ctx, 6, 0x1000F520u);
    setReg(ctx, 7, 0x1000F590u);
    setReg(ctx, 8, 0x10000u);
    if (wasOn != 0)
    {
        tailJump(ctx, 0x326EE0u);
        return;
    }
    retVoid(ctx);
}
} // namespace fn_00302bd8

// ===== 0x302C50 SetToIpuChcr (was 00302c50_SetToIpuChcr.cpp) =====
// 0x302C50 SetToIpuChcr (value): with interrupts off (0x326E90) and DMA held (D_ENABLEW = D_ENABLER | 0x10000), writes value to
// the channel's CHCR (0x1000B400), lets DMA go again, then interrupts back on (tail jump to 0x326EE0) when they were
#include "decomp_d.h"
namespace fn_00302c50 {
PS2X_DECOMP(0x302C50, SetToIpuChcr, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    uint64_t wasOn;
    {
        const Frame frame(ctx, 0x20);
        jal(rdram, ctx, runtime, 0x326E90u);
        wasOn = reg64(ctx, 2);
        g.st32(0x1000F590u, g.ld32(0x1000F520u) | 0x10000u); // D_ENABLEW = D_ENABLER | suspend
        g.st32(0x1000B400u, value);
        g.st32(0x1000F590u, g.ld32(0x1000F520u) & 0xFFFEFFFFu);
    }
    setReg(ctx, 4, 0x1000B400u);
    setReg(ctx, 5, 0xFFFEFFFFu);
    setReg(ctx, 6, 0x1000F520u);
    setReg(ctx, 7, 0x1000F590u);
    setReg(ctx, 8, 0x10000u);
    if (wasOn != 0)
    {
        tailJump(ctx, 0x326EE0u);
        return;
    }
    retVoid(ctx);
}
} // namespace fn_00302c50

// ===== 0x302CC8 SaveIpuState (was 00302cc8_SaveIpuState.cpp) =====
// 0x302CC8 SaveIpuState (state): stops DMA to the IPU (0x302C50(1)) and saves its MADR, TADR, QWC and CHCR at state +0..+0xC,
// waits for the IPU output FIFO (IPU_CTRL & 0xF0) to empty, stops DMA from the IPU (0x302BD8(0)), then saves its MADR,
// QWC and CHCR, IPU_BP and IPU_CTRL at +0x10..+0x20; returns IPU_CTRL
#include "decomp_d.h"
namespace fn_00302cc8 {
PS2X_DECOMP(0x302CC8, SaveIpuState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    jal(rdram, ctx, runtime, 0x302C50u, {1});
    g.st32(state, g.ld32(0x1000B410u));
    g.st32(state + 4, g.ld32(0x1000B430u));
    g.st32(state + 8, g.ld32(0x1000B420u));
    g.st32(state + 0xC, g.ld32(0x1000B400u));
    while ((g.ld32(0x10002010u) & 0xF0u) != 0)
    {
        pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
    }
    setReg(ctx, 5, 0x1000B400u);
    setReg(ctx, 6, 0x1000B430u);
    setReg(ctx, 7, 0x10002010u);
    jal(rdram, ctx, runtime, 0x302BD8u, {0});
    g.st32(state + 0x10, g.ld32(0x1000B010u));
    g.st32(state + 0x14, g.ld32(0x1000B020u));
    g.st32(state + 0x18, g.ld32(0x1000B000u));
    g.st32(state + 0x1C, g.ld32(0x10002020u));
    const uint32_t ctrl = g.ld32(0x10002010u);
    g.st32(state + 0x20, ctrl);
    ret(ctx, ctrl);
}
} // namespace fn_00302cc8

// ===== 0x302DB0 RestoreIpuState (was 00302db0_RestoreIpuState.cpp) =====
// 0x302DB0 RestoreIpuState (state): undoes 0x302CC8: restarts DMA from the IPU (MADR / QWC, CHCR | 0x100 through 0x302BD8) when it
// had an address and a count, waits for the IPU, BCLR with the saved bit pointer (BP & 0x7F) and waits again; then,
// with the to-IPU MADR and QWC moved back over the FIFO's saved quadwords (IFC + FP), restarts DMA to the IPU (TADR,
// CHCR | 0x100 through 0x302C50, a tail jump) unless either is 0
#include "decomp_d.h"
namespace fn_00302db0 {
PS2X_DECOMP(0x302DB0, RestoreIpuState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 0);
    const uint32_t bp = g.ld32(state + 0x1C);
    const uint32_t queued = ((bp >> 16) & 3) + ((bp >> 8) & 0xF);
    const uint32_t toQwc = g.ld32(state + 8) + queued;
    const uint32_t toMadr = g.ld32(state) - (queued << 4);
    bool restart;
    {
        const Frame frame(ctx, 0x50);
        const uint32_t fromMadr = g.ld32(state + 0x10);
        setReg(ctx, 5, g.ld32(state));
        setReg(ctx, 6, fromMadr);
        if (fromMadr != 0 && g.ld32(state + 0x14) != 0)
        {
            g.st32(0x1000B010u, fromMadr);
            g.st32(0x1000B020u, g.ld32(state + 0x14));
            jal(rdram, ctx, runtime, 0x302BD8u, {g.ld32(state + 0x18) | 0x100u});
        }
        uint32_t ctrl;
        while (static_cast<int32_t>(ctrl = g.ld32(0x10002010u)) < 0)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
        g.st32(0x10002000u, bp & 0x7F); // BCLR
        while (static_cast<int32_t>(ctrl = g.ld32(0x10002010u)) < 0)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
        setReg(ctx, 2, ctrl);
        setReg(ctx, 3, 0x10002010u);
        restart = toMadr != 0 && toQwc != 0;
        if (restart)
        {
            g.st32(0x1000B410u, toMadr);
            const uint32_t tadr = g.ld32(state + 4);
            g.st32(0x1000B430u, tadr);
            g.st32(0x1000B420u, toQwc);
            setReg(ctx, 2, tadr);
            setReg(ctx, 3, 0x1000B420u);
            setReg(ctx, 4, g.ld32(state + 0xC) | 0x100u);
        }
    }
    if (restart)
    {
        tailJump(ctx, 0x302C50u);
        return;
    }
    retVoid(ctx);
}
} // namespace fn_00302db0

// ===== 0x302F00 IpuSyncMode (was 00302f00_IpuSyncMode.cpp) =====
// 0x302F00 IpuSyncMode (mode): 0 waits until the IPU is not busy (IPU_CTRL bit 31) and returns 0; 1 returns the busy bit; any
// other mode 0
#include "decomp_d.h"
namespace fn_00302f00 {
PS2X_DECOMP(0x302F00, IpuSyncMode, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t mode = reg64(ctx, 4);
    uint32_t result = 0;
    if (mode == 0)
    {
        setReg(ctx, 3, 0x10002010u);
        while (static_cast<int32_t>(g.ld32(0x10002010u)) < 0)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
    }
    else if (mode == 1)
        result = g.ld32(0x10002010u) >> 31;
    setReg(ctx, 3, result);
    ret(ctx, result);
}
} // namespace fn_00302f00

// ===== 0x302F68 SetToIpuChcr2 (was 00302f68_SetToIpuChcr2.cpp) =====
// 0x302F68 SetToIpuChcr2 (value): with interrupts off (0x326E90) and DMA held (D_ENABLEW = D_ENABLER | 0x10000), writes value to
// the channel's CHCR (0x1000B400), lets DMA go again, then interrupts back on (tail jump to 0x326EE0) when they were
#include "decomp_d.h"
namespace fn_00302f68 {
PS2X_DECOMP(0x302F68, SetToIpuChcr2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    uint64_t wasOn;
    {
        const Frame frame(ctx, 0x20);
        jal(rdram, ctx, runtime, 0x326E90u);
        wasOn = reg64(ctx, 2);
        g.st32(0x1000F590u, g.ld32(0x1000F520u) | 0x10000u); // D_ENABLEW = D_ENABLER | suspend
        g.st32(0x1000B400u, value);
        g.st32(0x1000F590u, g.ld32(0x1000F520u) & 0xFFFEFFFFu);
    }
    setReg(ctx, 4, 0x1000B400u);
    setReg(ctx, 5, 0xFFFEFFFFu);
    setReg(ctx, 6, 0x1000F520u);
    setReg(ctx, 7, 0x1000F590u);
    setReg(ctx, 8, 0x10000u);
    if (wasOn != 0)
    {
        tailJump(ctx, 0x326EE0u);
        return;
    }
    retVoid(ctx);
}
} // namespace fn_00302f68

// ===== 0x302FE0 IpuResetAndLoadTables (was 00302fe0_IpuResetAndLoadTables.cpp) =====
// 0x302FE0 IpuResetAndLoadTables (): stops DMA to the IPU (0x302F68(1)), resets the IPU (IPU_CTRL RST) and BCLR; feeds the FIFO
// (0x10007010) the two default quantiser matrices from 0x686890 (the second as the 0x40 quadword four times) for SETIQ
// intra / non-intra, 0x6868E0's two quadwords for SETVQ, then SETTH 0, another reset and BCLR, waiting for the IPU after
// each
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00302fe0 {
PS2X_DECOMP(0x302FE0, IpuResetAndLoadTables, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    jal(rdram, ctx, runtime, 0x302F68u, {1});
    uint32_t ctrl = 0;
    auto wait = [&]() {
        while (static_cast<int32_t>(ctrl = g.ld32(0x10002010u)) < 0)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
    };
    auto command = [&](uint32_t cmd) {
        g.st32(0x10002000u, cmd);
        wait();
    };
    const uint32_t fifo = 0x10007010u, iq = 0x686890u, vq = 0x6868E0u;
    g.st32(0x10002010u, 0x40000000u); // IPU_CTRL RST
    wait();
    command(0); // BCLR
    for (uint32_t off : {0x00u, 0x10u, 0x20u, 0x30u, 0x40u, 0x40u, 0x40u, 0x40u})
    {
        const Quad q = lq(g, iq + off);
        sq(g, fifo, q);
    }
    command(0x50000000u); // SETIQ intra
    command(0x58000000u); // SETIQ non-intra
    sq(g, fifo, lq(g, vq));
    sq(g, fifo, lq(g, vq + 0x10));
    command(0x60000000u); // SETVQ
    command(0x90000000u); // SETTH 0
    g.st32(0x10002010u, 0x40000000u);
    wait();
    command(0);
    setReg(ctx, 2, ctrl);
    retVoid(ctx);
}
} // namespace fn_00302fe0

// ===== 0x303218 Call24DB70On5C02D0 (was 00303218_Call24DB70On5C02D0.cpp) =====
// 0x303218 Call24DB70On5C02D0 (a, b, c, d): returns 0x24DB70(0x5C02D0, a, b, c, d)
#include "decomp_d.h"
namespace fn_00303218 {
PS2X_DECOMP(0x303218, Call24DB70On5C02D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x24DB70u, {0x5C02D0u, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    retVoid(ctx);
}
} // namespace fn_00303218

// ===== 0x303250 LoadObjectFromStream (was 00303250_LoadObjectFromStream.cpp) =====
// 0x303250 LoadObjectFromStream (stream): reads a chunk header (0x249C28(stream, 1, &size, &version)); a version outside 0x35000 .. 0x37002 posts
// error 0x80000004 (0x24A120 / 0x24A068) and gives 0; else reads size bytes into a cleared 0x20-byte record, makes an object
// (0x225270), lets 0x24DC20(0x5C02D0, stream, obj) load it, and sets it from the record: 0x225158 (+0), 0x224EA8 (+8),
// 0x224EF0 (f12 = +0x10), 0x224F30 (f12 = +0x14), obj+0x88 = +0x18, 0x2250D8 (+0x1C); returns the object (0 on failure)
#include "decomp_d.h"
namespace fn_00303250 {
PS2X_DECOMP(0x303250, LoadObjectFromStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), stream = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x249C28u, {stream, 1, sp + 0x30, sp + 0x34});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(sp + 0x34) - 0x35000u >= 0x2003)
    {
        g.st32(sp + 0x20, 1);
        g.st32(sp + 0x24, jal(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        jal(rdram, ctx, runtime, 0x24A068u, {sp + 0x20});
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x3124F4u, {sp, 0, 0x20});
    jal(rdram, ctx, runtime, 0x24D518u, {stream, sp, g.ld32(sp + 0x30)});
    if (reg64(ctx, 2) != sext(g.ld32(sp + 0x30)))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t obj = jal(rdram, ctx, runtime, 0x225270u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint64_t obj64 = reg64(ctx, 2);
    jal(rdram, ctx, runtime, 0x24DC20u, {0x5C02D0u, stream, obj});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x225158u, {obj, sp});
    jal(rdram, ctx, runtime, 0x224EA8u, {obj, sp | 8});
    ctx->f[12] = g.ldf(sp + 0x10);
    jal(rdram, ctx, runtime, 0x224EF0u, {obj});
    ctx->f[12] = g.ldf(sp + 0x14);
    jal(rdram, ctx, runtime, 0x224F30u, {obj});
    ctx->f[0] = g.ldf(sp + 0x18);
    g.stf(obj + 0x88, ctx->f[0]);
    jal(rdram, ctx, runtime, 0x2250D8u, {obj, g.ld32(sp + 0x1C)});
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_00303250

// ===== 0x303370 StackAllocTop (was 00303370_StackAllocTop.cpp) =====
// 0x303370 StackAllocTop (n): takes (n + 3) & ~3 bytes off the top of the arena (top at gp-0x7320, floor at 0x6B3D54) and
// returns the new top; when it would pass the floor: puts the top back, DebugPrintf(0x80000013, size), reports
// {1, that print's result} with 0x24A068 (on its 0x20-byte frame) and returns 0
#include "decomp_d.h"
namespace fn_00303370 {
PS2X_DECOMP(0x303370, StackAllocTop, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), n = arg(ctx, 0);
    const uint32_t top = g.ld32(gp - 0x7320), size = (n + 3) & 0xFFFFFFFCu;
    const uint32_t floor = g.ld32(0x6B3D54u), nt = top - size;
    g.st32(gp - 0x7320, nt);
    if (!(nt < floor))
    {
        ret(ctx, nt);
        return;
    }
    const Frame frame(ctx, 0x20);
    const uint32_t sp = frame.at(0);
    g.st32(sp, 1);
    g.st32(gp - 0x7320, nt + size);
    const uint32_t r = jal(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size});
    g.st32(sp + 4, r);
    jal(rdram, ctx, runtime, 0x24A068u, {sp});
    ret(ctx, 0);
}
} // namespace fn_00303370

// ===== 0x3033E8 StackAllocBottom (was 003033e8_StackAllocBottom.cpp) =====
// 0x3033E8 StackAllocBottom (n): the same arena from the bottom (0x6B3D54 goes up by (n + 3) & ~3, limit gp-0x7320); returns the
// old bottom; when it would pass the top: puts it back, DebugPrintf(0x80000013, size), reports {1, that print's result}
// with 0x24A068 and returns 0
#include "decomp_d.h"
namespace fn_003033e8 {
PS2X_DECOMP(0x3033E8, StackAllocBottom, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), n = arg(ctx, 0);
    const uint32_t bottom = g.ld32(0x6B3D54u), size = (n + 3) & 0xFFFFFFFCu;
    const uint32_t top = g.ld32(gp - 0x7320), nb = bottom + size;
    g.st32(0x6B3D54u, nb);
    if (!(top < nb))
    {
        ret(ctx, nb - size);
        return;
    }
    const Frame frame(ctx, 0x20);
    const uint32_t sp = frame.at(0);
    g.st32(sp, 1);
    g.st32(0x6B3D54u, nb - size);
    const uint32_t r = jal(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size});
    g.st32(sp + 4, r);
    jal(rdram, ctx, runtime, 0x24A068u, {sp});
    ret(ctx, 0);
}
} // namespace fn_003033e8

// ===== 0x303470 CountDistinctIds (was 00303470_CountDistinctIds.cpp) =====
// 0x303470 CountDistinctIds(set): set = {count +4, groups +8 (0x28 bytes each, a pointer at +0 to {n +0x20,
// entries +0x24 (12 bytes each, id +0)})}: the number of different ids over all groups, ids 0 and 0xFFFFFFFF not
// counted. Done as the original: round after round, find the smallest id above the last one found.
#include "ps2x_decomp.h"
namespace fn_00303470 {
PS2X_DECOMP(0x303470, CountDistinctIds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0);
    const uint32_t count = g.ld32(set + 4);
    uint32_t found = 0, last = 0;
    for (;;)
    {
        uint32_t best = 0xFFFFFFFFu;
        if (count != 0)
        {
            const uint32_t groups = g.ld32(set + 8);
            for (uint32_t i = 0; i < count; ++i)
            {
                const uint32_t grp = g.ld32(groups + i * 0x28u);
                const uint32_t n = g.ld32(grp + 0x20);
                if (n == 0)
                    continue;
                uint32_t e = g.ld32(grp + 0x24);
                for (uint32_t j = 0; j < n; ++j, e += 0xC)
                {
                    const uint32_t id = g.ld32(e);
                    if (last < id && id < best)
                        best = id;
                }
            }
        }
        if (best == 0xFFFFFFFFu)
            return ret(ctx, found);
        ++found;
        last = best;
    }
}
} // namespace fn_00303470

// ===== 0x303520 ResizeGeometryBlock (was 00303520_ResizeGeometryBlock.cpp) =====
// 0x303520 ResizeGeometryBlock (blk, size): moves the block's data (+0x20) to a new size with the realloc hook at 0x7310D8 (flags 0x1040409) and moves
// every pointer into it by the distance: +8 and +0x20 (the data), +0x14 and +0x1C when set, and the six words at +8 .. +0x1C
// of each of the +4 0x28-byte entries when set; +0x24 = size; returns 1, or posts error 0x80000013 (0x24A120 / 0x24A068)
// and returns 0 when the realloc fails
#include "decomp_d.h"
namespace fn_00303520 {
PS2X_DECOMP(0x303520, ResizeGeometryBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), blk = arg(ctx, 0), size = arg(ctx, 1);
    const uint32_t old = g.ld32(blk + 0x20);
    setReg(ctx, 4, old);
    setReg(ctx, 6, 0x1040409u);
    jal(rdram, ctx, runtime, g.ld32(0x7310D8u));
    const uint32_t data = reg(ctx, 2);
    if (reg64(ctx, 2) == 0)
    {
        g.st32(sp, 1);
        g.st32(sp + 4, jal(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
        jal(rdram, ctx, runtime, 0x24A068u, {sp});
        ret(ctx, 0);
        return;
    }
    const uint32_t delta = data - old;
    const uint32_t p14 = g.ld32(blk + 0x14);
    g.st32(blk + 0x24, size);
    g.st32(blk + 8, data);
    const uint32_t count = g.ld32(blk + 4);
    g.st32(blk + 0x20, data);
    if (p14 != 0)
        g.st32(blk + 0x14, p14 + delta);
    if (g.ld32(blk + 0x1C) != 0)
        g.st32(blk + 0x1C, g.ld32(blk + 0x1C) + delta);
    for (uint32_t i = 0; i < count; i++)
        for (uint32_t o = 8; o <= 0x1C; o += 4)
        {
            const uint32_t at = g.ld32(blk + 8) + i * 0x28 + o;
            if (g.ld32(at) != 0)
                g.st32(at, g.ld32(at) + delta);
        }
    ret(ctx, 1);
}
} // namespace fn_00303520

// ===== 0x303698 CopyBatchList (was 00303698_CopyBatchList.cpp) =====
// 0x303698 CopyBatchList (dst, src): copies src's +4 used 0x28-byte slots (+8) into dst, last first, clearing +0xC .. +0x18 and
// giving each slot with data (+0x24 bytes) its own copy (alloc hook 0x7310D0(size, 0x30409), then 0x1D7F70(copy, src data, size));
// dst->+4 = src->+4; then (also when dst == src) points each slot's +8 at its 0x80-byte block after the dst->+8 table's limit slots
// (limit at [0x6B4190] + 0x731000) and copies src's block there, and each slot's +0x1C at a cleared 12-byte entry after those blocks;
// returns 1, or reports 0x80000013 (0x24A068({1, 0x24A120(code)})) and returns 0 when a copy can't be made
#include "decomp_d.h"
namespace fn_00303698 {
PS2X_DECOMP(0x303698, CopyBatchList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t sp = reg(ctx, 29), dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t kAllocHook = 0x7310D0u;
    const auto limit = [&] { return g.ld32(g.ld32(0x6B4190u) + 0x730FC8u + 0x38); };

    if (dst != src)
    {
        for (int32_t i = static_cast<int32_t>(g.ld32(src + 4)) - 1; i >= 0; i--)
        {
            const uint32_t off = static_cast<uint32_t>(i) * 0x28;
            const uint32_t from = g.ld32(src + 8) + off, to = g.ld32(dst + 8) + off;
            const uint64_t w0 = g.ldu64(from), w1 = g.ldu64(from + 8), w2 = g.ldu64(from + 0x10), w3 = g.ldu64(from + 0x18);
            g.stu64(to, w0);
            g.stu64(to + 8, w1);
            g.stu64(to + 0x10, w2);
            g.stu64(to + 0x18, w3);
            g.stu64(to + 0x20, g.ldu64(from + 0x20));
            g.st32(g.ld32(dst + 8) + off + 0xC, 0);
            g.st32(g.ld32(dst + 8) + off + 0x10, 0);
            g.st32(g.ld32(dst + 8) + off + 0x14, 0);
            g.st32(g.ld32(dst + 8) + off + 0x18, 0);
            const uint32_t size = g.ld32(g.ld32(dst + 8) + off + 0x24);
            if (size == 0)
                continue;
            setReg64(ctx, 6, w2); // left from the copy
            setReg64(ctx, 7, w3);
            const uint32_t copy = jal(rdram, ctx, runtime, g.ld32(kAllocHook), {size, 0x30409u});
            g.st32(g.ld32(dst + 8) + off + 0x20, copy);
            const uint32_t slot = g.ld32(dst + 8) + off;
            if (g.ld32(slot + 0x20) == 0)
            {
                g.st32(sp, 1);
                g.st32(sp + 4, jal(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(slot + 0x24)}));
                jal(rdram, ctx, runtime, 0x24A068u, {sp});
                ret(ctx, 0);
                return;
            }
            jal(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(slot + 0x20), g.ld32(g.ld32(src + 8) + off + 0x20), g.ld32(slot + 0x24)});
        }
        g.st32(dst + 4, g.ld32(src + 4));
    }

    // the 0x80-byte blocks after the slot table
    const uint32_t blocks = g.ld32(dst + 8) + limit() * 0x28;
    for (int32_t i = static_cast<int32_t>(g.ld32(src + 4)) - 1; i >= 0; i--)
    {
        const uint32_t off = static_cast<uint32_t>(i) * 0x28;
        g.st32(g.ld32(dst + 8) + off + 8, blocks + static_cast<uint32_t>(i) * 0x80);
        const uint32_t from = g.ld32(g.ld32(src + 8) + off + 8);
        if (from == 0)
            continue;
        const uint32_t to = g.ld32(g.ld32(dst + 8) + off + 8);
        for (uint32_t k = 0; k < 0x80; k += 0x20)
        {
            const uint64_t w0 = g.ldu64(from + k), w1 = g.ldu64(from + k + 8), w2 = g.ldu64(from + k + 0x10), w3 = g.ldu64(from + k + 0x18);
            g.stu64(to + k, w0);
            g.stu64(to + k + 8, w1);
            g.stu64(to + k + 0x10, w2);
            g.stu64(to + k + 0x18, w3);
        }
    }

    // and the cleared 12-byte entries after those
    uint32_t entry = blocks + limit() * 0x80;
    for (uint32_t i = 0; i < g.ld32(src + 4); i++, entry += 0xC)
    {
        g.st32(entry, 0);
        g.st32(entry + 4, 0);
        g.st32(entry + 8, 0);
        g.st32(g.ld32(dst + 8) + i * 0x28 + 0x1C, entry);
    }
    ret(ctx, 1);
}
} // namespace fn_00303698

// ===== 0x3039A8 TotalSize28 (was 003039a8_TotalSize28.cpp) =====
// 0x3039A8 TotalSize28(table): table->+4 * (0x28 + 4 * the word at table->+8 +4): the size of that many 0x28-byte
// records, each with that many words (added up one record at a time, as the original).
#include "ps2x_decomp.h"
namespace fn_003039a8 {
PS2X_DECOMP(0x3039A8, TotalSize28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    const uint32_t count = g.ld32(table + 4);
    uint32_t size = count * 0x28u;
    for (uint32_t i = 0; i < count; ++i)
        size += g.ld32(g.ld32(table + 8) + 4) << 2;
    ret(ctx, size);
}
} // namespace fn_003039a8

// ===== 0x3039E8 BlockSize3039E8 (was 003039e8_BlockSize3039E8.cpp) =====
// 0x3039E8 BlockSize3039E8 (desc, n): bytes for n records over desc's m = desc->+4 entries (0x28 each at desc->+8, each with a
// pointer at +0): 20n + 8mn + 4m, plus for each entry its +0x34 (when nonzero) and 4 * its +0x20, plus 0x30 +
// (n - 1) * 0x1C
#include "decomp_d.h"
namespace fn_003039e8 {
PS2X_DECOMP(0x3039E8, BlockSize3039E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0), n = arg(ctx, 1);
    const uint32_t m = g.ld32(desc + 4);
    uint32_t size = (n << 3) + n * 0xCu + ((m * n) << 2) + ((n * m + m) << 2);
    if (m != 0)
    {
        uint32_t p = g.ld32(desc + 8);
        for (uint32_t i = 0; i < m; ++i, p += 0x28)
        {
            const uint32_t e = g.ld32(p);
            const uint32_t extra = g.ld32(e + 0x34);
            if (extra != 0)
                size += extra;
            size += g.ld32(e + 0x20) << 2;
        }
    }
    ret(ctx, size + 0x30 + (n - 1) * 0x1Cu);
}
} // namespace fn_003039e8

// ===== 0x303A88 SetupBatchRecord (was 00303a88_SetupBatchRecord.cpp) =====
// 0x303A88 SetupBatchRecord (pool, rec, desc): rec (0x28 bytes) is cleared; a count desc +0x2C over 0x20 (error 0x29), a desc +0x20 over 0x20 (0x28)
// or a count not under the current table's limit (0x730FC8 + the offset at 0x6B4190, its +0x38; error 0x2A) are
// reported (0x24A120 / 0x24A068) and give 0; else rec +4 = count, +8 = pool +8 + limit * 0x28 + pool +4 * 0x80 (count
// words set to -1 there), +0 = desc, +0x1C = the three cleared words at pool +8 + limit * 0xA8 + pool +4 * 12, +0x20 =
// +0x24 = 0, pool +4 grows by one and 1 is returned
#include "decomp_d.h"
namespace fn_00303a88 {
PS2X_DECOMP(0x303A88, SetupBatchRecord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t pool = arg(ctx, 0), rec = arg(ctx, 1), desc = arg(ctx, 2);
    const uint32_t table = 0x730FC8u;
    const uint32_t count = g.ld32(desc + 0x2C);
    jal(rdram, ctx, runtime, 0x3124F4u, {rec, 0, 0x28});
    bool ok = true;
    auto report = [&](uint32_t at, uint32_t code) {
        g.st32(at, 1);
        g.st32(at + 4, jal(rdram, ctx, runtime, 0x24A120u, {code}));
        jal(rdram, ctx, runtime, 0x24A068u, {at});
        ok = false;
    };
    if (!(count < 0x21))
        report(frame.at(0), 0x29);
    if (!(g.ld32(desc + 0x20) < 0x21))
        report(frame.at(0x10), 0x28);
    if (!(count < g.ld32(g.ld32(0x6B4190u) + table + 0x38)))
        report(frame.at(0x20), 0x2A);
    if (!ok)
    {
        ret(ctx, 0);
        return;
    }
    // the game reads the table offset gp-relative here (gp - 0x6EE0 = 0x6B4190)
    const uint32_t limit = g.ld32(g.ld32(reg(ctx, 28) - 0x6EE0u) + table + 0x38);
    const uint32_t base = g.ld32(pool + 8), used = g.ld32(pool + 4);
    g.st32(rec + 4, count);
    uint32_t at = base + limit * 0x28 + (used << 7);
    g.st32(rec + 8, at);
    if (g.ld32(rec + 4) != 0)
    {
        uint64_t k = 0;
        do
        {
            g.st32(at, 0xFFFFFFFFu);
            ++k;
            at += 4;
        } while (k < sext(g.ld32(rec + 4)));
    }
    const uint32_t limit2 = g.ld32(g.ld32(0x6B4190u) + table + 0x38);
    const uint32_t words = g.ld32(pool + 8) + limit2 * 0x28 + (limit2 << 7) + g.ld32(pool + 4) * 12;
    g.st32(words, 0);
    g.st32(words + 4, 0);
    g.st32(words + 8, 0);
    g.st32(rec, desc);
    g.st32(rec + 0x1C, words);
    g.st32(rec + 0x20, 0);
    g.st32(rec + 0x24, 0);
    g.st32(pool + 4, g.ld32(pool + 4) + 1);
    ret(ctx, 1);
}
} // namespace fn_00303a88

// ===== 0x303C60 CountReferences (was 00303c60_CountReferences.cpp) =====
// 0x303C60 CountReferences (tab): for tab's entries (count +4, 0x28 bytes each at +8): first every used entry (+0 set) has its
// counter pair (+0x1C -> {+0, +4}) cleared; then for every used entry, each of its +4 references (indices in the
// array at +8, -1 = none) adds 1 to the referenced entry's counter. Returns 0
#include "decomp_d.h"
namespace fn_00303c60 {
PS2X_DECOMP(0x303C60, CountReferences, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0);
    uint32_t entry = g.ld32(tab + 8);
    for (uint32_t i = 0; i < g.ld32(tab + 4); ++i, entry += 0x28)
    {
        if (g.ld32(entry) == 0)
            continue;
        g.st32(g.ld32(entry + 0x1C) + 4, 0);
        g.st32(g.ld32(entry + 0x1C), 0);
    }
    if (g.ld32(tab + 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    entry = g.ld32(tab + 8);
    for (uint32_t i = 0; i < g.ld32(tab + 4); ++i, entry += 0x28)
    {
        if (g.ld32(entry) == 0)
            continue;
        uint32_t refs = g.ld32(entry + 8);
        for (uint32_t n = g.ld32(entry + 4); n != 0; --n, refs += 4)
        {
            const uint32_t index = g.ld32(refs);
            if (index == 0xFFFFFFFFu)
                continue;
            const uint32_t counter = g.ld32(index * 0x28u + g.ld32(tab + 8) + 0x1C);
            g.st32(counter, g.ld32(counter) + 1);
        }
    }
    ret(ctx, 0);
}
} // namespace fn_00303c60

// ===== 0x303D30 SortNodeVisit (was 00303d30_SortNodeVisit.cpp) =====
// 0x303D30 SortNodeVisit (sorter, index): the node at index (sorter +0 -> +8, 0x28 bytes each) is moved to the next sorted place (sorter +4):
// unless it is already there the two nodes trade their 32 link words, link arrays (+8), 12-byte records (+0x1C) and then
// their whole 0x28 bytes, and every link (in all sorter +0 -> +4 nodes) to one of them is turned to the other; the place
// counts up; each node linked from it (-1: none) counts one more visit (+0x1C -> +4) and is visited in turn (this
// function) once that reaches its link count (+0); returns 0
#include "decomp_d.h"
namespace fn_00303d30 {
PS2X_DECOMP(0x303D30, SortNodeVisit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t sorter = arg(ctx, 0);
    const uint64_t index = reg64(ctx, 5);
    const uint32_t at = g.ld32(sorter + 4);
    auto nodes = [&]() { return g.ld32(g.ld32(sorter) + 8); };
    auto ld64u = [&](uint32_t p) {
        uint64_t v = 0;
        for (int b = 7; b >= 0; --b)
            v = v << 8 | g.ld8(p + b);
        return v;
    };
    auto st64u = [&](uint32_t p, uint64_t v) {
        for (int b = 0; b < 8; ++b)
            g.st8(p + b, static_cast<uint8_t>(v >> (b * 8)));
    };
    if (sext(at) != index)
    {
        const uint32_t offA = at * 0x28, offB = static_cast<uint32_t>(index) * 0x28;
        const uint32_t linksA = g.ld32(nodes() + offA + 8), linksB = g.ld32(nodes() + offB + 8);
        for (uint32_t i = 0; i < 0x20; ++i)
        {
            const uint32_t b = g.ld32(linksB + i * 4), a = g.ld32(linksA + i * 4);
            g.st32(linksA + i * 4, b);
            g.st32(linksB + i * 4, a);
        }
        g.st32(nodes() + offA + 8, linksB);
        g.st32(nodes() + offB + 8, linksA);
        const uint32_t recA = g.ld32(nodes() + offA + 0x1C), recB = g.ld32(nodes() + offB + 0x1C);
        const uint64_t tmpLo = ld64u(recA);
        const uint32_t tmpHi = g.ld32(recA + 8);
        st64u(frame.at(0), tmpLo);
        g.st32(frame.at(8), tmpHi);
        st64u(recA, ld64u(recB));
        g.st32(recA + 8, g.ld32(recB + 8));
        st64u(recB, ld64u(frame.at(0)));
        g.st32(recB + 8, g.ld32(frame.at(8)));
        g.st32(nodes() + offA + 0x1C, recB);
        g.st32(nodes() + offB + 0x1C, recA);
        // the whole 0x28 bytes trade places through the stack
        uint32_t nodeA = nodes() + offA;
        uint64_t save[5];
        for (int i = 0; i < 4; ++i)
            save[i] = ld64u(nodeA + i * 8);
        for (int i = 0; i < 4; ++i)
            st64u(frame.at(0x10 + i * 8), save[i]);
        st64u(frame.at(0x30), ld64u(nodeA + 0x20));
        const uint32_t base = g.ld32(g.ld32(sorter) + 8);
        nodeA = offA + base;
        const uint32_t nodeB0 = offB + base;
        uint64_t copy[4];
        for (int i = 0; i < 4; ++i)
            copy[i] = ld64u(nodeB0 + i * 8);
        for (int i = 0; i < 4; ++i)
            st64u(nodeA + i * 8, copy[i]);
        st64u(nodeA + 0x20, ld64u(nodeB0 + 0x20));
        const uint32_t nodeB = offB + nodes();
        for (int i = 0; i < 4; ++i)
            copy[i] = ld64u(frame.at(0x10 + i * 8));
        for (int i = 0; i < 4; ++i)
            st64u(nodeB + i * 8, copy[i]);
        st64u(nodeB + 0x20, ld64u(frame.at(0x30)));
        // links to either node now name the other
        for (uint32_t n = 0; n < g.ld32(g.ld32(sorter) + 4); ++n)
        {
            const uint32_t node = g.ld32(g.ld32(sorter) + 8) + n * 0x28;
            for (uint32_t k = 0; k < g.ld32(node + 4); ++k)
            {
                const uint32_t linkAt = g.ld32(node + 8) + k * 4;
                const uint64_t link = sext(g.ld32(linkAt));
                if (link == sext(at))
                    g.st32(linkAt, static_cast<uint32_t>(index));
                else if (link == index)
                    g.st32(linkAt, at);
            }
        }
    }
    const uint32_t place = g.ld32(sorter + 4);
    g.st32(sorter + 4, place + 1);
    const uint32_t node = g.ld32(g.ld32(sorter) + 8) + place * 0x28;
    for (uint32_t k = 0; k < g.ld32(node + 4); ++k)
    {
        const uint32_t link = g.ld32(g.ld32(node + 8) + k * 4);
        if (link == 0xFFFFFFFFu)
            continue;
        const uint32_t other = g.ld32(g.ld32(sorter) + 8) + link * 0x28;
        const uint32_t visits = g.ld32(other + 0x1C);
        g.st32(visits + 4, g.ld32(visits + 4) + 1);
        const uint32_t rec = g.ld32(other + 0x1C);
        if (g.ld32(rec) == g.ld32(rec + 4))
            jal(rdram, ctx, runtime, 0x303D30u, {sorter, link});
    }
    ret(ctx, 0);
}
} // namespace fn_00303d30

// ===== 0x3040D0 IndexOf28_3040D0 (was 003040d0_IndexOf28_3040D0.cpp) =====
// 0x3040D0 IndexOf28_3040D0 (tab, e): the index of entry e in tab's 0x28-byte entries at tab->+8 ((e - base) / 0x28 by the
// compiler's multiply by 0xCCCCCCCD then >> 3), or -1 when e isn't exactly on an entry or the index isn't below
// tab->+4
#include "decomp_d.h"
namespace fn_003040d0 {
PS2X_DECOMP(0x3040D0, IndexOf28_3040D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0), e = arg(ctx, 1);
    const uint32_t base = g.ld32(tab + 8);
    const uint32_t i = static_cast<uint32_t>(static_cast<int32_t>((e - base) * 0xCCCCCCCDu) >> 3);
    if (i * 0x28u + base != e || i >= g.ld32(tab + 4))
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    ret(ctx, i);
}
} // namespace fn_003040d0

// ===== 0x304120 CheckStreamsIdle (was 00304120_CheckStreamsIdle.cpp) =====
// 0x304120 CheckStreamsIdle (set): 0x303C60(set); every stream of the set (set->+4 of them, 0x28 bytes each at set->+8, each with a queue at +0x1C)
// must be idle: the current one (+0x28) has nothing queued (else error 0x24), every other one has something queued (else
// 0x22); then 0x303D30(&msg, current) and every queue's head and tail (+0, +4) must be equal (else 0x1C); an error is
// reported (0x24A120(code), then 0x24A068 with {1, that result} on the stack) and 0 returned; else current = 0 and set
#include "decomp_d.h"
namespace fn_00304120 {
PS2X_DECOMP(0x304120, CheckStreamsIdle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t set = arg(ctx, 0), msg = frame.at(0), report = frame.at(0x10);
    g.st32(frame.at(4), 0);
    g.st32(msg, set);
    jal(rdram, ctx, runtime, 0x303C60u);
    auto queueOf = [&](uint32_t k) { return g.ld32(g.ld32(set + 8) + k * 0x28 + 0x1C); };
    uint32_t code = 0;
    if (g.ld32(queueOf(g.ld32(set + 0x28))) != 0)
        code = 0x24;
    else
    {
        const uint32_t n = g.ld32(set + 4);
        for (uint32_t k = 0; k < n && code == 0; ++k)
            if (k != g.ld32(set + 0x28) && g.ld32(queueOf(k)) == 0)
                code = 0x22;
        if (code == 0)
        {
            jal(rdram, ctx, runtime, 0x303D30u, {msg, g.ld32(set + 0x28)});
            for (uint32_t k = 0; k < g.ld32(set + 4); ++k)
            {
                const uint32_t q = queueOf(k);
                if (g.ld32(q) != g.ld32(q + 4))
                {
                    code = 0x1C;
                    break;
                }
            }
        }
    }
    if (code != 0)
    {
        g.st32(report, 1);
        const uint32_t r = jal(rdram, ctx, runtime, 0x24A120u, {code});
        g.st32(report + 4, r);
        jal(rdram, ctx, runtime, 0x24A068u, {report});
        ret(ctx, 0);
        return;
    }
    g.st32(set + 0x28, 0);
    ret(ctx, set);
}
} // namespace fn_00304120

// ===== 0x304258 WordArrayAt (was 00304258_WordArrayAt.cpp) =====
// 0x304258 WordArrayAt(array, i): array = {in use +0, count +4, words +8}: the address of word i, or 0 if array is
// 0, not in use, or i >= count.
#include "ps2x_decomp.h"
namespace fn_00304258 {
PS2X_DECOMP(0x304258, WordArrayAt, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), i = arg(ctx, 1);
    if (array == 0 || g.ld32(array) == 0 || !(i < g.ld32(array + 4)))
        return ret(ctx, 0);
    ret(ctx, g.ld32(array + 8) + (i << 2));
}
} // namespace fn_00304258

// ===== 0x304290 NonEmpty304290 (was 00304290_NonEmpty304290.cpp) =====
// 0x304290 NonEmpty304290 (p): p when p and its first word are both nonzero, else 0
#include "decomp_d.h"
namespace fn_00304290 {
PS2X_DECOMP(0x304290, NonEmpty304290, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 4) == 0 || g.ld32(arg(ctx, 0)) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_00304290

// ===== 0x3042B0 ResizeWorkBuffer (was 003042b0_ResizeWorkBuffer.cpp) =====
// 0x3042B0 ResizeWorkBuffer (obj, size): frees the old buffer (+0x20, with the free hook at 0x7310D4) and allocates size bytes (alloc hook
// 0x7310D0, flags 0x30409) as the new one (+0x20, size +0x24); returns it, or on failure reports error 0x80000013 (the
// record {1, 0x24A120(0x80000013, size)} to 0x24A068) and returns 0
#include "decomp_d.h"
namespace fn_003042b0 {
PS2X_DECOMP(0x3042B0, ResizeWorkBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t obj = arg(ctx, 0);
    const uint64_t size64 = reg64(ctx, 5);
    const uint32_t old = g.ld32(obj + 0x20);
    setReg(ctx, 4, old);
    if (old != 0)
    {
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u));
        g.st32(obj + 0x20, 0);
        g.st32(obj + 0x24, 0);
    }
    setReg64(ctx, 4, size64);
    setReg(ctx, 5, 0x30409);
    jal(rdram, ctx, runtime, g.ld32(0x7310D0u));
    const uint64_t buf = reg64(ctx, 2);
    g.st32(obj + 0x20, static_cast<uint32_t>(buf));
    if (buf != 0)
    {
        g.st32(obj + 0x24, static_cast<uint32_t>(size64));
        retVoid(ctx);
        return;
    }
    const uint32_t report = frame.at(0);
    g.st32(report, 1);
    setReg(ctx, 4, 0x80000013u);
    setReg64(ctx, 5, size64);
    jal(rdram, ctx, runtime, 0x24A120u);
    g.st32(report + 4, static_cast<uint32_t>(reg64(ctx, 2)));
    setReg(ctx, 4, report);
    jal(rdram, ctx, runtime, 0x24A068u);
    ret(ctx, 0);
}
} // namespace fn_003042b0

// ===== 0x304358 GetField20_304358 (was 00304358_GetField20_304358.cpp) =====
// 0x304358 GetField20_304358(obj): the word at +0x20.
#include "ps2x_decomp.h"
namespace fn_00304358 {
PS2X_DECOMP(0x304358, GetField20_304358, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x20));
}
} // namespace fn_00304358

// ===== 0x304360 CompileBatch (was 00304360_CompileBatch.cpp) =====
// 0x304360 CompileBatch (batch): checks it (0x80000016 for none, 0x34 without +0, 0x24 when the current slot +0x28 is out of range
// or empty; reported with 0x24A068({1, 0x24A120(code)}) and 0); no slots: +0 = 0 and returns batch; sizes the buffer (+0x20, room +0x24)
// from the slot limit and 0x303470 / 0x3039A8 / 0x3039E8 (growing it with 0x303520), lays the batch out again (0x304120 gives the new
// one), moves the slots' 12-byte entries to the buffer end and packs their word blocks after the slot table, finishes (0x306178, 0x303520
// to the used size), then for each slot, last first: first reference runs the object's +8 hook, then its +0x10 hook(slot); then each +0x18
// hook(slot, batch); on a failure releases what was taken (+0x14 hooks, +0xC when the count +0x3C drops to 0), restores the layout
// (CopyBatchList(batch, batch)) and returns 0; else +0 = 0 and returns the new batch
#include "decomp_d.h"
namespace fn_00304360 {
PS2X_DECOMP(0x304360, CompileBatch, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t sp = reg(ctx, 29), gp = reg(ctx, 28);
    uint32_t batch = arg(ctx, 0);
    const uint32_t kEnd = 0x6B3D54u;
    const auto limit = [&] { return g.ld32(g.ld32(0x6B4190u) + 0x730FC8u + 0x38); };
    const auto error = [&](uint32_t code) {
        g.st32(sp, 1);
        g.st32(sp + 4, jal(rdram, ctx, runtime, 0x24A120u, {code}));
        jal(rdram, ctx, runtime, 0x24A068u, {sp});
        ret(ctx, 0);
    };

    if (batch == 0)
        return error(0x80000016u);
    if (g.ld32(batch) == 0)
        return error(0x34);
    if (g.ld32(batch + 4) == 0)
    {
        g.st32(batch, 0);
        ret(ctx, batch);
        return;
    }
    const uint32_t current = g.ld32(batch + 0x28);
    if (!(current < g.ld32(batch + 4)) || g.ld32(g.ld32(batch + 8) + current * 0x28) == 0)
        return error(0x24);

    // the size it needs
    const uint32_t per = jal(rdram, ctx, runtime, 0x303470u, {batch});
    const uint32_t lim = limit();
    uint32_t size = lim * 0xB4;
    setReg(ctx, 5, 0xB4);
    uint32_t need = lim * 0xC + jal(rdram, ctx, runtime, 0x3039A8u, {batch});
    const uint32_t count = g.ld32(batch + 4), words = count * per;
    need += count * 0x14 + words * 0x24 + words * 16;
    setReg(ctx, 5, per);
    setReg(ctx, 6, words * 0x24);
    need += jal(rdram, ctx, runtime, 0x3039E8u, {batch});
    if (size < need)
        size = need;
    if (g.ld32(batch + 0x24) < size)
    {
        if (jal(rdram, ctx, runtime, 0x303520u, {batch, size}) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    g.st32(kEnd, 0);
    g.st32(gp - 0x7320, g.ld32(batch + 0x20) + size);
    batch = jal(rdram, ctx, runtime, 0x304120u, {batch});
    if (batch == 0)
    {
        ret(ctx, 0);
        return;
    }

    // the slots' 12-byte entries go to the end of the buffer, last first
    const uint32_t n = g.ld32(batch + 4), lim2 = limit();
    const uint32_t slots = g.ld32(batch + 8);
    uint32_t blocks = slots + lim2 * 0x28;
    uint32_t from = blocks + lim2 * 0x80 + n * 0xC - 0xC;
    uint32_t to = g.ld32(batch + 0x20) + size - 0xC;
    setReg(ctx, 7, slots);
    setReg(ctx, 8, 0x28);
    for (int32_t i = static_cast<int32_t>(n) - 1; i >= 0; i--, from -= 0xC, to -= 0xC)
    {
        const uint64_t w = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        g.stu64(to, w);
        g.st32(to + 8, z);
        g.st32(g.ld32(batch + 8) + static_cast<uint32_t>(i) * 0x28 + 0x1C, to);
    }
    const uint32_t entries = from; // just before the first one

    // pack each slot's words after the slot table
    uint32_t packed = g.ld32(batch + 8) + g.ld32(batch + 4) * 0x28, total = 0;
    for (uint32_t i = 0; i < g.ld32(batch + 4); i++, blocks += 0x80)
    {
        const uint32_t slot = g.ld32(batch + 8) + i * 0x28;
        const uint32_t k = g.ld32(slot + 4);
        if (k == 0)
            g.st32(slot + 8, 0);
        else
        {
            jal(rdram, ctx, runtime, 0x1D7F70u, {packed, blocks, k << 2});
            g.st32(g.ld32(batch + 8) + i * 0x28 + 8, packed);
        }
        const uint32_t used = g.ld32(g.ld32(batch + 8) + i * 0x28 + 4);
        total += used;
        packed += used * 4;
    }
    g.st32(gp - 0x7320, entries);
    g.st32(kEnd, blocks + total * 4);
    if (jal(rdram, ctx, runtime, 0x306178u, {batch}) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const auto undo = [&] {
        jal(rdram, ctx, runtime, 0x303698u, {batch, batch});
        ret(ctx, 0);
    };
    if (jal(rdram, ctx, runtime, 0x303520u, {batch, g.ld32(kEnd) - g.ld32(batch + 0x20)}) == 0)
        return undo();
    for (uint32_t i = 0; i < g.ld32(batch + 4); i++)
        g.st32(g.ld32(batch + 8) + i * 0x28 + 0x1C, 0);

    // take each slot's object (last first): +8 on its first reference, then +0x10(slot)
    uint32_t keep = 0; // how many slots (from the end) hold a reference when something fails
    bool failed = false;
    for (int32_t i = static_cast<int32_t>(g.ld32(batch + 4)) - 1; i >= 0; i--)
    {
        const uint32_t slot = g.ld32(batch + 8) + static_cast<uint32_t>(i) * 0x28;
        const uint32_t obj = g.ld32(slot);
        const uint32_t refs = g.ld32(obj + 0x3C);
        g.st32(obj + 0x3C, refs + 1);
        bool ok = true;
        if (refs == 0 && g.ld32(obj + 8) != 0)
            ok = jal(rdram, ctx, runtime, g.ld32(obj + 8), {obj}) != 0;
        if (ok && g.ld32(obj + 0x10) != 0)
        {
            if (jal(rdram, ctx, runtime, g.ld32(obj + 0x10), {slot}) == 0)
            {
                // drop this reference again
                g.st32(obj + 0x3C, g.ld32(obj + 0x3C) - 1);
                if (g.ld32(obj + 0x3C) == 0 && g.ld32(obj + 0xC) != 0)
                    jal(rdram, ctx, runtime, g.ld32(obj + 0xC), {obj});
                ok = false;
            }
        }
        if (!ok)
        {
            keep = g.ld32(batch + 4) - (static_cast<uint32_t>(i) + 1);
            failed = true;
            break;
        }
    }
    if (!failed)
    {
        // then +0x18(slot, batch), last first
        for (int32_t i = static_cast<int32_t>(g.ld32(batch + 4)) - 1; i >= 0; i--)
        {
            const uint32_t slot = g.ld32(batch + 8) + static_cast<uint32_t>(i) * 0x28;
            const uint32_t hook = g.ld32(g.ld32(slot) + 0x18);
            if (hook != 0 && jal(rdram, ctx, runtime, hook, {slot, batch}) == 0)
            {
                keep = g.ld32(batch + 4);
                failed = true;
                break;
            }
        }
    }
    if (!failed)
    {
        g.st32(batch, 0);
        ret(ctx, batch);
        return;
    }

    // release the references taken: +0x14(slot), then +0xC(obj) when the count drops to 0
    for (uint32_t i = g.ld32(batch + 4) - keep; i < g.ld32(batch + 4); i++)
    {
        const uint32_t slot = g.ld32(batch + 8) + i * 0x28;
        const uint32_t obj = g.ld32(slot);
        if (g.ld32(obj + 0x14) != 0)
        {
            setReg(ctx, 4, slot);
            jal(rdram, ctx, runtime, g.ld32(obj + 0x14));
        }
        g.st32(obj + 0x3C, g.ld32(obj + 0x3C) - 1);
        if (g.ld32(obj + 0x3C) == 0 && g.ld32(obj + 0xC) != 0)
            jal(rdram, ctx, runtime, g.ld32(obj + 0xC), {obj});
    }
    undo();
}
} // namespace fn_00304360

// ===== 0x304878 PrepareGeometryBlock (was 00304878_PrepareGeometryBlock.cpp) =====
// 0x304878 PrepareGeometryBlock (blk): once (blk->+0 set afterwards): makes room for the current scene's count (0x730FC8 + *0x6B4190, +0x38) of 0xB4-byte
// records: grows existing data (ResizeGeometryBlock, then 0x303698(blk, blk)) or allocates it (alloc hook 0x7310D0, flags
// 0x1030409; error 0x80000013 when that fails); then for each entry (+4 of them, 0x28 bytes from +8) runs its type's set-up
// (type = entry+0, hook type+0x14 on the entry), drops the type's use count (+0x3C) and runs its release hook (type+0xC)
// when that reaches 0, and clears entry+0xC; returns blk, or 0 on failure
#include "decomp_d.h"
namespace fn_00304878 {
PS2X_DECOMP(0x304878, PrepareGeometryBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t sp = reg(ctx, 29), blk = arg(ctx, 0);
    const uint64_t blk64 = reg64(ctx, 4);
    if (g.ld32(blk) != 0)
    {
        setReg64(ctx, 2, blk64);
        retVoid(ctx);
        return;
    }
    const uint32_t scene = 0x730FC8u + g.ld32(0x6B4190u);
    const uint32_t size = g.ld32(scene + 0x38) * 0xB4;
    setReg(ctx, 6, 0x730FC8u); // a2 still holds the scene table base in the game
    if (g.ld32(blk + 8) != 0)
    {
        if (g.ld32(blk + 0x24) < size)
        {
            jal(rdram, ctx, runtime, 0x303520u, {blk, size});
            if (reg64(ctx, 2) == 0)
            {
                ret(ctx, 0);
                return;
            }
        }
        jal(rdram, ctx, runtime, 0x303698u, {blk, blk});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    else
    {
        jal(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x108), {size, 0x1030409u});
        const uint32_t data = reg(ctx, 2);
        g.st32(blk + 0x20, data);
        if (reg64(ctx, 2) == 0)
        {
            g.st32(sp, 1);
            g.st32(sp + 4, jal(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
            jal(rdram, ctx, runtime, 0x24A068u, {sp});
            ret(ctx, 0);
            return;
        }
        g.st32(blk + 0x24, size);
        g.st32(blk + 8, data);
    }
    const uint32_t entries = g.ld32(blk + 8);
    g.st32(blk, 1);
    if (entries != 0 && g.ld32(blk + 4) != 0)
    {
        for (uint32_t i = 0, off = 0; i < g.ld32(blk + 4); i++, off += 0x28)
        {
            const uint32_t entry = g.ld32(blk + 8) + off;
            const uint32_t hooks = g.ld32(entry) + 4;
            const uint32_t setup = g.ld32(hooks + 0x10);
            if (setup != 0)
            {
                setReg(ctx, 4, entry); // (only a0 is set; the game passes the other registers on as they are)
                jal(rdram, ctx, runtime, setup);
            }
            const uint32_t type = g.ld32(g.ld32(blk + 8) + off);
            const uint32_t uses = g.ld32(type + 0x3C) - 1;
            g.st32(type + 0x3C, uses);
            if (uses == 0)
            {
                const uint32_t release = g.ld32(hooks + 8);
                if (release != 0)
                {
                    setReg(ctx, 4, g.ld32(g.ld32(blk + 8) + off));
                    jal(rdram, ctx, runtime, release);
                }
            }
            g.st32(g.ld32(blk + 8) + off + 0xC, 0);
        }
    }
    setReg64(ctx, 2, blk64);
    retVoid(ctx);
}
} // namespace fn_00304878

// ===== 0x304A18 FindNamedEntry (was 00304a18_FindNamedEntry.cpp) =====
// 0x304A18 FindNamedEntry (table, key, after, &index): searches the table's entries (count +4, 0x28-byte entries from +8; each starts with a
// pointer to its name pointer) for one the compare hook (0x730FC8+0xE8; 0 = equal) matches with key, starting after the
// entry `after` when given; returns the entry and sets *index to its number (when index is given), else 0 and -1
#include "decomp_d.h"
namespace fn_00304a18 {
PS2X_DECOMP(0x304A18, FindNamedEntry, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), index = arg(ctx, 3);
    const uint64_t key = reg64(ctx, 5), after = reg64(ctx, 6), indexPtr = reg64(ctx, 7);
    if (reg64(ctx, 4) != 0 && key != 0 && g.ld32(table + 4) != 0)
    {
        uint32_t e = g.ld32(table + 8);
        int32_t left = static_cast<int32_t>(g.ld32(table + 4));
        if (after != 0)
        {
            // step past `after` (the count runs one further, as in the game)
            const bool first = sext(e) == after;
            e += 0x28;
            if (!first && left > 0)
            {
                for (;;)
                {
                    const bool hit = sext(e) == after;
                    left--;
                    if (hit || left <= 0)
                        break;
                    e += 0x28;
                }
                e += 0x28;
            }
            left--;
        }
        for (; left > 0; e += 0x28)
        {
            const uint32_t name = g.ld32(e);
            if (name != 0)
            {
                setReg(ctx, 4, g.ld32(name));
                setReg64(ctx, 5, key);
                jal(rdram, ctx, runtime, g.ld32(0x730FC8u + 0xE8));
                if (reg64(ctx, 2) == 0)
                {
                    if (indexPtr != 0)
                        g.st32(index, g.ld32(table + 4) - left);
                    ret(ctx, e);
                    return;
                }
            }
            left--;
        }
    }
    if (indexPtr != 0)
        g.st32(index, 0xFFFFFFFFu);
    ret(ctx, 0);
}
} // namespace fn_00304a18

// ===== 0x304B30 AddSlotsChained (was 00304b30_AddSlotsChained.cpp) =====
// 0x304B30 AddSlotsChained (list, &first, item, ...): adds the 0-ended items (a2, then a3 / t0-t3 saved as 64-bit varargs at +0xF8)
// to list as new 0x28-byte slots after its +4 used ones (list->+8): each with 0x303A88(list, slot, item) and, from the second on, chained to
// the one before (0x304D90(list, 0x304258(previous, 0), 0x304290(slot))); when all go in: *first = the old count (if &first) and returns
// list; when one fails it is released (0x248BE0(slot, list) when the chaining failed) along with the ones already added, newest first,
// and returns 0; 0 with no items; error 0x80000016 (no list), 0x34 (no list->+0), 0x2A (more than the limit at [gp-0x6EE0] + 0x731000):
// 0x24A068({1, 0x24A120(code)}) and 0
#include "decomp_d.h"
namespace fn_00304b30 {
PS2X_DECOMP(0x304B30, AddSlotsChained, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x120);
    const uint32_t sp = reg(ctx, 29), list = arg(ctx, 0), first = arg(ctx, 1), item0 = arg(ctx, 2);
    const uint32_t varargs = sp + 0xF8;
    for (int i = 0; i < 5; ++i)
        g.st64(varargs + 8 * i, reg64(ctx, 7 + i));
    for (int i = 0; i < 4; ++i)
        g.stf(sp + 0xE8 + 4 * i, ctx->f[12 + 2 * i]);

    // the error report: 0x24A068({1, 0x24A120(code)})
    const auto error = [&](uint32_t code) {
        g.st32(sp, 1);
        g.st32(sp + 4, jal(rdram, ctx, runtime, 0x24A120u, {code}));
        jal(rdram, ctx, runtime, 0x24A068u, {sp});
        ret(ctx, 0);
    };
    // item k: a2 for 0, else the low word of vararg k - 1
    const auto item = [&](uint32_t k) { return k == 0 ? item0 : g.ld32(varargs + (k - 1) * 8); };

    if (list == 0)
        return error(0x80000016u);
    if (g.ld32(list) == 0)
        return error(0x34);

    uint32_t count = 0;
    if (item0 != 0)
        while (item(++count) != 0)
        {
        }
    if (count == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t used = g.ld32(list + 4);
    if (g.ld32(g.ld32(reg(ctx, 28) - 0x6EE0) + 0x730FC8u + 0x38) < used + count)
        return error(0x2A);

    // add them, chaining each to the one before
    setReg(ctx, 7, varargs); // left in a3
    uint32_t added = 0, previous = 0;
    for (uint32_t it; (it = item(added)) != 0; added++)
    {
        const uint32_t slot = g.ld32(list + 8) + (used + added) * 0x28;
        jal(rdram, ctx, runtime, 0x303A88u, {list, slot, it});
        if (reg64(ctx, 2) == 0)
            break;
        if (previous != 0)
        {
            const uint32_t from = jal(rdram, ctx, runtime, 0x304258u, {previous, 0});
            const uint32_t to = jal(rdram, ctx, runtime, 0x304290u, {slot});
            jal(rdram, ctx, runtime, 0x304D90u, {list, from, to});
            if (reg64(ctx, 2) == 0)
            {
                jal(rdram, ctx, runtime, 0x248BE0u, {slot, list});
                break;
            }
        }
        previous = slot;
    }
    if (added == count) // (the game checks only the count, also after a failure)
    {
        if (first != 0)
            g.st32(first, used);
        ret(ctx, list);
        return;
    }

    // release the ones already added, newest first
    for (uint32_t k = added; k-- != 0;)
        jal(rdram, ctx, runtime, 0x248BE0u, {g.ld32(list + 8) + (used + k) * 0x28, list});
    ret(ctx, 0);
}
} // namespace fn_00304b30

// ===== 0x304D90 IndexOf304D90 (was 00304d90_IndexOf304D90.cpp) =====
// 0x304D90 IndexOf304D90 (obj, out, item): when obj and obj->+0 are set, *out == -1 and item and item->+0 are set:
// i = 0x3040D0(obj, item) (its index); i != -1: *out = i, returns obj. Otherwise 0
#include "decomp_d.h"
namespace fn_00304d90 {
PS2X_DECOMP(0x304D90, IndexOf304D90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1), item = arg(ctx, 2);
    if (obj == 0 || g.ld32(obj) == 0 || out == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t cur = g.ld32(out);
    if (cur != 0xFFFFFFFFu || item == 0 || g.ld32(item) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x3040D0u, {obj, item});
    if (reg64(ctx, 2) == sext(cur))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(out, reg(ctx, 2));
    ret(ctx, obj);
}
} // namespace fn_00304d90

// ===== 0x304E28 NewTable304E28 (was 00304e28_NewTable304E28.cpp) =====
// 0x304E28 NewTable304E28 (owner, n): a 0x14-byte header and n * 0x24 bytes of entries from StackAllocTop (0x303370); the header
// gets +0xC = entries, +4 = n, +0x10 = owner, +0 = +8 = 0 and is returned. 0 when either allocation fails (the
// header's +0xC is still written)
#include "decomp_d.h"
namespace fn_00304e28 {
PS2X_DECOMP(0x304E28, NewTable304E28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), n = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x303370u, {0x14u});
    const uint64_t hdr = reg64(ctx, 2);
    if (hdr == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t h = static_cast<uint32_t>(hdr);
    const uint32_t ents = jal(rdram, ctx, runtime, 0x303370u, {n * 0x24u});
    const bool ok = reg64(ctx, 2) != 0;
    g.st32(h + 0xC, ents);
    if (!ok)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(h + 4, n);
    g.st32(h + 0x10, owner);
    g.st32(h, 0);
    g.st32(h + 8, 0);
    setReg64(ctx, 2, hdr);
    retVoid(ctx);
}
} // namespace fn_00304e28

// ===== 0x304EA0 FindEntry24 (was 00304ea0_FindEntry24.cpp) =====
// 0x304EA0 FindEntry24(array, key): array = {count +0, ..., entries +0xC}: the first 0x24-byte entry whose +0 is key,
// or 0.
#include "ps2x_decomp.h"
namespace fn_00304ea0 {
PS2X_DECOMP(0x304EA0, FindEntry24, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), key = arg(ctx, 1);
    const uint32_t count = g.ld32(array);
    if (count == 0)
        return ret(ctx, 0);
    uint32_t e = g.ld32(array + 0xC);
    for (uint32_t i = 1;; ++i, e += 0x24)
    {
        if (g.ld32(e) == key)
            return ret(ctx, e);
        if (!(i < count))
            return ret(ctx, 0);
    }
}
} // namespace fn_00304ea0

// ===== 0x304EE0 FindOrAddEntry24 (was 00304ee0_FindOrAddEntry24.cpp) =====
// 0x304EE0 FindOrAddEntry24 (tab, key, kind, x, y): e = 0x304EA0(the same arguments) (a lookup); found: kind 1 sets e->+4 = 1 and
// e->+0x20 = y; returns e. Not found: appends entry tab->+0 (count, 0x24 bytes each at tab->+0xC) =
// {key, kind, x, +0xC 0, +0x10 0, tab, +0x18 0, -1, y} and returns it
#include "decomp_d.h"
namespace fn_00304ee0 {
PS2X_DECOMP(0x304EE0, FindOrAddEntry24, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0), key = arg(ctx, 1), kind = arg(ctx, 2), x = arg(ctx, 3), y = arg(ctx, 4);
    const uint32_t e = jal(rdram, ctx, runtime, 0x304EA0u);
    if (e != 0)
    {
        if (kind == 1)
        {
            g.st32(e + 4, kind);
            g.st32(e + 0x20, y);
        }
        ret(ctx, e);
        return;
    }
    const uint32_t n = g.ld32(tab);
    g.st32(tab, n + 1);
    const uint32_t ne = g.ld32(tab + 0xC) + n * 0x24;
    g.st32(ne, key);
    g.st32(ne + 4, kind);
    g.st32(ne + 8, x);
    g.st32(ne + 0x14, tab);
    g.st32(ne + 0x1C, 0xFFFFFFFFu);
    g.st32(ne + 0x20, y);
    g.st32(ne + 0x10, 0);
    g.st32(ne + 0xC, 0);
    g.st32(ne + 0x18, 0);
    ret(ctx, ne);
}
} // namespace fn_00304ee0

// ===== 0x304FA0 SwapRemove24 (was 00304fa0_SwapRemove24.cpp) =====
// 0x304FA0 SwapRemove24(array, item): array = {count +0, ..., entries +0xC} of 0x24-byte entries: the last entry is
// copied over item (unless item is the last; 32 bytes read then written, then the last word) and the count goes
// down by one. Returns the new count.
#include "ps2x_decomp.h"
namespace fn_00304fa0 {
PS2X_DECOMP(0x304FA0, SwapRemove24, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t end = g.ld32(array) * 0x24u + g.ld32(array + 0xC);
    if (item != end - 0x24)
    {
        uint8_t buf[32];
        for (uint32_t i = 0; i < 32; ++i)
            buf[i] = g.ld8(end - 0x24 + i);
        for (uint32_t i = 0; i < 32; ++i)
            g.st8(item + i, buf[i]);
        g.st32(item + 0x20, g.ld32(end - 4));
    }
    const uint32_t count = g.ld32(array) - 1;
    g.st32(array, count);
    ret(ctx, count);
}
} // namespace fn_00304fa0

// ===== 0x305020 IndexOfEntryC (was 00305020_IndexOfEntryC.cpp) =====
// 0x305020 IndexOfEntryC(array, key): array = {count +0, entries +4}: the index of the first 12-byte entry whose +0
// is key, or -1.
#include "ps2x_decomp.h"
namespace fn_00305020 {
PS2X_DECOMP(0x305020, IndexOfEntryC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), key = arg(ctx, 1);
    const uint32_t count = g.ld32(array);
    if (count == 0)
        return ret(ctx, 0xFFFFFFFFu);
    uint32_t e = g.ld32(array + 4);
    for (uint32_t i = 0;; e += 0xC)
    {
        if (g.ld32(e) == key)
            return ret(ctx, i);
        if (!(++i < count))
            return ret(ctx, 0xFFFFFFFFu);
    }
}
} // namespace fn_00305020
