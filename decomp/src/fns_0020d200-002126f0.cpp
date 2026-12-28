// Hand-written game functions 0x20D200 to 0x2126F0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x20D200 InitUpsampler_20D200
//   0x20D4D0 CopyIntoState1C4
//   0x20D4E8 SepUpsample_20D4E8
//   0x20D678 StoreThirdInFourth
//   0x20D680 ClearFourth
//   0x20D688 IntUpsample_20D688
//   0x20D7B0 H2V1Upsample
//   0x20D830 H2V2Upsample
//   0x20D908 H2V1FancyUpsample
//   0x20D9F8 JpegStdError
//   0x20DA68 JpegErrorExit
//   0x20DA98 JpegOutputMessage
//   0x20DAC0 JpegEmitMessage
//   0x20DB38 FormatMessage_20DB38
//   0x20DC50 JpegResetErrorMgr
//   0x20DC68 AllocSmall_20DC68
//   0x20DE80 AllocSarray_20DE80
//   0x20E0B0 AllocBarray_20E0B0
//   0x20E2E8 RealizeVirtArrays_20E2E8
//   0x20E608 DoSarrayIo_20E608
//   0x20E768 DoBarrayIo_20E768
//   0x20E8C8 AccessVirtSarray_20E8C8
//   0x20EAF8 AccessVirtBarray_20EAF8
//   0x20ED30 FreePool_20ED30
//   0x20EED0 InitMemoryMgr_20EED0
//   0x20F0A0 AllocLarge_20F0A0
//   0x20F1E0 JpegRequestVirtSarray
//   0x20F2B0 JpegRequestVirtBarray
//   0x20F380 Shutdown20F380
//   0x20F3E8 Second206BD8_20F3E8
//   0x20F408 Second206C00_20F408
//   0x20F428 Second206BD8_20F428
//   0x20F448 Second206C00_20F448
//   0x20F468 ReturnArg2_20F468
//   0x20F470 RaiseError31
//   0x20F4A8 Return0_20F4A8
//   0x20F4B0 Nothing_20F4B0
//   0x20F4B8 SelectNcolors_20F4B8
//   0x20F668 CreateColormap_20F668
//   0x20F8B8 CreateColorindex_20F8B8
//   0x20FAF8 CreateOditherTables_20FAF8
//   0x20FCE8 QuantizeFsDither_20FCE8
//   0x20FF10 StartPass1Quant_20FF10
//   0x2100D0 Init1PassQuantizer_2100D0
//   0x210230 JpegColorQuantize
//   0x2102E0 JpegColorQuantize3
//   0x210390 QuantizeOrdDither_210390
//   0x2104E8 QuantizeOrdDither3_2104E8
//   0x210638 DoNothing_210638
//   0x210640 SetMode2EAndCallSlot0
//   0x210678 UpdateBox_210678
//   0x210B88 MedianCut_210B88
//   0x210DB0 ComputeColor_210DB0
//   0x211010 FindNearbyColors_211010
//   0x211300 FillInverseCmap_211300
//   0x2115F0 Pass2FsDither_2115F0
//   0x211960 StartPass2Quant_211960
//   0x211BD0 Init2PassQuantizer_211BD0
//   0x211E78 JpegPrescanQuantize
//   0x211F20 MapPixelsNoDither_211F20
//   0x212048 SelectColors_212048
//   0x212168 DoNothing_212168
//   0x212170 SetFlag1C_1CC
//   0x212180 Call328AE0SumMinus1
//   0x2121A0 RoundDownVia329360
//   0x2121D0 Call1D7F70ForPairs
//   0x212248 Call1D7F70Swap
//   0x212270 ClearBytes_212270
//   0x212290 JpegStreamSrc
//   0x212350 SetFlag24_18
//   0x212360 JpegFillInputBuffer
//   0x212420 SkipInputData_212420
//   0x212568 DoNothing_212568
//   0x212570 InflateInit2_212570
//   0x2126F0 UpdateWindow_2126F0

// ===== 0x20D200 InitUpsampler_20D200 (was 0020d200_InitUpsampler_20D200.cpp) =====
// 0x20D200 InitUpsampler(cinfo): libjpeg jdsample jinit_upsampler. The 0xA0-byte upsampler comes from alloc_small
// (cinfo +4: +0) into cinfo +0x1C4 with start_pass_upsample / sep_upsample (0x20D4D0 / 0x20D4E8). CCIR601 sampling
// is an error (0x19). Each component gets its row group height (+0x64) and method (+0x34): noop, fullsize, h2v1 or
// h2v2 (fancy when wanted, the scaled size is over 1 and the component is over 2 samples wide; h2v2 fancy needs
// context rows, +8), or int_upsample with its expansions (+0x8C / +0x96 bytes); other ratios are an error (0x26).
// Those that need one get a colour buffer (+0xC) from alloc_sarray (+8) of the output width rounded up.
#include "ps2x_decomp.h"
namespace fn_0020d200 {
PS2X_DECOMP(0x20D200, InitUpsampler, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const auto setLoHi = [&](uint32_t lo, uint32_t hi) { ctx->lo = sext(lo); ctx->hi = sext(hi); };
    // div: PS2RECOMP-QUIRK: by 0 gives lo = dividend < 0 ? 1 : -1 and hi = dividend, and the game's break 7 goes to
    // handleBreak and the game keeps going; on the PS2 the break traps first.
    const auto divide = [&](int32_t a, int32_t b, int32_t &rem) {
        int32_t q;
        if (b == 0)
            q = a < 0 ? 1 : -1, rem = a;
        else if (b == -1 && a == INT32_MIN)
            q = a, rem = 0;
        else
            q = a / b, rem = a % b;
        setLoHi(static_cast<uint32_t>(q), static_cast<uint32_t>(rem));
        return q;
    };
    const auto multiply = [&](int32_t a, int32_t b) {
        const int64_t p = static_cast<int64_t>(a) * b;
        setLoHi(static_cast<uint32_t>(p), static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<int32_t>(p);
    };
    const auto errorExit = [&](uint32_t code) {
        const uint32_t err = g.ld32(cinfo);
        setReg(ctx, 5, err);
        g.st32(err + 0x14u, code);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo});
    };

    setReg(ctx, 5, 1);
    setReg(ctx, 6, 0xA0);
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {}); // alloc_small(cinfo, JPOOL_IMAGE, 0xA0)
    const uint32_t up = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(cinfo + 0x1C4u, up);
    g.st32(up + 0u, 0x20D4D0u); // start_pass_upsample
    g.st32(up + 4u, 0x20D4E8u); // sep_upsample
    g.st32(up + 8u, 0);         // need_context_rows
    if (g.ld32(cinfo + 0x12Cu) != 0)
        errorExit(0x19); // JERR_CCIR601_NOTIMPL

    bool doFancy = false;
    if (g.ld32(cinfo + 0x4Cu) != 0)
        doFancy = !(static_cast<int32_t>(g.ld32(cinfo + 0x13Cu)) < 2);

    if (static_cast<int32_t>(g.ld32(cinfo + 0x24u)) <= 0)
        return ret(ctx, g.ld32(cinfo + 0x24u)); // v0: the component count
    uint32_t comp = g.ld32(cinfo + 0xD8u);
    int32_t ci = 0;
    do
    {
        const int32_t minScaled = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu));
        const int32_t scaled = static_cast<int32_t>(g.ld32(comp + 0x24u));
        bool needBuffer = true;
        if (minScaled == 0)
            runtime->handleBreak(rdram, ctx); // break 0, 7
        const int32_t hProd = multiply(static_cast<int32_t>(g.ld32(comp + 8u)), scaled);
        const int32_t maxH = static_cast<int32_t>(g.ld32(cinfo + 0x134u));
        const int32_t vProd = multiply(static_cast<int32_t>(g.ld32(comp + 0xCu)), scaled);
        const int32_t maxV = static_cast<int32_t>(g.ld32(cinfo + 0x138u));
        int32_t rem;
        const int32_t hIn = divide(hProd, minScaled, rem);
        const int32_t vIn = divide(vProd, minScaled, rem);
        const uint32_t slot = up + static_cast<uint32_t>(ci) * 4u;
        g.st32(slot + 0x64u, static_cast<uint32_t>(vIn)); // rowgroup_height
        setReg(ctx, 4, static_cast<uint32_t>(vIn));
        setReg(ctx, 5, static_cast<uint32_t>(maxV));
        setReg(ctx, 6, slot);
        setReg(ctx, 7, static_cast<uint32_t>(hIn));
        setReg(ctx, 8, static_cast<uint32_t>(maxH));
        setReg(ctx, 9, static_cast<uint32_t>(hIn));
        const uint32_t method = slot + 0x34u;
        const bool wide = doFancy && g.ld32(comp + 0x28u) >= 3u;

        if (g.ld32(comp + 0x30u) == 0)
        {
            g.st32(method, 0x20D680u); // noop_upsample
            needBuffer = false;
        }
        else if (hIn == maxH && vIn == maxV)
        {
            g.st32(method, 0x20D678u); // fullsize_upsample
            needBuffer = false;
        }
        else if (static_cast<int32_t>(static_cast<uint32_t>(hIn) << 1) == maxH && vIn == maxV)
            g.st32(method, wide ? 0x20D908u : 0x20D7B0u); // h2v1_fancy_upsample / h2v1_upsample
        else if (static_cast<int32_t>(static_cast<uint32_t>(hIn) << 1) == maxH && static_cast<int32_t>(static_cast<uint32_t>(vIn) << 1) == maxV)
        {
            if (wide)
            {
                g.st32(method, 0x20D058u); // h2v2_fancy_upsample
                g.st32(up + 8u, 1);
            }
            else
                g.st32(method, 0x20D830u); // h2v2_upsample
        }
        else
        {
            const int32_t hExpand = divide(maxH, hIn, rem);
            if (hIn == 0)
                runtime->handleBreak(rdram, ctx); // break 0, 7
            setReg(ctx, 6, static_cast<uint32_t>(hExpand));
            bool fractional = rem != 0;
            if (!fractional)
            {
                const int32_t vExpand = divide(maxV, vIn, rem);
                if (vIn == 0)
                    runtime->handleBreak(rdram, ctx); // break 0, 7
                setReg(ctx, 5, static_cast<uint32_t>(vExpand));
                fractional = rem != 0;
                if (!fractional)
                {
                    g.st32(method, 0x20D688u); // int_upsample
                    if (hIn == 0)
                        runtime->handleBreak(rdram, ctx); // break 0, 7 (checked again)
                    g.st8(up + 0x8Cu + static_cast<uint32_t>(ci), static_cast<uint8_t>(hExpand));
                    g.st8(up + 0x96u + static_cast<uint32_t>(ci), static_cast<uint8_t>(vExpand));
                }
            }
            if (fractional)
                errorExit(0x26); // JERR_FRACT_SAMPLE_NOTIMPL
        }

        if (needBuffer)
        {
            setReg64(ctx, 4, g.ld32(cinfo + 0x70u)); // output_width, zero-extended
            setReg(ctx, 5, g.ld32(cinfo + 0x134u));
            call(rdram, ctx, runtime, 0x2121A0u, {}); // jround_up
            const uint32_t width = static_cast<uint32_t>(reg64(ctx, 2));
            const uint32_t allocSarray = g.ld32(g.ld32(cinfo + 4u) + 8u);
            setReg(ctx, 8, allocSarray);
            call(rdram, ctx, runtime, allocSarray, {cinfo, 1u, width, g.ld32(cinfo + 0x138u)});
            g.st32(slot + 0xCu, static_cast<uint32_t>(reg64(ctx, 2))); // color_buf
        }
        ++ci;
        comp += 0x54u;
    } while (ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)));
    ret(ctx, 0u); // v0: the loop's last compare
}
} // namespace fn_0020d200

// ===== 0x20D4D0 CopyIntoState1C4 (was 0020d4d0_CopyIntoState1C4.cpp) =====
// 0x20D4D0 CopyIntoState1C4(obj): with s = word obj+0x1C4: s+0x5C = word obj+0x138 (left in v0), s+0x60 = word
// obj+0x74.
#include "ps2x_decomp.h"
namespace fn_0020d4d0 {
PS2X_DECOMP(0x20D4D0, CopyIntoState1C4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // the state block (obj+0x1C4) may sit at any address, special ones included
    const uint32_t obj = arg(ctx, 0);
    const uint32_t state = ld32(rdram, obj + 0x1C4u);
    const uint32_t first = ld32(rdram, obj + 0x138u);
    g.st32(state + 0x5Cu, first);
    const uint32_t second = ld32(rdram, obj + 0x74u);
    g.st32(state + 0x60u, second);
    setReg(ctx, 5, state);
    setReg(ctx, 3, second);
    ret(ctx, first);
}
} // namespace fn_0020d4d0

// ===== 0x20D4E8 SepUpsample_20D4E8 (was 0020d4e8_SepUpsample_20D4E8.cpp) =====
// 0x20D4E8 SepUpsample(cinfo, in, inGroup*, inAvail, out t0, outRow* t1, outAvail t2): libjpeg jdsample
// sep_upsample. When the upsampler (+0x1C4) has used up its rows (next_row_out +0x5C >= max_v_samp_factor +0x138),
// each component's method (+0x34 + ci * 4) upsamples its row group (height +0x64 + ci * 4) into color_buf (+0xC +
// ci * 4), and next_row_out starts again. Then as many rows as are left, still to go (+0x60) and fit in the output
// go through color_convert (cinfo +0x1C8's +4); the counters move on and a used-up group bumps *inGroup. Returns 1,
// or the new *inGroup.
#include "ps2x_decomp.h"
namespace fn_0020d4e8 {
PS2X_DECOMP(0x20D4E8, SepUpsample, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), in = arg(ctx, 1), inGroup = arg(ctx, 2);
    const uint32_t out = reg(ctx, 8), outRow = reg(ctx, 9), outAvail = reg(ctx, 10);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{20, 0x60}, {23, 0x30}, {30, 0x20}, {16, 0xA0}, {17, 0x90}, {18, 0x80}, {19, 0x70}, {22, 0x40}, {21, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    g.st32(frame.at(0), inGroup);
    g.st32(frame.at(4), out);

    const uint32_t up = g.ld32(cinfo + 0x1C4u);
    if (!(static_cast<int32_t>(g.ld32(up + 0x5Cu)) < static_cast<int32_t>(g.ld32(cinfo + 0x138u))))
    {
        uint32_t comp = g.ld32(cinfo + 0xD8u);
        for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
        {
            const uint32_t k = static_cast<uint32_t>(ci) * 4u;
            const uint32_t height = g.ld32(up + 0x64u + k);
            const uint32_t group = g.ld32(g.ld32(frame.at(0)));
            const int64_t p = static_cast<int64_t>(static_cast<int32_t>(group)) * static_cast<int32_t>(height);
            ctx->lo = sext(static_cast<uint32_t>(p));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
            const uint32_t buf = g.ld32(in + k);
            const uint32_t fn = g.ld32(up + 0x34u + k);
            setReg(ctx, 2, height);
            setReg(ctx, 3, fn);
            setReg(ctx, 8, buf);
            call(rdram, ctx, runtime, fn, {cinfo, comp, buf + static_cast<uint32_t>(p) * 4u, up + 0xCu + k});
        }
        g.st32(up + 0x5Cu, 0u);
    }

    const uint32_t next = g.ld32(up + 0x5Cu);
    uint32_t rows = g.ld32(cinfo + 0x138u) - next;
    const uint32_t toGo = g.ld32(up + 0x60u);
    if (toGo < rows)
        rows = toGo;
    const uint32_t done = g.ld32(outRow);
    const uint32_t room = outAvail - done;
    if (room < rows)
        rows = room;
    const uint32_t fn = g.ld32(g.ld32(cinfo + 0x1C8u) + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 2, g.ld32(frame.at(4)));
    setReg(ctx, 8, rows);
    call(rdram, ctx, runtime, fn, {cinfo, up + 0xCu, next, g.ld32(frame.at(4)) + done * 4u}); // color_convert
    g.st32(outRow, g.ld32(outRow) + rows);
    g.st32(up + 0x60u, g.ld32(up + 0x60u) - rows);
    const uint32_t nextOut = g.ld32(up + 0x5Cu) + rows;
    g.st32(up + 0x5Cu, nextOut);
    if (static_cast<int32_t>(nextOut) < static_cast<int32_t>(g.ld32(cinfo + 0x138u)))
        return ret(ctx, 1u);
    const uint32_t group = g.ld32(frame.at(0));
    const uint32_t bumped = g.ld32(group) + 1u;
    g.st32(group, bumped);
    ret(ctx, bumped);
}
} // namespace fn_0020d4e8

// ===== 0x20D678 StoreThirdInFourth (was 0020d678_StoreThirdInFourth.cpp) =====
// 0x20D678 StoreThirdInFourth(a, b, value, out): *out = value.
#include "ps2x_decomp.h"
namespace fn_0020d678 {
PS2X_DECOMP(0x20D678, StoreThirdInFourth, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 3), arg(ctx, 2));
    retVoid(ctx);
}
} // namespace fn_0020d678

// ===== 0x20D680 ClearFourth (was 0020d680_ClearFourth.cpp) =====
// 0x20D680 ClearFourth(a, b, c, out): *out = 0.
#include "ps2x_decomp.h"
namespace fn_0020d680 {
PS2X_DECOMP(0x20D680, ClearFourth, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 3), 0);
    retVoid(ctx);
}
} // namespace fn_0020d680

// ===== 0x20D688 IntUpsample_20D688 (was 0020d688_IntUpsample_20D688.cpp) =====
// 0x20D688 IntUpsample(cinfo, component, input, &output): libjpeg's int_upsample: each input pixel of the
// component's rows is repeated h times across (the upsampler +0x1C4's per-component bytes +0x8C / +0x96 hold h / v),
// over the output width (+0x70), and each output row is copied v - 1 more times below (Call1D7F70ForPairs =
// jcopy_sample_rows), for as many output rows as the largest vertical factor (+0x138). Returns 0 (or, with no
// rows, the factors' address, as the game leaves it).
#include "ps2x_decomp.h"
namespace fn_0020d688 {
PS2X_DECOMP(0x20D688, IntUpsample, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), component = arg(ctx, 1), input = arg(ctx, 2), outputAt = arg(ctx, 3);
    const Frame frame(ctx, 0x90);

    const uint32_t factors = g.ld32(cinfo + 0x1C4u) + g.ld32(component + 4u);
    const uint32_t output = g.ld32(outputAt);
    const int32_t v = g.ld8(factors + 0x96u);
    const int32_t h = g.ld8(factors + 0x8Cu);
    if (static_cast<int32_t>(g.ld32(cinfo + 0x138u)) <= 0)
        return ret(ctx, factors);
    uint32_t inRow = 0;
    for (int32_t outRow = 0; outRow < static_cast<int32_t>(g.ld32(cinfo + 0x138u)); outRow += v, ++inRow)
    {
        uint32_t out = g.ld32(output + static_cast<uint32_t>(outRow) * 4u);
        uint32_t in = g.ld32(input + inRow * 4u);
        const uint32_t end = out + g.ld32(cinfo + 0x70u);
        while (out < end)
        {
            const uint8_t value = g.ld8(in++);
            for (int32_t k = h; k > 0; --k)
                g.st8(out++, value);
        }
        if (v >= 2)
        {
            setReg(ctx, 8, static_cast<uint32_t>(v - 1));
            setReg(ctx, 9, g.ld32(cinfo + 0x70u));
            call(rdram, ctx, runtime, 0x2121D0u, {output, static_cast<uint32_t>(outRow), output,
                                                  static_cast<uint32_t>(outRow) + 1u}); // jcopy_sample_rows
        }
    }
    ret(ctx, 0);
}
} // namespace fn_0020d688

// ===== 0x20D7B0 H2V1Upsample (was 0020d7b0_H2V1Upsample.cpp) =====
// 0x20D7B0 H2V1Upsample(cinfo, comp, input, &output): libjpeg's h2v1_upsample: for each of the cinfo->max_v_samp
// rows (int at cinfo+0x138), every input byte is written twice into the output row until output_width bytes
// (cinfo+0x70) are filled (the last pair may go one byte past, as in the game).
#include "ps2x_decomp.h"
namespace fn_0020d7b0 {
PS2X_DECOMP(0x20D7B0, H2V1Upsample, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t cinfo = arg(ctx, 0), input = arg(ctx, 2);
    const uint32_t output = g.ld32(arg(ctx, 3));
    const int32_t rows = static_cast<int32_t>(g.ld32(cinfo + 0x138u));
    if (rows <= 0)
    {
        ret(ctx, static_cast<uint32_t>(rows));
        return;
    }
    int32_t row = 0;
    do
    {
        uint32_t out = g.ld32(output + static_cast<uint32_t>(row) * 4u);
        uint32_t in = g.ld32(input + static_cast<uint32_t>(row) * 4u);
        const uint32_t end = out + g.ld32(cinfo + 0x70u);
        while (out < end)
        {
            const uint8_t value = g.ld8(in++);
            g.st8(out, value);
            g.st8(out + 1u, value);
            out += 2u;
        }
        ++row;
    } while (row < static_cast<int32_t>(g.ld32(cinfo + 0x138u))); // re-read each row, as the game does
    ret(ctx, static_cast<uint32_t>(row) << 2); // v0 as the game's loop leaves it
}
} // namespace fn_0020d7b0

// ===== 0x20D830 H2V2Upsample (was 0020d830_H2V2Upsample.cpp) =====
// 0x20D830 H2V2Upsample(cinfo, comp, input_data, &output_data): libjpeg's h2v2_upsample (jdsample.c): each input row
// is doubled horizontally into every other output row (output_width at cinfo+0x70 bytes), which is then copied to
// the row below (0x2121D0 = jcopy_sample_rows(out, row, out, row + 1, 1, width)), for max_v_samp_factor (+0x138)
// output rows. v0 is what the game leaves: 0 after the loop, else the row count.
#include "ps2x_decomp.h"
namespace fn_0020d830 {
PS2X_DECOMP(0x20D830, H2V2Upsample, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), input = arg(ctx, 2);
    const uint32_t output = g.ld32(arg(ctx, 3));
    const int32_t rows = static_cast<int32_t>(g.ld32(cinfo + 0x138u));
    if (rows <= 0)
    {
        ret(ctx, static_cast<uint32_t>(rows));
        return;
    }
    for (uint32_t inRow = 0, outRow = 0; static_cast<int32_t>(outRow) < static_cast<int32_t>(g.ld32(cinfo + 0x138u));
         ++inRow, outRow += 2u)
    {
        uint32_t in = g.ld32(input + 4u * inRow);
        uint32_t out = g.ld32(output + 4u * outRow);
        const uint32_t end = out + g.ld32(cinfo + 0x70u);
        while (out < end)
        {
            const uint8_t sample = g.ld8(in++);
            g.st8(out++, sample);
            g.st8(out++, sample);
        }
        call(rdram, ctx, runtime, 0x2121D0u, {output, outRow, output, outRow + 1u, 1u, g.ld32(cinfo + 0x70u)});
    }
    ret(ctx, 0);
}
} // namespace fn_0020d830

// ===== 0x20D908 H2V1FancyUpsample (was 0020d908_H2V1FancyUpsample.cpp) =====
// 0x20D908 H2V1FancyUpsample(cinfo, comp, input_data, &output_data): libjpeg's h2v1_fancy_upsample (jdsample.c):
// triangle-filtered 2:1 horizontal upsampling of max_v_samp_factor (cinfo+0x138) rows of downsampled_width
// (comp+0x28) samples; the inner loop counts width - 2 down to 0 (do-while style, as the game). v0 is what the game
// leaves: 4 * the rows done (a delay slot), else the row count.
#include "ps2x_decomp.h"
namespace fn_0020d908 {
PS2X_DECOMP(0x20D908, H2V1FancyUpsample, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), comp = arg(ctx, 1), input = arg(ctx, 2);
    const uint32_t output = g.ld32(arg(ctx, 3));
    if (static_cast<int32_t>(g.ld32(cinfo + 0x138u)) <= 0)
    {
        ret(ctx, g.ld32(cinfo + 0x138u));
        return;
    }
    int32_t row = 0;
    for (; row < static_cast<int32_t>(g.ld32(cinfo + 0x138u)); ++row)
    {
        uint32_t in = g.ld32(input + 4u * static_cast<uint32_t>(row));
        uint32_t out = g.ld32(output + 4u * static_cast<uint32_t>(row));
        int32_t value = g.ld8(in++);
        g.st8(out++, static_cast<uint8_t>(value));
        g.st8(out++, static_cast<uint8_t>((value * 3 + g.ld8(in) + 2) >> 2));
        uint32_t left = g.ld32(comp + 0x28u) - 2u;
        while (left != 0)
        {
            value = g.ld8(in++) * 3;
            --left;
            g.st8(out++, static_cast<uint8_t>((value + g.ld8(in - 2u) + 1) >> 2));
            g.st8(out++, static_cast<uint8_t>((value + g.ld8(in) + 2) >> 2));
        }
        value = g.ld8(in);
        g.st8(out + 1u, static_cast<uint8_t>(value));
        g.st8(out, static_cast<uint8_t>((value * 3 + g.ld8(in - 1u) + 1) >> 2));
    }
    ret(ctx, static_cast<uint32_t>(row) << 2);
}
} // namespace fn_0020d908

// ===== 0x20D9F8 JpegStdError (was 0020d9f8_JpegStdError.cpp) =====
// 0x20D9F8 JpegStdError(err): libjpeg's jpeg_std_error: fills in the error manager: methods {+0 error_exit
// 0x20DA68, +4 emit_message 0x20DAC0, +8 output_message 0x20DA98, +0xC format_message 0x20DB38, +0x10
// reset_error_mgr 0x20DC50}, +0x78 message table 0x6A4020, +0x7C last message 0x7B, and +0x68, +0x70
// (doubleword), +0x14, +0x80, +0x84, +0x88 = 0. Returns err.
#include "ps2x_decomp.h"
namespace fn_0020d9f8 {
PS2X_DECOMP(0x20D9F8, JpegStdError, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t src = arg(ctx, 0);
    st32(rdram, src + 0x0u, 0x20DA68u);
    st32(rdram, src + 0x4u, 0x20DAC0u);
    st32(rdram, src + 0x8u, 0x20DA98u);
    st32(rdram, src + 0xCu, 0x20DB38u);
    st32(rdram, src + 0x10u, 0x20DC50u);
    st32(rdram, src + 0x78u, 0x6A4020u);
    st32(rdram, src + 0x7Cu, 0x7Bu);
    st32(rdram, src + 0x68u, 0);
    st<uint64_t>(rdram, src + 0x70u, 0);
    st32(rdram, src + 0x14u, 0);
    st32(rdram, src + 0x80u, 0);
    st32(rdram, src + 0x84u, 0);
    st32(rdram, src + 0x88u, 0);
    setReg(ctx, 3, 0x20DAC0u);
    ret(ctx, src);
}
} // namespace fn_0020d9f8

// ===== 0x20DA68 JpegErrorExit (was 0020da68_JpegErrorExit.cpp) =====
// TESTED in the never-return (jump-out) mode of kit decomp-0900 (JUMPOUT=1, END_FIX 0x20DA68=0x20DA98,
// JUMPOUT_NORET 0x1F6980): 4000 cases, 0 differ, compared at the exit call (registers, memory, calls, live frame).
// The ordinary kit cannot run it: after exit(1) the recompiled code runs on into 0x20DA98 and loops.
// 0x20DA68 JpegErrorExit(cinfo): libjpeg's error_exit (method +0 of JpegStdError's manager): the manager's
// output_message (cinfo->err +0x8) shows the message, jpeg_destroy 0x21C0E0(cinfo), then exit 0x1F6980(1).
// exit never comes back; the game's code just runs on into JpegOutputMessage below it (0x20DA98) - see the note.
#include "ps2x_decomp.h"
namespace fn_0020da68 {
PS2X_DECOMP(0x20DA68, JpegErrorExit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t cinfo = arg(ctx, 0);
    auto spill = [&](uint32_t at, int r) { // sq: the whole 128-bit register, as the game saves it
        std::memcpy(rdram + (ps2xRamOff9711(at)), &ctx->r[r], 16);
    };
    spill(frame.at(0x10), 16);
    g.st64(frame.at(0), reg64(ctx, 31)); // sd ra
    setReg64(ctx, 16, reg64(ctx, 4)); // s0 = cinfo (the game keeps it there; it is never given back)
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 8u), {cinfo});
    call(rdram, ctx, runtime, 0x21C0E0u, {cinfo});
    call(rdram, ctx, runtime, 0x1F6980u, {1u});
}
} // namespace fn_0020da68

// ===== 0x20DA98 JpegOutputMessage (was 0020da98_JpegOutputMessage.cpp) =====
// 0x20DA98 JpegOutputMessage(cinfo): libjpeg's output_message (method +8 of JpegStdError's manager) with the
// printing taken out: the manager's format_message (cinfo->err +0xC) writes the text into a stack buffer, and
// nothing is done with it. Leaves what format_message returns.
#include "ps2x_decomp.h"
namespace fn_0020da98 {
PS2X_DECOMP(0x20DA98, JpegOutputMessage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0); // the message buffer at +0
    const uint32_t cinfo = arg(ctx, 0);
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 0xCu), {cinfo, frame.at(0)});
}
} // namespace fn_0020da98

// ===== 0x20DAC0 JpegEmitMessage (was 0020dac0_JpegEmitMessage.cpp) =====
// 0x20DAC0 JpegEmitMessage(cinfo, level): libjpeg's emit_message (err = word cinfo+0): level < 0 (a warning, the
// whole register): output_message (err+8) runs for the first warning or when trace_level (err+0x68) is 3 or more,
// and num_warnings (doubleword err+0x70) goes up by 1 (its new value is returned). level >= 0: output_message runs
// when trace_level >= level, else 1 is returned.
#include "ps2x_decomp.h"
namespace fn_0020dac0 {
PS2X_DECOMP(0x20DAC0, JpegEmitMessage, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const int64_t level = static_cast<int64_t>(reg64(ctx, 5));
    const uint32_t err = g.ld32(arg(ctx, 0));
    if (level < 0)
    {
        const uint64_t warnings = ld<uint64_t>(rdram, err + 0x70u);
        if (warnings == 0 || static_cast<int32_t>(g.ld32(err + 0x68u)) >= 3)
        {
            const uint32_t outputMessage = g.ld32(err + 8u);
            setReg(ctx, 2, outputMessage);
            call(rdram, ctx, runtime, outputMessage);
        }
        const uint64_t count = ld<uint64_t>(rdram, err + 0x70u) + 1u;
        st<uint64_t>(rdram, err + 0x70u, count);
        setReg64(ctx, 2, count);
        retVoid(ctx);
        return;
    }
    const int64_t traceLevel = static_cast<int32_t>(g.ld32(err + 0x68u));
    if (traceLevel < level)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t outputMessage = g.ld32(err + 8u);
    setReg(ctx, 2, outputMessage);
    call(rdram, ctx, runtime, outputMessage);
    retVoid(ctx);
}
} // namespace fn_0020dac0

// ===== 0x20DB38 FormatMessage_20DB38 (was 0020db38_FormatMessage_20DB38.cpp) =====
// 0x20DB38 FormatMessage(cinfo, buffer): libjpeg's format_message. The message text for the error manager's code
// (+0x14) comes from the library table (+0x78, codes 1..+0x7C) or the add-on table (+0x80, codes +0x84..+0x88);
// an unknown code is put in the first parameter (+0x18) and text 0 used. When the text's first '%' is a "%s" the
// string parameter (+0x18) is printed (sprintf(buffer, text, err+0x18)), else the eight integer parameters
// (+0x18..+0x34; the last two on the stack).
#include "ps2x_decomp.h"
namespace fn_0020db38 {
PS2X_DECOMP(0x20DB38, FormatMessage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t err = g.ld32(arg(ctx, 0)), buffer = arg(ctx, 1);
    const Frame frame(ctx, 0x20);

    const int32_t code = static_cast<int32_t>(g.ld32(err + 0x14u));
    uint32_t text = 0;
    if (code > 0)
    {
        if (!(static_cast<int32_t>(g.ld32(err + 0x7Cu)) < code))
            text = g.ld32(g.ld32(err + 0x78u) + static_cast<uint32_t>(code) * 4u);
        else
        {
            const uint32_t addon = g.ld32(err + 0x80u);
            const int32_t first = static_cast<int32_t>(g.ld32(err + 0x84u));
            if (addon != 0 && !(code < first) && !(static_cast<int32_t>(g.ld32(err + 0x88u)) < code))
                text = g.ld32(addon + static_cast<uint32_t>(code - first) * 4u);
        }
    }
    if (text == 0)
    {
        g.st32(err + 0x18u, static_cast<uint32_t>(code));
        text = g.ld32(g.ld32(err + 0x78u));
    }
    bool isString = false;
    for (uint32_t at = text;;)
    {
        const int8_t c = static_cast<int8_t>(g.ld8(at++));
        if (c == 0)
            break;
        if (c == '%')
        {
            isString = static_cast<int8_t>(g.ld8(at)) == 's';
            break;
        }
    }
    setReg(ctx, 7, '%');
    setReg(ctx, 8, 1);
    setReg(ctx, 10, err);
    if (isString)
    {
        call(rdram, ctx, runtime, 0x313F10u, {buffer, text, err + 0x18u}); // sprintf
        return retVoid(ctx);
    }
    g.st32(frame.at(0), g.ld32(err + 0x30u));
    g.st32(frame.at(8), g.ld32(err + 0x34u));
    call(rdram, ctx, runtime, 0x313F10u, {buffer, text, g.ld32(err + 0x18u), g.ld32(err + 0x1Cu), g.ld32(err + 0x20u),
                                          g.ld32(err + 0x24u), g.ld32(err + 0x28u), g.ld32(err + 0x2Cu)}); // sprintf
    retVoid(ctx);
}
} // namespace fn_0020db38

// ===== 0x20DC50 JpegResetErrorMgr (was 0020dc50_JpegResetErrorMgr.cpp) =====
// 0x20DC50 JpegResetErrorMgr(cinfo): libjpeg's reset_error_mgr: with err = cinfo->err (+0): num_warnings
// (doubleword err+0x70) = 0, then (err read again) msg_code (err+0x14) = 0. Returns the first err.
#include "ps2x_decomp.h"
namespace fn_0020dc50 {
PS2X_DECOMP(0x20DC50, JpegResetErrorMgr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t holder = arg(ctx, 0);
    const uint32_t p = ld32(rdram, holder);
    st<uint64_t>(rdram, p + 0x70u, 0);
    const uint32_t again = ld32(rdram, holder); // the store above may have changed it
    st32(rdram, again + 0x14u, 0);
    setReg(ctx, 3, again);
    ret(ctx, p);
}
} // namespace fn_0020dc50

// ===== 0x20DC68 AllocSmall_20DC68 (was 0020dc68_AllocSmall_20DC68.cpp) =====
// 0x20DC68 AllocSmall(cinfo, poolId, size): libjpeg jmemmgr alloc_small. Sizes over 999,999,984 are out of memory
// (error 0x36, 1); a pool id over 1 is error 0xE (JERR_BAD_POOL_ID). The size is rounded up to 8. The first block
// of the pool's small list (memory manager +0x40) with room is used; otherwise a new one of the size plus slop
// (first_pool_slop 0x6A5588 for a pool's first block, extra_pool_slop 0x6A5590 after, capped at 1e9 in all) from
// jpeg_get_small, the slop halved while that fails (under 50 is out of memory, 2), counted in
// total_space_allocated (+0x58) and linked at the end. Returns the space after the block's 16-byte header.
#include "ps2x_decomp.h"
namespace fn_0020dc68 {
PS2X_DECOMP(0x20DC68, AllocSmall, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), pool = arg(ctx, 1);
    uint32_t size = arg(ctx, 2);
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {20, 0x50},
                             {21, 0x40}, {22, 0x30}, {30, 0x10}, {23, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t m = g.ld32(cinfo + 4u);
    const auto error = [&](uint32_t code, uint32_t parm) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        g.st32(g.ld32(cinfo) + 0x18u, parm);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo, err}); // error_exit
    };
    if (size > 999999984u)
    {
        setReg(ctx, 6, 1u);
        error(0x36u, 1u); // out_of_memory(cinfo, 1)
    }
    if (size & 7u)
        size += 8u - (size & 7u);
    if (pool >= 2u)
        error(0xEu, pool); // JERR_BAD_POOL_ID

    const uint32_t listAt = m + 0x40u + pool * 4u;
    uint32_t prev = 0, hdr = g.ld32(listAt);
    while (hdr != 0 && g.ld32(hdr + 8u) < size) // bytes_left
    {
        prev = hdr;
        hdr = g.ld32(hdr);
    }
    if (hdr == 0)
    {
        const uint32_t minRequest = size + 16u;
        uint32_t slop = g.ld32((prev == 0 ? 0x6A5588u : 0x6A5590u) + pool * 4u);
        if (1000000000u - minRequest < slop)
            slop = 1000000000u - minRequest;
        setReg(ctx, 7, 0u); // a3: the search's empty end
        for (;;)
        {
            hdr = call(rdram, ctx, runtime, 0x20F3E8u, {cinfo, minRequest + slop}); // jpeg_get_small
            if (hdr != 0)
                break;
            setReg(ctx, 7, 0u); // the failed block, kept in a3
            slop >>= 1;
            if (slop < 50u)
            {
                setReg(ctx, 6, 2u);
                error(0x36u, 2u); // out_of_memory(cinfo, 2)
            }
        }
        g.st64(m + 0x58u, g.ld64(m + 0x58u) + static_cast<uint64_t>(minRequest) + static_cast<uint64_t>(slop));
        g.st32(hdr + 8u, size + slop);
        g.st32(hdr, 0u);
        g.st32(hdr + 4u, 0u);
        if (prev == 0)
            g.st32(listAt, hdr);
        else
            g.st32(prev, hdr);
    }
    const uint32_t used = g.ld32(hdr + 4u);
    const uint32_t left = g.ld32(hdr + 8u);
    g.st32(hdr + 4u, used + size);
    g.st32(hdr + 8u, left - size);
    ret(ctx, hdr + 0x10u + used);
}
} // namespace fn_0020dc68

// ===== 0x20DE80 AllocSarray_20DE80 (was 0020de80_AllocSarray_20DE80.cpp) =====
// 0x20DE80 AllocSarray(cinfo, pool, samplesPerRow, rows): libjpeg jmemmgr alloc_sarray. Works out how many rows
// fit in one large chunk (0x3B9AC9F0 / samples by the 64-bit divide 0x328AE0; error 0x46 when none), keeps it in
// the memory manager (+0x60), takes the row pointer list from AllocSmall_20DC68, then fills it chunk by chunk
// with alloc_large inline (round up to 8, pool check 0xE, jpeg_get_large 0x20F428 for size + 0x10 bytes, out of
// memory 0x36 with 3 / 4, the header linked into the pool's large list +0x48 and the total +0x58 grown).
// Returns the row pointer list.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_0020de80 {
PS2X_DECOMP(0x20DE80, AllocSarray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), pool = arg(ctx, 1), samples = arg(ctx, 2), rows = arg(ctx, 3);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{23, 0x30}, {30, 0x20}, {17, 0x90}, {22, 0x40}, {16, 0xA0}, {18, 0x80}, {19, 0x70}, {20, 0x60}, {21, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const auto errorExit = [&](uint32_t a1) {
        setReg(ctx, 5, a1);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo});
    };
    const auto error = [&](uint32_t code) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        setReg(ctx, 3, code);
        errorExit(g.ld32(cinfo));
    };
    const auto outOfMemory = [&](uint32_t which) {
        g.st32(g.ld32(cinfo) + 0x14u, 0x36u); // JERR_OUT_OF_MEMORY
        g.st32(g.ld32(cinfo) + 0x18u, which);
        errorExit(0x36u);
    };

    // rows per chunk: (MAX_ALLOC_CHUNK - header) / samples, as 64-bit values
    setReg(ctx, 4, 0x3B9AC9F0u);
    setReg64(ctx, 5, static_cast<uint64_t>(samples));
    call(rdram, ctx, runtime, 0x328AE0u, {});
    const int64_t fit = static_cast<int64_t>(reg64(ctx, 2));
    const uint32_t memm = g.ld32(cinfo + 4u);
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bgtz tests only the low 32 bits of the 64-bit quotient
    if (br64(fit) <= 0)
        error(0x46u); // JERR_WIDTH_OVERFLOW
    uint32_t perChunk = fit < static_cast<int64_t>(static_cast<uint64_t>(rows)) ? static_cast<uint32_t>(fit) : rows;
    g.st32(memm + 0x60u, perChunk); // last_rowsperchunk
    const uint32_t result = call(rdram, ctx, runtime, 0x20DC68u, {cinfo, pool, rows << 2}); // AllocSmall_20DC68
    g.st32(frame.at(0), result);
    g.st32(frame.at(4), pool << 2);

    uint32_t row = 0;
    if (rows != 0)
    {
        do
        {
            if (!(perChunk < rows - row))
                perChunk = rows - row;
            // alloc_large(cinfo, pool, perChunk * samples)
            const int64_t product = static_cast<int64_t>(static_cast<int32_t>(perChunk)) * static_cast<int32_t>(samples);
            ctx->lo = sext(static_cast<uint32_t>(product));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
            uint32_t size = static_cast<uint32_t>(product);
            const uint32_t mgr = g.ld32(cinfo + 4u);
            if (0x3B9AC9F0u < size)
                outOfMemory(3u);
            if ((size & 7u) != 0)
                size = size + 8u - (size & 7u);
            if (pool >= 2u)
            {
                g.st32(g.ld32(cinfo) + 0x14u, 0xEu); // JERR_BAD_POOL_ID
                g.st32(g.ld32(cinfo) + 0x18u, pool);
                setReg(ctx, 3, 0xEu);
                errorExit(g.ld32(cinfo));
            }
            const uint32_t hdr = call(rdram, ctx, runtime, 0x20F428u, {cinfo, size + 0x10u}); // jpeg_get_large
            if (hdr == 0)
                outOfMemory(4u);
            g.st64(mgr + 0x58u, g.ld64(mgr + 0x58u) + 0x10u + static_cast<uint64_t>(size)); // total_space_allocated
            const uint32_t list = mgr + 0x48u + (pool << 2);
            g.st32(hdr + 4u, size);
            g.st32(hdr, g.ld32(list));
            g.st32(hdr + 8u, 0u);
            g.st32(list, hdr);
            uint32_t work = hdr + 0x10u;
            for (uint32_t n = perChunk; n != 0; --n)
            {
                g.st32(result + row * 4u, work);
                ++row;
                work += samples;
            }
        } while (row < rows);
    }
    ret(ctx, g.ld32(frame.at(0)));
}
} // namespace fn_0020de80

// ===== 0x20E0B0 AllocBarray_20E0B0 (was 0020e0b0_AllocBarray_20E0B0.cpp) =====
// 0x20E0B0 AllocBarray(cinfo, pool, blocksPerRow, rows): libjpeg jmemmgr alloc_barray, alloc_sarray for rows of
// 0x80-byte coefficient blocks. Works out how many rows fit in one large chunk (0x3B9AC9F0 / (blocks * 0x80) by
// the 64-bit divide 0x328AE0; error 0x46 when none), keeps it in
// the memory manager (+0x60), takes the row pointer list from AllocSmall_20DC68, then fills it chunk by chunk
// with alloc_large inline (round up to 8, pool check 0xE, jpeg_get_large 0x20F428 for size + 0x10 bytes, out of
// memory 0x36 with 3 / 4, the header linked into the pool's large list +0x48 and the total +0x58 grown).
// Returns the row pointer list.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_0020e0b0 {
PS2X_DECOMP(0x20E0B0, AllocBarray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), pool = arg(ctx, 1), blocks = arg(ctx, 2), rows = arg(ctx, 3);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{23, 0x30}, {30, 0x20}, {17, 0x90}, {22, 0x40}, {16, 0xA0}, {18, 0x80}, {19, 0x70}, {20, 0x60}, {21, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const auto errorExit = [&](uint32_t a1) {
        setReg(ctx, 5, a1);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo});
    };
    const auto error = [&](uint32_t code) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        setReg(ctx, 3, code);
        errorExit(g.ld32(cinfo));
    };
    const auto outOfMemory = [&](uint32_t which) {
        g.st32(g.ld32(cinfo) + 0x14u, 0x36u); // JERR_OUT_OF_MEMORY
        g.st32(g.ld32(cinfo) + 0x18u, which);
        if (which == 3u)
        {
            setReg(ctx, 6, 3u);
            setReg(ctx, 5, 0x36u);
        }
        else
            setReg(ctx, 3, 4u);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo});
    };

    // rows per chunk: (MAX_ALLOC_CHUNK - header) / (blocks * 0x80), as 64-bit values
    setReg(ctx, 4, 0x3B9AC9F0u);
    setReg64(ctx, 5, static_cast<uint64_t>(blocks) << 7);
    call(rdram, ctx, runtime, 0x328AE0u, {});
    const int64_t fit = static_cast<int64_t>(reg64(ctx, 2));
    const uint32_t memm = g.ld32(cinfo + 4u);
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bgtz tests only the low 32 bits of the 64-bit quotient
    if (br64(fit) <= 0)
        error(0x46u); // JERR_WIDTH_OVERFLOW
    uint32_t perChunk = fit < static_cast<int64_t>(static_cast<uint64_t>(rows)) ? static_cast<uint32_t>(fit) : rows;
    g.st32(memm + 0x60u, perChunk); // last_rowsperchunk
    const uint32_t result = call(rdram, ctx, runtime, 0x20DC68u, {cinfo, pool, rows << 2}); // AllocSmall_20DC68
    g.st32(frame.at(0), result);
    g.st32(frame.at(4), pool << 2);

    uint32_t row = 0;
    if (rows != 0)
    {
        do
        {
            if (!(perChunk < rows - row))
                perChunk = rows - row;
            // alloc_large(cinfo, pool, perChunk * blocks * 0x80)
            const int64_t product = static_cast<int64_t>(static_cast<int32_t>(perChunk)) * static_cast<int32_t>(blocks);
            ctx->lo = sext(static_cast<uint32_t>(product));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
            uint32_t size = static_cast<uint32_t>(product) << 7;
            const uint32_t mgr = g.ld32(cinfo + 4u);
            if (0x3B9AC9F0u < size)
                outOfMemory(3u);
            if ((size & 7u) != 0)
                size = size + 8u - (size & 7u);
            if (pool >= 2u)
            {
                g.st32(g.ld32(cinfo) + 0x14u, 0xEu); // JERR_BAD_POOL_ID
                g.st32(g.ld32(cinfo) + 0x18u, pool);
                setReg(ctx, 3, 0xEu);
                errorExit(g.ld32(cinfo));
            }
            const uint32_t hdr = call(rdram, ctx, runtime, 0x20F428u, {cinfo, size + 0x10u}); // jpeg_get_large
            if (hdr == 0)
                outOfMemory(4u);
            g.st64(mgr + 0x58u, g.ld64(mgr + 0x58u) + 0x10u + static_cast<uint64_t>(size)); // total_space_allocated
            const uint32_t list = mgr + 0x48u + (pool << 2);
            g.st32(hdr + 4u, size);
            g.st32(hdr, g.ld32(list));
            g.st32(hdr + 8u, 0u);
            g.st32(list, hdr);
            uint32_t work = hdr + 0x10u;
            for (uint32_t n = perChunk; n != 0; --n)
            {
                g.st32(result + row * 4u, work);
                ++row;
                work += blocks << 7;
            }
            if (perChunk != 0)
                setReg(ctx, 6, g.ld32(frame.at(0))); // the game reloads the list into a2 for the row loop
        } while (row < rows);
    }
    ret(ctx, g.ld32(frame.at(0)));
}
} // namespace fn_0020e0b0

// ===== 0x20E2E8 RealizeVirtArrays_20E2E8 (was 0020e2e8_RealizeVirtArrays_20E2E8.cpp) =====
// 0x20E2E8 RealizeVirtArrays(cinfo): libjpeg jmemmgr realize_virt_arrays. Sums the least and the most space the
// unrealized virtual sample arrays (mem +0x50) and block arrays (mem +0x54, 128-byte blocks) need (64-bit
// products), asks jpeg_mem_available (0x20F468) how much there is, and works out how many minimum heights fit
// (__divdi3 0x328AE0; 1000000000 when everything fits). Each array then keeps all its rows in memory, or that many
// heights with a backing store opened (0x20F470), and gets its buffer (alloc_sarray 0x20DE80 / alloc_barray
// 0x20E0B0). Array: +0 buffer, +4 rows, +8 width, +0xC maxaccess, +0x10 rows in memory, +0x14 rows per chunk,
// +0x18 / +0x1C start and first undefined row, +0x24 dirty, +0x28 backing store open, +0x2C next, +0x30 store info.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_0020e2e8 {
PS2X_DECOMP(0x20E2E8, RealizeVirtArrays, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0x80);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t memmgr = g.ld32(cinfo + 4u);
    uint64_t v0 = reg64(ctx, 2); // what the game leaves in v0, followed to the end
    // multu: the 64-bit product of the low words, hi:lo as the game reassembles it
    const auto multu = [&](uint32_t a, uint32_t b) {
        const uint64_t p = static_cast<uint64_t>(a) * b;
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(p >> 32));
        return p;
    };

    int64_t spacePerMinheight = 0, maximumSpace = 0;
    for (uint32_t list = 0; list < 2; ++list) // sarrays, then barrays (sizes * 128)
    {
        const uint32_t shift = list ? 7u : 0u;
        for (uint32_t a = g.ld32(memmgr + 0x50u + list * 4u); a != 0; a = g.ld32(a + 0x2Cu))
        {
            if (g.ld32(a) != 0)
            {
                v0 = sext(g.ld32(a));
                continue;
            }
            const uint32_t width = g.ld32(a + 8u);
            const uint64_t least = multu(g.ld32(a + 0xCu), width) << shift;
            spacePerMinheight += static_cast<int64_t>(least);
            maximumSpace += static_cast<int64_t>(multu(g.ld32(a + 4u), width) << shift);
            v0 = least;
        }
    }
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) blez on the 64-bit space looks at its low 32 bits
    if (br64(spacePerMinheight) <= 0)
    {
        setReg64(ctx, 2, v0);
        return retVoid(ctx);
    }

    setReg64(ctx, 4, cinfo64);
    setReg64(ctx, 5, static_cast<uint64_t>(spacePerMinheight));
    setReg64(ctx, 6, static_cast<uint64_t>(maximumSpace));
    setReg64(ctx, 7, g.ld64(memmgr + 0x58u));
    call(rdram, ctx, runtime, 0x20F468u, {}); // jpeg_mem_available
    const int64_t avail = static_cast<int64_t>(reg64(ctx, 2));
    int64_t maxMinheights = 1000000000;
    v0 = 0;
    if (avail < maximumSpace)
    {
        setReg64(ctx, 4, static_cast<uint64_t>(avail));
        setReg64(ctx, 5, static_cast<uint64_t>(spacePerMinheight));
        call(rdram, ctx, runtime, 0x328AE0u, {}); // __divdi3
        maxMinheights = static_cast<int64_t>(reg64(ctx, 2));
        v0 = 0 < maxMinheights ? 1u : 0u;
        if (v0 == 0)
            maxMinheights = 1;
    }

    for (uint32_t list = 0; list < 2; ++list)
    {
        const uint32_t shift = list ? 7u : 0u;
        for (uint32_t a = g.ld32(memmgr + 0x50u + list * 4u); a != 0; a = g.ld32(a + 0x2Cu))
        {
            if (g.ld32(a) != 0)
            {
                v0 = sext(g.ld32(a));
                continue;
            }
            const uint64_t maxaccess = g.ld32(a + 0xCu);
            const uint32_t rows = g.ld32(a + 4u);
            setReg64(ctx, 4, static_cast<uint64_t>(rows) - 1u);
            setReg64(ctx, 5, maxaccess);
            call(rdram, ctx, runtime, 0x328AE0u, {}); // __divdi3
            const int64_t minheights = static_cast<int64_t>(reg64(ctx, 2) + 1u);
            if (!(maxMinheights < minheights))
                g.st32(a + 0x10u, rows);
            else
            {
                setReg64(ctx, 4, static_cast<uint64_t>(maxMinheights));
                setReg64(ctx, 5, maxaccess);
                call(rdram, ctx, runtime, 0x1F9390u, {}); // muldi3
                g.st32(a + 0x10u, static_cast<uint32_t>(reg64(ctx, 2)));
                const uint64_t size = multu(rows, g.ld32(a + 8u)) << shift;
                setReg64(ctx, 4, cinfo64);
                setReg(ctx, 5, a + 0x30u);
                setReg64(ctx, 6, size);
                call(rdram, ctx, runtime, 0x20F470u, {}); // jpeg_open_backing_store
                g.st32(a + 0x28u, 1);
            }
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, 1);
            setReg(ctx, 6, g.ld32(a + 8u));
            setReg(ctx, 7, g.ld32(a + 0x10u));
            call(rdram, ctx, runtime, list ? 0x20E0B0u : 0x20DE80u, {}); // alloc_barray / alloc_sarray
            g.st32(a, static_cast<uint32_t>(reg64(ctx, 2)));
            const uint32_t perChunk = g.ld32(memmgr + 0x60u);
            g.st32(a + 0x18u, 0);
            g.st32(a + 0x14u, perChunk);
            g.st32(a + 0x1Cu, 0);
            g.st32(a + 0x24u, 0);
            v0 = sext(perChunk);
        }
    }
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
} // namespace fn_0020e2e8

// ===== 0x20E608 DoSarrayIo_20E608 (was 0020e608_DoSarrayIo_20E608.cpp) =====
// 0x20E608 DoSarrayIo(cinfo, ptr, writing): libjpeg jmemmgr do_sarray_io. The array's rows in memory ({+0 mem_buffer, +4
// rows_in_array, +8 samplesperrow, +0x10 rows_in_mem, +0x14 rowsperchunk, +0x18 cur_start_row, +0x1C first_undef_row,
// +0x30 backing store {+0 read, +4 write}}) go to or come from the backing store chunk by chunk, each chunk cut to
// the rows defined and in the array, stopping at the first empty one. Byte counts and offsets are 64-bit (longs,
// muldi3_1F9390), the row size is samplesperrow. Returns what the game leaves in v0.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_0020e608 {
PS2X_DECOMP(0x20E608, DoSarrayIo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), ptr = arg(ctx, 1), writing = arg(ctx, 2);
    const Frame frame(ctx, 0x80);
    const int saves[7][2] = {{16, 0x70}, {18, 0x50}, {19, 0x40}, {20, 0x30}, {22, 0x10}, {17, 0x60}, {21, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto muldi3 = [&](int64_t a, int64_t b) {
        setReg64(ctx, 4, static_cast<uint64_t>(a));
        setReg64(ctx, 5, static_cast<uint64_t>(b));
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return static_cast<int64_t>(reg64(ctx, 2));
    };
    const auto u = [&](uint32_t off) { return static_cast<int64_t>(g.ld32(ptr + off)); }; // lwu

    const int64_t bytesPerRow = u(8u);
    int64_t offset = muldi3(u(0x18u), bytesPerRow);
    uint64_t result = static_cast<uint64_t>(offset);
    if (g.ld32(ptr + 0x10u) != 0)
    {
        int64_t i = 0;
        do
        {
            int64_t rows = u(0x10u) - i;
            if (u(0x14u) < rows)
                rows = u(0x14u);
            const int64_t thisRow = u(0x18u) + i;
            int64_t left = u(0x1Cu) - thisRow;
            if (rows < left)
                left = rows;
            rows = u(4u) - thisRow;
            result = left < rows ? 1u : 0u;
            if (left < rows)
                rows = left;
            // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) blez tests the low 32 bits of the 64-bit row count.
            if (br64(rows) <= 0)
                break;
            setReg64(ctx, 6, static_cast<uint64_t>(rows));
            const int64_t bytes = muldi3(rows, bytesPerRow);
            const uint32_t buffer = g.ld32(g.ld32(ptr) + static_cast<uint32_t>(static_cast<int32_t>(i)) * 4u);
            const uint32_t fn = g.ld32(ptr + (writing != 0 ? 0x34u : 0x30u));
            setReg(ctx, 9, fn);
            setReg64(ctx, 7, static_cast<uint64_t>(offset));
            setReg64(ctx, 8, static_cast<uint64_t>(bytes));
            call(rdram, ctx, runtime, fn, {cinfo, ptr + 0x30u, buffer});
            offset += bytes;
            i += u(0x14u);
            result = i < u(0x10u) ? 1u : 0u;
        } while (i < u(0x10u));
    }
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_0020e608

// ===== 0x20E768 DoBarrayIo_20E768 (was 0020e768_DoBarrayIo_20E768.cpp) =====
// 0x20E768 DoBarrayIo(cinfo, ptr, writing): libjpeg jmemmgr do_barray_io. The array's rows in memory ({+0 mem_buffer, +4
// rows_in_array, +8 blocksperrow, +0x10 rows_in_mem, +0x14 rowsperchunk, +0x18 cur_start_row, +0x1C first_undef_row,
// +0x30 backing store {+0 read, +4 write}}) go to or come from the backing store chunk by chunk, each chunk cut to
// the rows defined and in the array, stopping at the first empty one. Byte counts and offsets are 64-bit (longs,
// muldi3_1F9390), the row size is blocksperrow * 128. Returns what the game leaves in v0.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_0020e768 {
PS2X_DECOMP(0x20E768, DoBarrayIo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), ptr = arg(ctx, 1), writing = arg(ctx, 2);
    const Frame frame(ctx, 0x80);
    const int saves[7][2] = {{16, 0x70}, {18, 0x50}, {19, 0x40}, {20, 0x30}, {22, 0x10}, {17, 0x60}, {21, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto muldi3 = [&](int64_t a, int64_t b) {
        setReg64(ctx, 4, static_cast<uint64_t>(a));
        setReg64(ctx, 5, static_cast<uint64_t>(b));
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return static_cast<int64_t>(reg64(ctx, 2));
    };
    const auto u = [&](uint32_t off) { return static_cast<int64_t>(g.ld32(ptr + off)); }; // lwu

    const int64_t bytesPerRow = u(8u) << 7;
    int64_t offset = muldi3(u(0x18u), bytesPerRow);
    uint64_t result = static_cast<uint64_t>(offset);
    if (g.ld32(ptr + 0x10u) != 0)
    {
        int64_t i = 0;
        do
        {
            int64_t rows = u(0x10u) - i;
            if (u(0x14u) < rows)
                rows = u(0x14u);
            const int64_t thisRow = u(0x18u) + i;
            int64_t left = u(0x1Cu) - thisRow;
            if (rows < left)
                left = rows;
            rows = u(4u) - thisRow;
            result = left < rows ? 1u : 0u;
            if (left < rows)
                rows = left;
            // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) blez tests the low 32 bits of the 64-bit row count.
            if (br64(rows) <= 0)
                break;
            setReg64(ctx, 6, static_cast<uint64_t>(rows));
            const int64_t bytes = muldi3(rows, bytesPerRow);
            const uint32_t buffer = g.ld32(g.ld32(ptr) + static_cast<uint32_t>(static_cast<int32_t>(i)) * 4u);
            const uint32_t fn = g.ld32(ptr + (writing != 0 ? 0x34u : 0x30u));
            setReg(ctx, 9, fn);
            setReg64(ctx, 7, static_cast<uint64_t>(offset));
            setReg64(ctx, 8, static_cast<uint64_t>(bytes));
            call(rdram, ctx, runtime, fn, {cinfo, ptr + 0x30u, buffer});
            offset += bytes;
            i += u(0x14u);
            result = i < u(0x10u) ? 1u : 0u;
        } while (i < u(0x10u));
    }
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_0020e768

// ===== 0x20E8C8 AccessVirtSarray_20E8C8 (was 0020e8c8_AccessVirtSarray_20E8C8.cpp) =====
// 0x20E8C8 AccessVirtSarray(cinfo, array, start, count, writable): libjpeg jmemmgr access_virt_sarray. Checks
// the access (error 0x16), moves the in-memory window of the virtual array when the rows are outside it
// (writing back a dirty window and reading the new one with do_sarray_io 0x20E608; error 0x45 without backing
// store), zeroes or rejects rows not yet defined, marks the window dirty when writing, and returns the address
// of the start row's pointer. Array: rows +0, rows in array +4, samples per row +8, max access +0xC, rows in
// memory +0x10, current start +0x18, first undefined row +0x1C, pre-zero +0x20, dirty +0x24, store open +0x28.
#include "ps2x_decomp.h"
namespace fn_0020e8c8 {
PS2X_DECOMP(0x20E8C8, AccessVirtSarray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), arr = arg(ctx, 1), start = arg(ctx, 2), count = arg(ctx, 3);
    const uint32_t writable = arg(ctx, 4);
    const uint32_t end = start + count;
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{17, 0x50}, {18, 0x40}, {19, 0x30}, {20, 0x20}, {21, 0x10}, {16, 0x60}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto errorExit = [&](uint32_t code) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        setReg(ctx, 3, code);
        setReg(ctx, 5, err);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo});
    };

    if (g.ld32(arr + 4u) < end || g.ld32(arr + 0xCu) < count || g.ld32(arr) == 0)
        errorExit(0x16u); // JERR_BAD_VIRTUAL_ACCESS

    // the window must hold start .. end
    if (start < g.ld32(arr + 0x18u) || g.ld32(arr + 0x18u) + g.ld32(arr + 0x10u) < end)
    {
        if (g.ld32(arr + 0x28u) == 0)
            errorExit(0x45u); // JERR_VIRTUAL_BUG
        if (g.ld32(arr + 0x24u) != 0)
        {
            call(rdram, ctx, runtime, 0x20E608u, {cinfo, arr, 1u}); // do_sarray_io, write
            g.st32(arr + 0x24u, 0u);
        }
        if (g.ld32(arr + 0x18u) < start)
            g.st32(arr + 0x18u, start);
        else
        {
            const int64_t first = static_cast<int64_t>(end) - static_cast<int64_t>(g.ld32(arr + 0x10u));
            g.st32(arr + 0x18u, static_cast<uint32_t>(first > -1 ? first : 0));
        }
        call(rdram, ctx, runtime, 0x20E608u, {cinfo, arr, 0u}); // do_sarray_io, read
    }

    uint32_t firstUndefined = g.ld32(arr + 0x1Cu);
    if (firstUndefined < end)
    {
        uint32_t undefRow;
        if (firstUndefined < start)
        {
            if (writable != 0)
                errorExit(0x16u); // writing past undefined rows
            undefRow = start;
        }
        else
            undefRow = firstUndefined;
        if (writable != 0)
            g.st32(arr + 0x1Cu, end);
        if (g.ld32(arr + 0x20u) != 0) // pre-zero the new rows
        {
            const uint32_t cur = g.ld32(arr + 0x18u);
            const uint32_t stop = end - cur;
            const uint32_t samples = g.ld32(arr + 8u);
            for (uint32_t row = undefRow - cur; row < stop; ++row)
                call(rdram, ctx, runtime, 0x212270u, {g.ld32(g.ld32(arr) + row * 4u), samples}); // ClearBytes_212270
        }
        else if (writable == 0)
            errorExit(0x16u); // reading undefined rows
    }
    if (writable != 0)
        g.st32(arr + 0x24u, 1u);
    ret(ctx, g.ld32(arr) + (start - g.ld32(arr + 0x18u)) * 4u);
}
} // namespace fn_0020e8c8

// ===== 0x20EAF8 AccessVirtBarray_20EAF8 (was 0020eaf8_AccessVirtBarray_20EAF8.cpp) =====
// 0x20EAF8 AccessVirtBarray(cinfo, array, start, count, writable): libjpeg jmemmgr access_virt_barray. Checks
// the access (error 0x16), moves the in-memory window of the virtual array when the rows are outside it
// (writing back a dirty window and reading the new one with do_barray_io 0x20E768; error 0x45 without backing
// store), zeroes or rejects rows not yet defined, marks the window dirty when writing, and returns the address
// of the start row's pointer. Array: rows +0, rows in array +4, blocks per row +8 (rows of 0x80-byte blocks), max access +0xC, rows in
// memory +0x10, current start +0x18, first undefined row +0x1C, pre-zero +0x20, dirty +0x24, store open +0x28.
#include "ps2x_decomp.h"
namespace fn_0020eaf8 {
PS2X_DECOMP(0x20EAF8, AccessVirtBarray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), arr = arg(ctx, 1), start = arg(ctx, 2), count = arg(ctx, 3);
    const uint32_t writable = arg(ctx, 4);
    const uint32_t end = start + count;
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{17, 0x50}, {18, 0x40}, {19, 0x30}, {20, 0x20}, {21, 0x10}, {16, 0x60}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto errorExit = [&](uint32_t code) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        setReg(ctx, 3, code);
        setReg(ctx, 5, err);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo});
    };

    if (g.ld32(arr + 4u) < end || g.ld32(arr + 0xCu) < count || g.ld32(arr) == 0)
        errorExit(0x16u); // JERR_BAD_VIRTUAL_ACCESS

    // the window must hold start .. end
    if (start < g.ld32(arr + 0x18u) || g.ld32(arr + 0x18u) + g.ld32(arr + 0x10u) < end)
    {
        if (g.ld32(arr + 0x28u) == 0)
            errorExit(0x45u); // JERR_VIRTUAL_BUG
        if (g.ld32(arr + 0x24u) != 0)
        {
            call(rdram, ctx, runtime, 0x20E768u, {cinfo, arr, 1u}); // do_barray_io, write
            g.st32(arr + 0x24u, 0u);
        }
        if (g.ld32(arr + 0x18u) < start)
            g.st32(arr + 0x18u, start);
        else
        {
            const int64_t first = static_cast<int64_t>(end) - static_cast<int64_t>(g.ld32(arr + 0x10u));
            g.st32(arr + 0x18u, static_cast<uint32_t>(first > -1 ? first : 0));
        }
        call(rdram, ctx, runtime, 0x20E768u, {cinfo, arr, 0u}); // do_barray_io, read
    }

    uint32_t firstUndefined = g.ld32(arr + 0x1Cu);
    if (firstUndefined < end)
    {
        uint32_t undefRow;
        if (firstUndefined < start)
        {
            if (writable != 0)
                errorExit(0x16u); // writing past undefined rows
            undefRow = start;
        }
        else
            undefRow = firstUndefined;
        if (writable != 0)
            g.st32(arr + 0x1Cu, end);
        if (g.ld32(arr + 0x20u) != 0) // pre-zero the new rows
        {
            const uint32_t cur = g.ld32(arr + 0x18u);
            const uint32_t stop = end - cur;
            const uint32_t bytes = g.ld32(arr + 8u) << 7; // blocks of 64 shorts
            for (uint32_t row = undefRow - cur; row < stop; ++row)
                call(rdram, ctx, runtime, 0x212270u, {g.ld32(g.ld32(arr) + row * 4u), bytes}); // ClearBytes_212270
        }
        else if (writable == 0)
            errorExit(0x16u); // reading undefined rows
    }
    if (writable != 0)
        g.st32(arr + 0x24u, 1u);
    ret(ctx, g.ld32(arr) + (start - g.ld32(arr + 0x18u)) * 4u);
}
} // namespace fn_0020eaf8

// ===== 0x20ED30 FreePool_20ED30 (was 0020ed30_FreePool_20ED30.cpp) =====
// 0x20ED30 FreePool(cinfo, pool): libjpeg jmemmgr free_pool. A pool id of 2 or more is error 0xE (bad pool id).
// For the image pool (1) every virtual sample / block array (+0x50 / +0x54 lists, next at +0x2C) with an open
// backing store (+0x28) has it closed (+0x38(cinfo, &info +0x30)) and both lists are dropped. Then the pool's
// large blocks (+0x48 + pool * 4, jpeg_free_large 0x20F448) and small blocks (+0x40 + pool * 4, jpeg_free_small
// 0x20F408) are freed, each taking its size (used + left + 0x10 header) off the 64-bit total (+0x58). Returns what
// the game leaves in v0 (the last small block's size zero-extended, or the small list's slot).
#include "ps2x_decomp.h"
namespace fn_0020ed30 {
PS2X_DECOMP(0x20ED30, FreePool, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), pool = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{16, 0x60}, {19, 0x30}, {17, 0x50}, {20, 0x20}, {21, 0x10}, {18, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t memmgr = g.ld32(cinfo + 4u);
    if (pool >= 2u)
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0xEu); // JERR_BAD_POOL_ID
        g.st32(g.ld32(cinfo) + 0x18u, pool);
        const uint32_t e = g.ld32(cinfo);
        setReg(ctx, 3, e);
        setReg(ctx, 5, err);
        call(rdram, ctx, runtime, g.ld32(e), {cinfo});
    }
    if (pool == 1u)
    {
        for (uint32_t list : {0x50u, 0x54u})
        {
            for (uint32_t arr = g.ld32(memmgr + list); arr != 0; arr = g.ld32(arr + 0x2Cu))
            {
                if (g.ld32(arr + 0x28u) == 0)
                    continue;
                g.st32(arr + 0x28u, 0u);
                const uint32_t fn = g.ld32(arr + 0x38u);
                setReg(ctx, 2, fn);
                call(rdram, ctx, runtime, fn, {cinfo, arr + 0x30u}); // close_backing_store
            }
            g.st32(memmgr + list, 0u);
        }
    }

    uint64_t result = 0;
    const auto freeList = [&](uint32_t slot, uint32_t freer) {
        uint32_t block = g.ld32(slot);
        g.st32(slot, 0u);
        result = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(slot))); // addu: sign-extended
        while (block != 0)
        {
            const uint32_t next = g.ld32(block);
            const uint32_t space = g.ld32(block + 4u) + g.ld32(block + 8u) + 0x10u;
            call(rdram, ctx, runtime, freer, {cinfo, block, space});
            g.st64(memmgr + 0x58u, g.ld64(memmgr + 0x58u) - static_cast<uint64_t>(space));
            result = space;
            block = next;
        }
    };
    freeList(memmgr + 0x48u + pool * 4u, 0x20F448u); // jpeg_free_large
    freeList(memmgr + 0x40u + pool * 4u, 0x20F408u); // jpeg_free_small
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_0020ed30

// ===== 0x20EED0 InitMemoryMgr_20EED0 (was 0020eed0_InitMemoryMgr_20EED0.cpp) =====
// 0x20EED0 InitMemoryMgr(cinfo): libjpeg jinit_memory_mgr. A 0x68-byte memory manager (jpeg_get_small; out of
// memory is error 0x36 after jpeg_mem_term) with its eleven methods, max_memory_to_use from jpeg_mem_init,
// max_alloc_chunk 1,000,000,000, empty small / large pool lists and virtual array lists, total_space_allocated
// 0x68, then put in cinfo +4. A JPEGMEM environment value ("%ld%c", thousands, or millions with m / M) replaces
// max_memory_to_use. Returns what the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_0020eed0 {
PS2X_DECOMP(0x20EED0, InitMemoryMgr, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    g.st32(cinfo + 4u, 0u);
    call(rdram, ctx, runtime, 0x20F4A8u, {cinfo}); // jpeg_mem_init
    const uint32_t maxToUseAt = frame.at(8);
    g.st64(maxToUseAt, reg64(ctx, 2));
    const uint32_t m = call(rdram, ctx, runtime, 0x20F3E8u, {cinfo, 0x68u}); // jpeg_get_small
    if (m == 0)
    {
        call(rdram, ctx, runtime, 0x20F4B0u, {cinfo}); // jpeg_mem_term
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x36u); // JERR_OUT_OF_MEMORY
        g.st32(g.ld32(cinfo) + 0x18u, 0u);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo, err}); // error_exit
    }
    static const uint32_t kMethods[11] = {
        0x20DC68u, // alloc_small
        0x20F0A0u, // alloc_large
        0x20DE80u, // alloc_sarray
        0x20E0B0u, // alloc_barray
        0x20F1E0u, // request_virt_sarray
        0x20F2B0u, // request_virt_barray
        0x20E2E8u, // realize_virt_arrays
        0x20E8C8u, // access_virt_sarray
        0x20EAF8u, // access_virt_barray
        0x20ED30u, // free_pool
        0x20F380u, // self_destruct
    };
    for (uint32_t k = 0; k < 11; ++k)
        g.st32(m + k * 4u, kMethods[k]);
    g.st64(m + 0x38u, 1000000000ull); // max_alloc_chunk
    g.st64(m + 0x30u, g.ld64(maxToUseAt)); // max_memory_to_use
    for (int32_t pool = 1; pool >= 0; --pool)
    {
        g.st32(m + 0x40u + static_cast<uint32_t>(pool) * 4u, 0u); // small_list
        g.st32(m + 0x48u + static_cast<uint32_t>(pool) * 4u, 0u); // large_list
    }
    g.st32(m + 0x50u, 0u);     // virt_sarray_list
    g.st64(m + 0x58u, 0x68u);  // total_space_allocated
    g.st32(m + 0x54u, 0u);     // virt_barray_list
    // the method addresses the game leaves in registers for the next two calls
    const int left[7] = {5, 6, 7, 8, 9, 10, 11};
    const uint32_t leftVals[7] = {0x20E0B0u, 0x20F1E0u, 0x20F2B0u, 0x20E2E8u, 0x20E8C8u, 0x20EAF8u, 0x20ED30u};
    for (int k = 0; k < 7; ++k)
        setReg(ctx, left[k], leftVals[k]);
    g.st32(cinfo + 4u, m);
    const uint32_t env = call(rdram, ctx, runtime, 0x315008u, {0x6A5598u}); // getenv("JPEGMEM")
    if (env == 0)
        return ret(ctx, 0x78u);
    const uint32_t chAt = frame.at(0);
    g.st8(chAt, 'x');
    const uint32_t got = call(rdram, ctx, runtime, 0x313F98u, {env, 0x6A55A0u, maxToUseAt, chAt}); // sscanf "%ld%c"
    if (static_cast<int32_t>(got) <= 0)
        return ret(ctx, got);
    const int8_t ch = static_cast<int8_t>(g.ld8(chAt));
    if (ch == 'm' || ch == 'M')
        g.st64(maxToUseAt, g.ld64(maxToUseAt) * 1000u);
    const uint64_t bytes = g.ld64(maxToUseAt) * 1000u;
    g.st64(m + 0x30u, bytes);
    setReg64(ctx, 2, bytes);
    retVoid(ctx);
}
} // namespace fn_0020eed0

// ===== 0x20F0A0 AllocLarge_20F0A0 (was 0020f0a0_AllocLarge_20F0A0.cpp) =====
// 0x20F0A0 AllocLarge(cinfo, pool, size): libjpeg jmemmgr alloc_large. A size above 0x3B9AC9F0 is error 0x36 (out
// of memory, 3); the size is rounded up to 8; a pool id of 2 or more is error 0xE (bad pool id). The block (size +
// 0x10 header) comes from 0x20F428 (jpeg_get_large), else error 0x36 (4). The memory manager (+4) counts it at +0x58
// (64-bit, header included), and the header {+0 next, +4 size, +8 bytes left 0} goes at the front of the pool's
// large list (+0x48 + pool * 4). Returns the block past its header.
#include "ps2x_decomp.h"
namespace fn_0020f0a0 {
PS2X_DECOMP(0x20F0A0, AllocLarge, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), pool = arg(ctx, 1);
    uint32_t size = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[20], 16);
    const uint32_t memmgr = g.ld32(cinfo + 4u);

    // error(code, param, a2): err->msg_code / msg_parm, then err->error_exit(cinfo)
    const auto error = [&](uint32_t code, uint32_t param, bool setA2) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        g.st32(g.ld32(cinfo) + 0x18u, param);
        const uint32_t e = g.ld32(cinfo);
        setReg(ctx, 3, e);
        setReg(ctx, 5, err);
        if (setA2)
            setReg(ctx, 6, param);
        call(rdram, ctx, runtime, g.ld32(e), {cinfo});
    };

    if (size > 0x3B9AC9F0u)
        error(0x36u, 3u, true);
    if ((size & 7u) != 0)
        size = size + 8u - (size & 7u);
    if (pool >= 2u)
        error(0xEu, pool, false);
    const uint32_t block = call(rdram, ctx, runtime, 0x20F428u, {cinfo, size + 0x10u}); // jpeg_get_large
    if (block == 0)
        error(0x36u, 4u, true);

    g.st64(memmgr + 0x58u, g.ld64(memmgr + 0x58u) + 0x10u + size);
    const uint32_t head = memmgr + 0x48u + pool * 4u;
    g.st32(block + 4u, size);
    g.st32(block, g.ld32(head));
    g.st32(block + 8u, 0u);
    g.st32(head, block);
    ret(ctx, block + 0x10u);
}
} // namespace fn_0020f0a0

// ===== 0x20F1E0 JpegRequestVirtSarray (was 0020f1e0_JpegRequestVirtSarray.cpp) =====
// 0x20F1E0 JpegRequestVirtSarray(cinfo, pool_id, pre_zero, samplesperrow, numrows, maxaccess): libjpeg's request_virt_sarray (jmemmgr.c): only
// JPOOL_IMAGE (1) is allowed, else ERREXIT(JERR_BAD_POOL_ID = 0xE) with the pool id (err+0x14 msg_code, +0x18 the
// parameter, error_exit at err+0). The 0x80-byte control block comes from alloc_small (0x20DC68): +0 mem_buffer = 0,
// +4 rows_in_array = numrows, +8 samplesperrow, +0xC maxaccess, +0x20 pre_zero, +0x28 b_s_open = 0, and it is
// pushed on the memory manager's (cinfo+4) virt_sarray_list at +0x50 through +0x2C. Returns it.
#include "ps2x_decomp.h"
namespace fn_0020f1e0 {
PS2X_DECOMP(0x20F1E0, JpegRequestVirtSarray, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // cinfo and pool_id go on as whole 64-bit registers (daddu), and the pool test compares all of pool_id
    const uint64_t cinfo = reg64(ctx, 4), poolId = reg64(ctx, 5);
    const uint32_t preZero = arg(ctx, 2), perRow = arg(ctx, 3), numRows = arg(ctx, 4), maxAccess = arg(ctx, 5);
    const uint32_t mem = g.ld32(static_cast<uint32_t>(cinfo) + 0x4u);
    if (poolId != 1)
    {
        const uint32_t err = g.ld32(static_cast<uint32_t>(cinfo));
        g.st32(err + 0x14u, 0xEu);
        g.st32(g.ld32(static_cast<uint32_t>(cinfo)) + 0x18u, static_cast<uint32_t>(poolId));
        setReg(ctx, 5, err); // a1 still holds the error manager, a0 cinfo
        call(rdram, ctx, runtime, g.ld32(g.ld32(static_cast<uint32_t>(cinfo))), {});
    }
    setReg64(ctx, 4, cinfo);
    setReg64(ctx, 5, poolId);
    setReg(ctx, 6, 0x80u);
    const uint32_t control = call(rdram, ctx, runtime, 0x20DC68u, {});
    g.st32(control + 0x4u, numRows);
    g.st32(control + 0x8u, perRow);
    g.st32(control + 0xCu, maxAccess);
    g.st32(control + 0x20u, preZero);
    g.st32(control + 0x0u, 0);
    g.st32(control + 0x28u, 0);
    g.st32(control + 0x2Cu, g.ld32(mem + 0x50u));
    g.st32(mem + 0x50u, control);
    setReg(ctx, 3, control);
    ret(ctx, control);
}
} // namespace fn_0020f1e0

// ===== 0x20F2B0 JpegRequestVirtBarray (was 0020f2b0_JpegRequestVirtBarray.cpp) =====
// 0x20F2B0 JpegRequestVirtBarray(cinfo, pool_id, pre_zero, blocksperrow, numrows, maxaccess): libjpeg's request_virt_barray (jmemmgr.c): only
// JPOOL_IMAGE (1) is allowed, else ERREXIT(JERR_BAD_POOL_ID = 0xE) with the pool id (err+0x14 msg_code, +0x18 the
// parameter, error_exit at err+0). The 0x80-byte control block comes from alloc_small (0x20DC68): +0 mem_buffer = 0,
// +4 rows_in_array = numrows, +8 blocksperrow, +0xC maxaccess, +0x20 pre_zero, +0x28 b_s_open = 0, and it is
// pushed on the memory manager's (cinfo+4) virt_barray_list at +0x54 through +0x2C. Returns it.
#include "ps2x_decomp.h"
namespace fn_0020f2b0 {
PS2X_DECOMP(0x20F2B0, JpegRequestVirtBarray, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // cinfo and pool_id go on as whole 64-bit registers (daddu), and the pool test compares all of pool_id
    const uint64_t cinfo = reg64(ctx, 4), poolId = reg64(ctx, 5);
    const uint32_t preZero = arg(ctx, 2), perRow = arg(ctx, 3), numRows = arg(ctx, 4), maxAccess = arg(ctx, 5);
    const uint32_t mem = g.ld32(static_cast<uint32_t>(cinfo) + 0x4u);
    if (poolId != 1)
    {
        const uint32_t err = g.ld32(static_cast<uint32_t>(cinfo));
        g.st32(err + 0x14u, 0xEu);
        g.st32(g.ld32(static_cast<uint32_t>(cinfo)) + 0x18u, static_cast<uint32_t>(poolId));
        setReg(ctx, 5, err); // a1 still holds the error manager, a0 cinfo
        call(rdram, ctx, runtime, g.ld32(g.ld32(static_cast<uint32_t>(cinfo))), {});
    }
    setReg64(ctx, 4, cinfo);
    setReg64(ctx, 5, poolId);
    setReg(ctx, 6, 0x80u);
    const uint32_t control = call(rdram, ctx, runtime, 0x20DC68u, {});
    g.st32(control + 0x4u, numRows);
    g.st32(control + 0x8u, perRow);
    g.st32(control + 0xCu, maxAccess);
    g.st32(control + 0x20u, preZero);
    g.st32(control + 0x0u, 0);
    g.st32(control + 0x28u, 0);
    g.st32(control + 0x2Cu, g.ld32(mem + 0x54u));
    g.st32(mem + 0x54u, control);
    setReg(ctx, 3, control);
    ret(ctx, control);
}
} // namespace fn_0020f2b0

// ===== 0x20F380 Shutdown20F380 (was 0020f380_Shutdown20F380.cpp) =====
// 0x20F380 Shutdown20F380(obj): 0x20ED30(obj, 1), 0x20ED30(obj, 0), 0x20F408(obj, word obj+4, 0x68), obj+4 = 0,
// then 0x20F4B0(obj) (tail).
#include "ps2x_decomp.h"
namespace fn_0020f380 {
PS2X_DECOMP(0x20F380, Shutdown20F380, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    for (int32_t which = 1; which >= 0; --which)
        call(rdram, ctx, runtime, 0x20ED30u, {obj, static_cast<uint32_t>(which)});
    call(rdram, ctx, runtime, 0x20F408u, {obj, ld32(rdram, obj + 4u), 0x68u});
    st32(rdram, obj + 4u, 0);
    call(rdram, ctx, runtime, 0x20F4B0u, {obj});
    retVoid(ctx);
}
} // namespace fn_0020f380

// ===== 0x20F3E8 Second206BD8_20F3E8 (was 0020f3e8_Second206BD8_20F3E8.cpp) =====
// 0x20F3E8 Second206BD8_20F3E8(?, x): 0x206BD8(x) (all 64 bits of a1 moved to a0).
#include "ps2x_decomp.h"
namespace fn_0020f3e8 {
PS2X_DECOMP(0x20F3E8, Second206BD8_20F3E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 4, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x206BD8u);
    retVoid(ctx);
}
} // namespace fn_0020f3e8

// ===== 0x20F408 Second206C00_20F408 (was 0020f408_Second206C00_20F408.cpp) =====
// 0x20F408 Second206C00_20F408(?, x): 0x206C00(x).
#include "ps2x_decomp.h"
namespace fn_0020f408 {
PS2X_DECOMP(0x20F408, Second206C00_20F408, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 4, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x206C00u);
    retVoid(ctx);
}
} // namespace fn_0020f408

// ===== 0x20F428 Second206BD8_20F428 (was 0020f428_Second206BD8_20F428.cpp) =====
// 0x20F428 Second206BD8_20F428(?, x): 0x206BD8(x) (same code as 0x20F3E8).
#include "ps2x_decomp.h"
namespace fn_0020f428 {
PS2X_DECOMP(0x20F428, Second206BD8_20F428, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 4, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x206BD8u);
    retVoid(ctx);
}
} // namespace fn_0020f428

// ===== 0x20F448 Second206C00_20F448 (was 0020f448_Second206C00_20F448.cpp) =====
// 0x20F448 Second206C00_20F448(?, x): 0x206C00(x) (same code as 0x20F408).
#include "ps2x_decomp.h"
namespace fn_0020f448 {
PS2X_DECOMP(0x20F448, Second206C00_20F448, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 4, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x206C00u);
    retVoid(ctx);
}
} // namespace fn_0020f448

// ===== 0x20F468 ReturnArg2_20F468 (was 0020f468_ReturnArg2_20F468.cpp) =====
// 0x20F468 ReturnArg2_20F468(): returns its argument 2 unchanged.
#include "ps2x_decomp.h"
namespace fn_0020f468 {
PS2X_DECOMP(0x20F468, ReturnArg2_20F468, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 6)); // returns a2 (argument 2, the whole register)
    retVoid(ctx);
}
} // namespace fn_0020f468

// ===== 0x20F470 RaiseError31 (was 0020f470_RaiseError31.cpp) =====
// 0x20F470 RaiseError31(obj): the error code (+0x14) of obj's error manager (obj+0) = 0x31, then the manager's
// first method is called with (obj, obj, 0x31).
#include "ps2x_decomp.h"
namespace fn_0020f470 {
PS2X_DECOMP(0x20F470, RaiseError31, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    g.st32(g.ld32(obj) + 0x14u, 0x31u);
    const uint32_t err = g.ld32(obj);
    const uint32_t fn = g.ld32(err);
    setReg64(ctx, 5, obj64);
    setReg(ctx, 6, 0x31u);
    setReg(ctx, 2, err);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_0020f470

// ===== 0x20F4A8 Return0_20F4A8 (was 0020f4a8_Return0_20F4A8.cpp) =====
// 0x20F4A8 Return0_20F4A8(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_0020f4a8 {
PS2X_DECOMP(0x20F4A8, Return0_20F4A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_0020f4a8

// ===== 0x20F4B0 Nothing_20F4B0 (was 0020f4b0_Nothing_20F4B0.cpp) =====
// 0x20F4B0 Nothing_20F4B0(): does nothing.
#include "ps2x_decomp.h"
namespace fn_0020f4b0 {
PS2X_DECOMP(0x20F4B0, Nothing_20F4B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0020f4b0

// ===== 0x20F4B8 SelectNcolors_20F4B8 (was 0020f4b8_SelectNcolors_20F4B8.cpp) =====
// 0x20F4B8 SelectNcolors(cinfo, Ncolors): libjpeg jquant1 select_ncolors. The largest per-component count iroot with
// iroot ^ out_color_components (+0x78) within desired_number_of_colors (+0x60) (powers through __muldi3); fewer
// than 2 is error 0x38 (JERR_QUANT_FEW_COLORS, with the count tried). Every component starts with iroot values,
// then one more value each while the total still fits, in RGB_order (0x6A56A8: G, R, B) for an RGB output space
// (+0x2C == 2), repeated until a pass adds nothing. Returns the total colour count.
#include "ps2x_decomp.h"
namespace fn_0020f4b8 {
PS2X_DECOMP(0x20F4B8, SelectNcolors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), ncolors = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{18, 0x80}, {23, 0x30}, {16, 0xA0}, {17, 0x90}, {19, 0x70},
                             {20, 0x60}, {21, 0x50}, {22, 0x40}, {30, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    g.st32(frame.at(0), ncolors);

    const auto muldi3 = [&](int64_t a, int64_t b) {
        setReg64(ctx, 4, static_cast<uint64_t>(a));
        setReg64(ctx, 5, static_cast<uint64_t>(b));
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return static_cast<int64_t>(reg64(ctx, 2));
    };
    const auto setLoHi = [&](uint32_t lo, uint32_t hi) { ctx->lo = sext(lo); ctx->hi = sext(hi); };

    const int64_t maxColors = static_cast<int32_t>(g.ld32(cinfo + 0x60u));
    st<uint64_t>(rdram, frame.at(8), static_cast<uint64_t>(maxColors));
    const int32_t nc = static_cast<int32_t>(g.ld32(cinfo + 0x78u));

    // iroot ^ nc, counting up until it no longer fits
    int32_t iroot = 1;
    int64_t temp;
    do
    {
        ++iroot;
        temp = iroot;
        for (int32_t i = 1; i < nc; ++i)
            temp = muldi3(temp, iroot);
    } while (temp <= maxColors);
    --iroot;
    if (iroot < 2)
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x38u); // JERR_QUANT_FEW_COLORS
        g.st32(g.ld32(cinfo) + 0x18u, static_cast<uint32_t>(temp));
        const uint32_t e = g.ld32(cinfo);
        const uint32_t fn = g.ld32(e);
        setReg(ctx, 2, fn);
        setReg(ctx, 3, e);
        setReg(ctx, 6, static_cast<uint32_t>(temp));
        call(rdram, ctx, runtime, fn, {cinfo, err}); // error_exit
    }

    int32_t total = 1;
    for (int32_t i = 0; i < nc; ++i)
    {
        g.st32(ncolors + static_cast<uint32_t>(i) * 4u, static_cast<uint32_t>(iroot));
        const int64_t p = static_cast<int64_t>(total) * iroot; // mult s4, s4, s2
        setLoHi(static_cast<uint32_t>(p), static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        total = static_cast<int32_t>(p);
    }

    bool changed;
    do
    {
        changed = false;
        if (nc <= 0)
            break;
        for (int32_t i = 0; i < nc; ++i)
        {
            const uint32_t j = g.ld32(cinfo + 0x2Cu) == 2u ? g.ld32(0x6A56A8u + static_cast<uint32_t>(i) * 4u) // RGB_order
                                                           : static_cast<uint32_t>(i);
            const uint32_t slot = j * 4u + ncolors;
            const int32_t n = static_cast<int32_t>(g.ld32(slot));
            int32_t q;
            // PS2RECOMP-QUIRK: div by 0 gives lo = dividend < 0 ? 1 : -1 and hi = dividend, and the break 7 goes to
            // handleBreak and the game keeps going; on the PS2 the break traps first.
            if (n == 0)
            {
                q = total < 0 ? 1 : -1;
                setLoHi(static_cast<uint32_t>(q), static_cast<uint32_t>(total));
                runtime->handleBreak(rdram, ctx); // break 0, 7 (divide by zero)
            }
            else if (n == -1 && total == INT32_MIN)
            {
                q = INT32_MIN;
                setLoHi(static_cast<uint32_t>(q), 0u);
            }
            else
            {
                q = total / n;
                setLoHi(static_cast<uint32_t>(q), static_cast<uint32_t>(total % n));
            }
            temp = muldi3(q, n + 1);
            if (maxColors < temp)
                break;
            g.st32(slot, static_cast<uint32_t>(n + 1));
            total = static_cast<int32_t>(temp);
            changed = true;
        }
    } while (changed);
    ret(ctx, static_cast<uint32_t>(total));
}
} // namespace fn_0020f4b8

// ===== 0x20F668 CreateColormap_20F668 (was 0020f668_CreateColormap_20F668.cpp) =====
// 0x20F668 CreateColormap(cinfo): libjpeg jquant1 create_colormap. Picks the colour counts (SelectNcolors_20F4B8
// into quantizer +0x20), traces them (message 0x5E with the three counts for 3 components, else 0x5F), takes the
// colormap rows from alloc_sarray (cinfo +4: +8) and fills each component's row with the evenly spaced output
// values (j * 0xFF + maxj / 2) / maxj (the 64-bit divide 0x328AE0), repeated in blocks. Keeps the colormap and
// its size in the quantizer (+0x10 / +0x14). Returns 0, or the component count with none.
#include "ps2x_decomp.h"
namespace fn_0020f668 {
PS2X_DECOMP(0x20F668, CreateColormap, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0xF0);
    const int saves[9][2] = {{19, 0xB0}, {21, 0x90}, {16, 0xE0}, {17, 0xD0}, {18, 0xC0}, {20, 0xA0}, {22, 0x80}, {30, 0x60}, {23, 0x70}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));

    const auto setLoHi = [ctx](uint32_t lo, uint32_t hi) {
        ctx->lo = sext(lo);
        ctx->hi = sext(hi);
    };
    const auto mult = [&](int32_t a, int32_t b) {
        const int64_t product = static_cast<int64_t>(a) * b;
        setLoHi(static_cast<uint32_t>(product), static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return product;
    };

    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    const int32_t total = static_cast<int32_t>(call(rdram, ctx, runtime, 0x20F4B8u, {cinfo, quant + 0x20u})); // SelectNcolors
    const uint32_t err = g.ld32(cinfo);
    if (g.ld32(cinfo + 0x78u) == 3u)
    {
        g.st32(err + 0x18u, static_cast<uint32_t>(total));
        g.st32(err + 0x1Cu, g.ld32(quant + 0x20u));
        g.st32(err + 0x20u, g.ld32(quant + 0x24u));
        g.st32(err + 0x24u, g.ld32(quant + 0x28u));
        g.st32(g.ld32(cinfo) + 0x14u, 0x5Eu); // JTRC_QUANT_3_NCOLORS
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {cinfo, 1u, err + 0x18u, 0x5Eu}); // emit_message
    }
    else
    {
        g.st32(err + 0x14u, 0x5Fu); // JTRC_QUANT_NCOLORS
        g.st32(g.ld32(cinfo) + 0x18u, static_cast<uint32_t>(total));
        setReg(ctx, 6, err);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {cinfo, 1u});
    }
    const uint32_t colormap = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u) + 8u),
                                   {cinfo, 1u, static_cast<uint32_t>(total), g.ld32(cinfo + 0x78u)}); // alloc_sarray

    uint32_t last = g.ld32(cinfo + 0x78u);
    int32_t blockDist = total;
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x78u)); ++ci)
    {
        const int32_t colours = static_cast<int32_t>(g.ld32(quant + 0x20u + static_cast<uint32_t>(ci) * 4u));
        int32_t blockSize;
        if (colours == 0)
        {
            // PS2RECOMP-QUIRK: div by 0 leaves lo = dividend < 0 ? 1 : -1 and hi = dividend, and the break 7 goes to
            // handleBreak and the game keeps going (the PS2 traps)
            blockSize = blockDist < 0 ? 1 : -1;
            setLoHi(static_cast<uint32_t>(blockSize), static_cast<uint32_t>(blockDist));
            runtime->handleBreak(rdram, ctx);
        }
        else if (colours == -1 && blockDist == INT32_MIN)
        {
            blockSize = INT32_MIN;
            setLoHi(static_cast<uint32_t>(INT32_MIN), 0u);
        }
        else
        {
            blockSize = blockDist / colours;
            setLoHi(static_cast<uint32_t>(blockSize), static_cast<uint32_t>(blockDist % colours));
        }
        if (colours > 0)
        {
            const int32_t maxj = colours - 1;
            for (int32_t j = 0; j < colours; ++j)
            {
                const int64_t scaled = mult(j, 0xFF);
                setReg64(ctx, 4, static_cast<uint64_t>(scaled + maxj / 2));
                setReg(ctx, 5, static_cast<uint32_t>(maxj));
                const uint8_t value = static_cast<uint8_t>(call(rdram, ctx, runtime, 0x328AE0u, {})); // (j * 0xFF + maxj / 2) / maxj
                int32_t ptr = static_cast<int32_t>(mult(j, blockSize));
                for (; ptr < total; ptr = static_cast<int32_t>(static_cast<uint32_t>(ptr) + static_cast<uint32_t>(blockDist)))
                {
                    if (blockSize > 0)
                        setReg(ctx, 7, colormap + static_cast<uint32_t>(ci) * 4u);
                    for (int32_t k = 0; k < blockSize; ++k)
                        g.st8(g.ld32(colormap + static_cast<uint32_t>(ci) * 4u) + static_cast<uint32_t>(ptr + k), value);
                }
                setReg(ctx, 6, static_cast<uint32_t>(ptr));
            }
            mult(colours, 0xFF);
        }
        blockDist = blockSize;
        last = 0;
    }
    g.st32(quant + 0x14u, static_cast<uint32_t>(total));
    g.st32(quant + 0x10u, colormap);
    ret(ctx, last);
}
} // namespace fn_0020f668

// ===== 0x20F8B8 CreateColorindex_20F8B8 (was 0020f8b8_CreateColorindex_20F8B8.cpp) =====
// 0x20F8B8 CreateColorindex(cinfo): libjpeg jquant1 create_colorindex. The colour index table (one row per
// component, from alloc_sarray: cinfo +4: +8) maps each sample value to the nearest colour's step times the
// component's block size (sv_actual +0x14 divided down by each colour count +0x20 + ci * 4). The table's
// boundaries come from largest_input_value inline, through the 64-bit divide 0x328AE0. With ordered dithering
// (+0x58 == 1) each row is padded by 0xFF entries on both sides (is_padded +0x1C) copying the end values.
#include "ps2x_decomp.h"
namespace fn_0020f8b8 {
PS2X_DECOMP(0x20F8B8, CreateColorindex, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0xE0);
    const int saves[9][2] = {{16, 0xD0}, {17, 0xC0}, {18, 0xB0}, {19, 0xA0}, {20, 0x90}, {21, 0x80}, {22, 0x70}, {23, 0x60}, {30, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));

    const auto setLoHi = [ctx](uint32_t lo, uint32_t hi) {
        ctx->lo = sext(lo);
        ctx->hi = sext(hi);
    };
    // the 64-bit divide helper, with a0 / a1 as given and a2 / a3 as the game leaves them
    const auto divide64 = [&](uint64_t a, uint64_t b, uint32_t a2, uint32_t a3) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        setReg(ctx, 6, a2);
        setReg(ctx, 7, a3);
        return static_cast<int32_t>(call(rdram, ctx, runtime, 0x328AE0u, {}));
    };

    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    uint32_t pad;
    if (g.ld32(cinfo + 0x58u) == 1u) // JDITHER_ORDERED
    {
        g.st32(quant + 0x1Cu, 1u);
        pad = 0x1FEu;
    }
    else
    {
        g.st32(quant + 0x1Cu, 0u);
        pad = 0u;
    }
    const uint32_t table = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u) + 8u), {cinfo, 1u, pad + 0x100u, g.ld32(cinfo + 0x78u)}); // alloc_sarray
    g.st32(quant + 0x18u, table);

    uint32_t last = g.ld32(cinfo + 0x78u);
    int32_t blockSize = static_cast<int32_t>(g.ld32(quant + 0x14u));
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x78u)); ++ci)
    {
        const uint32_t slot = static_cast<uint32_t>(ci) * 4u;
        const int32_t colours = static_cast<int32_t>(g.ld32(quant + 0x20u + slot));
        if (colours == 0)
        {
            // PS2RECOMP-QUIRK: div by 0 leaves lo = dividend < 0 ? 1 : -1 and hi = dividend, and the break 7 goes to
            // handleBreak and the game keeps going (the PS2 traps)
            setLoHi(blockSize < 0 ? 1u : 0xFFFFFFFFu, static_cast<uint32_t>(blockSize));
            runtime->handleBreak(rdram, ctx);
            blockSize = blockSize < 0 ? 1 : -1;
        }
        else if (colours == -1 && blockSize == INT32_MIN)
            setLoHi(static_cast<uint32_t>(INT32_MIN), 0u);
        else
        {
            setLoHi(static_cast<uint32_t>(blockSize / colours), static_cast<uint32_t>(blockSize % colours));
            blockSize /= colours;
        }
        if (pad != 0)
            g.st32(g.ld32(quant + 0x18u) + slot, g.ld32(g.ld32(quant + 0x18u) + slot) + 0xFFu);
        const uint32_t index = g.ld32(g.ld32(quant + 0x18u) + slot);
        const int32_t maxj = colours - 1;

        // largest_input_value(cinfo, ci, j, maxj) = ((2 * j + 1) * 0xFF + maxj) / (2 * maxj)
        int32_t largest = divide64(static_cast<uint64_t>(static_cast<int64_t>(maxj) + 0xFF), sext(static_cast<uint32_t>(maxj) << 1), slot,
                                   static_cast<uint32_t>(blockSize));
        uint32_t value = 0;      // step * blockSize
        uint32_t odd = 1;        // 2 * step + 1
        for (int32_t j = 0; j <= 0xFF; ++j)
        {
            const uint32_t at = index + static_cast<uint32_t>(j);
            while (largest < j)
            {
                odd += 2u;
                value += static_cast<uint32_t>(blockSize);
                const int64_t product = static_cast<int64_t>(static_cast<int32_t>(odd)) * 0xFF;
                setLoHi(static_cast<uint32_t>(product), static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
                largest = divide64(static_cast<uint64_t>(product + maxj), sext(static_cast<uint32_t>(maxj) << 1), at,
                                   static_cast<uint32_t>(blockSize));
            }
            g.st8(at, static_cast<uint8_t>(value));
        }
        if (pad != 0)
            for (uint32_t j = 1; j < 0x100u; ++j)
            {
                g.st8(index - j, g.ld8(index));
                g.st8(index + 0xFFu + j, g.ld8(index + 0xFFu));
            }
        last = 0;
    }
    ret(ctx, last);
}
} // namespace fn_0020f8b8

// ===== 0x20FAF8 CreateOditherTables_20FAF8 (was 0020faf8_CreateOditherTables_20FAF8.cpp) =====
// 0x20FAF8 CreateOditherTables(cinfo): libjpeg jquant1 create_odither_tables. Each output component gets a 16x16
// ordered-dither table for its colour count (Ncolors, quantizer +0x20), shared with an earlier component of the same
// count; a new one (make_odither_array, 0x400 bytes from alloc_small) holds (255 - 2 * base_dither_matrix
// 0x6A55A8) * 255 / ((count - 1) * 512), rounded towards zero (__divdi3 0x328AE0 on the magnitude). The tables go in
// the quantizer's odither (+0x34). Returns what the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_0020faf8 {
PS2X_DECOMP(0x20FAF8, CreateOditherTables, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{23, 0x30}, {16, 0xA0}, {17, 0x90}, {18, 0x80}, {19, 0x70},
                             {20, 0x60}, {21, 0x50}, {22, 0x40}, {30, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const int32_t nc = static_cast<int32_t>(g.ld32(cinfo + 0x78u));
    const uint32_t cq = g.ld32(cinfo + 0x1CCu);
    if (nc <= 0)
        return ret(ctx, static_cast<uint32_t>(nc));
    const uint32_t ncolors = cq + 0x20u, odither = cq + 0x34u;
    g.st32(frame.at(0), ncolors);
    g.st32(frame.at(8), odither);
    const auto divdi3 = [&](int64_t a, int64_t b) {
        setReg64(ctx, 4, static_cast<uint64_t>(a));
        setReg64(ctx, 5, static_cast<uint64_t>(b));
        call(rdram, ctx, runtime, 0x328AE0u, {});
        return static_cast<int32_t>(reg(ctx, 2));
    };
    int32_t i = 0;
    for (; i < static_cast<int32_t>(g.ld32(cinfo + 0x78u)); ++i)
    {
        g.st32(frame.at(0xC), static_cast<uint32_t>(i) * 4u);
        g.st32(frame.at(4), static_cast<uint32_t>(i + 1));
        const uint32_t nci = g.ld32(ncolors + static_cast<uint32_t>(i) * 4u);
        // an earlier component with the same count shares its table
        uint32_t table = 0;
        int32_t j = 0;
        if (i > 0)
        {
            if (nci == g.ld32(ncolors))
                table = g.ld32(odither);
            else
                for (j = 1; j < i; ++j)
                    if (g.ld32(ncolors + static_cast<uint32_t>(j) * 4u) == nci)
                    {
                        table = g.ld32(odither + static_cast<uint32_t>(j) * 4u);
                        break;
                    }
        }
        if (table == 0)
        {
            setReg(ctx, 7, static_cast<uint32_t>(j));
            table = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {cinfo, 1u, 0x400u}); // alloc_small
            const int64_t den = static_cast<int64_t>(static_cast<int32_t>(nci - 1u)) << 9;
            for (uint32_t r = 0; r < 16; ++r)
                for (uint32_t k = 0; k < 16; ++k)
                {
                    const int32_t m = static_cast<int32_t>(255u - 2u * g.ld8(0x6A55A8u + r * 16u + k));
                    const int64_t num = static_cast<int64_t>(m) * 255; // mult: lo / hi kept
                    ctx->lo = sext(static_cast<uint32_t>(num));
                    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(num) >> 32));
                    const int32_t q = num < 0 ? static_cast<int32_t>(0u - static_cast<uint32_t>(divdi3(-num, den)))
                                              : divdi3(num, den);
                    g.st32(table + r * 64u + k * 4u, static_cast<uint32_t>(q));
                }
        }
        g.st32(odither + static_cast<uint32_t>(i) * 4u, table);
    }
    ret(ctx, static_cast<uint32_t>(i) * 4u); // the loop's last delay slot
}
} // namespace fn_0020faf8

// ===== 0x20FCE8 QuantizeFsDither_20FCE8 (was 0020fce8_QuantizeFsDither_20FCE8.cpp) =====
// 0x20FCE8 QuantizeFsDither(cinfo, in, out, rows): libjpeg jquant1 quantize_fs_dither (Floyd-Steinberg dithering,
// any number of components +0x78, width +0x70, range limit table +0x144). Each output row is cleared
// (ClearBytes_212270), then each component runs along the row (backwards on odd rows, quantizer +0x1CC: +0x54),
// spreading the error 7/16, 3/16, 5/16, 1/16 through its 16-bit error row (+0x44 + ci * 4, one entry before and
// after); the row direction flips after each row. Returns the new odd-row flag, or the range limit table with no
// rows.
#include "ps2x_decomp.h"
namespace fn_0020fce8 {
PS2X_DECOMP(0x20FCE8, QuantizeFsDither, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), in = arg(ctx, 1), out = arg(ctx, 2);
    const int32_t rows = static_cast<int32_t>(arg(ctx, 3));
    const Frame frame(ctx, 0xC0);
    const int saves[9][2] = {{16, 0xB0}, {17, 0xA0}, {18, 0x90}, {19, 0x80}, {20, 0x70}, {21, 0x60}, {22, 0x50}, {23, 0x40}, {30, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));

    const uint32_t rangeLimit = g.ld32(cinfo + 0x144u);
    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    const int32_t components = static_cast<int32_t>(g.ld32(cinfo + 0x78u));
    const uint32_t width = g.ld32(cinfo + 0x70u);
    if (rows <= 0)
    {
        ret(ctx, rangeLimit);
        return;
    }
    uint32_t odd = 0;
    for (int32_t row = 0; row < rows; ++row)
    {
        const uint32_t outRow = g.ld32(out + static_cast<uint32_t>(row) * 4u);
        call(rdram, ctx, runtime, 0x212270u, {outRow, width}); // ClearBytes_212270
        if (components > 0)
        {
            // the game multiplies (width - 1) * components once per row, so lo / hi keep it
            const int64_t product = static_cast<int64_t>(static_cast<int32_t>(width - 1u)) * components;
            ctx->lo = sext(static_cast<uint32_t>(product));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        }
        for (int32_t ci = 0; ci < components; ++ci)
        {
            uint32_t src = g.ld32(in + static_cast<uint32_t>(row) * 4u) + static_cast<uint32_t>(ci);
            uint32_t dst = g.ld32(out + static_cast<uint32_t>(row) * 4u);
            uint32_t errors = g.ld32(quant + 0x44u + static_cast<uint32_t>(ci) * 4u);
            int32_t dir, dirStep;
            if (g.ld32(quant + 0x54u) != 0) // odd row: right to left
            {
                src += (width - 1u) * static_cast<uint32_t>(components);
                dst += width - 1u;
                errors += width * 2u + 2u;
                dir = -1;
                dirStep = -components;
            }
            else
            {
                dir = 1;
                dirStep = components;
            }
            const uint32_t colourIndex = g.ld32(g.ld32(quant + 0x18u) + static_cast<uint32_t>(ci) * 4u);
            const uint32_t colourMap = g.ld32(g.ld32(quant + 0x10u) + static_cast<uint32_t>(ci) * 4u);
            int32_t cur = 0, belowErr = 0, belowPrevErr = 0;
            for (uint32_t n = width; n != 0; --n)
            {
                const uint32_t next = errors + static_cast<uint32_t>(dir) * 2u;
                cur = (cur + static_cast<int16_t>(g.ld16(next)) + 8) >> 4;
                cur += g.ld8(src);
                src += static_cast<uint32_t>(dirStep);
                cur = g.ld8(rangeLimit + static_cast<uint32_t>(cur));
                const uint32_t pix = g.ld8(colourIndex + static_cast<uint32_t>(cur));
                g.st8(dst, static_cast<uint8_t>(g.ld8(dst) + pix));
                dst += static_cast<uint32_t>(dir);
                const int32_t err = cur - static_cast<int32_t>(g.ld8(colourMap + pix));
                g.st16(errors, static_cast<uint16_t>(belowErr + err * 3));
                belowErr = belowPrevErr + err * 5;
                belowPrevErr = err;
                cur = err * 7;
                errors = next;
            }
            g.st16(errors, static_cast<uint16_t>(belowErr));
        }
        odd = g.ld32(quant + 0x54u) == 0 ? 1u : 0u;
        g.st32(quant + 0x54u, odd);
    }
    ret(ctx, odd);
}
} // namespace fn_0020fce8

// ===== 0x20FF10 StartPass1Quant_20FF10 (was 0020ff10_StartPass1Quant_20FF10.cpp) =====
// 0x20FF10 StartPass1Quant(cinfo, isPreScan): libjpeg jquant1 start_pass_1_quant. Hands the colormap (+0x88) and
// its size (+0x84) to the decompressor and picks color_quantize(3) for no dithering, quantize(3)_ord_dither for
// ordered dithering (making the padded colour index and the dither tables when missing), or quantize_fs_dither for
// Floyd-Steinberg (error rows of (output_width + 2) shorts per component, made when missing, then cleared). Any
// other mode is error 0x30 (JERR_NOT_COMPILED). Returns what the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_0020ff10 {
PS2X_DECOMP(0x20FF10, StartPass1Quant, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const int saves[5][2] = {{17, 0x40}, {16, 0x50}, {18, 0x30}, {20, 0x10}, {19, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t cq = g.ld32(cinfo + 0x1CCu);
    const uint32_t mode = g.ld32(cinfo + 0x58u); // dither_mode
    g.st32(cinfo + 0x88u, g.ld32(cq + 0x10u)); // colormap
    g.st32(cinfo + 0x84u, g.ld32(cq + 0x14u)); // actual_number_of_colors
    const bool three = g.ld32(cinfo + 0x78u) == 3u;
    if (mode == 0) // JDITHER_NONE
    {
        const uint32_t fn = three ? 0x2102E0u : 0x210230u; // color_quantize3 / color_quantize
        g.st32(cq + 4u, fn);
        return ret(ctx, fn);
    }
    if (mode == 1) // JDITHER_ORDERED
    {
        g.st32(cq + 4u, three ? 0x2104E8u : 0x210390u); // quantize3_ord_dither / quantize_ord_dither
        g.st32(cq + 0x30u, 0u); // row_index
        setReg(ctx, 5, mode);
        if (g.ld32(cq + 0x1Cu) == 0) // is_padded
            call(rdram, ctx, runtime, 0x20F8B8u, {cinfo}); // create_colorindex
        const uint32_t odither = g.ld32(cq + 0x34u);
        if (odither != 0)
            return ret(ctx, odither);
        call(rdram, ctx, runtime, 0x20FAF8u, {cinfo}); // create_odither_tables
        return retVoid(ctx);
    }
    if (mode == 2) // JDITHER_FS
    {
        g.st32(cq + 0x54u, 0u); // on_odd_row
        g.st32(cq + 4u, 0x20FCE8u); // quantize_fs_dither
        if (g.ld32(cq + 0x44u) == 0)
        {
            const uint32_t size = (g.ld32(cinfo + 0x70u) + 2u) * 2u;
            const uint32_t errs = g.ld32(cinfo + 0x1CCu) + 0x44u;
            for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(cinfo + 0x78u)); ++i)
                g.st32(errs + static_cast<uint32_t>(i) * 4u,
                       call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u) + 4u), {cinfo, 1u, size})); // alloc_large
        }
        const uint32_t width2 = g.ld32(cinfo + 0x70u) + 2u;
        if (static_cast<int32_t>(g.ld32(cinfo + 0x78u)) <= 0)
            return ret(ctx, width2);
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(cinfo + 0x78u)); ++i)
            call(rdram, ctx, runtime, 0x212270u, {g.ld32(cq + 0x44u + static_cast<uint32_t>(i) * 4u), width2 * 2u}); // jzero_far
        return ret(ctx, 0u);
    }
    const uint32_t err = g.ld32(cinfo);
    g.st32(err + 0x14u, 0x30u); // JERR_NOT_COMPILED
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo, err}); // error_exit
    retVoid(ctx);
}
} // namespace fn_0020ff10

// ===== 0x2100D0 Init1PassQuantizer_2100D0 (was 002100d0_Init1PassQuantizer_2100D0.cpp) =====
// 0x2100D0 Init1PassQuantizer(cinfo): libjpeg jinit_1pass_quantizer. The 0x58-byte quantizer (alloc_small, at
// +0x1CC) gets start_pass 0x20FF10, finish_pass 0x210638 and new_color_map 0x210640, no ordered dither / FS error
// tables yet. More than 4 components is error 0x37 (4), more than 256 colours error 0x39 (256). The colour map and
// index are made (0x20F668, 0x20F8B8); for Floyd-Steinberg dithering (+0x58 == 2) each component gets an error row
// of (width + 2) * 2 bytes (alloc_large). Returns what the game leaves in v0 (2 without FS, else 0, or width + 2
// with no components).
#include "ps2x_decomp.h"
namespace fn_002100d0 {
PS2X_DECOMP(0x2100D0, Init1PassQuantizer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto alloc = [&](uint32_t slot, uint32_t size) {
        const uint32_t m = g.ld32(cinfo + 4u);
        const uint32_t fn = g.ld32(m + slot);
        setReg(ctx, 3, m);
        return call(rdram, ctx, runtime, fn, {cinfo, 1u, size});
    };
    const auto error = [&](uint32_t code, uint32_t param) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        g.st32(g.ld32(cinfo) + 0x18u, param);
        const uint32_t e = g.ld32(cinfo);
        setReg(ctx, 3, e);
        setReg(ctx, 5, err);
        setReg(ctx, 6, param);
        call(rdram, ctx, runtime, g.ld32(e), {cinfo});
    };

    const uint32_t quant = alloc(0u, 0x58u); // alloc_small
    g.st32(cinfo + 0x1CCu, quant);
    g.st32(quant, 0x20FF10u);       // start_pass_1_quant
    g.st32(quant + 8u, 0x210638u);  // finish_pass_1_quant
    g.st32(quant + 0xCu, 0x210640u); // new_color_map_1_quant
    g.st32(quant + 0x34u, 0u);
    g.st32(quant + 0x44u, 0u);
    if (!(static_cast<int32_t>(g.ld32(cinfo + 0x78u)) < 5))
        error(0x37u, 4u); // JERR_QUANT_COMPONENTS
    if (!(static_cast<int32_t>(g.ld32(cinfo + 0x60u)) < 0x101))
        error(0x39u, 0x100u); // JERR_QUANT_MANY_COLORS
    call(rdram, ctx, runtime, 0x20F668u, {cinfo}); // create_colormap
    call(rdram, ctx, runtime, 0x20F8B8u, {cinfo}); // create_colorindex
    if (g.ld32(cinfo + 0x58u) != 2u)
    {
        ret(ctx, 2u);
        return;
    }
    // alloc_fs_workspace
    uint32_t result = g.ld32(cinfo + 0x70u) + 2u;
    const uint32_t size = result * 2u;
    uint32_t slot = g.ld32(cinfo + 0x1CCu) + 0x44u;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(cinfo + 0x78u)); ++i, slot += 4u)
    {
        g.st32(slot, alloc(4u, size)); // alloc_large
        result = 0;
    }
    ret(ctx, result);
}
} // namespace fn_002100d0

// ===== 0x210230 JpegColorQuantize (was 00210230_JpegColorQuantize.cpp) =====
// 0x210230 JpegColorQuantize(cinfo, input_buf, output_buf, num_rows): libjpeg's color_quantize (jquant1, any number
// of components): each output pixel is the sum of colorindex[ci][input sample] over the out_color_components
// (cinfo+0x78) components; output_width (cinfo+0x70) pixels per row; colorindex = cinfo->cquantize (+0x1CC) +0x18.
// v0 is left as the game's loop leaves it (num_rows * 4, or the cquantize pointer when there are no rows).
#include "ps2x_decomp.h"
namespace fn_00210230 {
PS2X_DECOMP(0x210230, JpegColorQuantize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), inputBuf = arg(ctx, 1), outputBuf = arg(ctx, 2);
    const int32_t numRows = static_cast<int32_t>(arg(ctx, 3));
    const uint32_t cquantize = g.ld32(cinfo + 0x1CCu);
    const int32_t nc = static_cast<int32_t>(g.ld32(cinfo + 0x78u));
    const uint32_t width = g.ld32(cinfo + 0x70u);
    const uint32_t colorindex = g.ld32(cquantize + 0x18u);
    if (numRows <= 0)
    {
        ret(ctx, cquantize);
        return;
    }
    for (int32_t row = 0; row < numRows; ++row)
    {
        uint32_t in = g.ld32(inputBuf + static_cast<uint32_t>(row) * 4u);
        uint32_t out = g.ld32(outputBuf + static_cast<uint32_t>(row) * 4u);
        for (uint32_t col = width; col != 0; --col)
        {
            uint32_t pixcode = 0;
            for (int32_t ci = 0; ci < nc; ++ci)
                pixcode += g.ld8(g.ld32(colorindex + static_cast<uint32_t>(ci) * 4u) + g.ld8(in++));
            g.st8(out++, static_cast<uint8_t>(pixcode));
        }
    }
    ret(ctx, static_cast<uint32_t>(numRows) << 2);
}
} // namespace fn_00210230

// ===== 0x2102E0 JpegColorQuantize3 (was 002102e0_JpegColorQuantize3.cpp) =====
// 0x2102E0 JpegColorQuantize3(cinfo, input_buf, output_buf, num_rows): libjpeg's color_quantize3 (jquant1, three
// components): each output pixel is colorindex0[r] + colorindex1[g] + colorindex2[b] for output_width (cinfo+0x70)
// pixels per row; the colorindex rows are at cinfo->cquantize (+0x1CC) +0x18. v0 is left as the game's loop leaves
// it (num_rows * 4, or the colorindex pointer when there are no rows).
#include "ps2x_decomp.h"
namespace fn_002102e0 {
PS2X_DECOMP(0x2102E0, JpegColorQuantize3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), inputBuf = arg(ctx, 1), outputBuf = arg(ctx, 2);
    const int32_t numRows = static_cast<int32_t>(arg(ctx, 3));
    const uint32_t width = g.ld32(cinfo + 0x70u);
    const uint32_t colorindex = g.ld32(g.ld32(cinfo + 0x1CCu) + 0x18u);
    const uint32_t index0 = g.ld32(colorindex), index1 = g.ld32(colorindex + 4u), index2 = g.ld32(colorindex + 8u);
    if (numRows <= 0)
    {
        ret(ctx, colorindex);
        return;
    }
    for (int32_t row = 0; row < numRows; ++row)
    {
        uint32_t in = g.ld32(inputBuf + static_cast<uint32_t>(row) * 4u);
        uint32_t out = g.ld32(outputBuf + static_cast<uint32_t>(row) * 4u);
        for (uint32_t col = width; col != 0; --col, in += 3u)
            g.st8(out++, static_cast<uint8_t>(g.ld8(index0 + g.ld8(in)) + g.ld8(index1 + g.ld8(in + 1u)) +
                                              g.ld8(index2 + g.ld8(in + 2u))));
    }
    ret(ctx, static_cast<uint32_t>(numRows) << 2);
}
} // namespace fn_002102e0

// ===== 0x210390 QuantizeOrdDither_210390 (was 00210390_QuantizeOrdDither_210390.cpp) =====
// 0x210390 QuantizeOrdDither(cinfo, in, out, rows): libjpeg jquant1 quantize_ord_dither for any number of
// components (cinfo +0x78). Each output row is cleared (ClearBytes_212270(row, width +0x70)), then for each
// component its colour index table (quantizer +0x1CC: +0x18 list) is added in at the sample plus the row's ordered
// dither value (+0x34 + ci * 4 tables of 16 x 16 ints, row index +0x30 mod 16, column mod 16). Returns the last row
// index + 1 (before the wrap); with no rows v0 is left as it was.
#include "ps2x_decomp.h"
namespace fn_00210390 {
PS2X_DECOMP(0x210390, QuantizeOrdDither, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), in = arg(ctx, 1), out = arg(ctx, 2);
    const int32_t rows = static_cast<int32_t>(arg(ctx, 3));
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{16, 0x90}, {22, 0x30}, {23, 0x20}, {30, 0x10}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {20, 0x50}, {21, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t width = g.ld32(cinfo + 0x70u);
    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    const int32_t components = static_cast<int32_t>(g.ld32(cinfo + 0x78u));
    if (rows <= 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t result = 0;
    for (int32_t row = 0; row < rows; ++row)
    {
        const uint32_t outRow = out + static_cast<uint32_t>(row) * 4u;
        call(rdram, ctx, runtime, 0x212270u, {g.ld32(outRow), width}); // ClearBytes_212270
        const uint32_t dither = g.ld32(quant + 0x30u);
        for (int32_t ci = 0; ci < components; ++ci)
        {
            const uint32_t index = g.ld32(g.ld32(quant + 0x18u) + static_cast<uint32_t>(ci) * 4u);
            const uint32_t table = g.ld32(quant + 0x34u + static_cast<uint32_t>(ci) * 4u) + dither * 64u;
            uint32_t src = g.ld32(in + static_cast<uint32_t>(row) * 4u) + static_cast<uint32_t>(ci);
            uint32_t dst = g.ld32(outRow);
            uint32_t col = 0;
            for (uint32_t n = width; n != 0; --n)
            {
                const uint32_t add = g.ld8(index + g.ld8(src) + g.ld32(table + col * 4u));
                g.st8(dst, static_cast<uint8_t>(g.ld8(dst) + add));
                src += static_cast<uint32_t>(components);
                ++dst;
                col = (col + 1u) & 15u;
            }
        }
        result = dither + 1u;
        g.st32(quant + 0x30u, (dither + 1u) & 15u);
    }
    ret(ctx, result);
}
} // namespace fn_00210390

// ===== 0x2104E8 QuantizeOrdDither3_2104E8 (was 002104e8_QuantizeOrdDither3_2104E8.cpp) =====
// 0x2104E8 QuantizeOrdDither3(cinfo, in, out, rows): libjpeg jquant1 quantize3_ord_dither. For each row, each
// pixel's three samples get the row's ordered-dither values (the quantizer +0x34 / +0x38 / +0x3C tables of 16 x 16
// ints, the row index at +0x30 counting mod 16, the column mod 16) and index the three colour index tables
// (+0x18's list), whose entries are added into the output byte. Width is cinfo +0x70. A leaf: it saves its
// s-registers on the stack all the same. Returns the last row index + 1 (before the wrap), or with no rows
// the colour index list.
#include "ps2x_decomp.h"
namespace fn_002104e8 {
PS2X_DECOMP(0x2104E8, QuantizeOrdDither3, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), in = arg(ctx, 1), out = arg(ctx, 2);
    const int32_t rows = static_cast<int32_t>(arg(ctx, 3));
    const Frame frame(ctx, 0x70);
    const int saves[7][2] = {{19, 0x30}, {20, 0x20}, {22, 0x00}, {16, 0x60}, {17, 0x50}, {18, 0x40}, {21, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);

    const uint32_t width = g.ld32(cinfo + 0x70u);
    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    const uint32_t index = g.ld32(quant + 0x18u);
    const uint32_t index0 = g.ld32(index), index1 = g.ld32(index + 4u), index2 = g.ld32(index + 8u);
    uint32_t result = index;
    for (int32_t row = 0; row < rows; ++row)
    {
        const uint32_t dither = g.ld32(quant + 0x30u);
        const uint32_t d0 = g.ld32(quant + 0x34u) + dither * 64u;
        const uint32_t d1 = g.ld32(quant + 0x38u) + dither * 64u;
        const uint32_t d2 = g.ld32(quant + 0x3Cu) + dither * 64u;
        uint32_t src = g.ld32(in + static_cast<uint32_t>(row) * 4u);
        uint32_t dst = g.ld32(out + static_cast<uint32_t>(row) * 4u);
        uint32_t col = 0;
        for (uint32_t n = width; n != 0; --n)
        {
            const uint32_t c0 = g.ld8(index0 + g.ld8(src) + g.ld32(d0 + col * 4u));
            const uint32_t c1 = g.ld8(index1 + g.ld8(src + 1u) + g.ld32(d1 + col * 4u));
            const uint32_t c2 = g.ld8(index2 + g.ld8(src + 2u) + g.ld32(d2 + col * 4u));
            g.st8(dst, static_cast<uint8_t>(c0 + c1 + c2));
            src += 3u;
            ++dst;
            col = (col + 1u) & 15u;
        }
        result = dither + 1u;
        g.st32(quant + 0x30u, (dither + 1u) & 15u);
    }
    ret(ctx, result);
}
} // namespace fn_002104e8

// ===== 0x210638 DoNothing_210638 (was 00210638_DoNothing_210638.cpp) =====
// 0x210638 DoNothing_210638(): returns straight away.
#include "ps2x_decomp.h"
namespace fn_00210638 {
PS2X_DECOMP(0x210638, DoNothing_210638, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
} // namespace fn_00210638

// ===== 0x210640 SetMode2EAndCallSlot0 (was 00210640_SetMode2EAndCallSlot0.cpp) =====
// 0x210640 SetMode2EAndCallSlot0(obj): with h = word obj+0: h+0x14 = 0x2E, then h's first virtual function (word at
// (word obj+0)+0) is called with (obj, obj, 0x2E).
#include "ps2x_decomp.h"
namespace fn_00210640 {
PS2X_DECOMP(0x210640, SetMode2EAndCallSlot0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, ld32(rdram, obj) + 0x14u, 0x2Eu);
    const uint32_t vtable = ld32(rdram, obj); // read again after the store
    const uint32_t fn = ld32(rdram, vtable);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, fn);
    call(rdram, ctx, runtime, fn, {obj, obj, 0x2Eu});
    retVoid(ctx);
}
} // namespace fn_00210640

// ===== 0x210678 UpdateBox_210678 (was 00210678_UpdateBox_210678.cpp) =====
// 0x210678 UpdateBox(cinfo, box): libjpeg jquant2 update_box. Shrinks the box {c0min, c0max, c1min, c1max, c2min,
// c2max (words), volume, colorcount (64-bit)} to the cells of the histogram (cquantize +0x18: one row pointer per
// c0, rows of 64 bytes per c1, 16-bit counts per c2) that are in use, one bound at a time (a min bound only moves
// when the box is wider than one value). Then volume = (16 dc0)^2 + (12 dc1)^2 + (8 dc2)^2 (muldi3) and colorcount =
// the number of non-empty cells. The search loops are kept as the game runs them, since what they leave in the
// argument registers reaches the first muldi3.
#include "ps2x_decomp.h"
namespace fn_00210678 {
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
} // namespace fn_00210678

// ===== 0x210B88 MedianCut_210B88 (was 00210b88_MedianCut_210B88.cpp) =====
// 0x210B88 MedianCut(cinfo, boxes, count, desired): libjpeg jquant2 median_cut. While there are fewer boxes than
// wanted, picks the box with the most colours (while under half way) or the biggest volume, splits it at the
// middle of its longest scaled side (R x16, G x12, B x8) into the next free box, and updates both (update_box
// 0x210678). Boxes are 0x28 bytes: min / max for each colour (+0 .. +0x14), volume (+0x18) and colour count
// (+0x20) as 64-bit values. Returns the box count.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_00210b88 {
PS2X_DECOMP(0x210B88, MedianCut, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), boxes = arg(ctx, 1);
    int32_t count = static_cast<int32_t>(arg(ctx, 2));
    const int32_t desired = static_cast<int32_t>(arg(ctx, 3));
    const Frame frame(ctx, 0x60);
    const int saves[5][2] = {{17, 0x40}, {19, 0x20}, {18, 0x30}, {20, 0x10}, {16, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    while (count < desired)
    {
        uint32_t biggest = 0;
        int64_t most = 0;
        uint32_t box = boxes;
        if (desired >= count * 2)
        {
            // find_biggest_color_pop: the most colours among boxes with some volume
            for (int32_t n = count; n > 0; --n, box += 0x28u)
            {
                const int64_t colours = static_cast<int64_t>(g.ld64(box + 0x20u));
                // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) blez tests only the low 32 bits of the 64-bit volume
                if (most < colours && br64(g.ld64(box + 0x18u)) > 0)
                {
                    most = colours;
                    biggest = box;
                }
            }
        }
        else
        {
            // find_biggest_volume
            for (int32_t n = count; n > 0; --n, box += 0x28u)
            {
                const int64_t volume = static_cast<int64_t>(g.ld64(box + 0x18u));
                if (most < volume)
                {
                    most = volume;
                    biggest = box;
                }
            }
        }
        if (biggest == 0)
            break;

        const int64_t product = static_cast<int64_t>(count) * 0x28;
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        const uint32_t split = boxes + static_cast<uint32_t>(product);
        for (uint32_t off : {4u, 0xCu, 0x14u, 0u, 8u, 0x10u})
            g.st32(split + off, g.ld32(biggest + off));
        const int32_t c0min = static_cast<int32_t>(g.ld32(biggest + 0u)), c0max = static_cast<int32_t>(g.ld32(biggest + 4u));
        const int32_t c1min = static_cast<int32_t>(g.ld32(biggest + 8u)), c1max = static_cast<int32_t>(g.ld32(biggest + 0xCu));
        const int32_t c2min = static_cast<int32_t>(g.ld32(biggest + 0x10u)), c2max = static_cast<int32_t>(g.ld32(biggest + 0x14u));
        const int32_t side0 = static_cast<int32_t>(static_cast<uint32_t>(c0max - c0min) << 4);
        const int32_t side1 = static_cast<int32_t>(static_cast<uint32_t>(c1max - c1min) * 12u);
        const int32_t side2 = static_cast<int32_t>(static_cast<uint32_t>(c2max - c2min) << 3);
        int32_t longest = side1, which = 1;
        if (side1 < side0)
        {
            longest = side0;
            which = 0;
        }
        if (longest < side2)
            which = 2;
        const uint32_t maxOff = which == 0 ? 4u : which == 1 ? 0xCu : 0x14u;
        const int32_t lo = which == 0 ? c0min : which == 1 ? c1min : c2min;
        const int32_t hi = which == 0 ? c0max : which == 1 ? c1max : c2max;
        const int32_t middle = static_cast<int32_t>(static_cast<uint32_t>(hi) + static_cast<uint32_t>(lo)) / 2;
        g.st32(biggest + maxOff, static_cast<uint32_t>(middle));
        g.st32(split + maxOff - 4u, static_cast<uint32_t>(middle + 1));

        ++count;
        call(rdram, ctx, runtime, 0x210678u, {cinfo, biggest}); // update_box
        call(rdram, ctx, runtime, 0x210678u, {cinfo, split});
    }
    ret(ctx, static_cast<uint32_t>(count));
}
} // namespace fn_00210b88

// ===== 0x210DB0 ComputeColor_210DB0 (was 00210db0_ComputeColor_210DB0.cpp) =====
// 0x210DB0 ComputeColor(cinfo, box, icolor): libjpeg jquant2 compute_color. Sums the histogram cells of a box
// (quantizer +0x1CC: +0x18 rows by c0, 32 x 32 u16 cells by c1 / c2) weighted by each cell's centre, with 64-bit
// totals (the 64-bit multiply 0x1F9390), and writes the rounded average of each colour into the colormap
// (cinfo +0x88: three rows) at icolor (the 64-bit divide 0x328AE0). Returns the last value written.
#include "ps2x_decomp.h"
namespace fn_00210db0 {
PS2X_DECOMP(0x210DB0, ComputeColor, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), box = arg(ctx, 1), icolor = arg(ctx, 2);
    const Frame frame(ctx, 0xF0);
    const int saves[9][2] = {{16, 0xE0}, {17, 0xD0}, {18, 0xC0}, {19, 0xB0}, {20, 0xA0}, {21, 0x90}, {22, 0x80}, {23, 0x70}, {30, 0x60}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));

    const int32_t c0min = static_cast<int32_t>(g.ld32(box)), c0max = static_cast<int32_t>(g.ld32(box + 4u));
    const int32_t c1min = static_cast<int32_t>(g.ld32(box + 8u)), c1max = static_cast<int32_t>(g.ld32(box + 0xCu));
    const int32_t c2min = static_cast<int32_t>(g.ld32(box + 0x10u)), c2max = static_cast<int32_t>(g.ld32(box + 0x14u));
    const uint32_t histogram = g.ld32(g.ld32(cinfo + 0x1CCu) + 0x18u);
    // the 64-bit multiply helper
    const auto mul64 = [&](uint32_t a, uint32_t b) {
        call(rdram, ctx, runtime, 0x1F9390u, {a, b});
        return reg64(ctx, 2);
    };

    uint64_t total = 0, c0total = 0, c1total = 0, c2total = 0;
    for (int32_t c0 = c0min; c0 <= c0max; ++c0)
        for (int32_t c1 = c1min; c1 <= c1max; ++c1)
        {
            uint32_t cell = g.ld32(histogram + static_cast<uint32_t>(c0) * 4u) + static_cast<uint32_t>(c1) * 64u +
                            static_cast<uint32_t>(c2min) * 2u;
            for (int32_t c2 = c2min; c2 <= c2max; ++c2, cell += 2u)
            {
                const uint32_t count = g.ld16(cell);
                if (count == 0)
                    continue;
                total += count;
                c0total += mul64(static_cast<uint32_t>(c0) * 8u + 4u, count);
                c1total += mul64(static_cast<uint32_t>(c1) * 4u + 2u, count);
                c2total += mul64(static_cast<uint32_t>(c2) * 8u + 4u, count);
            }
        }

    const uint64_t half = static_cast<uint64_t>(static_cast<int64_t>(total) >> 1);
    const uint64_t sums[3] = {c0total, c1total, c2total};
    uint32_t value = 0;
    for (uint32_t k = 0; k < 3; ++k)
    {
        const uint32_t at = g.ld32(g.ld32(cinfo + 0x88u) + k * 4u) + icolor;
        setReg64(ctx, 4, sums[k] + half);
        setReg64(ctx, 5, total);
        value = call(rdram, ctx, runtime, 0x328AE0u, {}) & 0xFFu; // (sum + total / 2) / total
        g.st8(at, static_cast<uint8_t>(value));
    }
    ret(ctx, value);
}
} // namespace fn_00210db0

// ===== 0x211010 FindNearbyColors_211010 (was 00211010_FindNearbyColors_211010.cpp) =====
// 0x211010 FindNearbyColors(cinfo, minc0, minc1, minc2, colorlist): libjpeg jquant2 find_nearby_colors. For the
// update box starting at (minc0, minc1, minc2) (sides 0x18 / 0x1C / 0x18), works out each colormap entry's (cinfo
// +0x88, +0x84 colours) least and greatest scaled squared distance (scales 2 / 3 / 1, squares through muldi3
// 0x1F9390, 64-bit sums); lists in colorlist the entries whose least distance is at most the smallest greatest
// distance. Returns how many it listed.
#include "ps2x_decomp.h"
namespace fn_00211010 {
PS2X_DECOMP(0x211010, FindNearbyColors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), colorlist = arg(ctx, 4);
    const int64_t min0 = static_cast<int64_t>(reg64(ctx, 5)), min1 = static_cast<int64_t>(reg64(ctx, 6)),
                  min2 = static_cast<int64_t>(reg64(ctx, 7));
    const Frame frame(ctx, 0x8D0);
    std::memcpy(mem(rdram, frame.at(0x8C0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x8B0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x8A0)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x890)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x880)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x870)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x860)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x850)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x840)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x830), reg64(ctx, 31));
    const uint32_t mindist = frame.at(0);
    const auto lo32 = [](int64_t v) { return static_cast<uint32_t>(v); };
    const auto s32 = [](uint32_t v) { return static_cast<int64_t>(static_cast<int32_t>(v)); };

    // the box's far corner and centre, 32-bit sums as the game makes them
    const int64_t max0 = s32(lo32(min0) + 0x18u), max1 = s32(lo32(min1) + 0x1Cu), max2 = s32(lo32(min2) + 0x18u);
    const int64_t centre0 = s32(lo32(min0) + lo32(max0)) >> 1, centre1 = s32(lo32(min1) + lo32(max1)) >> 1,
                  centre2 = s32(lo32(min2) + lo32(max2)) >> 1;
    const int32_t numColors = static_cast<int32_t>(g.ld32(cinfo + 0x84u));
    g.st32(frame.at(0x800), colorlist);
    g.st32(frame.at(0x804), static_cast<uint32_t>(numColors));
    g.st32(frame.at(0x808), lo32(max0));
    g.st32(frame.at(0x80C), lo32(centre0));
    g.st32(frame.at(0x810), lo32(centre1));
    g.st32(frame.at(0x814), lo32(centre2));
    int64_t minmaxdist = 0x7FFFFFFF;
    g.st64(frame.at(0x818), static_cast<uint64_t>(minmaxdist));
    // tdist * tdist through muldi3, tdist = (x - edge) * scale in 32 bits
    const auto square = [&](int64_t x, int64_t edge, uint32_t scale) {
        const uint32_t t = (lo32(x) - lo32(edge)) * scale;
        setReg(ctx, 4, t);
        setReg(ctx, 5, t);
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return static_cast<int64_t>(reg64(ctx, 2));
    };

    if (numColors > 0)
    {
        const uint32_t colormap = g.ld32(cinfo + 0x88u);
        g.st32(frame.at(0x820), colormap);
        for (int32_t i = 0; i < numColors; ++i)
        {
            int64_t minDist = 0, maxDist = 0;
            const struct { int64_t lo, hi, centre; uint32_t scale; } axis[3] = {
                {min0, max0, centre0, 2u}, {min1, max1, centre1, 3u}, {min2, max2, centre2, 1u}};
            for (uint32_t c = 0; c < 3; ++c)
            {
                const int64_t x = g.ld8(g.ld32(g.ld32(frame.at(0x820)) + c * 4u) + static_cast<uint32_t>(i));
                const auto &a = axis[c];
                if (x < a.lo)
                {
                    minDist += square(x, a.lo, a.scale);
                    maxDist += square(x, a.hi, a.scale);
                }
                else if (a.hi < x)
                {
                    minDist += square(x, a.hi, a.scale);
                    maxDist += square(x, a.lo, a.scale);
                }
                else
                    maxDist += square(x, a.centre < x ? a.lo : a.hi, a.scale);
            }
            g.st64(mindist + static_cast<uint32_t>(i) * 8u, static_cast<uint64_t>(minDist));
            if (maxDist < minmaxdist)
                minmaxdist = maxDist;
            g.st64(frame.at(0x818), static_cast<uint64_t>(minmaxdist));
        }
    }

    uint32_t count = 0;
    for (int32_t i = 0; i < numColors; ++i)
    {
        if (!(minmaxdist < static_cast<int64_t>(g.ld64(mindist + static_cast<uint32_t>(i) * 8u))))
            g.st8(colorlist + count++, static_cast<uint8_t>(i));
    }
    ret(ctx, count);
}
} // namespace fn_00211010

// ===== 0x211300 FillInverseCmap_211300 (was 00211300_FillInverseCmap_211300.cpp) =====
// 0x211300 FillInverseCmap(cinfo, c0, c1, c2): libjpeg jquant2 fill_inverse_cmap, with find_best_colors inline. For
// the 4x8x4 update box around histogram cell (c0, c1, c2): the colours near it (find_nearby_colors 0x211010), then
// for each of them the box's distances stepped incrementally (64-bit; first squares through muldi3 0x1F9390), keeping
// the nearest colour per cell; the histogram (cquantize +0x18; 64-byte rows of 16-bit cells) gets colour + 1.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_00211300 {
PS2X_DECOMP(0x211300, FillInverseCmap, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const int32_t box0 = static_cast<int32_t>(arg(ctx, 1)) >> 2, box1 = static_cast<int32_t>(arg(ctx, 2)) >> 3,
                  box2 = static_cast<int32_t>(arg(ctx, 3)) >> 2;
    const Frame frame(ctx, 0x640);
    std::memcpy(mem(rdram, frame.at(0x630)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x620)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x610)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x600)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x5F0)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x5E0)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x5D0)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x5C0)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x5B0)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x5A0), reg64(ctx, 31));
    const uint32_t colorlist = frame.at(0), bestcolor = frame.at(0x100), bestdist = frame.at(0x180);

    const uint32_t minc0 = (static_cast<uint32_t>(box0) << 5) + 4u;
    const uint32_t minc1 = (static_cast<uint32_t>(box1) << 5) + 2u;
    const uint32_t minc2 = (static_cast<uint32_t>(box2) << 5) + 4u;
    const uint32_t histogram = g.ld32(g.ld32(cinfo + 0x1CCu) + 0x18u);
    g.st32(frame.at(0x580), histogram);
    g.st32(frame.at(0x584), minc0);
    g.st32(frame.at(0x588), minc1);
    g.st32(frame.at(0x58C), minc2);
    setReg64(ctx, 4, cinfo64);
    setReg(ctx, 5, minc0);
    setReg(ctx, 6, minc1);
    setReg(ctx, 7, minc2);
    setReg(ctx, 8, colorlist);
    call(rdram, ctx, runtime, 0x211010u, {}); // find_nearby_colors
    const int64_t numColors = static_cast<int64_t>(reg64(ctx, 2));
    g.st32(frame.at(0x590), colorlist);

    // find_best_colors
    for (uint32_t k = 0; k < 128; ++k)
        g.st64(bestdist + k * 8u, 0x7FFFFFFFu);
    const uint32_t c0 = static_cast<uint32_t>(box0) << 2, c1 = static_cast<uint32_t>(box1) << 3,
                   c2 = static_cast<uint32_t>(box2) << 2;
    g.st32(frame.at(0x594), c0);
    g.st32(frame.at(0x598), c1);
    g.st32(frame.at(0x59C), c2);
    const auto square = [&](uint32_t t) {
        setReg(ctx, 4, t);
        setReg(ctx, 5, t);
        call(rdram, ctx, runtime, 0x1F9390u, {}); // muldi3
        return static_cast<int64_t>(reg64(ctx, 2));
    };
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) blez on the colour count looks at its low 32 bits (the loop's slt then compares all 64)
    if (br64(numColors) > 0)
    {
        for (int64_t i = 0; i < numColors; ++i)
        {
            const uint32_t icolor = g.ld8(g.ld32(frame.at(0x590)) + static_cast<uint32_t>(i));
            const auto cmap = [&](uint32_t c) { return g.ld8(g.ld32(g.ld32(cinfo + 0x88u) + c * 4u) + icolor); };
            const uint32_t d0 = (minc0 - cmap(0)) << 1;
            int64_t dist0 = square(d0);
            const uint32_t t1 = g.ld32(frame.at(0x588)) - cmap(1), d1 = (t1 << 1) + t1;
            dist0 += square(d1);
            const uint32_t d2 = g.ld32(frame.at(0x58C)) - cmap(2);
            dist0 += square(d2);
            const int64_t s0 = static_cast<int32_t>(d0), s1 = static_cast<int32_t>(d1), s2 = static_cast<int32_t>(d2);
            int64_t xx0 = s0 * 32 + 0x100;
            const int64_t inc1 = s1 * 24 + 0x90, inc2 = s2 * 16 + 0x40;
            uint32_t bptr = bestdist, cptr = bestcolor;
            for (int ix0 = 3; ix0 >= 0; --ix0)
            {
                int64_t dist1 = dist0, xx1 = inc1;
                for (int ix1 = 7; ix1 >= 0; --ix1)
                {
                    int64_t dist2 = dist1, xx2 = inc2;
                    for (int ix2 = 3; ix2 >= 0; --ix2)
                    {
                        if (dist2 < static_cast<int64_t>(g.ld64(bptr)))
                        {
                            g.st64(bptr, static_cast<uint64_t>(dist2));
                            g.st8(cptr, static_cast<uint8_t>(icolor));
                        }
                        dist2 += xx2;
                        xx2 += 0x80;
                        bptr += 8u;
                        ++cptr;
                    }
                    dist1 += xx1;
                    xx1 += 0x120;
                }
                dist0 += xx0;
                xx0 += 0x200;
            }
        }
    }

    // the box's cells get their colour + 1
    uint32_t cptr = bestcolor;
    for (uint32_t ic0 = 0; ic0 < 4; ++ic0)
    {
        const uint32_t plane = histogram + (g.ld32(frame.at(0x594)) + ic0) * 4u;
        for (uint32_t ic1 = 0; ic1 < 8; ++ic1)
        {
            uint32_t cell = g.ld32(plane) + (g.ld32(frame.at(0x598)) + ic1) * 64u + (c2 << 1);
            for (uint32_t ic2 = 0; ic2 < 4; ++ic2, ++cptr, cell += 2u)
                g.st16(cell, static_cast<uint16_t>(g.ld8(cptr) + 1u));
        }
    }
    ret(ctx, 0u); // v0: the outer loop's last compare
}
} // namespace fn_00211300

// ===== 0x2115F0 Pass2FsDither_2115F0 (was 002115f0_Pass2FsDither_2115F0.cpp) =====
// 0x2115F0 Pass2FsDither(cinfo, inputBuf, outputBuf, numRows): libjpeg jquant2 pass2_fs_dither. Maps each RGB
// pixel to a colormap index with Floyd-Steinberg dithering, serpentine (odd rows right to left): the error carried
// from the row above and the pixel before is rounded, limited by error_limiter and added to the pixel, which is
// then clamped by sample_range_limit; the histogram cell (c0 >> 3, c1 >> 2, c2 >> 3) gives index + 1, filled by
// fill_inverse_cmap 0x211300 when 0. The new error is spread 3/5/7 sixteenths into the fserrors row.
#include "ps2x_decomp.h"
namespace fn_002115f0 {
PS2X_DECOMP(0x2115F0, Pass2FsDither, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const uint32_t inputBuf = arg(ctx, 1), outputBuf = arg(ctx, 2);
    const int32_t numRows = static_cast<int32_t>(arg(ctx, 3));
    const Frame frame(ctx, 0x170);
    const int saves[9][2] = {{16, 0x160}, {17, 0x150}, {18, 0x140}, {19, 0x130}, {20, 0x120},
                             {21, 0x110}, {22, 0x100}, {23, 0xF0}, {30, 0xE0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0xD0), reg64(ctx, 31));

    const uint32_t cquantize = g.ld32(cinfo + 0x1CCu);
    const uint32_t width = g.ld32(cinfo + 0x70u);
    const uint32_t histogram = g.ld32(cquantize + 0x18u);
    const uint32_t colormaps = g.ld32(cinfo + 0x88u);
    const uint32_t rangeLimit = g.ld32(cinfo + 0x144u);
    const uint32_t errorLimit = g.ld32(cquantize + 0x28u);
    const uint32_t colormap0 = g.ld32(colormaps), colormap1 = g.ld32(colormaps + 4u), colormap2 = g.ld32(colormaps + 8u);

    if (numRows <= 0)
        return ret(ctx, colormap1); // v0 still holds colormap[1]

    // mult: the error row's length in bytes, (width + 1) * 3 shorts
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(width + 1u)) * 6;
    ctx->lo = sext(static_cast<uint32_t>(product));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    const uint32_t oddErrorOffset = static_cast<uint32_t>(product);

    for (int32_t row = 0; row < numRows; ++row)
    {
        uint32_t inptr = g.ld32(inputBuf + static_cast<uint32_t>(row) * 4u);
        uint32_t outptr = g.ld32(outputBuf + static_cast<uint32_t>(row) * 4u);
        int32_t dir, dir3;
        uint32_t errorptr;
        if (g.ld32(cquantize + 0x24u) != 0) // on_odd_row: right to left
        {
            inptr += (width - 1u) * 3u;
            outptr += width - 1u;
            dir = -1;
            dir3 = -3;
            errorptr = g.ld32(cquantize + 0x20u) + oddErrorOffset;
            g.st32(cquantize + 0x24u, 0u);
        }
        else
        {
            dir = 1;
            dir3 = 3;
            errorptr = g.ld32(cquantize + 0x20u);
            g.st32(cquantize + 0x24u, 1u);
        }

        int32_t cur0 = 0, cur1 = 0, cur2 = 0;
        int32_t belowerr0 = 0, belowerr1 = 0, belowerr2 = 0;
        int32_t bpreverr0 = 0, bpreverr1 = 0, bpreverr2 = 0;
        for (uint32_t col = width; col != 0; --col)
        {
            const uint32_t next = errorptr + static_cast<uint32_t>(dir3) * 2u;
            cur0 = (cur0 + static_cast<int16_t>(g.ld16(next)) + 8) >> 4;
            cur1 = (cur1 + static_cast<int16_t>(g.ld16(next + 2u)) + 8) >> 4;
            cur2 = (cur2 + static_cast<int16_t>(g.ld16(next + 4u)) + 8) >> 4;
            cur0 = static_cast<int32_t>(g.ld32(errorLimit + static_cast<uint32_t>(cur0) * 4u)) + g.ld8(inptr);
            cur1 = static_cast<int32_t>(g.ld32(errorLimit + static_cast<uint32_t>(cur1) * 4u)) + g.ld8(inptr + 1u);
            cur2 = static_cast<int32_t>(g.ld32(errorLimit + static_cast<uint32_t>(cur2) * 4u)) + g.ld8(inptr + 2u);
            cur0 = g.ld8(rangeLimit + static_cast<uint32_t>(cur0));
            cur1 = g.ld8(rangeLimit + static_cast<uint32_t>(cur1));
            cur2 = g.ld8(rangeLimit + static_cast<uint32_t>(cur2));

            const uint32_t c0 = static_cast<uint32_t>(cur0 >> 3), c1 = static_cast<uint32_t>(cur1 >> 2),
                           c2 = static_cast<uint32_t>(cur2 >> 3);
            const uint32_t cachep = g.ld32(histogram + c0 * 4u) + (c1 << 6) + (c2 << 1);
            if (g.ld16(cachep) == 0)
            {
                setReg64(ctx, 4, cinfo64);
                setReg(ctx, 5, c0);
                setReg(ctx, 6, c1);
                setReg(ctx, 7, c2);
                setReg(ctx, 8, cquantize);
                setReg(ctx, 9, errorLimit);
                setReg(ctx, 10, rangeLimit);
                setReg64(ctx, 11, cinfo64);
                call(rdram, ctx, runtime, 0x211300u, {}); // fill_inverse_cmap(cinfo, c0, c1, c2)
            }
            const uint32_t pixcode = static_cast<uint32_t>(g.ld16(cachep)) - 1u;
            g.st8(outptr, static_cast<uint8_t>(pixcode));
            cur0 -= g.ld8(colormap0 + pixcode);
            cur1 -= g.ld8(colormap1 + pixcode);
            cur2 -= g.ld8(colormap2 + pixcode);

            // error spread: 3/16 below-left (into errorptr), 5/16 below, 7/16 to the next pixel
            int32_t bnexterr = cur0, delta = cur0 * 2;
            cur0 += delta;
            g.st16(errorptr, static_cast<uint16_t>(bpreverr0 + cur0));
            cur0 += delta;
            bpreverr0 = belowerr0 + cur0;
            belowerr0 = bnexterr;
            cur0 += delta;

            bnexterr = cur1;
            delta = cur1 * 2;
            cur1 += delta;
            g.st16(errorptr + 2u, static_cast<uint16_t>(bpreverr1 + cur1));
            cur1 += delta;
            bpreverr1 = belowerr1 + cur1;
            belowerr1 = bnexterr;
            cur1 += delta;

            bnexterr = cur2;
            delta = cur2 * 2;
            cur2 += delta;
            g.st16(errorptr + 4u, static_cast<uint16_t>(bpreverr2 + cur2));
            cur2 += delta;
            bpreverr2 = belowerr2 + cur2;
            belowerr2 = bnexterr;
            cur2 += delta;

            inptr += static_cast<uint32_t>(dir3);
            outptr += static_cast<uint32_t>(dir);
            errorptr = next;
        }
        g.st16(errorptr + 4u, static_cast<uint16_t>(bpreverr2));
        g.st16(errorptr, static_cast<uint16_t>(bpreverr0));
        g.st16(errorptr + 2u, static_cast<uint16_t>(bpreverr1));
    }
    ret(ctx, 0u); // the last row test leaves 0 in v0
}
} // namespace fn_002115f0

// ===== 0x211960 StartPass2Quant_211960 (was 00211960_StartPass2Quant_211960.cpp) =====
// 0x211960 StartPass2Quant(cinfo, isPreScan): libjpeg jquant2 start_pass_2_quant. Any dithering becomes
// Floyd-Steinberg (+0x58 = 2). The pre-scan pass uses prescan_quantize / finish_pass1 (0x211E78 / 0x212048) and
// wants the histogram zeroed; the output pass uses pass2_fs_dither or pass2_no_dither (0x2115F0 / 0x211F20) and
// finish_pass2 (0x212168), checks the colour count (+0x84, errors 0x38 / 0x39), and for dithering clears the
// error rows (allocated once with alloc_large, (width + 2) * 6 bytes) and builds the error limit table once
// (init_error_limit inline, alloc_small 0x7FC bytes). A histogram to zero (32 rows of 0x1000 bytes) is cleared.
#include "ps2x_decomp.h"
namespace fn_00211960 {
PS2X_DECOMP(0x211960, StartPass2Quant, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), isPreScan = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const int saves[4][2] = {{16, 0x40}, {17, 0x30}, {19, 0x10}, {18, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    const uint32_t histogram = g.ld32(quant + 0x18u);
    const auto error1 = [&](uint32_t code, uint32_t parm) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        g.st32(g.ld32(cinfo) + 0x18u, parm);
        setReg(ctx, 3, code);
        setReg(ctx, 5, g.ld32(cinfo));
        setReg(ctx, 6, parm);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo}); // error_exit
    };

    if (g.ld32(cinfo + 0x58u) != 0)
        g.st32(cinfo + 0x58u, 2u); // JDITHER_FS
    if (isPreScan != 0)
    {
        g.st32(quant + 4u, 0x211E78u); // prescan_quantize
        g.st32(quant + 8u, 0x212048u); // finish_pass1
        g.st32(quant + 0x1Cu, 1u);     // needs_zeroed
    }
    else
    {
        g.st32(quant + 4u, g.ld32(cinfo + 0x58u) == 2u ? 0x2115F0u : 0x211F20u); // pass2_fs_dither / pass2_no_dither
        g.st32(quant + 8u, 0x212168u); // finish_pass2
        const int32_t colours = static_cast<int32_t>(g.ld32(cinfo + 0x84u));
        if (colours < 1)
            error1(0x38u, 1u); // JERR_QUANT_FEW_COLORS
        if (colours > 0x100)
            error1(0x39u, 0x100u); // JERR_QUANT_MANY_COLORS
        if (g.ld32(cinfo + 0x58u) == 2u)
        {
            const int64_t product = static_cast<int64_t>(static_cast<int32_t>(g.ld32(cinfo + 0x70u) + 2u)) * 6;
            ctx->lo = sext(static_cast<uint32_t>(product));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
            const uint32_t size = static_cast<uint32_t>(product);
            if (g.ld32(quant + 0x20u) == 0)
                g.st32(quant + 0x20u, call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u) + 4u), {cinfo, 1u, size})); // alloc_large
            call(rdram, ctx, runtime, 0x212270u, {g.ld32(quant + 0x20u), size}); // ClearBytes_212270
            if (g.ld32(quant + 0x28u) == 0)
            {
                // init_error_limit
                const uint32_t q = g.ld32(cinfo + 0x1CCu);
                const uint32_t table = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {cinfo, 1u, 0x7FCu}) + 0x3FCu; // alloc_small
                g.st32(q + 0x28u, table);
                int32_t out = 0, in = 0;
                for (; in < 16; ++in, ++out)
                {
                    g.st32(table + static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(out));
                    g.st32(table - static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(-out));
                }
                for (; in < 48; ++in, out += (in & 1) ? 0 : 1)
                {
                    g.st32(table + static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(out));
                    g.st32(table - static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(-out));
                }
                for (; in <= 0xFF; ++in)
                {
                    g.st32(table + static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(out));
                    g.st32(table - static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(-out));
                }
            }
            g.st32(quant + 0x24u, 0u); // on_odd_row
        }
    }
    uint32_t v0 = g.ld32(quant + 0x1Cu);
    if (v0 != 0)
    {
        for (uint32_t i = 0; i < 32; ++i)
            v0 = call(rdram, ctx, runtime, 0x212270u, {g.ld32(histogram + i * 4u), 0x1000u}); // ClearBytes_212270
        g.st32(quant + 0x1Cu, 0u);
    }
    ret(ctx, v0);
}
} // namespace fn_00211960

// ===== 0x211BD0 Init2PassQuantizer_211BD0 (was 00211bd0_Init2PassQuantizer_211BD0.cpp) =====
// 0x211BD0 Init2PassQuantizer(cinfo): libjpeg jquant2 jinit_2pass_quantizer. The 0x2C-byte quantizer comes from
// alloc_small (cinfo +4: +0) into cinfo +0x1CC with start_pass_2_quant / new_color_map_2_quant (0x211960 /
// 0x212170). Needs 3 output components (error 0x2F). The histogram is 32 rows of 0x1000 bytes from alloc_large
// (+4), marked to be zeroed. With two-pass quantizing (+0x6C) the colormap for the wanted colour count (+0x60,
// 8..256, errors 0x38 / 0x39) comes from alloc_sarray (+8). Any dithering becomes Floyd-Steinberg, which gets its
// error rows ((width + 2) * 6 bytes) and the error limit table (init_error_limit inline, alloc_small 0x7FC).
#include "ps2x_decomp.h"
namespace fn_00211bd0 {
PS2X_DECOMP(0x211BD0, Init2PassQuantizer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const int saves[3][2] = {{16, 0x30}, {18, 0x10}, {17, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto method = [&](uint32_t slot) { return g.ld32(g.ld32(cinfo + 4u) + slot); };
    const auto error = [&](uint32_t code, bool withParm, uint32_t parm) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        if (withParm)
        {
            g.st32(g.ld32(cinfo) + 0x18u, parm);
            setReg(ctx, 6, parm);
        }
        setReg(ctx, 3, code);
        setReg(ctx, 5, g.ld32(cinfo));
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo}); // error_exit
    };

    const uint32_t quant = call(rdram, ctx, runtime, method(0), {cinfo, 1u, 0x2Cu}); // alloc_small
    g.st32(cinfo + 0x1CCu, quant);
    g.st32(quant, 0x211960u);        // start_pass_2_quant
    g.st32(quant + 0xCu, 0x212170u); // new_color_map_2_quant
    g.st32(quant + 0x20u, 0u);       // fserrors
    g.st32(quant + 0x28u, 0u);       // error_limiter
    if (g.ld32(cinfo + 0x78u) != 3u)
        error(0x2Fu, false, 0u); // JERR_NOTIMPL

    g.st32(quant + 0x18u, call(rdram, ctx, runtime, method(0), {cinfo, 1u, 0x80u})); // the histogram's rows
    for (uint32_t i = 0; i < 32; ++i)
    {
        const uint32_t row = call(rdram, ctx, runtime, method(4), {cinfo, 1u, 0x1000u}); // alloc_large
        g.st32(g.ld32(quant + 0x18u) + i * 4u, row);
    }
    g.st32(quant + 0x1Cu, 1u); // needs_zeroed

    if (g.ld32(cinfo + 0x6Cu) != 0) // enable_2pass_quant
    {
        const int32_t desired = static_cast<int32_t>(g.ld32(cinfo + 0x60u));
        if (desired < 8)
            error(0x38u, true, 8u); // JERR_QUANT_FEW_COLORS
        if (desired > 0x100)
            error(0x39u, true, 0x100u); // JERR_QUANT_MANY_COLORS
        g.st32(quant + 0x10u, call(rdram, ctx, runtime, method(8), {cinfo, 1u, static_cast<uint32_t>(desired), 3u})); // alloc_sarray
        g.st32(quant + 0x14u, static_cast<uint32_t>(desired));
    }
    else
        g.st32(quant + 0x10u, 0u);

    if (g.ld32(cinfo + 0x58u) != 0)
        g.st32(cinfo + 0x58u, 2u); // JDITHER_FS
    if (g.ld32(cinfo + 0x58u) != 2u)
    {
        ret(ctx, 2u);
        return;
    }
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(g.ld32(cinfo + 0x70u) + 2u)) * 6;
    ctx->lo = sext(static_cast<uint32_t>(product));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    g.st32(quant + 0x20u, call(rdram, ctx, runtime, method(4), {cinfo, 1u, static_cast<uint32_t>(product)})); // fserrors

    // init_error_limit
    const uint32_t q = g.ld32(cinfo + 0x1CCu);
    const uint32_t table = call(rdram, ctx, runtime, method(0), {cinfo, 1u, 0x7FCu}) + 0x3FCu;
    g.st32(q + 0x28u, table);
    int32_t out = 0, in = 0;
    for (; in < 16; ++in, ++out)
    {
        g.st32(table + static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(out));
        g.st32(table - static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(-out));
    }
    for (; in < 48; ++in, out += (in & 1) ? 0 : 1)
    {
        g.st32(table + static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(out));
        g.st32(table - static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(-out));
    }
    for (; in <= 0xFF; ++in)
    {
        g.st32(table + static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(out));
        g.st32(table - static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(-out));
    }
    ret(ctx, 0u);
}
} // namespace fn_00211bd0

// ===== 0x211E78 JpegPrescanQuantize (was 00211e78_JpegPrescanQuantize.cpp) =====
// 0x211E78 JpegPrescanQuantize(cinfo, input_buf, output_buf, num_rows): libjpeg's prescan_quantize (jquant2):
// counts every RGB pixel of each row (output_width = cinfo+0x70 pixels) in the 5-6-5 bit histogram of
// cinfo->cquantize (+0x1CC, histogram at +0x18: 32 row pointers of 64 x 32 u16 counts), saturating at 0xFFFF.
// v0 is left as the game's loop leaves it (num_rows * 4, or the cquantize pointer when there are no rows).
#include "ps2x_decomp.h"
namespace fn_00211e78 {
PS2X_DECOMP(0x211E78, JpegPrescanQuantize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), inputBuf = arg(ctx, 1);
    const int32_t numRows = static_cast<int32_t>(arg(ctx, 3));
    const uint32_t cquantize = g.ld32(cinfo + 0x1CCu);
    const uint32_t width = g.ld32(cinfo + 0x70u);
    const uint32_t histogram = g.ld32(cquantize + 0x18u);
    if (numRows <= 0)
    {
        ret(ctx, cquantize);
        return;
    }
    for (int32_t row = 0; row < numRows; ++row)
    {
        uint32_t ptr = g.ld32(inputBuf + static_cast<uint32_t>(row) * 4u);
        for (uint32_t col = width; col != 0; --col, ptr += 3u)
        {
            const uint32_t red = g.ld8(ptr) >> 3, green = g.ld8(ptr + 1u) >> 2, blue = g.ld8(ptr + 2u) >> 3;
            const uint32_t cell = g.ld32(histogram + red * 4u) + (green << 6) + (blue << 1);
            const uint16_t count = g.ld16(cell);
            g.st16(cell, static_cast<uint16_t>(count + 1u));
            if (static_cast<uint16_t>(count + 1u) == 0)
                g.st16(cell, count); // already full: stays at 0xFFFF
        }
    }
    ret(ctx, static_cast<uint32_t>(numRows) << 2);
}
} // namespace fn_00211e78

// ===== 0x211F20 MapPixelsNoDither_211F20 (was 00211f20_MapPixelsNoDither_211F20.cpp) =====
// 0x211F20 MapPixelsNoDither(cinfo, input, output, rows): libjpeg's jquant2 pass2_no_dither: each RGB pixel of the
// rows (output width +0x70) is looked up in the histogram cache (quantizer +0x1CC's +0x18: per 5-bit c0 a table of
// 64-byte rows by 6-bit c1, u16 entries by 5-bit c2); an empty entry is filled first (0x211300, fill_inverse_cmap
// (cinfo, c0, c1, c2)); the output byte is the entry's low byte - 1. Returns rows * 4 (the quantizer with no rows),
// as the game leaves it.
#include "ps2x_decomp.h"
namespace fn_00211f20 {
PS2X_DECOMP(0x211F20, MapPixelsNoDither, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), input = arg(ctx, 1), output = arg(ctx, 2);
    const int32_t rows = static_cast<int32_t>(arg(ctx, 3));
    const Frame frame(ctx, 0xB0);

    g.st32(frame.at(0), input);
    g.st32(frame.at(4), g.ld32(cinfo + 0x70u));
    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    const uint32_t histogram = g.ld32(quant + 0x18u);
    if (rows <= 0) // PS2Recomp's blez looks at the low 32 bits (the same here)
        return ret(ctx, quant);
    for (int32_t row = 0; row < rows; ++row)
    {
        uint32_t in = g.ld32(g.ld32(frame.at(0)) + static_cast<uint32_t>(row) * 4u);
        uint32_t out = g.ld32(output + static_cast<uint32_t>(row) * 4u);
        for (uint32_t col = g.ld32(frame.at(4)); col != 0; --col)
        {
            const uint32_t c0 = g.ld8(in) >> 3, c1 = g.ld8(in + 1u) >> 2, c2 = g.ld8(in + 2u) >> 3;
            in += 3;
            const uint32_t cache = g.ld32(histogram + c0 * 4u) + c1 * 64u + c2 * 2u;
            if (g.ld16(cache) == 0)
            {
                setReg(ctx, 8, c0);
                call(rdram, ctx, runtime, 0x211300u, {cinfo, c0, c1, c2}); // fill_inverse_cmap
            }
            g.st8(out++, static_cast<uint8_t>(g.ld8(cache) - 1u));
        }
    }
    ret(ctx, static_cast<uint32_t>(rows) * 4u); // the loop's last delay slot (sll) leaves rows * 4
}
} // namespace fn_00211f20

// ===== 0x212048 SelectColors_212048 (was 00212048_SelectColors_212048.cpp) =====
// 0x212048 SelectColors(cinfo): libjpeg's jquant2 select_colors (quantizer +0x1CC: {+0x10 colormap, +0x14 colours
// wanted, +0x1C needs zeroing}). The colormap goes in +0x88; a box list of one 0x28-byte box per colour wanted is
// allocated (memory manager +4's first callback(cinfo, 1, n * 0x28)); the first box covers the whole histogram
// (0..0x1F, 0..0x3F, 0..0x1F) and is shrunk (0x210678, update_box), the boxes split (0x210B88, median_cut(cinfo,
// boxes, 1, n)) and each one's colour computed (0x210DB0, compute_color(cinfo, box, i)). The count goes in +0x84
// and is traced (code 0x60, level 1); the histogram is marked for zeroing. Returns what the trace call answers.
#include "ps2x_decomp.h"
namespace fn_00212048 {
PS2X_DECOMP(0x212048, SelectColors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x70);

    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    const uint32_t mem = g.ld32(cinfo + 4u);
    g.st32(cinfo + 0x88u, g.ld32(quant + 0x10u));
    const uint32_t wanted = g.ld32(quant + 0x14u);
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(wanted)) * 0x28;
    ctx->lo = sext(static_cast<uint32_t>(product));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    const uint32_t fn = g.ld32(mem);
    setReg(ctx, 2, fn);
    setReg(ctx, 3, mem);
    const uint32_t boxes = call(rdram, ctx, runtime, fn, {cinfo, 1u, static_cast<uint32_t>(product)});
    g.st32(boxes + 0x0u, 0);
    g.st32(boxes + 0x8u, 0);
    g.st32(boxes + 0x10u, 0);
    g.st32(boxes + 0xCu, 0x3F);
    g.st32(boxes + 0x14u, 0x1F);
    g.st32(boxes + 0x4u, 0x1F);
    call(rdram, ctx, runtime, 0x210678u, {cinfo, boxes}); // update_box
    const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x210B88u, {cinfo, boxes, 1u, wanted}));
    for (int32_t i = 0; i < count; ++i) // PS2Recomp's blez looks at the low 32 bits (the same here: a 32-bit count)
        call(rdram, ctx, runtime, 0x210DB0u, {cinfo, boxes + static_cast<uint32_t>(i) * 0x28u, static_cast<uint32_t>(i)}); // compute_color
    g.st32(cinfo + 0x84u, static_cast<uint32_t>(count));
    g.st32(g.ld32(cinfo) + 0x14u, 0x60u);
    g.st32(g.ld32(cinfo) + 0x18u, static_cast<uint32_t>(count));
    const uint32_t emit = g.ld32(g.ld32(cinfo) + 4u);
    setReg(ctx, 3, g.ld32(cinfo));
    const uint32_t result = call(rdram, ctx, runtime, emit, {cinfo, 1u});
    g.st32(quant + 0x1Cu, 1);
    ret(ctx, result);
}
} // namespace fn_00212048

// ===== 0x212168 DoNothing_212168 (was 00212168_DoNothing_212168.cpp) =====
// 0x212168 DoNothing_212168(): returns straight away.
#include "ps2x_decomp.h"
namespace fn_00212168 {
PS2X_DECOMP(0x212168, DoNothing_212168, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
} // namespace fn_00212168

// ===== 0x212170 SetFlag1C_1CC (was 00212170_SetFlag1C_1CC.cpp) =====
// 0x212170 SetFlag1C_1CC(obj): the word at (word obj+0x1CC)+0x1C = 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_00212170 {
PS2X_DECOMP(0x212170, SetFlag1C_1CC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t state = ld32(rdram, arg(ctx, 0) + 0x1CCu);
    st32(rdram, state + 0x1Cu, 1);
    setReg(ctx, 3, state);
    ret(ctx, 1);
}
} // namespace fn_00212170

// ===== 0x212180 Call328AE0SumMinus1 (was 00212180_Call328AE0SumMinus1.cpp) =====
// 0x212180 Call328AE0SumMinus1(a, b): 0x328AE0(a + b - 1) (64-bit add, as the game's daddu).
#include "ps2x_decomp.h"
namespace fn_00212180 {
PS2X_DECOMP(0x212180, Call328AE0SumMinus1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 4, reg64(ctx, 4) + reg64(ctx, 5) - 1u);
    call(rdram, ctx, runtime, 0x328AE0u);
    retVoid(ctx);
}
} // namespace fn_00212180

// ===== 0x2121A0 RoundDownVia329360 (was 002121a0_RoundDownVia329360.cpp) =====
// 0x2121A0 RoundDownVia329360(a, b): x = a - 1 + b; returns x - 0x329360(x) (64-bit, as the game's daddu/dsubu).
#include "ps2x_decomp.h"
namespace fn_002121a0 {
PS2X_DECOMP(0x2121A0, RoundDownVia329360, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 4) - 1u + reg64(ctx, 5);
    setReg64(ctx, 4, x);
    call(rdram, ctx, runtime, 0x329360u);
    setReg64(ctx, 2, x - reg64(ctx, 2));
    retVoid(ctx);
}
} // namespace fn_002121a0

// ===== 0x2121D0 Call1D7F70ForPairs (was 002121d0_Call1D7F70ForPairs.cpp) =====
// 0x2121D0 Call1D7F70ForPairs(a, i, b, j, n, x): for k < n: 0x1D7F70(b[j + k], a[i + k], x) (word arrays; n and x in
// t0 / t1).
#include "ps2x_decomp.h"
namespace fn_002121d0 {
PS2X_DECOMP(0x2121D0, Call1D7F70ForPairs, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t pa = arg(ctx, 0) + (arg(ctx, 1) << 2);
    uint32_t pb = arg(ctx, 2) + (arg(ctx, 3) << 2);
    setReg(ctx, 7, arg(ctx, 3) << 2);
    const uint64_t x = reg64(ctx, 9);
    int64_t n = static_cast<int64_t>(reg64(ctx, 8));
    if (n <= 0)
        return retVoid(ctx);
    do
    {
        const uint32_t va = g.ld32(pa);
        setReg64(ctx, 6, x);
        const uint32_t vb = g.ld32(pb);
        pa += 4u;
        pb += 4u;
        n = static_cast<int64_t>(sext(static_cast<uint32_t>(n) - 1u));
        call(rdram, ctx, runtime, 0x1D7F70u, {vb, va});
    } while (n > 0);
    retVoid(ctx);
}
} // namespace fn_002121d0

// ===== 0x212248 Call1D7F70Swap (was 00212248_Call1D7F70Swap.cpp) =====
// 0x212248 Call1D7F70Swap(a, b, n): 0x1D7F70(b, a, n * 128).
#include "ps2x_decomp.h"
namespace fn_00212248 {
PS2X_DECOMP(0x212248, Call1D7F70Swap, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 6, arg(ctx, 2) << 7);
    setReg64(ctx, 5, a);
    call(rdram, ctx, runtime, 0x1D7F70u);
    retVoid(ctx);
}
} // namespace fn_00212248

// ===== 0x212270 ClearBytes_212270 (was 00212270_ClearBytes_212270.cpp) =====
// 0x212270 ClearBytes_212270(p, n): memset(p, 0, n).
#include "ps2x_decomp.h"
namespace fn_00212270 {
PS2X_DECOMP(0x212270, ClearBytes_212270, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 6, reg64(ctx, 5));
    setReg(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x3124F4u);
    retVoid(ctx);
}
} // namespace fn_00212270

// ===== 0x212290 JpegStreamSrc (was 00212290_JpegStreamSrc.cpp) =====
// 0x212290 JpegStreamSrc(cinfo, stream): libjpeg's jpeg_stdio_src for this game's streams: on first use allocates
// the source manager (0x28 bytes) and its 0x1000-byte buffer (+0x20) with cinfo->mem->alloc_small (cinfo+4, method
// +0; pool 0 = JPOOL_PERMANENT), then sets the stream (+0x1C), the methods (+8 init_source 0x212350, +0xC
// fill_input_buffer 0x212360, +0x10 skip_input_data 0x212420, +0x14 resync_to_restart 0x20A1D8 (jpeg_resync_to_restart),
// +0x18 term_source 0x212568) and an empty buffer (+0 next_input_byte, +4 bytes_in_buffer = 0).
#include "ps2x_decomp.h"
namespace fn_00212290 {
PS2X_DECOMP(0x212290, JpegStreamSrc, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), stream = arg(ctx, 1);
    if (g.ld32(cinfo + 0x18u) == 0)
    {
        const uint32_t src = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 0u, 0x28u});
        g.st32(cinfo + 0x18u, src);
        g.st32(src + 0x20u, call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 0u, 0x1000u}));
    }
    const uint32_t src = g.ld32(cinfo + 0x18u);
    g.st32(src + 0x1Cu, stream);
    g.st32(src + 0x8u, 0x212350u);
    g.st32(src + 0xCu, 0x212360u);
    g.st32(src + 0x10u, 0x212420u);
    g.st32(src + 0x14u, 0x20A1D8u);
    g.st32(src + 0x18u, 0x212568u);
    g.st32(src + 0x0u, 0);
    g.st32(src + 0x4u, 0);
    ret(ctx, 0x212350u);
}
} // namespace fn_00212290

// ===== 0x212350 SetFlag24_18 (was 00212350_SetFlag24_18.cpp) =====
// 0x212350 SetFlag24_18(obj): the word at (word obj+0x18)+0x24 = 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_00212350 {
PS2X_DECOMP(0x212350, SetFlag24_18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t state = ld32(rdram, arg(ctx, 0) + 0x18u);
    st32(rdram, state + 0x24u, 1);
    setReg(ctx, 3, state);
    ret(ctx, 1);
}
} // namespace fn_00212350

// ===== 0x212360 JpegFillInputBuffer (was 00212360_JpegFillInputBuffer.cpp) =====
// 0x212360 JpegFillInputBuffer(cinfo): libjpeg's fill_input_buffer for this game's stream source (cinfo->src at
// +0x18: +0 next_input_byte, +4 bytes_in_buffer, +0x1C stream, +0x20 buffer, +0x24 start_of_file): reads up to
// 0x1000 bytes with 0x24D518(stream, buffer, 0x1000). On 0 bytes: an empty file is an error (JERR_INPUT_EMPTY
// 0x2A, error_exit), otherwise a warning (JWRN_JPEG_EOF 0x78, emit_message(-1)) and a fake EOI marker (FF D9,
// 2 bytes) is put in. Then the buffer is current and start_of_file is cleared. Returns 1.
#include "ps2x_decomp.h"
namespace fn_00212360 {
PS2X_DECOMP(0x212360, JpegFillInputBuffer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t bytes = call(rdram, ctx, runtime, 0x24D518u, {g.ld32(src + 0x1Cu), g.ld32(src + 0x20u), 0x1000u});
    if (bytes == 0)
    {
        if (g.ld32(src + 0x24u) != 0) // start of file: nothing at all
        {
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x14u, 0x2Au); // msg_code = JERR_INPUT_EMPTY
            call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 0x0u), {cinfo, err, 0u}); // error_exit
        }
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x78u); // msg_code = JWRN_JPEG_EOF
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 0x4u), {cinfo, 0xFFFFFFFFu, err}); // emit_message(-1)
        g.st8(g.ld32(src + 0x20u), 0xFF); // insert a fake EOI marker
        g.st8(g.ld32(src + 0x20u) + 1u, 0xD9);
        bytes = 2;
    }
    const uint32_t buffer = g.ld32(src + 0x20u);
    g.st32(src + 0x4u, bytes);
    g.st32(src + 0x0u, buffer);
    g.st32(src + 0x24u, 0);
    ret(ctx, 1);
}
} // namespace fn_00212360

// ===== 0x212420 SkipInputData_212420 (was 00212420_SkipInputData_212420.cpp) =====
// 0x212420 SkipInputData(cinfo, count): libjpeg's stdio source skip_input_data. The source manager (+0x18: {+0 next
// byte, +4 bytes left, +0x1C file, +0x20 buffer, +0x24 start of file}) drops count bytes, refilling its 0x1000-byte
// buffer (fill_input_buffer, inlined: 0x24D518(file, buffer, 0x1000)) while count is more than what is left. A read
// of nothing is error 0x2A (input empty) at the start of the file, then always warning 0x78 (premature end: emit
// message -1) and a fake EOI marker (FF D9, 2 bytes). Returns the new next byte; with count <= 0 nothing changes and
// v0 is left as it was.
#include "ps2x_decomp.h"
namespace fn_00212420 {
PS2X_DECOMP(0x212420, SkipInputData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    int64_t count = static_cast<int64_t>(reg64(ctx, 5));
    const Frame frame(ctx, 0x90);
    const int saves[8][2] = {{17, 0x70}, {19, 0x50}, {16, 0x80}, {20, 0x40}, {21, 0x30}, {22, 0x20}, {23, 0x10}, {18, 0x60}};
    for (int k = 0; k < 8; ++k)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(saves[k][1]))), &ctx->r[saves[k][0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t src = g.ld32(cinfo + 0x18u);
    if (count <= 0) // a 64-bit test of the argument as passed
    {
        retVoid(ctx);
        return;
    }
    while (static_cast<int64_t>(static_cast<uint64_t>(g.ld32(src + 4u))) < count)
    {
        const uint32_t s = g.ld32(cinfo + 0x18u);
        count -= static_cast<int64_t>(static_cast<uint64_t>(g.ld32(src + 4u)));
        uint32_t got = call(rdram, ctx, runtime, 0x24D518u, {g.ld32(s + 0x1Cu), g.ld32(s + 0x20u), 0x1000u}); // fread
        if (got == 0)
        {
            if (g.ld32(s + 0x24u) != 0)
            {
                g.st32(g.ld32(cinfo) + 0x14u, 0x2Au); // JERR_INPUT_EMPTY
                const uint32_t err = g.ld32(cinfo);
                setReg(ctx, 3, err);
                call(rdram, ctx, runtime, g.ld32(err), {cinfo});
            }
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x14u, 0x78u); // JWRN_JPEG_EOF
            const uint32_t fn = g.ld32(g.ld32(cinfo) + 4u);
            setReg(ctx, 3, fn);
            call(rdram, ctx, runtime, fn, {cinfo, 0xFFFFFFFFu}); // emit_message(cinfo, -1)
            g.st8(g.ld32(s + 0x20u), 0xFFu);
            g.st8(g.ld32(s + 0x20u) + 1u, 0xD9u);
            got = 2;
        }
        g.st32(s + 4u, got);
        g.st32(s, g.ld32(s + 0x20u));
        g.st32(s + 0x24u, 0u);
    }
    const uint32_t next = g.ld32(src) + static_cast<uint32_t>(count);
    g.st32(src, next);
    g.st32(src + 4u, g.ld32(src + 4u) - static_cast<uint32_t>(count));
    ret(ctx, next);
}
} // namespace fn_00212420

// ===== 0x212568 DoNothing_212568 (was 00212568_DoNothing_212568.cpp) =====
// 0x212568 DoNothing_212568(): returns straight away.
#include "ps2x_decomp.h"
namespace fn_00212568 {
PS2X_DECOMP(0x212568, DoNothing_212568, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
} // namespace fn_00212568

// ===== 0x212570 InflateInit2_212570 (was 00212570_InflateInit2_212570.cpp) =====
// 0x212570 InflateInit2(strm, windowBits, version, size): zlib inflateInit2_. A version not starting with '1' or a
// stream size other than 0x48 is -6 (Z_VERSION_ERROR), no stream -2. Missing zalloc / zfree get the defaults
// 0x2149B0 / 0x2149D0 (opaque 0 with the default zalloc). The 0x2540-byte state comes from zalloc(opaque, 1, ..)
// (none: -4). A negative windowBits means raw inflate (wrap 0), else wrap = bits / 16 + 1 with bits below 48 cut
// to the low 4; bits outside 8..15 free the state again and return -2. Then inflateReset (inlined): totals, msg,
// adler 1, the state's mode / flags cleared, dmax 0x8000, the code pointers at state + 0x53C. Returns 0.
#include "ps2x_decomp.h"
namespace fn_00212570 {
PS2X_DECOMP(0x212570, InflateInit2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t strm = arg(ctx, 0), version = arg(ctx, 2), size = arg(ctx, 3);
    int32_t bits = static_cast<int32_t>(arg(ctx, 1));
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t versionError = static_cast<uint32_t>(-6), streamError = static_cast<uint32_t>(-2);
    if (version == 0 || static_cast<int8_t>(g.ld8(version)) != '1' || size != 0x48u)
        return ret(ctx, versionError);
    if (strm == 0)
        return ret(ctx, streamError);

    g.st32(strm + 0x20u, 0u); // msg
    if (g.ld32(strm + 0x28u) == 0)
    {
        g.st32(strm + 0x30u, 0u);
        g.st32(strm + 0x28u, 0x2149B0u); // zcalloc
    }
    if (g.ld32(strm + 0x2Cu) == 0)
        g.st32(strm + 0x2Cu, 0x2149D0u); // zcfree
    const uint32_t zalloc = g.ld32(strm + 0x28u);
    setReg(ctx, 2, zalloc);
    const uint32_t state = call(rdram, ctx, runtime, zalloc, {g.ld32(strm + 0x30u), 1u, 0x2540u});
    if (state == 0)
        return ret(ctx, static_cast<uint32_t>(-4)); // Z_MEM_ERROR
    g.st32(strm + 0x24u, state);
    if (bits < 0)
    {
        g.st32(state + 8u, 0u);
        bits = -bits;
    }
    else
    {
        g.st32(state + 8u, static_cast<uint32_t>((bits >> 4) + 1));
        if (!(47 < bits))
            bits &= 15;
    }
    if (static_cast<uint32_t>(bits - 8) >= 8u)
    {
        const uint32_t zfree = g.ld32(strm + 0x2Cu);
        setReg(ctx, 2, zfree);
        call(rdram, ctx, runtime, zfree, {g.ld32(strm + 0x30u), state});
        g.st32(strm + 0x24u, 0u);
        return ret(ctx, streamError);
    }
    g.st32(state + 0x2Cu, static_cast<uint32_t>(bits));
    g.st32(state + 0x3Cu, 0u); // window

    // inflateReset
    const uint32_t s = g.ld32(strm + 0x24u);
    if (s == 0)
        return ret(ctx, streamError);
    g.st64(s + 0x20u, 0u);
    g.st64(strm + 0x38u, 1u); // adler
    g.st64(strm + 0x18u, 0u); // total_out
    g.st64(strm + 8u, 0u);    // total_in
    g.st32(strm + 0x20u, 0u);
    const uint32_t codes = s + 0x53Cu;
    g.st32(s + 0x58u, codes);
    g.st32(s + 0x14u, 0x8000u);
    g.st32(s, 0u);
    g.st32(s + 4u, 0u);
    g.st32(s + 0xCu, 0u);
    g.st32(s + 0x28u, 0u);
    g.st32(s + 0x30u, 0u);
    g.st32(s + 0x34u, 0u);
    g.st32(s + 0x38u, 0u);
    g.st64(s + 0x40u, 0u);
    g.st32(s + 0x48u, 0u);
    g.st32(s + 0x78u, codes);
    g.st32(s + 0x5Cu, codes);
    ret(ctx, 0u);
}
} // namespace fn_00212570

// ===== 0x2126F0 UpdateWindow_2126F0 (was 002126f0_UpdateWindow_2126F0.cpp) =====
// 0x2126F0 UpdateWindow(strm, out): zlib inflate's updatewindow. The state (+0x24: {+0x2C wbits, +0x30 wsize, +0x34
// whave, +0x38 write, +0x3C window}) gets its window on first use (zalloc +0x28(opaque +0x30, 1 << wbits, 1); none
// returns 1) and the size set up on first use; the bytes written since the call (out - avail_out +0x14, ending at
// next_out +0x10) are copied in (MemCopy1D7F70): the last wsize of them filling the window, else into the ring at
// write, wrapping once. Returns 0.
#include "ps2x_decomp.h"
namespace fn_002126f0 {
PS2X_DECOMP(0x2126F0, UpdateWindow, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t strm = arg(ctx, 0), out = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);

    const uint32_t state = g.ld32(strm + 0x24u);
    if (g.ld32(state + 0x3Cu) == 0)
    {
        const uint32_t bits = g.ld32(state + 0x2Cu);
        setReg(ctx, 3, bits);
        const uint32_t window = call(rdram, ctx, runtime, g.ld32(strm + 0x28u), {g.ld32(strm + 0x30u), 1u << (bits & 31u), 1u});
        g.st32(state + 0x3Cu, window);
        if (window == 0)
        {
            ret(ctx, 1u);
            return;
        }
    }
    if (g.ld32(state + 0x30u) == 0)
    {
        g.st32(state + 0x38u, 0u);
        g.st32(state + 0x34u, 0u);
        g.st32(state + 0x30u, 1u << (g.ld32(state + 0x2Cu) & 31u));
    }

    const uint32_t size = g.ld32(state + 0x30u);
    uint32_t copy = out - g.ld32(strm + 0x14u);
    setReg(ctx, 7, size);
    if (copy >= size)
    {
        call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(state + 0x3Cu), g.ld32(strm + 0x10u) - size, size}); // MemCopy1D7F70
        g.st32(state + 0x38u, 0u);
        g.st32(state + 0x34u, g.ld32(state + 0x30u));
        ret(ctx, 0u);
        return;
    }
    const uint32_t write = g.ld32(state + 0x38u);
    uint32_t part = size - write;
    if (copy < part)
        part = copy;
    call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(state + 0x3Cu) + write, g.ld32(strm + 0x10u) - copy, part});
    copy -= part;
    if (copy != 0)
    {
        call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(state + 0x3Cu), g.ld32(strm + 0x10u) - copy, copy});
        g.st32(state + 0x38u, copy);
        g.st32(state + 0x34u, g.ld32(state + 0x30u));
        ret(ctx, 0u);
        return;
    }
    const uint32_t next = g.ld32(state + 0x38u) + part;
    g.st32(state + 0x38u, next);
    if (next == g.ld32(state + 0x30u))
        g.st32(state + 0x38u, 0u);
    const uint32_t have = g.ld32(state + 0x34u);
    if (have < g.ld32(state + 0x30u))
        g.st32(state + 0x34u, have + part);
    ret(ctx, 0u);
}
} // namespace fn_002126f0
