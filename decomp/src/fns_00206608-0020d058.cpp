// Hand-written game functions 0x206608 to 0x20D058 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x206608 Call202570Product
//   0x206628 Call202630Second
//   0x206648 DeleteWith2142C8
//   0x206680 InflateReadTo_206680
//   0x206868 ReturnZero_206868
//   0x206870 InflateRead_206870
//   0x206A48 Nothing_206A48
//   0x206A58 DecodeJpegToRaster
//   0x206BD8 CallHook7310D0_30000
//   0x206C00 CallHook7310D4_206C00
//   0x206C30 Utf16ToUtf8_206C30
//   0x206D58 DuplicateString
//   0x206DE0 DuplicateString_206DE0
//   0x206E68 TerminateThenHook731098
//   0x206EA8 AsciiToWide
//   0x206F38 FindFirstMatch
//   0x206F90 Query2266F0
//   0x206FC0 Call282DB8ReturnSelf
//   0x206FE8 Call255168_206FC0
//   0x207010 CountOrRemember
//   0x207038 FindWithCountOrRemember
//   0x207080 DefaultDecompressParms_207080
//   0x2072A0 CreateDecompress_2072A0
//   0x2073E8 Call21C0E0
//   0x207408 JpegReadHeader
//   0x2074D0 FinishDecompress_2074D0
//   0x2075F0 StepDecoder_2075F0
//   0x2076F8 StartDecompress_2076F8
//   0x207858 WriteScanlines_207858
//   0x207968 OutputPassSetup_207968
//   0x207A88 InitialSetup_207A88
//   0x207D58 PerScanSetup_207D58
//   0x207F80 StartInputPass_207F80
//   0x208168 CreateState1B4
//   0x2081E0 ConsumeMarkers_2081E0
//   0x208300 SetHandler2081E0
//   0x208318 Restart1B4
//   0x208380 GetSof_208380
//   0x2087C8 GetSos_2087C8
//   0x208BB0 GetDht_208BB0
//   0x209018 GetDqt_209018
//   0x209368 GetDri_209368
//   0x2094E0 ExamineApp0_2094E0
//   0x2097F8 GetInterestingAppn_2097F8
//   0x209AD0 NextMarker_209AD0
//   0x209C68 ReadMarkers_209C68
//   0x20A1D8 ResyncToRestart_20A1D8
//   0x20A378 JpegInitMarkerReader
//   0x20A440 SkipMarker_20A440
//   0x20A558 JpegReadRestartMarker
//   0x20A618 ResetCounters1B8
//   0x20A640 CalcOutputDimensions_20A640
//   0x20AA10 MasterSelection_20AA10
//   0x20AEE8 PrepareForOutputPass_20AEE8
//   0x20B0E0 CreateHandlers1A4
//   0x20B140 NotifyAndCount1A4
//   0x20B188 BuildYccRgbTable_20B188
//   0x20B2C0 H2v1MergedUpsample_20B2C0
//   0x20B490 H2v2MergedUpsample_20B490
//   0x20B720 InitState1C4
//   0x20B7E8 ResetState1C4
//   0x20B800 MergedUpsample2v_20B800
//   0x20B918 EmitAndAdvance
//   0x20B978 StartPassPhuffDecoder_20B978
//   0x20BCA0 DecodeMcuDcFirst_20BCA0
//   0x20BFE0 DecodeMcuAcFirst_20BFE0
//   0x20C340 DecodeMcuDcRefine_20C340
//   0x20C518 DecodeMcuAcRefine_20C518
//   0x20CA90 JpegInitPhuffDecoder
//   0x20CB60 CreateBuffers_20CB60
//   0x20CC58 StartPassMain_20CC58
//   0x20CD90 JpegPostProcess1Pass
//   0x20CE38 PullRows_20CE38
//   0x20CF48 FeedRows_20CF48
//   0x20D058 H2v2FancyUpsample_20D058

// ===== 0x206608 Call202570Product (was 00206608_Call202570Product.cpp) =====
// 0x206608 Call202570Product(unused, count, size): 0x202570(count * size, 0x2F) (EE mult: low 32 bits of the
// signed product, which also lands in LO / HI).
#include "ps2x_decomp.h"
namespace fn_00206608 {
PS2X_DECOMP(0x206608, Call202570Product, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(arg(ctx, 1))) *
                            static_cast<int64_t>(static_cast<int32_t>(arg(ctx, 2)));
    const uint32_t bytes = static_cast<uint32_t>(product);
    ctx->lo = sext(bytes);
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    call(rdram, ctx, runtime, 0x202570u, {bytes, 0x2Fu});
    retVoid(ctx);
}
} // namespace fn_00206608

// ===== 0x206628 Call202630Second (was 00206628_Call202630Second.cpp) =====
// 0x206628 Call202630Second(unused, p): 0x202630(p); returns what it returns.
#include "ps2x_decomp.h"
namespace fn_00206628 {
PS2X_DECOMP(0x206628, Call202630Second, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x202630u, {arg(ctx, 1)});
    retVoid(ctx);
}
} // namespace fn_00206628

// ===== 0x206648 DeleteWith2142C8 (was 00206648_DeleteWith2142C8.cpp) =====
// 0x206648 DeleteWith2142C8(obj): when obj is not 0: 0x2142C8(obj+0x2018), then operator delete(obj) (0x2022E0).
// Returns 1.
#include "ps2x_decomp.h"
namespace fn_00206648 {
PS2X_DECOMP(0x206648, DeleteWith2142C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    if (obj != 0)
    {
        call(rdram, ctx, runtime, 0x2142C8u, {obj + 0x2018u});
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    }
    ret(ctx, 1);
}
} // namespace fn_00206648

// ===== 0x206680 InflateReadTo_206680 (was 00206680_InflateReadTo_206680.cpp) =====
// 0x206680 InflateReadTo(st, buf, len): reads up to len bytes of a compressed stream into buf through zlib (the
// state as in InflateRead 0x206870: file stream +0, bytes left +4, 0x2000-byte input buffer +8 with position
// +0x2008 and bytes held +0x200C, z_stream +0x2018, output limit +0x2010 against total_out +0x2030). inflate runs
// until buf is full or the limit reached; Z_NEED_DICT, Z_DATA_ERROR and Z_MEM_ERROR return 0. Otherwise len is
// counted in +0x2014 and the bytes made are returned. A len of 0 returns the limit less total_out.
#include "ps2x_decomp.h"
namespace fn_00206680 {
PS2X_DECOMP(0x206680, InflateReadTo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t zst = arg(ctx, 0), buf = arg(ctx, 1), len = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    const int saves[5][2] = {{18, 0x30}, {19, 0x20}, {20, 0x10}, {16, 0x50}, {17, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    if (len == 0)
        return ret(ctx, g.ld32(zst + 0x2010u) - g.ld32(zst + 0x2030u));
    const uint32_t zs = zst + 0x2018u; // z_stream: next_in, avail_in, ..., next_out +0x10, avail_out +0x14
    const auto belowLimit = [&]() {
        return g.ld64(zst + 0x2030u) < static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(zst + 0x2010u))));
    };
    g.st32(zst + 0x2028u, buf);  // next_out
    g.st32(zst + 0x202Cu, len);  // avail_out
    uint32_t made = 0;
    if (belowLimit())
    {
        for (;;)
        {
            const int32_t pos = static_cast<int32_t>(g.ld32(zst + 0x2008u));
            if (pos >= 0x1000)
            {
                const int32_t held = static_cast<int32_t>(g.ld32(zst + 0x200Cu));
                if (held > 0)
                {
                    for (int32_t k = 0; k < held; ++k) // what is held moves to the front
                        g.st8(zst + 8u + static_cast<uint32_t>(k), g.ld8(zst + 8u + static_cast<uint32_t>(pos + k)));
                    g.st32(zst + 0x2008u, 0u);
                }
                else if (held == 0)
                    g.st32(zst + 0x2008u, 0u);
            }
            else if (g.ld32(zst + 0x200Cu) == 0)
                g.st32(zst + 0x2008u, 0u);

            const uint32_t used = g.ld32(zst + 0x200Cu) + g.ld32(zst + 0x2008u);
            int32_t space = static_cast<int32_t>(0x2000u - used);
            setReg(ctx, 6, static_cast<uint32_t>(space)); // still in a2 for inflate unless a read comes between
            if (space >= 0x1000)
            {
                const int32_t left = static_cast<int32_t>(g.ld32(zst + 4u));
                if (left < space)
                    space = left;
                setReg(ctx, 6, static_cast<uint32_t>(space));
                if (space > 0)
                {
                    const uint32_t got = call(rdram, ctx, runtime, 0x24D518u, {g.ld32(zst), zst + used + 8u, static_cast<uint32_t>(space)});
                    g.st32(zst + 0x200Cu, g.ld32(zst + 0x200Cu) + got);
                    g.st32(zst + 4u, g.ld32(zst + 4u) - got);
                }
            }
            const uint32_t avail = g.ld32(zst + 0x200Cu);
            const uint32_t totalBefore = g.ld32(zst + 0x2030u);
            g.st32(zs + 4u, avail);
            g.st32(zs, zst + g.ld32(zst + 0x2008u) + 8u);
            const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x212848u, {zs, 0u})); // inflate(Z_NO_FLUSH)
            const uint32_t consumed = avail - g.ld32(zs + 4u);
            made += g.ld32(zst + 0x2030u) - totalBefore;
            if (consumed != 0)
            {
                g.st32(zst + 0x200Cu, g.ld32(zst + 0x200Cu) - consumed);
                g.st32(zst + 0x2008u, g.ld32(zst + 0x2008u) + consumed);
            }
            if (r == -4 || r == -3 || r == 2) // Z_MEM_ERROR / Z_DATA_ERROR / Z_NEED_DICT
                return ret(ctx, 0u);
            if (g.ld32(zst + 0x202Cu) == 0 || !belowLimit())
                break;
        }
    }
    g.st32(zst + 0x2014u, g.ld32(zst + 0x2014u) + len);
    ret(ctx, made);
}
} // namespace fn_00206680

// ===== 0x206868 ReturnZero_206868 (was 00206868_ReturnZero_206868.cpp) =====
// 0x206868 ReturnZero_206868(): returns 0.
#include "ps2x_decomp.h"
namespace fn_00206868 {
PS2X_DECOMP(0x206868, ReturnZero_206868, ps2x_decomp::Leaf)
{
    ps2x_decomp::ret(ctx, 0);
}
} // namespace fn_00206868

// ===== 0x206870 InflateRead_206870 (was 00206870_InflateRead_206870.cpp) =====
// 0x206870 InflateRead(st, len): reads len bytes of a compressed stream through zlib, 0x400 at a time, into a
// buffer on the stack (thrown away: a skip). The state keeps the file stream (+0), the bytes left in the file
// (+4), a 0x2000-byte input buffer (+8; position +0x2008, bytes held +0x200C), the z_stream (+0x2018) and the
// output limit (+0x2010) against total_out (+0x2030, 64-bit). With 0x1000 or more consumed, what is held moves to
// the front; with 0x1000 or more free, more is read (RwStreamRead 0x24D518). inflate 0x212848 runs until the chunk
// is full or the limit reached; Z_NEED_DICT, Z_DATA_ERROR and Z_MEM_ERROR give up on the chunk, anything else
// counts it in +0x2014. Returns 1.
#include "ps2x_decomp.h"
namespace fn_00206870 {
PS2X_DECOMP(0x206870, InflateRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t zst = arg(ctx, 0);
    int32_t len = static_cast<int32_t>(arg(ctx, 1));
    const Frame frame(ctx, 0x450);
    const int saves[4][2] = {{17, 0x430}, {16, 0x440}, {18, 0x420}, {19, 0x410}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x400), reg64(ctx, 31));

    const uint32_t zs = zst + 0x2018u; // z_stream: next_in, avail_in, ..., next_out +0x10, avail_out +0x14
    const auto belowLimit = [&]() {
        return g.ld64(zst + 0x2030u) < static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(zst + 0x2010u))));
    };
    while (len > 0)
    {
        const int32_t chunk = len < 0x401 ? len : 0x400;
        len -= chunk;
        g.st32(zst + 0x2028u, frame.at(0)); // next_out
        g.st32(zst + 0x202Cu, static_cast<uint32_t>(chunk)); // avail_out
        bool counted = true;
        if (belowLimit())
        {
            for (;;)
            {
                const int32_t pos = static_cast<int32_t>(g.ld32(zst + 0x2008u));
                if (pos >= 0x1000)
                {
                    const int32_t held = static_cast<int32_t>(g.ld32(zst + 0x200Cu));
                    if (held > 0)
                    {
                        for (int32_t k = 0; k < held; ++k) // what is held moves to the front
                            g.st8(zst + 8u + static_cast<uint32_t>(k), g.ld8(zst + 8u + static_cast<uint32_t>(pos + k)));
                        g.st32(zst + 0x2008u, 0u);
                    }
                    else if (held == 0)
                        g.st32(zst + 0x2008u, 0u);
                }
                else if (g.ld32(zst + 0x200Cu) == 0)
                    g.st32(zst + 0x2008u, 0u);

                const uint32_t used = g.ld32(zst + 0x200Cu) + g.ld32(zst + 0x2008u);
                int32_t space = static_cast<int32_t>(0x2000u - used);
                setReg(ctx, 6, static_cast<uint32_t>(space)); // still in a2 for inflate unless a read comes between
                if (space >= 0x1000)
                {
                    const int32_t left = static_cast<int32_t>(g.ld32(zst + 4u));
                    if (left < space)
                        space = left;
                    setReg(ctx, 6, static_cast<uint32_t>(space));
                    if (space > 0)
                    {
                        const uint32_t got = call(rdram, ctx, runtime, 0x24D518u, {g.ld32(zst), zst + used + 8u, static_cast<uint32_t>(space)});
                        g.st32(zst + 0x200Cu, g.ld32(zst + 0x200Cu) + got);
                        g.st32(zst + 4u, g.ld32(zst + 4u) - got);
                    }
                }
                const uint32_t avail = g.ld32(zst + 0x200Cu);
                g.st32(zs + 4u, avail);
                g.st32(zs, zst + g.ld32(zst + 0x2008u) + 8u);
                const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x212848u, {zs, 0u})); // inflate(Z_NO_FLUSH)
                const uint32_t consumed = avail - g.ld32(zs + 4u);
                if (consumed != 0)
                {
                    g.st32(zst + 0x200Cu, g.ld32(zst + 0x200Cu) - consumed);
                    g.st32(zst + 0x2008u, g.ld32(zst + 0x2008u) + consumed);
                }
                if (r == -4 || r == -3 || r == 2) // Z_MEM_ERROR / Z_DATA_ERROR / Z_NEED_DICT
                {
                    counted = false;
                    break;
                }
                if (g.ld32(zst + 0x202Cu) == 0 || !belowLimit())
                    break;
            }
        }
        if (counted)
            g.st32(zst + 0x2014u, g.ld32(zst + 0x2014u) + static_cast<uint32_t>(chunk));
    }
    ret(ctx, 1u);
}
} // namespace fn_00206870

// ===== 0x206A48 Nothing_206A48 (was 00206a48_Nothing_206A48.cpp) =====
// 0x206A48 Nothing_206A48(): does nothing.
#include "ps2x_decomp.h"
namespace fn_00206a48 {
PS2X_DECOMP(0x206A48, Nothing_206A48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00206a48

// ===== 0x206A58 DecodeJpegToRaster (was 00206a58_DecodeJpegToRaster.cpp) =====
// 0x206A58 DecodeJpegToRaster(data): decodes a JPEG (libjpeg, the decompress struct on the stack) into a new 32-bit
// raster and returns it. Error manager 0x20D9F8 (at +0x1D0), create 0x2072A0 (version 62, size 0x1D0), +0x254/+0x258 =
// 1000/1007, the memory source 0x212290(cinfo, data), read header 0x207408(cinfo, 1), start 0x2076F8. A row-pointer
// array (new[] tagged 0x202490(height * 4, 2)) points into the raster's pixels (0x226DB0(width, height, 32), locked
// by 0x226EC8: pixels +0x14, stride +0x10); scanlines are read (0x207858) until output_scanline (+0x8C) reaches
// output_height (+0x74), then every pixel's alpha byte is set to 0xFF. Then delete[] 0x2022E0, finish 0x2074D0 and
// destroy 0x2073E8. Calls leave a1/a2 as the game's loops leave them.
#include "ps2x_decomp.h"
namespace fn_00206a58 {
PS2X_DECOMP(0x206A58, DecodeJpegToRaster, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x290);
    const uint32_t data = arg(ctx, 0);
    const uint32_t cinfo = frame.at(0), errorMgr = frame.at(0x1D0);
    auto width = [&] { return static_cast<int32_t>(g.ld32(cinfo + 0x1Cu)); };
    auto height = [&] { return static_cast<int32_t>(g.ld32(cinfo + 0x20u)); };

    g.st32(cinfo, call(rdram, ctx, runtime, 0x20D9F8u, {errorMgr})); // cinfo.err = jpeg_std_error(&err)
    call(rdram, ctx, runtime, 0x2072A0u, {cinfo, 0x3Eu, 0x1D0u});   // jpeg_CreateDecompress
    g.st32(cinfo + 0x258u, 0x3EFu);
    g.st32(cinfo + 0x254u, 0x3E8u);
    call(rdram, ctx, runtime, 0x212290u, {cinfo, data});
    call(rdram, ctx, runtime, 0x207408u, {cinfo, 1u}); // jpeg_read_header
    call(rdram, ctx, runtime, 0x2076F8u, {cinfo});     // jpeg_start_decompress
    const uint32_t rows = call(rdram, ctx, runtime, 0x202490u, {g.ld32(cinfo + 0x20u) << 2, 2u});
    const uint32_t raster = call(rdram, ctx, runtime, 0x226DB0u, {g.ld32(cinfo + 0x1Cu), g.ld32(cinfo + 0x20u), 0x20u});
    call(rdram, ctx, runtime, 0x226EC8u, {raster});

    const uint32_t stride = g.ld32(raster + 0x10u);
    uint32_t line = g.ld32(raster + 0x14u);
    if (height() > 0)
        for (uint32_t n = g.ld32(cinfo + 0x20u), at = rows; n != 0; --n, at += 4, line += stride)
            g.st32(at, line);

    uint32_t a2 = 0x20u;
    uint32_t scanline;
    while ((scanline = g.ld32(cinfo + 0x8Cu)) < g.ld32(cinfo + 0x74u))
    {
        a2 = g.ld32(cinfo + 0x20u);
        call(rdram, ctx, runtime, 0x207858u, {cinfo, rows + (scanline << 2), a2}); // jpeg_read_scanlines
    }
    uint32_t a1 = scanline << 2;

    for (int32_t y = 0; y < height(); ++y)
    {
        a2 = static_cast<uint32_t>(y + 1);
        a1 = g.ld32(rows + static_cast<uint32_t>(y) * 4u);
        for (int32_t x = 0; x < width(); ++x, a1 += 4)
            g.st8(a1 + 3u, 0xFFu); // opaque
    }
    call(rdram, ctx, runtime, 0x2022E0u, {rows, a1, a2}); // delete[]
    call(rdram, ctx, runtime, 0x2074D0u, {cinfo, a1, a2}); // jpeg_finish_decompress
    call(rdram, ctx, runtime, 0x2073E8u, {cinfo, a1, a2}); // jpeg_destroy_decompress
    ret(ctx, raster);
}
} // namespace fn_00206a58

// ===== 0x206BD8 CallHook7310D0_30000 (was 00206bd8_CallHook7310D0_30000.cpp) =====
// 0x206BD8 CallHook7310D0_30000(a): calls the function pointer at 0x7310D0 with (a, 0x30000).
#include "ps2x_decomp.h"
namespace fn_00206bd8 {
PS2X_DECOMP(0x206BD8, CallHook7310D0_30000, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x7310D0u);
    setReg(ctx, 2, fn);
    setReg(ctx, 5, 0x30000u);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_00206bd8

// ===== 0x206C00 CallHook7310D4_206C00 (was 00206c00_CallHook7310D4_206C00.cpp) =====
// 0x206C00 CallHook7310D4_206C00(...): calls the function pointer at 0x7310D4, arguments passed on (same code as
// 0x203448).
#include "ps2x_decomp.h"
namespace fn_00206c00 {
PS2X_DECOMP(0x206C00, CallHook7310D4_206C00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x7310D4u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_00206c00

// ===== 0x206C30 Utf16ToUtf8_206C30 (was 00206c30_Utf16ToUtf8_206C30.cpp) =====
// 0x206C30 Utf16ToUtf8(text, out): converts a 0-ended 16-bit string to UTF-8 (1, 2 or 3 bytes per character;
// characters below 10 are dropped) into out, or, when out is 0, into a new block of the right size (0x202220(size)).
// Returns the output (0 for no text).
#include "ps2x_decomp.h"
namespace fn_00206c30 {
PS2X_DECOMP(0x206C30, Utf16ToUtf8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t text = arg(ctx, 0), out = arg(ctx, 1);
    const Frame frame(ctx, 0x20);

    if (text == 0)
        return ret(ctx, 0);
    if (out == 0)
    {
        uint32_t size = 0;
        for (uint32_t at = text; g.ld16(at) != 0; at += 2)
        {
            const uint32_t c = g.ld16(at);
            if (c < 10)
                continue;
            size += c < 0x80 ? 1u : c < 0x800 ? 2u : 3u;
        }
        out = call(rdram, ctx, runtime, 0x202220u, {size + 1u});
    }
    uint32_t to = out;
    for (; g.ld16(text) != 0; text += 2)
    {
        const uint32_t c = g.ld16(text);
        if (c < 10)
            continue;
        if (c >= 0x80)
        {
            if (c >= 0x800)
            {
                g.st8(to++, static_cast<uint8_t>(c >> 12 | 0xE0u));
                g.st8(to++, static_cast<uint8_t>((g.ld16(text) >> 6 & 0x3Fu) | 0x80u));
            }
            else
                g.st8(to++, static_cast<uint8_t>(c >> 6 | 0xC0u));
            g.st8(to++, static_cast<uint8_t>((g.ld8(text) & 0x3Fu) | 0x80u));
        }
        else
            g.st8(to++, g.ld8(text));
    }
    g.st8(to, 0);
    ret(ctx, out);
}
} // namespace fn_00206c30

// ===== 0x206D58 DuplicateString (was 00206d58_DuplicateString.cpp) =====
// 0x206D58 DuplicateString(text, extra): 0 for no text, or when length + extra is 0 (length from the strlen at
// 0x7310BC); otherwise copy = 0x202490(length + extra + 1, 2) and the strcpy at 0x731094 copies text in. Returns
// copy.
#include "ps2x_decomp.h"
namespace fn_00206d58 {
PS2X_DECOMP(0x206D58, DuplicateString, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t text = arg(ctx, 0), extra = arg(ctx, 1);
    if (text == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t lengthFn = g.ld32(0x7310BCu);
    setReg(ctx, 2, lengthFn);
    const uint32_t size = call(rdram, ctx, runtime, lengthFn) + extra;
    if (size == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t copy = call(rdram, ctx, runtime, 0x202490u, {size + 1u, 2u});
    const uint32_t copyFn = g.ld32(0x731094u);
    setReg(ctx, 2, copyFn);
    call(rdram, ctx, runtime, copyFn, {copy, text});
    ret(ctx, copy);
}
} // namespace fn_00206d58

// ===== 0x206DE0 DuplicateString_206DE0 (was 00206de0_DuplicateString_206DE0.cpp) =====
// 0x206DE0 DuplicateString_206DE0(text, extra): the same as DuplicateString (0x206D58): 0 for no text, or when
// length + extra is 0 (length from the strlen at 0x7310BC); otherwise copy = 0x202490(length + extra + 1, 2) and the
// strcpy at 0x731094 copies text in. Returns copy.
#include "ps2x_decomp.h"
namespace fn_00206de0 {
PS2X_DECOMP(0x206DE0, DuplicateString_206DE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t text = arg(ctx, 0), extra = arg(ctx, 1);
    if (text == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t lengthFn = g.ld32(0x7310BCu);
    setReg(ctx, 2, lengthFn);
    const uint32_t size = call(rdram, ctx, runtime, lengthFn) + extra;
    if (size == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t copy = call(rdram, ctx, runtime, 0x202490u, {size + 1u, 2u});
    const uint32_t copyFn = g.ld32(0x731094u);
    setReg(ctx, 2, copyFn);
    call(rdram, ctx, runtime, copyFn, {copy, text});
    ret(ctx, copy);
}
} // namespace fn_00206de0

// ===== 0x206E68 TerminateThenHook731098 (was 00206e68_TerminateThenHook731098.cpp) =====
// 0x206E68 TerminateThenHook731098(buf, b, n): buf[n - 1] = 0, then the function pointer at 0x731098 with
// (buf, b, n).
#include "ps2x_decomp.h"
namespace fn_00206e68 {
PS2X_DECOMP(0x206E68, TerminateThenHook731098, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st8(arg(ctx, 2) + arg(ctx, 0) - 1u, 0);
    const uint32_t fn = g.ld32(0x731098u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_00206e68

// ===== 0x206EA8 AsciiToWide (was 00206ea8_AsciiToWide.cpp) =====
// 0x206EA8 AsciiToWide(text, buffer): copies a C string into 16-bit characters (each byte sign-extended), ending
// with a 0. Calls 0x312AE0(text) (strlen) first; without a buffer one of (length + 1) * 2 bytes comes from
// 0x202220. Returns the buffer (0 for no text).
#include "ps2x_decomp.h"
namespace fn_00206ea8 {
PS2X_DECOMP(0x206EA8, AsciiToWide, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    uint32_t text = arg(ctx, 0), buffer = arg(ctx, 1);
    if (text == 0)
    {
        ret(ctx, 0);
        return;
    }
    Frame frame(ctx, 0x30);
    // the game's frame: what its prologue saved, read back by its epilogue (a copy into an overlapping or runaway
    // buffer can overwrite it, and then the game returns with those values)
    st<uint64_t>(rdram, frame.at(0x0), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16); // s0
    const uint32_t length = call(rdram, ctx, runtime, 0x312AE0u, {});
    if (buffer == 0)
        buffer = call(rdram, ctx, runtime, 0x202220u, {(length + 1u) << 1});
    uint32_t out = buffer;
    for (; g.ld8(text) != 0; ++text, out += 2u)
        g.st16(out, static_cast<uint16_t>(static_cast<int8_t>(g.ld8(text))));
    g.st16(out, 0);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10)), 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x0)));
    ret(ctx, buffer);
}
} // namespace fn_00206ea8

// ===== 0x206F38 FindFirstMatch (was 00206f38_FindFirstMatch.cpp) =====
// 0x206F38 FindFirstMatch(node, out): r = 0x2506B0(node, out); when r is not 0 it is stored in *out and 0 is
// returned (stop); otherwise the search goes on below node with 0x2266F0(node, FindFirstMatch, out) and node is
// returned.
#include "ps2x_decomp.h"
namespace fn_00206f38 {
PS2X_DECOMP(0x206F38, FindFirstMatch, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t node = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t found = call(rdram, ctx, runtime, 0x2506B0u);
    setReg(ctx, 5, 0x200000u);
    if (found != 0)
    {
        st32(rdram, out, found);
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x2266F0u, {node, 0x206F38u, out});
    ret(ctx, node);
}
} // namespace fn_00206f38

// ===== 0x206F90 Query2266F0 (was 00206f90_Query2266F0.cpp) =====
// 0x206F90 Query2266F0(obj): 0x2266F0(word obj+4, 0x206F38, &result) with result (on the stack) set to 0 first;
// returns result.
#include "ps2x_decomp.h"
namespace fn_00206f90 {
PS2X_DECOMP(0x206F90, Query2266F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x20);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t result = frame.at(0);
    st32(rdram, result, 0);
    call(rdram, ctx, runtime, 0x2266F0u, {ld32(rdram, arg(ctx, 0) + 4u), 0x206F38u, result});
    ret(ctx, ld32(rdram, result));
}
} // namespace fn_00206f90

// ===== 0x206FC0 Call282DB8ReturnSelf (was 00206fc0_Call282DB8ReturnSelf.cpp) =====
// 0x206FC0 Call282DB8ReturnSelf(obj, ...): 0x282DB8(obj, ...); returns obj.
#include "ps2x_decomp.h"
namespace fn_00206fc0 {
PS2X_DECOMP(0x206FC0, Call282DB8ReturnSelf, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x282DB8u);
    ret(ctx, obj);
}
} // namespace fn_00206fc0

// ===== 0x206FE8 Call255168_206FC0 (was 00206fe8_Call255168_206FC0.cpp) =====
// 0x206FE8 Call255168_206FC0(a, b): 0x255168(a, 0x206FC0, b).
#include "ps2x_decomp.h"
namespace fn_00206fe8 {
PS2X_DECOMP(0x206FE8, Call255168_206FC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 6, reg64(ctx, 5));
    setReg(ctx, 5, 0x206FC0u);
    call(rdram, ctx, runtime, 0x255168u);
    retVoid(ctx);
}
} // namespace fn_00206fe8

// ===== 0x207010 CountOrRemember (was 00207010_CountOrRemember.cpp) =====
// 0x207010 CountOrRemember(value, counter): when *counter is 0, value is kept in the word at 0x5C0298 and 0 is
// returned; otherwise *counter goes up by 1 and value is returned.
#include "ps2x_decomp.h"
namespace fn_00207010 {
PS2X_DECOMP(0x207010, CountOrRemember, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 0), counter = arg(ctx, 1);
    const uint32_t count = ld32(rdram, counter);
    if (count == 0)
    {
        st32(rdram, 0x5C0298u, value);
        setReg(ctx, 3, 0x5C0000u);
        ret(ctx, 0);
        return;
    }
    st32(rdram, counter, count + 1u);
    setReg(ctx, 3, count + 1u);
    ret(ctx, value);
}
} // namespace fn_00207010

// ===== 0x207038 FindWithCountOrRemember (was 00207038_FindWithCountOrRemember.cpp) =====
// 0x207038 FindWithCountOrRemember(list, count): the word at 0x5C0298 = 0; 0x255168(list, CountOrRemember
// (0x207010), &count) with count on the stack; returns the word at 0x5C0298 (what the callback kept).
#include "ps2x_decomp.h"
namespace fn_00207038 {
PS2X_DECOMP(0x207038, FindWithCountOrRemember, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x30);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t counter = frame.at(0);
    st32(rdram, counter, arg(ctx, 1));
    st32(rdram, 0x5C0298u, 0);
    call(rdram, ctx, runtime, 0x255168u, {arg(ctx, 0), 0x207010u, counter});
    ret(ctx, ld32(rdram, 0x5C0298u));
}
} // namespace fn_00207038

// ===== 0x207080 DefaultDecompressParms_207080 (was 00207080_DefaultDecompressParms_207080.cpp) =====
// 0x207080 DefaultDecompressParms(cinfo): libjpeg jdapimin default_decompress_parms. Guesses the colour space
// (+0x24 in, +0x28 the source's, +0x2C output): grayscale stays; 3 components are YCbCr with a JFIF marker, else per
// an Adobe marker's transform (0 RGB, 1 YCbCr, other warns 0x72 and takes YCbCr), else by the component ids (1 2 3
// YCbCr, R G B RGB, other traces 0x6F and takes YCbCr), out RGB; 4 are CMYK or YCCK by the Adobe transform (0
// CMYK, 2 YCCK, other warns 0x72 and takes YCCK), out CMYK; anything else unknown. Then the usual defaults (scale
// 1/1, gamma 1.0, fancy upsampling, block smoothing, Floyd-Steinberg, 256 colours, no quantizing). Returns 1.
#include "ps2x_decomp.h"
namespace fn_00207080 {
PS2X_DECOMP(0x207080, DefaultDecompressParms, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto emit = [&](int32_t level) { // emit_message(cinfo, level), the error manager +4
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {cinfo, static_cast<uint32_t>(level)});
    };
    const auto warnTransform = [&]() { // JWRN_ADOBE_XFORM with the transform
        g.st32(g.ld32(cinfo) + 0x14u, 0x72u);
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x18u, g.ld8(cinfo + 0x128u));
        setReg(ctx, 6, err);
        emit(-1);
    };
    const int32_t cs = static_cast<int32_t>(g.ld32(cinfo + 0x24u));
    uint32_t in = 0, out = 0;
    if (cs == 1) // JCS_GRAYSCALE
        in = out = 1u;
    else if (cs == 3) // three components
    {
        out = 2u; // JCS_RGB
        if (g.ld32(cinfo + 0x118u) != 0) // saw_JFIF_marker
            in = 3u;
        else if (g.ld32(cinfo + 0x124u) != 0) // saw_Adobe_marker
        {
            const uint32_t transform = g.ld8(cinfo + 0x128u);
            if (transform == 0)
                in = 2u;
            else if (transform == 1)
                in = 3u;
            else
            {
                warnTransform();
                in = 3u;
            }
        }
        else
        {
            const uint32_t comps = g.ld32(cinfo + 0xD8u);
            const uint32_t id0 = g.ld32(comps), id2 = g.ld32(comps + 0xA8u), id1 = g.ld32(comps + 0x54u);
            if (id0 == 1u && id1 == 2u && id2 == 3u)
                in = 3u;
            else if (id0 == 'R' && id1 == 'G' && id2 == 'B')
                in = 2u;
            else
            {
                const uint32_t err = g.ld32(cinfo);
                g.st32(err + 0x18u, id0);
                g.st32(err + 0x20u, id2);
                g.st32(err + 0x1Cu, id1);
                g.st32(g.ld32(cinfo) + 0x14u, 0x6Fu); // JTRC_UNKNOWN_IDS
                setReg(ctx, 6, 0x6Fu);
                setReg(ctx, 7, id0);
                setReg(ctx, 8, id1);
                setReg(ctx, 9, id2);
                emit(1);
                in = 3u;
            }
        }
    }
    else if (cs == 4) // four components
    {
        out = 4u; // JCS_CMYK
        if (g.ld32(cinfo + 0x124u) == 0)
            in = 4u;
        else
        {
            const uint32_t transform = g.ld8(cinfo + 0x128u);
            if (transform == 0)
                in = 4u;
            else if (transform == 2)
                in = 5u; // JCS_YCCK
            else
            {
                warnTransform();
                in = 5u;
            }
        }
    }
    g.st32(cinfo + 0x28u, in);
    g.st32(cinfo + 0x2Cu, out);

    g.st64(cinfo + 0x38u, 0x3FF0000000000000ull); // output_gamma 1.0
    g.st32(cinfo + 0x58u, 2u);    // dither_mode JDITHER_FS
    g.st32(cinfo + 0x5Cu, 1u);    // two_pass_quantize
    g.st32(cinfo + 0x60u, 256u);  // desired_number_of_colors
    g.st32(cinfo + 0x6Cu, 0u);    // enable_2pass_quant
    g.st32(cinfo + 0x30u, 1u);    // scale_num
    g.st32(cinfo + 0x34u, 1u);    // scale_denom
    g.st32(cinfo + 0x40u, 0u);    // buffered_image
    g.st32(cinfo + 0x44u, 0u);    // raw_data_out
    g.st32(cinfo + 0x48u, 0u);    // dct_method
    g.st32(cinfo + 0x4Cu, 1u);    // do_fancy_upsampling
    g.st32(cinfo + 0x50u, 1u);    // do_block_smoothing
    g.st32(cinfo + 0x54u, 0u);    // quantize_colors
    g.st32(cinfo + 0x88u, 0u);    // colormap
    g.st32(cinfo + 0x64u, 0u);    // enable_1pass_quant
    g.st32(cinfo + 0x68u, 0u);    // enable_external_quant
    ret(ctx, 1u);
}
} // namespace fn_00207080

// ===== 0x2072A0 CreateDecompress_2072A0 (was 002072a0_CreateDecompress_2072A0.cpp) =====
// 0x2072A0 CreateDecompress(cinfo, version, structsize): libjpeg jpeg_CreateDecompress. A version other than 0x3E
// is error 0xC (bad library version: 0x3E, version), a size other than 0x1D0 error 0x15 (bad struct size: 0x1D0,
// size). The struct is cleared, keeping its error manager (+0) and client data (+0xC), is_decompressor (+0x10) = 1,
// the memory manager made (0x20EED0 jinit_memory_mgr), progress (+8) and source (+0x18) cleared, the four quant
// tables (+0xA4..+0xB0) and four DC / AC huffman tables (+0xB4 / +0xC4) cleared, the marker list (+0x130) cleared,
// the marker reader (JpegInitMarkerReader_20A378) and input controller (CreateState1B4_208168) made, and the global
// state (+0x14) set to 0xC8 (DSTATE_START). Leaves 0xC8 in v0.
#include "ps2x_decomp.h"
namespace fn_002072a0 {
PS2X_DECOMP(0x2072A0, CreateDecompress, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), version = arg(ctx, 1), size = arg(ctx, 2);
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    // err->msg_code, msg_parm.i[0..1], then err->error_exit(cinfo)
    const auto error = [&](uint32_t code, uint32_t want, uint32_t got, bool setA3) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        g.st32(g.ld32(cinfo) + 0x18u, want);
        g.st32(g.ld32(cinfo) + 0x1Cu, got);
        const uint32_t fn = g.ld32(g.ld32(cinfo));
        setReg(ctx, 3, fn);
        setReg(ctx, 5, err);
        setReg(ctx, 6, want);
        if (setA3)
            setReg(ctx, 7, got);
        call(rdram, ctx, runtime, fn, {cinfo});
    };

    g.st32(cinfo + 4u, 0u); // mem = NULL
    setReg(ctx, 7, version);
    setReg(ctx, 6, 0x3Eu);
    if (version != 0x3Eu)
        error(0xCu, 0x3Eu, version, true);
    setReg(ctx, 6, 0x1D0u);
    if (size != 0x1D0u)
        error(0x15u, 0x1D0u, size, false);

    const uint32_t err = g.ld32(cinfo), client = g.ld32(cinfo + 0xCu);
    call(rdram, ctx, runtime, 0x3124F4u, {cinfo, 0u, 0x1D0u}); // memset
    g.st32(cinfo, err);
    g.st32(cinfo + 0xCu, client);
    g.st32(cinfo + 0x10u, 1u);
    call(rdram, ctx, runtime, 0x20EED0u, {cinfo}); // jinit_memory_mgr
    g.st32(cinfo + 8u, 0u);
    g.st32(cinfo + 0x18u, 0u);
    for (uint32_t i = 0; i < 4; ++i)
        g.st32(cinfo + 0xB0u - 4u * i, 0u);
    for (uint32_t i = 0; i < 4; ++i)
    {
        g.st32(cinfo + 0xB4u + 4u * i, 0u);
        g.st32(cinfo + 0xC4u + 4u * i, 0u);
    }
    g.st32(cinfo + 0x130u, 0u);
    call(rdram, ctx, runtime, 0x20A378u, {cinfo, cinfo + 0xB4u}); // JpegInitMarkerReader_20A378
    call(rdram, ctx, runtime, 0x208168u, {cinfo});                // CreateState1B4_208168
    g.st32(cinfo + 0x14u, 0xC8u);
    ret(ctx, 0xC8u);
}
} // namespace fn_002072a0

// ===== 0x2073E8 Call21C0E0 (was 002073e8_Call21C0E0.cpp) =====
// 0x2073E8 Call21C0E0(...): passes its arguments on to 0x21C0E0.
#include "ps2x_decomp.h"
namespace fn_002073e8 {
PS2X_DECOMP(0x2073E8, Call21C0E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x21C0E0u);
    retVoid(ctx);
}
} // namespace fn_002073e8

// ===== 0x207408 JpegReadHeader (was 00207408_JpegReadHeader.cpp) =====
// 0x207408 JpegReadHeader(cinfo, require_image): libjpeg's jpeg_read_header: only in global_state (+0x14) 200 or
// 201 (else JERR_BAD_STATE 0x14 with the state, error_exit); runs jpeg_consume_input (0x2075F0). JPEG_REACHED_EOI
// (2) without an image is an error when one is required (JERR_NO_IMAGE 0x33) and aborts (0x21C068 jpeg_abort).
// Returns the consume_input result.
#include "ps2x_decomp.h"
namespace fn_00207408 {
PS2X_DECOMP(0x207408, JpegReadHeader, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), requireImage = arg(ctx, 1);
    const uint32_t state = g.ld32(cinfo + 0x14u);
    if (state - 200u >= 2u)
    {
        g.st32(g.ld32(cinfo) + 0x14u, 0x14u); // msg_code = JERR_BAD_STATE
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x18u, g.ld32(cinfo + 0x14u)); // msg_parm.i[0]
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo, err}); // error_exit
    }
    const uint32_t result = call(rdram, ctx, runtime, 0x2075F0u, {cinfo});
    if (result == 2)
    {
        if (requireImage != 0)
        {
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x14u, 0x33u); // msg_code = JERR_NO_IMAGE
            call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo, err}); // error_exit
        }
        call(rdram, ctx, runtime, 0x21C068u, {cinfo});
    }
    ret(ctx, result);
}
} // namespace fn_00207408

// ===== 0x2074D0 FinishDecompress_2074D0 (was 002074d0_FinishDecompress_2074D0.cpp) =====
// 0x2074D0 FinishDecompress(cinfo): libjpeg's jpeg_finish_decompress. In the scanning states (0xCD / 0xCE) without
// buffered-image mode (+0x40) it warns of too little data (code 0x43, error manager +0's first callback) when not
// every row was read (+0x8C below +0x74), ends the output pass (master +0x1A4's +4 callback) and goes to 0xD2; in
// 0xCF it goes to 0xD2; any state but 0xD2 is a bad-state error (code 0x14, the state). Then input is consumed (the
// input controller +0x1B4's first callback; 0 = suspended: returns 0) until the end of the image (+0x14 of it), the
// source is ended (+0x18's +0x18 callback) and the object reset (JpegAbort). Returns 1.
#include "ps2x_decomp.h"
namespace fn_002074d0 {
PS2X_DECOMP(0x2074D0, FinishDecompress, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x20);

    const uint32_t state = g.ld32(cinfo + 0x14u);
    if (state - 0xCDu < 2u && g.ld32(cinfo + 0x40u) == 0)
    {
        if (g.ld32(cinfo + 0x8Cu) < g.ld32(cinfo + 0x74u))
        {
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x14u, 0x43u);
            const uint32_t fn = g.ld32(g.ld32(cinfo));
            setReg(ctx, 3, fn);
            setReg(ctx, 5, err);
            call(rdram, ctx, runtime, fn, {cinfo});
        }
        const uint32_t master = g.ld32(cinfo + 0x1A4u);
        const uint32_t fn = g.ld32(master + 4u);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {cinfo});
        g.st32(cinfo + 0x14u, 0xD2u);
    }
    else
    {
        const uint32_t now = g.ld32(cinfo + 0x14u);
        if (now == 0xCFu)
            g.st32(cinfo + 0x14u, 0xD2u);
        else if (now != 0xD2u)
        {
            g.st32(g.ld32(cinfo) + 0x14u, 0x14u);
            g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0x14u));
            const uint32_t err = g.ld32(cinfo);
            setReg(ctx, 3, err);
            setReg(ctx, 5, g.ld32(cinfo));
            call(rdram, ctx, runtime, g.ld32(err), {cinfo});
        }
    }
    for (;;)
    {
        const uint32_t input = g.ld32(cinfo + 0x1B4u);
        setReg(ctx, 3, input);
        if (g.ld32(input + 0x14u) != 0)
            break;
        if (call(rdram, ctx, runtime, g.ld32(input), {cinfo}) == 0)
            return ret(ctx, 0);
    }
    const uint32_t source = g.ld32(cinfo + 0x18u);
    setReg(ctx, 3, source);
    call(rdram, ctx, runtime, g.ld32(source + 0x18u), {cinfo});
    call(rdram, ctx, runtime, 0x21C068u, {cinfo}); // JpegAbort
    ret(ctx, 1);
}
} // namespace fn_002074d0

// ===== 0x2075F0 StepDecoder_2075F0 (was 002075f0_StepDecoder_2075F0.cpp) =====
// 0x2075F0 StepDecoder(dec): one step of a decoder's state machine (state at +0x14, 0xC8..0xD2; the jump table at
// 0x6A3F50). 0xC8: starts (the reader's +4 callback, then the +8 callback of +0x18), state 0xC9, and goes on as
// 0xC9. 0xC9: reads (the reader +0x1B4's first callback); on 1 the rest is set up (0x207080), state 0xCA. 0xCA: 1.
// 0xCB..0xD0, 0xD2: reads again and returns that. 0xD1 and any other state: an error (code 0x14, the state) through
// the error handler (+0, its first callback). Returns the read result, 1, or 0.
#include "ps2x_decomp.h"
namespace fn_002075f0 {
PS2X_DECOMP(0x2075F0, StepDecoder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const auto read = [&] { return call(rdram, ctx, runtime, g.ld32(g.ld32(dec + 0x1B4u)), {dec}); };

    const uint32_t state = g.ld32(dec + 0x14u);
    const uint32_t index = state - 0xC8u;
    if (index < 11u && index != 9u)
        setReg(ctx, 3, 0x6A3F50u + index * 4u);
    switch (index < 11u ? index : 9u)
    {
    case 0:
        call(rdram, ctx, runtime, g.ld32(g.ld32(dec + 0x1B4u) + 4u), {dec});
        call(rdram, ctx, runtime, g.ld32(g.ld32(dec + 0x18u) + 8u), {dec});
        g.st32(dec + 0x14u, 0xC9u);
        [[fallthrough]];
    case 1: {
        const uint32_t result = read();
        if (result == 1)
        {
            call(rdram, ctx, runtime, 0x207080u, {dec});
            g.st32(dec + 0x14u, 0xCAu);
        }
        return ret(ctx, result);
    }
    case 2:
        return ret(ctx, 1);
    case 9: {
        const uint32_t error = g.ld32(dec);
        g.st32(error + 0x14u, 0x14u);
        g.st32(g.ld32(dec) + 0x18u, g.ld32(dec + 0x14u));
        const uint32_t handler = g.ld32(dec);
        setReg(ctx, 3, handler);
        setReg(ctx, 5, g.ld32(dec));
        call(rdram, ctx, runtime, g.ld32(handler), {dec});
        return ret(ctx, 0);
    }
    default:
        return ret(ctx, read());
    }
}
} // namespace fn_002075f0

// ===== 0x2076F8 StartDecompress_2076F8 (was 002076f8_StartDecompress_2076F8.cpp) =====
// 0x2076F8 StartDecompress(cinfo): libjpeg jpeg_start_decompress. From DSTATE_READY (0xCA) the master controller
// is made (CreateHandlers1A4_20B0E0); a buffered image goes to 0xCF and returns 1, else to DSTATE_PRELOAD (0xCB).
// In 0xCB a multi-scan file is read in (input controller +0x1B4: +0 consume_input, +0x10 has_multiple_scans) with
// the progress monitor (+8: {+0 fn, +8 pass_counter, +0x10 pass_limit}, 64-bit) told, until it ends (2) or suspends
// (returns 0); the output scan is the input scan (+0x98 = +0x90). A state other than 0xCB / 0xCC is error 0x14
// (bad state). Then OutputPassSetup_207968, whose answer is returned.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_002076f8 {
PS2X_DECOMP(0x2076F8, StartDecompress, ps2x_decomp::Calls)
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

    if (g.ld32(cinfo + 0x14u) == 0xCAu)
    {
        call(rdram, ctx, runtime, 0x20B0E0u, {cinfo}); // jinit_master_decompress
        if (g.ld32(cinfo + 0x40u) != 0)
        {
            g.st32(cinfo + 0x14u, 0xCFu);
            ret(ctx, 1u);
            return;
        }
        g.st32(cinfo + 0x14u, 0xCBu);
    }

    const uint32_t state = g.ld32(cinfo + 0x14u);
    if (state == 0xCBu)
    {
        if (g.ld32(g.ld32(cinfo + 0x1B4u) + 0x10u) != 0)
        {
            uint32_t progress = g.ld32(cinfo + 8u);
            for (;;)
            {
                if (progress != 0)
                    call(rdram, ctx, runtime, g.ld32(progress), {cinfo}); // progress_monitor
                const uint32_t input = g.ld32(cinfo + 0x1B4u);
                const uint32_t fn = g.ld32(input);
                setReg(ctx, 3, input);
                const uint32_t code = call(rdram, ctx, runtime, fn, {cinfo}); // consume_input
                if (code == 0) // suspended
                {
                    ret(ctx, 0u);
                    return;
                }
                if (code == 2) // reached EOI
                    break;
                progress = g.ld32(cinfo + 8u);
                if (progress != 0 && (code == 3u || code == 1u))
                {
                    const uint64_t counter = g.ld64(progress + 8u) + 1u;
                    g.st64(progress + 8u, counter);
                    const uint32_t p = g.ld32(cinfo + 8u);
                    const uint64_t limit = g.ld64(p + 0x10u);
                    if (!(static_cast<int64_t>(counter) < static_cast<int64_t>(limit)))
                        g.st64(p + 0x10u, limit + static_cast<uint64_t>(g.ld32(cinfo + 0x140u)));
                    progress = g.ld32(cinfo + 8u);
                }
            }
        }
        g.st32(cinfo + 0x98u, g.ld32(cinfo + 0x90u));
    }
    else if (state != 0xCCu)
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x14u);
        const uint32_t err2 = g.ld32(cinfo);
        setReg(ctx, 5, err2);
        g.st32(err2 + 0x18u, g.ld32(cinfo + 0x14u));
        const uint32_t e = g.ld32(cinfo);
        setReg(ctx, 3, e);
        call(rdram, ctx, runtime, g.ld32(e), {cinfo});
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x207968u, {cinfo})), retVoid(ctx)); // OutputPassSetup_207968
}
} // namespace fn_002076f8

// ===== 0x207858 WriteScanlines_207858 (was 00207858_WriteScanlines_207858.cpp) =====
// 0x207858 WriteScanlines(cinfo, lines, count): the JPEG compressor's write_scanlines. Outside state 0xCD it is a
// bad-state error (code 0x14, the state) through the error manager (+0, its first callback). With all rows written
// (next row +0x8C not below the height +0x74) it warns (code 0x7B, the error manager's +4 callback with -1) and
// returns 0. Otherwise the progress monitor (+8) gets the row and the height (64-bit, at +8 / +0x10) and its
// callback runs, then the main controller (+0x1A8)'s +4 callback(cinfo, lines, &done, count) writes them; the next
// row moves on by what was done. Returns that.
#include "ps2x_decomp.h"
namespace fn_00207858 {
PS2X_DECOMP(0x207858, WriteScanlines, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), lines = arg(ctx, 1), count = arg(ctx, 2);
    const Frame frame(ctx, 0x50);

    if (g.ld32(cinfo + 0x14u) != 0xCDu)
    {
        g.st32(g.ld32(cinfo) + 0x14u, 0x14u);
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0x14u));
        const uint32_t err = g.ld32(cinfo);
        setReg(ctx, 3, err);
        setReg(ctx, 5, g.ld32(cinfo));
        call(rdram, ctx, runtime, g.ld32(err), {cinfo});
    }
    const uint32_t row = g.ld32(cinfo + 0x8Cu);
    if (!(row < g.ld32(cinfo + 0x74u)))
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x7Bu);
        const uint32_t fn = g.ld32(g.ld32(cinfo) + 4u);
        setReg(ctx, 3, fn);
        setReg(ctx, 6, err);
        call(rdram, ctx, runtime, fn, {cinfo, 0xFFFFFFFFu});
        return ret(ctx, 0);
    }
    const uint32_t progress = g.ld32(cinfo + 8u);
    if (progress != 0)
    {
        g.st64(progress + 8u, row);
        g.st64(g.ld32(cinfo + 8u) + 0x10u, g.ld32(cinfo + 0x74u));
        const uint32_t monitor = g.ld32(cinfo + 8u);
        setReg(ctx, 3, monitor);
        setReg(ctx, 5, g.ld32(cinfo + 8u));
        call(rdram, ctx, runtime, g.ld32(monitor), {cinfo});
    }
    const uint32_t done = frame.at(0);
    g.st32(done, 0);
    const uint32_t main = g.ld32(cinfo + 0x1A8u);
    setReg(ctx, 3, main);
    call(rdram, ctx, runtime, g.ld32(main + 4u), {cinfo, lines, done, count});
    const uint32_t written = g.ld32(done);
    g.st32(cinfo + 0x8Cu, g.ld32(cinfo + 0x8Cu) + written);
    ret(ctx, written);
}
} // namespace fn_00207858

// ===== 0x207968 OutputPassSetup_207968 (was 00207968_OutputPassSetup_207968.cpp) =====
// 0x207968 OutputPassSetup(cinfo): libjpeg's output_pass_setup. Out of state 0xCC the master (+0x1A4) prepares the
// pass (its first callback), the state becomes 0xCC and the output row (+0x8C) 0. Then while the master is in a
// dummy pass (+8): rows are crunched (progress monitor +8 told of row / height, the main controller +0x1A8's +4
// callback(cinfo, 0, &row, 0)) until all of them (+0x74) are done, returning 0 when a call makes no progress; then
// the master ends the pass (+4) and prepares the next (first callback), the row back to 0. Then the state is 0xCD,
// or 0xCE in buffered-image mode (+0x44). Returns 1.
#include "ps2x_decomp.h"
namespace fn_00207968 {
PS2X_DECOMP(0x207968, OutputPassSetup, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const auto masterCall = [&](uint32_t off) {
        const uint32_t master = g.ld32(cinfo + 0x1A4u);
        const uint32_t fn = g.ld32(master + off);
        setReg(ctx, 3, master);
        call(rdram, ctx, runtime, fn, {cinfo});
    };

    if (g.ld32(cinfo + 0x14u) != 0xCCu)
    {
        const uint32_t master = g.ld32(cinfo + 0x1A4u);
        setReg(ctx, 3, master);
        call(rdram, ctx, runtime, g.ld32(master), {cinfo});
        g.st32(cinfo + 0x14u, 0xCCu);
        g.st32(cinfo + 0x8Cu, 0);
    }
    while (g.ld32(g.ld32(cinfo + 0x1A4u) + 8u) != 0)
    {
        while (g.ld32(cinfo + 0x8Cu) < g.ld32(cinfo + 0x74u))
        {
            const uint32_t progress = g.ld32(cinfo + 8u);
            if (progress != 0)
            {
                g.st64(progress + 8u, g.ld32(cinfo + 0x8Cu));
                g.st64(g.ld32(cinfo + 8u) + 0x10u, g.ld32(cinfo + 0x74u));
                const uint32_t p = g.ld32(cinfo + 8u);
                setReg(ctx, 3, p);
                setReg(ctx, 5, g.ld32(cinfo + 8u));
                call(rdram, ctx, runtime, g.ld32(p), {cinfo});
            }
            const uint32_t main = g.ld32(cinfo + 0x1A8u);
            const uint32_t before = g.ld32(cinfo + 0x8Cu);
            const uint32_t fn = g.ld32(main + 4u);
            setReg(ctx, 3, fn);
            call(rdram, ctx, runtime, fn, {cinfo, 0u, cinfo + 0x8Cu, 0u});
            if (g.ld32(cinfo + 0x8Cu) == before)
                return ret(ctx, 0);
        }
        masterCall(4u);
        masterCall(0u);
        g.st32(cinfo + 0x8Cu, 0);
    }
    g.st32(cinfo + 0x14u, g.ld32(cinfo + 0x44u) != 0 ? 0xCEu : 0xCDu);
    ret(ctx, 1);
}
} // namespace fn_00207968

// ===== 0x207A88 InitialSetup_207A88 (was 00207a88_InitialSetup_207A88.cpp) =====
// 0x207A88 InitialSetup(cinfo): libjpeg jdinput initial_setup. Checks the image size (at most 65500), the sample
// precision (8) and the component count (at most 10), finds the largest sampling factors (each 1-4), then gives every
// component its scaled size (8), sizes in blocks and samples (rounded up through muldi3 0x1F9390 and
// jdiv_round_up 0x212180), needed flag and no quant table; sets the iMCU row count and whether the input has
// several scans. Errors go to the error manager's error_exit (cinfo +0: +0x14 code, +0x18 / +0x1C values).
#include "ps2x_decomp.h"
namespace fn_00207a88 {
PS2X_DECOMP(0x207A88, InitialSetup, ps2x_decomp::Calls)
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
    const auto errorExit = [&]() {
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo}); // a1 and the rest as the game left them
    };
    const auto fail = [&](uint32_t code) { g.st32(g.ld32(cinfo) + 0x14u, code); };

    const uint32_t maxDim = 0xFFDC; // JPEG_MAX_DIMENSION 65500
    setReg(ctx, 6, maxDim);
    if (g.ld32(cinfo + 0x20u) > maxDim || g.ld32(cinfo + 0x1Cu) > maxDim)
    {
        setReg(ctx, 5, g.ld32(cinfo));
        fail(0x29); // JERR_IMAGE_TOO_BIG
        g.st32(g.ld32(cinfo) + 0x18u, maxDim);
        errorExit();
    }
    if (g.ld32(cinfo + 0xD4u) != 8)
    {
        fail(0xF); // JERR_BAD_PRECISION
        setReg(ctx, 5, g.ld32(cinfo));
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0xD4u));
        errorExit();
    }
    if (static_cast<int32_t>(g.ld32(cinfo + 0x24u)) >= 11)
    {
        fail(0x1A); // JERR_COMPONENT_COUNT
        setReg(ctx, 5, g.ld32(cinfo));
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0x24u));
        g.st32(g.ld32(cinfo) + 0x1Cu, 10);
        setReg(ctx, 6, 10);
        errorExit();
    }

    g.st32(cinfo + 0x138u, 1);
    g.st32(cinfo + 0x134u, 1);
    if (static_cast<int32_t>(g.ld32(cinfo + 0x24u)) > 0)
    {
        uint32_t comp = g.ld32(cinfo + 0xD8u);
        int32_t ci = 0;
        bool more;
        do
        {
            const int32_t v = static_cast<int32_t>(g.ld32(comp + 0xCu));
            if (g.ld32(comp + 8u) - 1u >= 4u || v <= 0 || v >= 5)
            {
                fail(0x12); // JERR_BAD_SAMPLING
                errorExit();
            }
            ++ci;
            const int32_t h = static_cast<int32_t>(g.ld32(comp + 8u));
            const int32_t maxH = static_cast<int32_t>(g.ld32(cinfo + 0x134u));
            const int32_t maxV = static_cast<int32_t>(g.ld32(cinfo + 0x138u));
            g.st32(cinfo + 0x134u, static_cast<uint32_t>(h < maxH ? maxH : h));
            more = ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u));
            const int32_t vs = static_cast<int32_t>(g.ld32(comp + 0xCu));
            comp += 0x54u;
            g.st32(cinfo + 0x138u, static_cast<uint32_t>(vs < maxV ? maxV : vs));
            setReg(ctx, 4, static_cast<uint32_t>(maxH));
            setReg(ctx, 5, more ? 1u : 0u);
            setReg(ctx, 6, static_cast<uint32_t>(maxV));
        } while (more);
    }

    // jdiv_round_up(dim * factor, max * scale): the product through muldi3 (dim zero-extended)
    const auto muldi3 = [&](uint32_t dimOff, uint32_t factor) {
        setReg64(ctx, 4, g.ld32(cinfo + dimOff));
        setReg(ctx, 5, factor);
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return reg64(ctx, 2);
    };
    const auto divRoundUp = [&](uint64_t a, uint32_t b) {
        setReg64(ctx, 4, a);
        setReg(ctx, 5, b);
        call(rdram, ctx, runtime, 0x212180u, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    g.st32(cinfo + 0x13Cu, 8);
    if (static_cast<int32_t>(g.ld32(cinfo + 0x24u)) > 0)
    {
        uint32_t comp = g.ld32(cinfo + 0xD8u);
        int32_t ci = 0;
        do
        {
            g.st32(comp + 0x24u, 8);
            ++ci;
            uint64_t p = muldi3(0x1Cu, g.ld32(comp + 8u));
            g.st32(comp + 0x1Cu, divRoundUp(p, g.ld32(cinfo + 0x134u) << 3));
            p = muldi3(0x20u, g.ld32(comp + 0xCu));
            g.st32(comp + 0x20u, divRoundUp(p, g.ld32(cinfo + 0x138u) << 3));
            p = muldi3(0x1Cu, g.ld32(comp + 8u));
            g.st32(comp + 0x28u, divRoundUp(p, g.ld32(cinfo + 0x134u)));
            p = muldi3(0x20u, g.ld32(comp + 0xCu));
            g.st32(comp + 0x2Cu, divRoundUp(p, g.ld32(cinfo + 0x138u)));
            g.st32(comp + 0x30u, 1);
            g.st32(comp + 0x4Cu, 0);
            comp += 0x54u;
        } while (ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)));
    }
    g.st32(cinfo + 0x140u, divRoundUp(g.ld32(cinfo + 0x20u), g.ld32(cinfo + 0x138u) << 3));

    const uint32_t inputctl = g.ld32(cinfo + 0x1B4u);
    if (static_cast<int32_t>(g.ld32(cinfo + 0x148u)) < static_cast<int32_t>(g.ld32(cinfo + 0x24u)) ||
        g.ld32(cinfo + 0xDCu) != 0)
    {
        g.st32(inputctl + 0x10u, 1);
        return ret(ctx, 1u);
    }
    g.st32(inputctl + 0x10u, 0);
    ret(ctx, inputctl);
}
} // namespace fn_00207a88

// ===== 0x207D58 PerScanSetup_207D58 (was 00207d58_PerScanSetup_207D58.cpp) =====
// 0x207D58 PerScanSetup(cinfo): libjpeg jdinput per_scan_setup. One component in the scan: an MCU is one block,
// the scan is the component's blocks (+0x1C / +0x20), last_row_height is the height in blocks mod v_samp_factor
// (or all of it). Several (1-4, else error 0x1A, JERR_COMPONENT_COUNT): MCUs per row / rows from the image size
// over the largest sampling factors times 8 (jdiv_round_up 0x212180), each component's MCU of h x v blocks with its
// last column / row sizes, and the MCU's block membership list (+0x168, more than 10 is error 0xD,
// JERR_BAD_MCU_SIZE). Returns what the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_00207d58 {
PS2X_DECOMP(0x207D58, PerScanSetup, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{17, 0x50}, {16, 0x60}, {18, 0x40}, {19, 0x30}, {20, 0x20}, {21, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    // PS2RECOMP-QUIRK: divu by 0 leaves lo all ones and the dividend in hi, and the game's break 7 goes to
    // handleBreak and the game keeps going (so the remainder used is the dividend); on the PS2 the break traps.
    const auto remU = [&](uint32_t a, uint32_t b) { // divu, then mfhi
        if (b == 0)
        {
            ctx->lo = 0xFFFFFFFFFFFFFFFFull;
            ctx->hi = sext(a);
            return a;
        }
        ctx->lo = sext(a / b);
        ctx->hi = sext(a % b);
        return a % b;
    };
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto error = [&](uint32_t code) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo}); // error_exit
    };

    const uint32_t nc = g.ld32(cinfo + 0x148u);
    setReg(ctx, 6, nc); // the game keeps the count in a2
    if (nc == 1u)
    {
        const uint32_t comp = g.ld32(cinfo + 0x14Cu);
        g.st32(cinfo + 0x15Cu, g.ld32(comp + 0x1Cu)); // MCUs_per_row = width_in_blocks
        g.st32(cinfo + 0x160u, g.ld32(comp + 0x20u)); // MCU_rows_in_scan = height_in_blocks
        g.st32(comp + 0x34u, 1u); // MCU_width
        const uint32_t vSamp = g.ld32(comp + 0xCu), height = g.ld32(comp + 0x20u);
        g.st32(comp + 0x38u, 1u); // MCU_height
        g.st32(comp + 0x40u, g.ld32(comp + 0x24u)); // MCU_sample_width = DCT_scaled_size
        g.st32(comp + 0x3Cu, 1u); // MCU_blocks
        g.st32(comp + 0x44u, 1u); // last_col_width
        const uint32_t tmp = remU(height, vSamp);
        if (vSamp == 0)
            runtime->handleBreak(rdram, ctx); // break 0, 7
        g.st32(comp + 0x48u, tmp != 0 ? tmp : vSamp); // last_row_height
        g.st32(cinfo + 0x164u, 1u); // blocks_in_MCU
        g.st32(cinfo + 0x168u, 0u); // MCU_membership[0]
        return ret(ctx, height);
    }
    if (nc - 1u >= 4u)
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x1Au); // JERR_COMPONENT_COUNT
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0x148u));
        g.st32(g.ld32(cinfo) + 0x1Cu, 4u); // MAX_COMPS_IN_SCAN
        setReg(ctx, 6, 4u);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo, g.ld32(cinfo)}); // error_exit
    }
    const auto roundUp = [&](uint32_t a, uint32_t b) {
        setReg64(ctx, 4, a); // lwu: zero-extended
        setReg(ctx, 5, b);
        call(rdram, ctx, runtime, 0x212180u, {}); // jdiv_round_up
        return reg(ctx, 2);
    };
    g.st32(cinfo + 0x15Cu, roundUp(g.ld32(cinfo + 0x1Cu), g.ld32(cinfo + 0x134u) << 3)); // max_h_samp_factor * DCTSIZE
    const uint32_t rows = roundUp(g.ld32(cinfo + 0x20u), g.ld32(cinfo + 0x138u) << 3);
    g.st32(cinfo + 0x160u, rows);
    g.st32(cinfo + 0x164u, 0u);
    if (static_cast<int32_t>(g.ld32(cinfo + 0x148u)) <= 0)
        return ret(ctx, rows);
    int32_t ci = 0;
    for (; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
    {
        const uint32_t comp = g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u);
        const uint32_t h = g.ld32(comp + 8u), v = g.ld32(comp + 0xCu), scaled = g.ld32(comp + 0x24u);
        const uint32_t width = g.ld32(comp + 0x1Cu);
        const uint32_t blocks = mult(h, v);
        const uint32_t sampleWidth = mult(h, scaled);
        g.st32(comp + 0x34u, h);
        const uint32_t colRem = remU(width, h);
        g.st32(comp + 0x38u, v);
        g.st32(comp + 0x3Cu, blocks);
        g.st32(comp + 0x40u, sampleWidth);
        if (h == 0)
            runtime->handleBreak(rdram, ctx); // break 0, 7
        const uint32_t rowRem = remU(g.ld32(comp + 0x20u), v); // no break check here in the game
        g.st32(comp + 0x44u, colRem != 0 ? colRem : h);
        g.st32(comp + 0x48u, rowRem != 0 ? rowRem : v);
        int32_t n = static_cast<int32_t>(blocks);
        if (static_cast<int32_t>(g.ld32(cinfo + 0x164u) + blocks) >= 11)
        {
            setReg(ctx, 5, rowRem); // the remainders and the component, still in a1 / a2 / a3
            setReg(ctx, 6, colRem);
            setReg(ctx, 7, comp);
            error(0xDu); // JERR_BAD_MCU_SIZE
        }
        for (; n > 0; --n)
        {
            const uint32_t at = g.ld32(cinfo + 0x164u);
            g.st32(cinfo + 0x168u + at * 4u, static_cast<uint32_t>(ci));
            g.st32(cinfo + 0x164u, at + 1u);
        }
    }
    ret(ctx, static_cast<uint32_t>(ci) * 4u);
}
} // namespace fn_00207d58

// ===== 0x207F80 StartInputPass_207F80 (was 00207f80_StartInputPass_207F80.cpp) =====
// 0x207F80 StartInputPass(cinfo): libjpeg jdinput start_input_pass. per_scan_setup (0x207D58), then latch_quant_tables:
// each scan component (+0x148 of them at +0x14C) without a saved table (+0x4C) gets a 0x84-byte copy of its
// quantization table (+0x10 indexes cinfo +0xA4; a missing one is error 0x34, JERR_NO_QUANT_TABLE). Then the
// entropy decoder's and the coefficient controller's start passes, and the input controller consumes through the
// coefficient controller's consume_data. Returns what the game leaves in v0 (consume_data).
#include "ps2x_decomp.h"
namespace fn_00207f80 {
PS2X_DECOMP(0x207F80, StartInputPass, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    const int saves[8][2] = {{17, 0x70}, {18, 0x60}, {16, 0x80}, {19, 0x50}, {20, 0x40}, {21, 0x30}, {22, 0x20}, {23, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    call(rdram, ctx, runtime, 0x207D58u, {cinfo}); // per_scan_setup
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
    {
        const uint32_t comp = g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u);
        setReg(ctx, 6, static_cast<uint32_t>(ci + 1)); // the game counts in a2
        if (g.ld32(comp + 0x4Cu) != 0) // quant_table saved already
            continue;
        const uint32_t qtblno = g.ld32(comp + 0x10u);
        if (qtblno >= 4u || g.ld32(cinfo + 0xA4u + qtblno * 4u) == 0)
        {
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x14u, 0x34u); // JERR_NO_QUANT_TABLE
            g.st32(g.ld32(cinfo) + 0x18u, qtblno);
            setReg(ctx, 3, g.ld32(cinfo));
            call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo}); // error_exit
        }
        const uint32_t qtbl = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {cinfo, 1u, 0x84u}); // alloc_small
        const uint32_t src = g.ld32(cinfo + 0xA4u + qtblno * 4u);
        // a 0x84-byte copy, 32 bytes at a time (ldl / ldr when either side is not 8-aligned), then the last word
        const bool aligned = ((src | qtbl) & 7u) == 0;
        uint64_t w[4] = {};
        for (uint32_t k = 0; k < 0x80u; k += 0x20u)
        {
            for (uint32_t q = 0; q < 4; ++q)
                w[q] = aligned ? g.ld64(src + k + q * 8u) : g.ldu64(src + k + q * 8u);
            for (uint32_t q = 0; q < 4; ++q)
                aligned ? g.st64(qtbl + k + q * 8u, w[q]) : g.stu64(qtbl + k + q * 8u, w[q]);
        }
        g.st32(qtbl + 0x80u, g.ld32(src + 0x80u));
        setReg(ctx, 4, qtbl + 0x80u);
        setReg(ctx, 5, qtbl);
        setReg(ctx, 6, static_cast<uint32_t>(ci + 1));
        for (int q = 0; q < 4; ++q)
            setReg64(ctx, 7 + q, w[q]); // a3, t0, t1, t2: the last 32 bytes
        g.st32(comp + 0x4Cu, qtbl);
    }
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1BCu)), {cinfo}); // entropy start_pass
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1ACu)), {cinfo}); // coef start_input_pass
    const uint32_t consume = g.ld32(g.ld32(cinfo + 0x1ACu) + 4u);
    g.st32(g.ld32(cinfo + 0x1B4u), consume); // inputctl consume_input
    ret(ctx, consume);
}
} // namespace fn_00207f80

// ===== 0x208168 CreateState1B4 (was 00208168_CreateState1B4.cpp) =====
// 0x208168 CreateState1B4(obj): s = obj's allocator (first function of the table at obj+4) called with (obj, 0,
// 0x1C); obj+0x1B4 = s, s {+0 0x2081E0, +4 0x208318, +8 0x207F80, +0xC 0x208300, +0x10 0, +0x14 0, +0x18 1}.
// Returns s.
#include "ps2x_decomp.h"
namespace fn_00208168 {
PS2X_DECOMP(0x208168, CreateState1B4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0);
    const uint32_t table = g.ld32(obj + 4u);
    const uint32_t allocFn = g.ld32(table);
    setReg(ctx, 3, table);
    setReg(ctx, 2, allocFn);
    const uint32_t state = call(rdram, ctx, runtime, allocFn, {obj, 0u, 0x1Cu});
    g.st32(obj + 0x1B4u, state);
    g.st32(state + 0x0u, 0x2081E0u);
    g.st32(state + 0x18u, 1);
    g.st32(state + 0x4u, 0x208318u);
    g.st32(state + 0x8u, 0x207F80u);
    g.st32(state + 0xCu, 0x208300u);
    g.st32(state + 0x10u, 0);
    g.st32(state + 0x14u, 0);
    setReg(ctx, 3, 1);
    setReg(ctx, 4, 0x2081E0u);
    setReg(ctx, 5, 0x208318u);
    setReg(ctx, 6, 0x207F80u);
    setReg(ctx, 7, 0x208300u);
    ret(ctx, state);
}
} // namespace fn_00208168

// ===== 0x2081E0 ConsumeMarkers_2081E0 (was 002081e0_ConsumeMarkers_2081E0.cpp) =====
// 0x2081E0 ConsumeMarkers(cinfo): libjpeg's consume_markers (input controller +0x1B4: {+0x10 has multiple scans,
// +0x14 end of image reached, +0x18 in headers}). After the end of the image: 2. Otherwise the marker reader
// (+0x1B8's +4 callback) runs. At a start of scan (1): the first one finishes the header setup (0x207A88,
// initial_setup) and leaves header mode; a later one without multiple scans is an error (code 0x23), then the input
// pass starts (0x207F80). At the end of the image (2): marked reached; in header mode a frame without a scan (marker
// +0x10 saw SOF) is an error (code 0x3B); otherwise the output scan number (+0x98) is kept at most the input one
// (+0x90). Returns what the reader returned.
#include "ps2x_decomp.h"
namespace fn_002081e0 {
PS2X_DECOMP(0x2081E0, ConsumeMarkers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const auto error = [&](uint32_t code) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        const uint32_t fn = g.ld32(g.ld32(cinfo));
        setReg(ctx, 3, fn);
        setReg(ctx, 5, err);
        call(rdram, ctx, runtime, fn, {cinfo});
    };

    const uint32_t input = g.ld32(cinfo + 0x1B4u);
    if (g.ld32(input + 0x14u) != 0)
        return ret(ctx, 2);
    const uint32_t marker = g.ld32(cinfo + 0x1B8u);
    const uint32_t read = g.ld32(marker + 4u);
    setReg(ctx, 3, marker);
    const uint32_t result = call(rdram, ctx, runtime, read, {cinfo});
    if (result == 1)
    {
        if (g.ld32(input + 0x18u) != 0)
        {
            call(rdram, ctx, runtime, 0x207A88u, {cinfo}); // initial_setup
            g.st32(input + 0x18u, 0);
        }
        else
        {
            if (g.ld32(input + 0x10u) == 0)
                error(0x23u);
            call(rdram, ctx, runtime, 0x207F80u, {cinfo}); // start_input_pass
        }
    }
    else if (result == 2)
    {
        g.st32(input + 0x14u, 1);
        if (g.ld32(input + 0x18u) != 0)
        {
            if (g.ld32(g.ld32(cinfo + 0x1B8u) + 0x10u) != 0)
                error(0x3Bu);
        }
        else
        {
            const int32_t inScan = static_cast<int32_t>(g.ld32(cinfo + 0x90u));
            if (inScan < static_cast<int32_t>(g.ld32(cinfo + 0x98u)))
                g.st32(cinfo + 0x98u, static_cast<uint32_t>(inScan));
        }
    }
    ret(ctx, result);
}
} // namespace fn_002081e0

// ===== 0x208300 SetHandler2081E0 (was 00208300_SetHandler2081E0.cpp) =====
// 0x208300 SetHandler2081E0(obj): the word at (word obj+0x1B4) = 0x2081E0 (also left in v0).
#include "ps2x_decomp.h"
namespace fn_00208300 {
PS2X_DECOMP(0x208300, SetHandler2081E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t target = ld32(rdram, arg(ctx, 0) + 0x1B4u);
    st32(rdram, target, 0x2081E0u);
    setReg(ctx, 3, target);
    ret(ctx, 0x2081E0u);
}
} // namespace fn_00208300

// ===== 0x208318 Restart1B4 (was 00208318_Restart1B4.cpp) =====
// 0x208318 Restart1B4(obj): with s = word obj+0x1B4: s {+0x18 1, +0 0x2081E0, +0x10 0, +0x14 0}; then obj's
// virtual function at vtable+0x10 (vtable = word obj+0) with (obj, 1), the first function of the table at obj+0x1B8
// with (obj, table), and obj+0xA0 = 0.
#include "ps2x_decomp.h"
namespace fn_00208318 {
PS2X_DECOMP(0x208318, Restart1B4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t state = ld32(rdram, obj + 0x1B4u);
    st32(rdram, state + 0x18u, 1);
    st32(rdram, state, 0x2081E0u);
    st32(rdram, state + 0x10u, 0);
    st32(rdram, state + 0x14u, 0);
    const uint32_t vtable = ld32(rdram, obj);
    const uint32_t fn = ld32(rdram, vtable + 0x10u);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, fn);
    call(rdram, ctx, runtime, fn, {obj, 1u});
    const uint32_t table = ld32(rdram, obj + 0x1B8u);
    const uint32_t first = ld32(rdram, table);
    setReg(ctx, 2, first);
    call(rdram, ctx, runtime, first, {obj, table});
    st32(rdram, obj + 0xA0u, 0);
    retVoid(ctx);
}
} // namespace fn_00208318

// ===== 0x208380 GetSof_208380 (was 00208380_GetSof_208380.cpp) =====
// 0x208380 GetSof(cinfo, is_prog, is_arith): libjpeg jdmarker get_sof. Stores the two flags, reads the length,
// precision, height, width and component count (traced, JTRC_SOF); a second SOF is JERR_SOF_DUPLICATE, a zero size
// or component count JERR_EMPTY_IMAGE, and a length that is not 8 + 3 per component JERR_BAD_LENGTH. The component
// table is allocated (alloc_small, JPOOL_IMAGE, 0x54 each) unless there is one, then each component's id, sampling
// factors and quant table are read (traced, JTRC_SOF_COMPONENT). Marks the SOF as seen and saves the source position
// back; returns 1, or 0 straight away when the source ran dry.
#include "ps2x_decomp.h"
namespace fn_00208380 {
PS2X_DECOMP(0x208380, GetSof, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{18, 0x40}, {16, 0x60}, {17, 0x50}, {20, 0x20}, {21, 0x10}, {19, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t next = g.ld32(src), left = g.ld32(src + 4u);
    g.st32(cinfo + 0xDCu, arg(ctx, 1)); // progressive_mode
    g.st32(cinfo + 0xE0u, arg(ctx, 2)); // arith_code
    const auto inputByte = [&](uint32_t &out) {
        if (left == 0)
        {
            setReg64(ctx, 4, cinfo64);
            call(rdram, ctx, runtime, g.ld32(src + 0xCu), {}); // fill_input_buffer
            if (reg64(ctx, 2) == 0)
                return false;
            next = g.ld32(src);
            left = g.ld32(src + 4u);
        }
        out = g.ld8(next);
        --left;
        ++next;
        return true;
    };
    const auto err = [&]() { return g.ld32(cinfo); };
    const auto errorExit = [&](uint32_t code) {
        g.st32(err() + 0x14u, code);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, err());
        call(rdram, ctx, runtime, g.ld32(err()), {});
    };
    const auto trace4 = [&](uint32_t code, uint32_t a, uint32_t b, uint32_t c, uint32_t d) { // TRACEMS4(cinfo, 1, ...)
        const uint32_t e = err();
        g.st32(e + 0x18u, a);
        g.st32(e + 0x1Cu, b);
        g.st32(e + 0x20u, c);
        g.st32(e + 0x24u, d);
        g.st32(err() + 0x14u, code);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, 1u);
        setReg(ctx, 6, e + 0x18u);
        setReg(ctx, 8, code);
        call(rdram, ctx, runtime, g.ld32(err() + 4u), {}); // emit_message
    };

    uint32_t b;
    if (!inputByte(b))
        return ret(ctx, 0u);
    int64_t length = static_cast<int32_t>(b << 8);
    if (!inputByte(b))
        return ret(ctx, 0u);
    length += b;
    if (!inputByte(b))
        return ret(ctx, 0u);
    g.st32(cinfo + 0xD4u, b); // data_precision
    if (!inputByte(b))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x20u, b << 8); // image_height
    if (!inputByte(b))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x20u, g.ld32(cinfo + 0x20u) + b);
    if (!inputByte(b))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x1Cu, b << 8); // image_width
    if (!inputByte(b))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x1Cu, g.ld32(cinfo + 0x1Cu) + b);
    if (!inputByte(b))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x24u, b); // num_components
    length -= 8;

    setReg(ctx, 7, err());
    trace4(0x64u, g.ld32(cinfo + 0x1A0u), g.ld32(cinfo + 0x1Cu), g.ld32(cinfo + 0x20u), g.ld32(cinfo + 0x24u));

    if (g.ld32(g.ld32(cinfo + 0x1B8u) + 0x10u) != 0) // marker->saw_SOF
        errorExit(0x3Au); // JERR_SOF_DUPLICATE
    if (g.ld32(cinfo + 0x20u) == 0 || g.ld32(cinfo + 0x1Cu) == 0 || static_cast<int32_t>(g.ld32(cinfo + 0x24u)) <= 0)
        errorExit(0x20u); // JERR_EMPTY_IMAGE
    if (length != static_cast<int64_t>(static_cast<int32_t>(g.ld32(cinfo + 0x24u) * 3u)))
        errorExit(0xBu); // JERR_BAD_LENGTH

    if (g.ld32(cinfo + 0xD8u) == 0) // comp_info = alloc_small(cinfo, JPOOL_IMAGE, num_components * 0x54)
    {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(g.ld32(cinfo + 0x24u))) * 0x54;
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, 1u);
        setReg(ctx, 6, static_cast<uint32_t>(p));
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {});
        g.st32(cinfo + 0xD8u, static_cast<uint32_t>(reg64(ctx, 2)));
    }

    uint32_t comp = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
    {
        g.st32(comp + 4u, static_cast<uint32_t>(ci)); // component_index
        if (!inputByte(b))
            return ret(ctx, 0u);
        g.st32(comp, b); // component_id
        if (!inputByte(b))
            return ret(ctx, 0u);
        g.st32(comp + 8u, b >> 4);   // h_samp_factor
        g.st32(comp + 0xCu, b & 0xFu); // v_samp_factor
        if (!inputByte(b))
            return ret(ctx, 0u);
        g.st32(comp + 0x10u, b); // quant_tbl_no
        setReg(ctx, 7, g.ld32(comp));
        trace4(0x65u, g.ld32(comp), g.ld32(comp + 8u), g.ld32(comp + 0xCu), g.ld32(comp + 0x10u));
    }

    g.st32(g.ld32(cinfo + 0x1B8u) + 0x10u, 1u); // saw_SOF
    g.st32(src + 4u, left);
    g.st32(src, next);
    ret(ctx, 1u);
}
} // namespace fn_00208380

// ===== 0x2087C8 GetSos_2087C8 (was 002087c8_GetSos_2087C8.cpp) =====
// 0x2087C8 GetSos(cinfo): libjpeg jdmarker get_sos. Needs an SOF first (JERR_SOS_NO_SOF), reads the length and
// the component count (traced, JTRC_SOS; JERR_BAD_LENGTH unless 1-4 and the length fits), then each component's
// id (looked up among the frame's components, JERR_BAD_COMPONENT_ID when missing) and its DC / AC table numbers,
// then Ss, Se and Ah / Al (traced). Resets the restart number and counts the scan. Returns 1, or 0 when the source
// ran dry; the source position is saved back.
#include "ps2x_decomp.h"
namespace fn_002087c8 {
PS2X_DECOMP(0x2087C8, GetSos, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{19, 0x70}, {16, 0xA0}, {17, 0x90}, {18, 0x80}, {20, 0x60},
                             {21, 0x50}, {22, 0x40}, {23, 0x30}, {30, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t next = g.ld32(src), left = g.ld32(src + 4u);
    const auto inputByte = [&](uint32_t &out) {
        if (left == 0)
        {
            setReg64(ctx, 4, cinfo64);
            call(rdram, ctx, runtime, g.ld32(src + 0xCu), {}); // fill_input_buffer
            if (reg64(ctx, 2) == 0)
                return false;
            next = g.ld32(src);
            left = g.ld32(src + 4u);
        }
        out = g.ld8(next);
        --left;
        ++next;
        return true;
    };
    const auto err = [&]() { return g.ld32(cinfo); };
    const auto errorExit = [&](uint32_t code) {
        g.st32(err() + 0x14u, code);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, err());
        call(rdram, ctx, runtime, g.ld32(err()), {});
    };
    const auto emit = [&]() { // emit_message(cinfo, 1)
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, 1u);
        call(rdram, ctx, runtime, g.ld32(err() + 4u), {});
    };

    if (g.ld32(g.ld32(cinfo + 0x1B8u) + 0x10u) == 0) // marker->saw_SOF
    {
        setReg(ctx, 5, err());
        g.st32(err() + 0x14u, 0x3Eu); // JERR_SOS_NO_SOF
        call(rdram, ctx, runtime, g.ld32(err()), {});
    }

    uint32_t hi, lo, n;
    if (!inputByte(hi) || !inputByte(lo) || !inputByte(n))
        return ret(ctx, 0u);
    const int64_t length = static_cast<int64_t>(static_cast<int32_t>(hi << 8)) + lo;
    g.st32(frame.at(0), n);
    g.st32(err() + 0x14u, 0x67u); // TRACEMS1(cinfo, 1, JTRC_SOS, n)
    g.st32(err() + 0x18u, n);
    setReg(ctx, 6, g.ld32(err() + 4u));
    emit();

    if (length != static_cast<int64_t>(static_cast<int32_t>(n * 2u + 6u)) || static_cast<int32_t>(n) <= 0 ||
        static_cast<int32_t>(n) >= 5)
        errorExit(0xBu); // JERR_BAD_LENGTH
    g.st32(cinfo + 0x148u, g.ld32(frame.at(0))); // comps_in_scan

    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(frame.at(0))); ++i)
    {
        uint32_t cc, c;
        if (!inputByte(cc) || !inputByte(c))
            return ret(ctx, 0u);
        uint32_t comp = g.ld32(cinfo + 0xD8u);
        const int32_t numComponents = static_cast<int32_t>(g.ld32(cinfo + 0x24u));
        bool found = false;
        for (int32_t ci = 0; ci < numComponents; ++ci, comp += 0x54u)
            if (cc == g.ld32(comp))
            {
                found = true;
                break;
            }
        if (!found)
        {
            g.st32(err() + 0x14u, 5u); // JERR_BAD_COMPONENT_ID
            g.st32(err() + 0x18u, cc);
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, err());
            call(rdram, ctx, runtime, g.ld32(err()), {});
        }
        g.st32(cinfo + 0x14Cu + static_cast<uint32_t>(i) * 4u, comp); // cur_comp_info[i]
        g.st32(comp + 0x14u, c >> 4);  // dc_tbl_no
        g.st32(comp + 0x18u, c & 0xFu); // ac_tbl_no
        const uint32_t e = err();
        g.st32(e + 0x18u, cc); // TRACEMS3(cinfo, 1, JTRC_SOS_COMPONENT, cc, dc, ac)
        g.st32(e + 0x1Cu, g.ld32(comp + 0x14u));
        g.st32(e + 0x20u, g.ld32(comp + 0x18u));
        g.st32(err() + 0x14u, 0x68u);
        setReg(ctx, 6, e + 0x18u);
        setReg(ctx, 7, 0x68u);
        emit();
    }

    uint32_t ss, se, c;
    if (!inputByte(ss))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x190u, ss);
    if (!inputByte(se))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x194u, se);
    if (!inputByte(c))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x198u, c >> 4);  // Ah
    g.st32(cinfo + 0x19Cu, c & 0xFu); // Al
    const uint32_t e = err();
    g.st32(e + 0x18u, g.ld32(cinfo + 0x190u)); // TRACEMS4(cinfo, 1, JTRC_SOS_PARAMS, Ss, Se, Ah, Al)
    g.st32(e + 0x1Cu, g.ld32(cinfo + 0x194u));
    g.st32(e + 0x20u, g.ld32(cinfo + 0x198u));
    g.st32(e + 0x24u, g.ld32(cinfo + 0x19Cu));
    g.st32(err() + 0x14u, 0x69u);
    setReg(ctx, 6, e + 0x18u);
    setReg(ctx, 7, e);
    setReg(ctx, 8, 0x69u);
    emit();

    g.st32(g.ld32(cinfo + 0x1B8u) + 0x14u, 0u); // next_restart_num
    g.st32(cinfo + 0x90u, g.ld32(cinfo + 0x90u) + 1u); // input_scan_number
    g.st32(src + 4u, left);
    g.st32(src, next);
    ret(ctx, 1u);
}
} // namespace fn_002087c8

// ===== 0x208BB0 GetDht_208BB0 (was 00208bb0_GetDht_208BB0.cpp) =====
// 0x208BB0 GetDht(cinfo): libjpeg jdmarker get_dht. Reads the marker length, then while more than 16 bytes are
// left: the table index (traced, JTRC_DHT), the 16 code counts (traced twice, JTRC_HUFFBITS) and the values; more
// than 256 values or more than the length is JERR_BAD_HUFF_TABLE. Index bit 0x10 picks the AC tables (cinfo +0xC4)
// over the DC ones (+0xB4); an index of 4 or more is JERR_DHT_INDEX. A missing table is made (0x21C038,
// jpeg_alloc_huff_table), then the 17 count bytes and all 256 value bytes (unread ones included) are copied in.
// A length left over is JERR_BAD_LENGTH. Over 256 values still all get read, past the 256-byte buffer into the
// saved registers, since error_exit is expected not to return. Saves the source position back; returns 1, or 0 when the source ran dry.
#include "ps2x_decomp.h"
namespace fn_00208bb0 {
PS2X_DECOMP(0x208BB0, GetDht, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0x1C0);
    const int saves[9][2] = {{17, 0x1A0}, {16, 0x1B0}, {18, 0x190}, {19, 0x180}, {20, 0x170},
                             {22, 0x150}, {23, 0x140}, {30, 0x130}, {21, 0x160}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x120), reg64(ctx, 31));
    // the saved registers come back from the frame, which a table of more than 256 values overruns (as in the game)
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x120)));
        ret(ctx, v0);
    };

    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t left = g.ld32(src + 4u), next = g.ld32(src);
    const auto inputByte = [&](uint32_t &out) {
        if (left == 0)
        {
            setReg64(ctx, 4, cinfo64);
            call(rdram, ctx, runtime, g.ld32(src + 0xCu), {}); // fill_input_buffer
            if (reg64(ctx, 2) == 0)
                return false;
            next = g.ld32(src);
            left = g.ld32(src + 4u);
        }
        out = g.ld8(next);
        --left;
        ++next;
        return true;
    };
    const auto err = [&]() { return g.ld32(cinfo); };
    const auto errorExit = [&](uint32_t code) {
        g.st32(err() + 0x14u, code);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, err());
        call(rdram, ctx, runtime, g.ld32(err()), {});
    };
    const auto emit = [&]() {
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, g.ld32(err() + 4u), {}); // emit_message
    };

    uint32_t b;
    if (!inputByte(b))
        return finish(0u);
    int64_t length = static_cast<int32_t>(b << 8);
    if (!inputByte(b))
        return finish(0u);
    length += b;
    length -= 2;

    const uint32_t bits = frame.at(0), huffval = frame.at(0x20);
    while (length >= 17)
    {
        uint32_t index;
        if (!inputByte(index))
            return finish(0u);
        g.st32(err() + 0x14u, 0x50u); // TRACEMS1(cinfo, 1, JTRC_DHT, index)
        g.st32(err() + 0x18u, index);
        setReg(ctx, 5, 1u);
        emit();

        g.st8(bits, 0u);
        int32_t count = 0;
        for (uint32_t i = 1; i < 17u; ++i)
        {
            if (!inputByte(b))
                return finish(0u);
            g.st8(bits + i, static_cast<uint8_t>(b));
            count += static_cast<int32_t>(b);
        }
        length -= 17;

        for (uint32_t half = 0; half < 2; ++half) // TRACEMS8(cinfo, 2, JTRC_HUFFBITS, bits[1..8]) then bits[9..16]
        {
            const uint32_t e = err();
            for (uint32_t k = 0; k < 8u; ++k)
                g.st32(e + 0x18u + 4u * k, g.ld8(bits + 1u + 8u * half + k));
            g.st32(err() + 0x14u, 0x56u);
            setReg(ctx, 5, 2u);
            setReg(ctx, 6, half ? 0x56u : e + 0x18u);
            setReg(ctx, 7, half ? e : g.ld8(bits + 1u));
            emit();
        }

        if (count > 256 || length < count)
            errorExit(8u); // JERR_BAD_HUFF_TABLE
        for (int32_t i = 0; i < count; ++i)
        {
            if (!inputByte(b))
                return finish(0u);
            g.st8(huffval + static_cast<uint32_t>(i), static_cast<uint8_t>(b));
        }
        length -= count;

        uint32_t slot;
        if (index & 0x10u)
        {
            index -= 0x10u;
            slot = cinfo + 0xC4u + index * 4u; // ac_huff_tbl_ptrs
        }
        else
            slot = cinfo + 0xB4u + index * 4u; // dc_huff_tbl_ptrs
        if (index >= 4u)
        {
            g.st32(err() + 0x14u, 0x1Eu); // JERR_DHT_INDEX
            g.st32(err() + 0x18u, index);
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, err());
            call(rdram, ctx, runtime, g.ld32(err()), {});
        }
        if (g.ld32(slot) == 0)
        {
            setReg64(ctx, 4, cinfo64);
            call(rdram, ctx, runtime, 0x21C038u, {}); // jpeg_alloc_huff_table
            g.st32(slot, static_cast<uint32_t>(reg64(ctx, 2)));
        }
        const uint32_t table = g.ld32(slot);
        for (uint32_t k = 0; k < 17u; ++k) // bits
            g.st8(table + k, g.ld8(bits + k));
        for (uint32_t k = 0; k < 256u; ++k) // huffval, all of it
            g.st8(table + 0x11u + k, g.ld8(huffval + k));
        // the copy loop leaves the last 32 bytes in a2 / a3 / t0 / t1
        setReg(ctx, 4, frame.at(0x120));
        setReg(ctx, 5, length < 17 ? 1u : 0u);
        for (uint32_t r = 0; r < 4u; ++r)
            setReg64(ctx, static_cast<int>(6u + r), g.ldu64(huffval + 0xE0u + 8u * r));
    }
    if (length != 0)
        errorExit(0xBu); // JERR_BAD_LENGTH
    g.st32(src + 4u, left);
    g.st32(src, next);
    finish(1u);
}
} // namespace fn_00208bb0

// ===== 0x209018 GetDqt_209018 (was 00209018_GetDqt_209018.cpp) =====
// 0x209018 GetDqt(cinfo): libjpeg jdmarker get_dqt. Reads a DQT segment's length, then table after table: a byte
// with the precision (high nibble) and the table number (low nibble), traced (JTRC_DQT); a number of 4 or more is
// an error (JERR_DQT_INDEX). The table is allocated by jpeg_alloc_quant_table 0x21C008 when missing, and its 64
// values (16-bit when the precision is set, else 8-bit) are stored in zigzag order through jpeg_natural_order
// (0x6A56B8). With trace level 2 or more each row of 8 is traced (JTRC_QUANTVALS). A length that does not come out
// even is an error (JERR_BAD_LENGTH). Returns 1, or 0 when the source ran dry; the source position is saved back.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_00209018 {
PS2X_DECOMP(0x209018, GetDqt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{19, 0x70}, {16, 0xA0}, {17, 0x90}, {18, 0x80}, {21, 0x50},
                             {22, 0x40}, {23, 0x30}, {30, 0x20}, {20, 0x60}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t naturalOrder = 0x6A56B8u;

    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t next = g.ld32(src), left = g.ld32(src + 4u);
    // INPUT_BYTE: refill through src->fill_input_buffer when empty; false when that fails
    const auto inputByte = [&](uint32_t &out) {
        if (left == 0)
        {
            setReg64(ctx, 4, cinfo64);
            call(rdram, ctx, runtime, g.ld32(src + 0xCu), {});
            if (reg64(ctx, 2) == 0)
                return false;
            next = g.ld32(src);
            left = g.ld32(src + 4u);
        }
        out = g.ld8(next);
        --left;
        ++next;
        return true;
    };
    const auto err = [&]() { return g.ld32(cinfo); };
    const auto errorExit = [&](uint32_t code) { // ERREXIT: a1 holds cinfo->err
        g.st32(err() + 0x14u, code);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, err());
        call(rdram, ctx, runtime, g.ld32(err()), {});
    };

    uint32_t hi, lo;
    if (!inputByte(hi))
        return ret(ctx, 0u);
    if (!inputByte(lo))
        return ret(ctx, 0u);
    int64_t length = static_cast<int64_t>(static_cast<int32_t>(hi << 8)) + lo - 2;

    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) blez / bgtz on the 64-bit length look at its low 32 bits
    if (br64(length) > 0)
    {
        do
        {
            uint32_t b;
            if (!inputByte(b))
                return ret(ctx, 0u);
            const uint32_t prec = static_cast<uint32_t>(static_cast<int32_t>(b) >> 4), n = b & 0xFu;
            g.st32(frame.at(0), prec);

            // TRACEMS2(cinfo, 1, JTRC_DQT, n, prec)
            g.st32(err() + 0x14u, 0x51u);
            g.st32(err() + 0x18u, n);
            g.st32(err() + 0x1Cu, prec);
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, 1u);
            call(rdram, ctx, runtime, g.ld32(err() + 4u), {}); // emit_message
            if (n >= 4)
            {
                // ERREXIT1(cinfo, JERR_DQT_INDEX, n)
                g.st32(err() + 0x14u, 0x1Fu);
                g.st32(err() + 0x18u, n);
                setReg64(ctx, 4, cinfo64);
                setReg(ctx, 5, err());
                call(rdram, ctx, runtime, g.ld32(err()), {});
            }

            const uint32_t slot = cinfo + 0xA4u + n * 4u; // quant_tbl_ptrs[n]
            if (g.ld32(slot) == 0)
            {
                setReg64(ctx, 4, cinfo64);
                call(rdram, ctx, runtime, 0x21C008u, {}); // jpeg_alloc_quant_table
                g.st32(slot, static_cast<uint32_t>(reg64(ctx, 2)));
            }
            const uint32_t table = g.ld32(slot);

            for (uint32_t i = 0; i < 64; ++i)
            {
                uint32_t value;
                if (g.ld32(frame.at(0)) != 0)
                {
                    uint32_t first, second;
                    if (!inputByte(first))
                        return ret(ctx, 0u);
                    if (!inputByte(second))
                        return ret(ctx, 0u);
                    value = (first << 8) + second;
                }
                else if (!inputByte(value))
                    return ret(ctx, 0u);
                g.st16(table + g.ld32(naturalOrder + i * 4u) * 2u, static_cast<uint16_t>(value));
            }

            if (static_cast<int32_t>(g.ld32(err() + 0x68u)) >= 2) // trace_level
            {
                uint32_t row = table;
                for (int32_t i = 0x38; i >= 0; i -= 8)
                {
                    // TRACEMS8(cinfo, 2, JTRC_QUANTVALS, quantval[i .. i + 7])
                    const uint32_t e = err();
                    for (uint32_t k = 0; k < 8; ++k)
                        g.st32(e + 0x18u + k * 4u, g.ld16(row + k * 2u));
                    g.st32(err() + 0x14u, 0x5Du);
                    setReg64(ctx, 4, cinfo64);
                    setReg(ctx, 5, 2u);
                    setReg(ctx, 6, e + 0x18u);
                    setReg(ctx, 7, e);
                    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {}); // emit_message
                    row += 16u;
                }
            }
            length -= 65;
            if (g.ld32(frame.at(0)) != 0)
                length -= 64;
        } while (static_cast<int32_t>(length) > 0);
    }

    if (length != 0)
        errorExit(0xBu); // JERR_BAD_LENGTH
    g.st32(src + 4u, left);
    g.st32(src, next);
    ret(ctx, 1u);
}
} // namespace fn_00209018

// ===== 0x209368 GetDri_209368 (was 00209368_GetDri_209368.cpp) =====
// 0x209368 GetDri(cinfo): libjpeg jdmarker get_dri. Reads the marker length (2 bytes, must be 4: else error 0xB,
// bad length) and the restart interval (2 bytes) from the source manager (+0x18: {+0 next byte, +4 bytes left, +0xC
// fill_input_buffer}), refilling when it runs dry (a failed fill returns 0, suspended), traces it (0x52, level 1),
// stores it at +0x114 and puts the source position back. Returns 1.
#include "ps2x_decomp.h"
namespace fn_00209368 {
PS2X_DECOMP(0x209368, GetDri, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[20], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);

    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t left = g.ld32(src + 4u), next = g.ld32(src);
    // one byte, refilling first when none are left; false when the fill suspends
    const auto readByte = [&](uint32_t &value) {
        if (left == 0)
        {
            const uint32_t fn = g.ld32(src + 0xCu);
            if (call(rdram, ctx, runtime, fn, {cinfo}) == 0)
                return false;
            next = g.ld32(src);
            left = g.ld32(src + 4u);
        }
        value = g.ld8(next);
        --left;
        ++next;
        return true;
    };

    uint32_t hi = 0, lo = 0;
    if (!readByte(hi) || !readByte(lo))
        return ret(ctx, 0u);
    if (((hi << 8) + lo) != 4u)
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0xBu); // JERR_BAD_LENGTH
        setReg(ctx, 5, err);
        const uint32_t fn = g.ld32(err);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {cinfo});
    }
    if (!readByte(hi) || !readByte(lo))
        return ret(ctx, 0u);
    const uint32_t interval = (hi << 8) + lo;
    g.st32(g.ld32(cinfo) + 0x14u, 0x52u); // JTRC_DRI
    g.st32(g.ld32(cinfo) + 0x18u, interval);
    const uint32_t err = g.ld32(cinfo);
    const uint32_t fn = g.ld32(err + 4u);
    setReg(ctx, 3, err);
    call(rdram, ctx, runtime, fn, {cinfo, 1u}); // emit_message(cinfo, 1)
    g.st32(cinfo + 0x114u, interval);
    g.st32(src + 4u, left);
    g.st32(src, next);
    ret(ctx, 1u);
}
} // namespace fn_00209368

// ===== 0x2094E0 ExamineApp0_2094E0 (was 002094e0_ExamineApp0_2094E0.cpp) =====
// 0x2094E0 ExamineApp0(cinfo, data, datalen, remaining): libjpeg jdmarker examine_app0. A JFIF header (14 bytes or
// more) sets saw_JFIF_marker (+0x118), the version (+0x11C / +0x11D), density unit (+0x11E) and densities (+0x120 /
// +0x122), warns about a major version other than 1 (0x77), traces it (0x57), its thumbnail size (0x5A) and a
// thumbnail length that does not match (0x58); a JFXX extension (6 bytes or more) traces its kind (0x6C / 0x6D /
// 0x6E, else 0x59); anything else traces as a plain APP0 (0x4D). Messages go through the error manager's
// emit_message (cinfo +0: +4).
#include "ps2x_decomp.h"
namespace fn_002094e0 {
PS2X_DECOMP(0x2094E0, ExamineApp0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4), datalen = reg64(ctx, 6);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64), data = arg(ctx, 1);
    int64_t totallen = static_cast<int64_t>((datalen & 0xFFFFFFFFu) + reg64(ctx, 7));
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const auto err = [&]() { return g.ld32(cinfo); };
    const auto emit = [&](uint32_t level) {
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, level);
        call(rdram, ctx, runtime, g.ld32(err() + 4u), {}); // emit_message(cinfo, level)
    };
    const auto byte = [&](uint32_t k) { return g.ld8(data + k); };

    if (datalen >= 14 && byte(0) == 'J' && byte(1) == 'F' && byte(2) == 'I' && byte(3) == 'F' && byte(4) == 0)
    {
        g.st32(cinfo + 0x118u, 1);
        const uint32_t major = byte(5);
        g.st8(cinfo + 0x11Cu, static_cast<uint8_t>(major));
        g.st8(cinfo + 0x11Du, static_cast<uint8_t>(byte(6)));
        g.st8(cinfo + 0x11Eu, static_cast<uint8_t>(byte(7)));
        g.st16(cinfo + 0x120u, static_cast<uint16_t>(byte(9) + (byte(8) << 8)));
        g.st16(cinfo + 0x122u, static_cast<uint16_t>(byte(11) + (byte(10) << 8)));
        if (major != 1)
        {
            g.st32(err() + 0x14u, 0x77); // JWRN_JFIF_MAJOR
            g.st32(err() + 0x18u, g.ld8(cinfo + 0x11Cu));
            const uint32_t e = err();
            g.st32(e + 0x1Cu, g.ld8(cinfo + 0x11Du));
            setReg(ctx, 6, e);
            emit(static_cast<uint32_t>(-1));
        }
        const uint32_t e = err();
        const uint32_t ver = g.ld8(cinfo + 0x11Cu);
        g.st32(e + 0x18u, ver);
        g.st32(e + 0x1Cu, g.ld8(cinfo + 0x11Du));
        g.st32(e + 0x20u, g.ld16(cinfo + 0x120u));
        g.st32(e + 0x24u, g.ld16(cinfo + 0x122u));
        g.st32(e + 0x28u, g.ld8(cinfo + 0x11Eu));
        g.st32(err() + 0x14u, 0x57); // JTRC_JFIF
        setReg(ctx, 6, e + 0x18u);
        setReg(ctx, 7, ver);
        setReg(ctx, 8, 0x57);
        emit(1);
        if ((byte(12) | byte(13)) != 0)
        {
            g.st32(err() + 0x14u, 0x5A); // JTRC_JFIF_THUMBNAIL
            g.st32(err() + 0x18u, byte(12));
            const uint32_t e2 = err();
            g.st32(e2 + 0x1Cu, byte(13));
            setReg(ctx, 6, e2);
            emit(1);
        }
        totallen -= 14;
        call(rdram, ctx, runtime, 0x1F9390u, {byte(12), byte(13)}); // muldi3
        const int64_t thumb = static_cast<int64_t>(reg64(ctx, 2));
        if (totallen == static_cast<int64_t>(static_cast<uint64_t>(thumb) * 3u))
            return ret(ctx, 0x58u); // v0: the code it would have traced
        const uint32_t len = static_cast<uint32_t>(totallen);
        g.st32(err() + 0x14u, 0x58); // JTRC_JFIF_BADTHUMBNAILSIZE
        g.st32(err() + 0x18u, len);
        setReg(ctx, 6, len);
        emit(1);
        return retVoid(ctx);
    }

    const uint32_t len = static_cast<uint32_t>(totallen);
    if (datalen >= 6 && byte(0) == 'J' && byte(1) == 'F' && byte(2) == 'X' && byte(3) == 'X' && byte(4) == 0)
    {
        const int32_t kind = static_cast<int32_t>(byte(5));
        uint32_t code = 0x59; // JTRC_JFIF_EXTENSION
        if (kind == 0x10)
            code = 0x6C; // JTRC_THUMB_JPEG
        else if (kind == 0x11)
            code = 0x6D; // JTRC_THUMB_PALETTE
        else if (kind == 0x13)
            code = 0x6E; // JTRC_THUMB_RGB
        g.st32(err() + 0x14u, code);
        if (code == 0x59)
        {
            g.st32(err() + 0x18u, static_cast<uint32_t>(kind));
            g.st32(err() + 0x1Cu, len);
            setReg(ctx, 6, static_cast<uint32_t>(kind));
            setReg(ctx, 7, len);
        }
        else
        {
            g.st32(err() + 0x18u, len);
            setReg(ctx, 6, len);
        }
        emit(1);
        return retVoid(ctx);
    }
    g.st32(err() + 0x14u, 0x4D); // JTRC_APP0
    g.st32(err() + 0x18u, len);
    setReg(ctx, 6, len);
    emit(1);
    retVoid(ctx);
}
} // namespace fn_002094e0

// ===== 0x2097F8 GetInterestingAppn_2097F8 (was 002097f8_GetInterestingAppn_2097F8.cpp) =====
// 0x2097F8 GetInterestingAppn(cinfo): libjpeg jdmarker get_interesting_appn, with examine_app14 inline. Reads the
// marker length and up to 14 bytes of an APP0 / APP14 marker through the source manager (cinfo +0x18: +0 next byte,
// +4 bytes left, +0xC fill_input_buffer, +0x10 skip_input_data); APP0 goes to examine_app0 (0x2094E0), APP14 is
// checked for "Adobe" (version, flags, transform traced as 0x4C; saw_Adobe_marker +0x124, Adobe_transform +0x128)
// or traced as 0x4E; other markers are an error (0x44). The rest of the marker is skipped. Returns 0 when the
// source runs dry, else 1.
#include "ps2x_decomp.h"
namespace fn_002097f8 {
PS2X_DECOMP(0x2097F8, GetInterestingAppn, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t next = g.ld32(src + 0u), left = g.ld32(src + 4u);
    // fill_input_buffer when the buffer is empty; false when the source has nothing more
    const auto ensure = [&]() {
        if (left != 0)
            return true;
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, g.ld32(src + 0xCu), {});
        if (reg64(ctx, 2) == 0)
            return false;
        next = g.ld32(src + 0u);
        left = g.ld32(src + 4u);
        return true;
    };
    const auto readByte = [&]() {
        const uint32_t b = g.ld8(next);
        --left;
        ++next;
        return b;
    };
    const auto emitMessage = [&](uint32_t code) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, 1);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {}); // emit_message(cinfo, 1)
    };

    if (!ensure())
        return ret(ctx, 0u);
    int64_t length = static_cast<int64_t>(readByte() << 8);
    if (!ensure())
        return ret(ctx, 0u);
    length = length + readByte() - 2;

    uint64_t toRead = 14; // APPN_DATA_LEN
    if (length < 14)
        toRead = length < 1 ? 0 : sext(static_cast<uint32_t>(length));
    const uint32_t b = frame.at(0);
    for (uint64_t i = 0; i < toRead; ++i)
    {
        if (!ensure())
            return ret(ctx, 0u);
        g.st8(b + static_cast<uint32_t>(i), static_cast<uint8_t>(readByte()));
    }
    length -= static_cast<int64_t>(static_cast<uint32_t>(toRead));

    const uint32_t marker = g.ld32(cinfo + 0x1A0u);
    if (marker == 0xE0) // M_APP0
    {
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, b);
        setReg64(ctx, 6, toRead);
        setReg64(ctx, 7, static_cast<uint64_t>(length));
        call(rdram, ctx, runtime, 0x2094E0u, {}); // examine_app0
    }
    else if (marker == 0xEE) // M_APP14: examine_app14
    {
        if (toRead >= 12 && g.ld8(b) == 'A' && g.ld8(b + 1u) == 'd' && g.ld8(b + 2u) == 'o' && g.ld8(b + 3u) == 'b' &&
            g.ld8(b + 4u) == 'e')
        {
            const uint32_t version = (g.ld8(b + 5u) << 8) + g.ld8(b + 6u);
            const uint32_t flags0 = (g.ld8(b + 7u) << 8) + g.ld8(b + 8u);
            const uint32_t flags1 = (g.ld8(b + 9u) << 8) + g.ld8(b + 10u);
            const uint32_t transform = g.ld8(b + 11u);
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x18u, version);
            g.st32(err + 0x1Cu, flags0);
            g.st32(err + 0x20u, flags1);
            g.st32(err + 0x24u, transform);
            setReg(ctx, 6, 0x4C);
            setReg(ctx, 7, flags1);
            emitMessage(0x4C); // JTRC_ADOBE
            g.st32(cinfo + 0x124u, 1);
            g.st8(cinfo + 0x128u, static_cast<uint8_t>(transform));
        }
        else
        {
            const uint32_t total = static_cast<uint32_t>(toRead) + static_cast<uint32_t>(length);
            g.st32(g.ld32(cinfo) + 0x14u, 0x4E);
            g.st32(g.ld32(cinfo) + 0x18u, total);
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, 1);
            setReg(ctx, 6, total);
            call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {}); // JTRC_APP14
        }
    }
    else
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x44); // JERR_UNKNOWN_MARKER
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0x1A0u));
        setReg(ctx, 5, g.ld32(cinfo));
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {}); // error_exit
    }
    g.st32(src + 4u, left);
    g.st32(src + 0u, next);
    if (length > 0)
    {
        setReg64(ctx, 4, cinfo64);
        setReg64(ctx, 5, static_cast<uint64_t>(length));
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x18u) + 0x10u), {}); // skip_input_data
    }
    ret(ctx, 1u);
}
} // namespace fn_002097f8

// ===== 0x209AD0 NextMarker_209AD0 (was 00209ad0_NextMarker_209AD0.cpp) =====
// 0x209AD0 NextMarker(cinfo): libjpeg jdmarker next_marker. Skips bytes up to an 0xFF (each one counted in the
// marker reader's discarded_bytes, +0x1B8's +0x18, with the source position saved), then any 0xFF fill bytes; a 0
// after them was a stuffed byte (2 more discarded, start again). The source manager is cinfo +0x18 ({+0 next, +4
// left, +0xC fill_input_buffer}); a fill that suspends returns 0. Discarded bytes give warning 0x74 (extraneous
// data: count, marker) and the count is cleared. The marker goes to +0x1A0 (unread_marker). Returns 1.
#include "ps2x_decomp.h"
namespace fn_00209ad0 {
PS2X_DECOMP(0x209AD0, NextMarker, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const int saves[7][2] = {{20, 0x30}, {22, 0x10}, {16, 0x70}, {17, 0x60}, {19, 0x40}, {21, 0x20}, {18, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t next = g.ld32(src), left = g.ld32(src + 4u);
    const auto readByte = [&](uint32_t &value) {
        if (left == 0)
        {
            if (call(rdram, ctx, runtime, g.ld32(src + 0xCu), {cinfo}) == 0)
                return false;
            next = g.ld32(src);
            left = g.ld32(src + 4u);
        }
        value = g.ld8(next);
        --left;
        ++next;
        return true;
    };
    const auto sync = [&] {
        g.st32(src, next);
        g.st32(src + 4u, left);
    };
    const auto discard = [&](uint32_t n) {
        const uint32_t m = g.ld32(cinfo + 0x1B8u);
        g.st32(m + 0x18u, g.ld32(m + 0x18u) + n);
    };

    uint32_t c = 0;
    for (;;)
    {
        if (!readByte(c))
            return ret(ctx, 0u);
        while (c != 0xFFu)
        {
            discard(1u);
            sync();
            if (!readByte(c))
                return ret(ctx, 0u);
        }
        do
        {
            if (!readByte(c))
                return ret(ctx, 0u);
        } while (c == 0xFFu);
        if (c != 0)
            break;
        discard(2u);
        sync();
    }

    const uint32_t discarded = g.ld32(g.ld32(cinfo + 0x1B8u) + 0x18u);
    if (discarded != 0)
    {
        g.st32(g.ld32(cinfo) + 0x14u, 0x74u); // JWRN_EXTRANEOUS_DATA
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(g.ld32(cinfo + 0x1B8u) + 0x18u));
        g.st32(g.ld32(cinfo) + 0x1Cu, c);
        const uint32_t err = g.ld32(cinfo);
        const uint32_t fn = g.ld32(err + 4u);
        setReg(ctx, 3, fn);
        setReg(ctx, 6, err);
        call(rdram, ctx, runtime, fn, {cinfo, 0xFFFFFFFFu}); // emit_message(cinfo, -1)
        g.st32(g.ld32(cinfo + 0x1B8u) + 0x18u, 0u);
    }
    g.st32(cinfo + 0x1A0u, c);
    g.st32(src + 4u, left);
    g.st32(src, next);
    ret(ctx, 1u);
}
} // namespace fn_00209ad0

// ===== 0x209C68 ReadMarkers_209C68 (was 00209c68_ReadMarkers_209C68.cpp) =====
// 0x209C68 ReadMarkers(cinfo): libjpeg jdmarker read_markers, with first_marker, get_soi and skip_variable inline.
// Reads markers until a scan starts (SOS: returns 1 when get_sos did), the image ends (EOI, traced: returns 2) or
// the source runs dry (returns 0). Before an SOI the first two bytes must be FF D8 (JERR_NO_SOI); after it markers
// come from next_marker (0x209AD0). SOF0 / SOF1 / SOF2 / SOF9 / SOF10 go to get_sof with their progressive and
// arithmetic flags, other SOFs are JERR_SOF_UNSUPPORTED; DHT, DQT, DRI and SOS go to their readers, APPn and COM to
// the marker reader's handlers (+0x20 + 4n, +0x1C); RSTn and TEM are traced (JTRC_PARMLESS_MARKER), DAC and DNL
// skipped (JTRC_MISC_MARKER, the source's skip_input_data); anything else is JERR_UNKNOWN_MARKER.
// get_soi traces JTRC_SOI, rejects a second SOI (JERR_SOI_DUPLICATE) and resets the arithmetic tables, restart
// interval, colour space and JFIF / Adobe fields.
#include "ps2x_decomp.h"
namespace fn_00209c68 {
PS2X_DECOMP(0x209C68, ReadMarkers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{17, 0x50}, {16, 0x60}, {18, 0x40}, {19, 0x30}, {20, 0x20}, {21, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto err = [&]() { return g.ld32(cinfo); };
    const auto run = [&](uint32_t fn) {
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    const auto errorExit = [&](uint32_t code, bool withMarker) {
        g.st32(err() + 0x14u, code);
        if (withMarker)
            g.st32(err() + 0x18u, g.ld32(cinfo + 0x1A0u));
        setReg(ctx, 5, err());
        run(g.ld32(err()));
    };
    const auto emit = [&](uint32_t code) { // TRACEMS(cinfo, 1, code)
        g.st32(err() + 0x14u, code);
        setReg(ctx, 5, 1u);
        setReg(ctx, 6, err());
        run(g.ld32(err() + 4u));
    };
    const auto getSof = [&](uint32_t progressive, uint32_t arith) {
        setReg(ctx, 5, progressive);
        setReg(ctx, 6, arith);
        return run(0x208380u);
    };
    const uint32_t src = g.ld32(cinfo + 0x18u);

    for (;;)
    {
        if (g.ld32(cinfo + 0x1A0u) == 0) // unread_marker
        {
            if (g.ld32(g.ld32(cinfo + 0x1B8u) + 0xCu) == 0) // !saw_SOI: first_marker
            {
                uint32_t next = g.ld32(src), left = g.ld32(src + 4u);
                uint32_t bytes[2];
                for (uint32_t &b : bytes)
                {
                    if (left == 0)
                    {
                        if (run(g.ld32(src + 0xCu)) == 0) // fill_input_buffer
                            return ret(ctx, 0u);
                        next = g.ld32(src);
                        left = g.ld32(src + 4u);
                    }
                    b = g.ld8(next);
                    --left;
                    ++next;
                }
                if (bytes[0] != 0xFFu || bytes[1] != 0xD8u)
                {
                    g.st32(err() + 0x14u, 0x35u); // JERR_NO_SOI
                    g.st32(err() + 0x18u, bytes[0]);
                    g.st32(err() + 0x1Cu, bytes[1]);
                    setReg(ctx, 5, err());
                    run(g.ld32(err()));
                }
                g.st32(cinfo + 0x1A0u, bytes[1]);
                g.st32(src + 4u, left);
                g.st32(src, next);
            }
            else if (run(0x209AD0u) == 0) // next_marker
                return ret(ctx, 0u);
        }

        const int32_t marker = static_cast<int32_t>(g.ld32(cinfo + 0x1A0u));
        uint64_t ok = 1;
        if (marker == 0xC0 || marker == 0xC1)
            ok = getSof(0u, 0u); // baseline
        else if (marker == 0xC2)
            ok = getSof(1u, 0u); // progressive
        else if (marker == 0xC9)
            ok = getSof(0u, 1u); // arithmetic
        else if (marker == 0xCA)
            ok = getSof(1u, 1u);
        else if ((marker >= 0xC3 && marker <= 0xCF && marker != 0xC4 && marker != 0xCC))
        {
            errorExit(0x3Cu, true); // JERR_SOF_UNSUPPORTED
            g.st32(cinfo + 0x1A0u, 0u);
            continue;
        }
        else if (marker == 0xD8) // get_soi
        {
            emit(0x66u); // JTRC_SOI
            if (g.ld32(g.ld32(cinfo + 0x1B8u) + 0xCu) != 0)
                errorExit(0x3Du, false); // JERR_SOI_DUPLICATE
            for (uint32_t i = 0; i < 16u; ++i)
            {
                g.st8(cinfo + 0xE4u + i, 0u); // arith_dc_L
                g.st8(cinfo + 0xF4u + i, 1u); // arith_dc_U
                g.st8(cinfo + 0x104u + i, 5u); // arith_ac_K
            }
            g.st8(cinfo + 0x11Du, 1u);   // JFIF_minor_version
            g.st16(cinfo + 0x122u, 1u);  // Y_density
            g.st32(cinfo + 0x114u, 0u);  // restart_interval
            g.st32(cinfo + 0x28u, 0u);   // jpeg_color_space = JCS_UNKNOWN
            g.st32(cinfo + 0x12Cu, 0u);  // CCIR601_sampling
            g.st32(cinfo + 0x118u, 0u);  // saw_JFIF_marker
            g.st8(cinfo + 0x11Cu, 1u);   // JFIF_major_version
            g.st8(cinfo + 0x11Eu, 0u);   // density_unit
            g.st16(cinfo + 0x120u, 1u);  // X_density
            g.st32(cinfo + 0x124u, 0u);  // saw_Adobe_marker
            g.st8(cinfo + 0x128u, 0u);   // Adobe_transform
            const uint32_t reader = g.ld32(cinfo + 0x1B8u);
            g.st32(reader + 0xCu, 1u);   // saw_SOI
            // what the reset loop leaves in the argument registers
            setReg(ctx, 5, reader);
            setReg(ctx, 6, cinfo + 0x104u);
            setReg(ctx, 7, cinfo + 0xF4u);
            setReg(ctx, 8, cinfo + 0xE4u);
            setReg(ctx, 9, 5u);
            setReg(ctx, 10, 1u);
            g.st32(cinfo + 0x1A0u, 0u);
            continue;
        }
        else if (marker == 0xDA) // SOS
        {
            if (run(0x2087C8u) == 0)
                return ret(ctx, 0u);
            g.st32(cinfo + 0x1A0u, 0u);
            return ret(ctx, 1u);
        }
        else if (marker == 0xD9) // EOI
        {
            emit(0x55u); // JTRC_EOI
            g.st32(cinfo + 0x1A0u, 0u);
            return ret(ctx, 2u);
        }
        else if (marker == 0xCC || marker == 0xDC) // DAC, DNL: skip_variable
        {
            uint32_t next = g.ld32(src), left = g.ld32(src + 4u);
            uint32_t bytes[2];
            for (uint32_t &b : bytes)
            {
                if (left == 0)
                {
                    if (run(g.ld32(src + 0xCu)) == 0)
                        return ret(ctx, 0u);
                    next = g.ld32(src);
                    left = g.ld32(src + 4u);
                }
                b = g.ld8(next);
                --left;
                ++next;
            }
            const int64_t length = static_cast<int64_t>(static_cast<int32_t>(bytes[0] << 8)) + bytes[1] - 2;
            const uint32_t e = err();
            g.st32(err() + 0x14u, 0x5Bu); // TRACEMS2(cinfo, 1, JTRC_MISC_MARKER, marker, length)
            g.st32(e + 0x18u, g.ld32(cinfo + 0x1A0u));
            g.st32(err() + 0x1Cu, static_cast<uint32_t>(length));
            setReg(ctx, 5, 1u);
            setReg(ctx, 6, err());
            setReg(ctx, 7, static_cast<uint32_t>(length));
            run(g.ld32(err() + 4u));
            g.st32(src + 4u, left);
            g.st32(src, next);
            if (length > 0)
            {
                setReg64(ctx, 5, static_cast<uint64_t>(length));
                run(g.ld32(g.ld32(cinfo + 0x18u) + 0x10u)); // skip_input_data
            }
            ok = 1;
        }
        else if (marker == 0xC4)
            ok = run(0x208BB0u); // get_dht
        else if (marker == 0xDB)
            ok = run(0x209018u); // get_dqt
        else if (marker == 0xDD)
            ok = run(0x209368u); // get_dri
        else if (marker >= 0xE0 && marker <= 0xEF) // APPn
            ok = run(g.ld32(g.ld32(cinfo + 0x1B8u) + 0x20u + static_cast<uint32_t>(marker - 0xE0) * 4u));
        else if (marker == 0xFE) // COM
            ok = run(g.ld32(g.ld32(cinfo + 0x1B8u) + 0x1Cu));
        else if (marker == 0x01 || (marker >= 0xD0 && marker <= 0xD7)) // TEM, RSTn
        {
            const uint32_t e = err();
            g.st32(e + 0x14u, 0x5Cu); // TRACEMS1(cinfo, 1, JTRC_PARMLESS_MARKER, marker)
            g.st32(err() + 0x18u, g.ld32(cinfo + 0x1A0u));
            setReg(ctx, 5, 1u);
            setReg(ctx, 6, err());
            run(g.ld32(err() + 4u));
            g.st32(cinfo + 0x1A0u, 0u);
            continue;
        }
        else
        {
            errorExit(0x44u, true); // JERR_UNKNOWN_MARKER
            g.st32(cinfo + 0x1A0u, 0u);
            continue;
        }
        if (ok == 0)
            return ret(ctx, 0u);
        g.st32(cinfo + 0x1A0u, 0u);
    }
}
} // namespace fn_00209c68

// ===== 0x20A1D8 ResyncToRestart_20A1D8 (was 0020a1d8_ResyncToRestart_20A1D8.cpp) =====
// 0x20A1D8 ResyncToRestart(cinfo, desired): libjpeg jpeg_resync_to_restart. Warns 0x79 (must resync: marker,
// desired), then decides by the unread marker (+0x1A0): below SOF0 skip it (2), not an RSTn resync here (3), the
// next RST or the one after (3), the previous two (2), else discard it (1); traces 0x61 (recovery action, level 4).
// 1 clears the unread marker and returns 1; 2 reads the next marker (NextMarker_209AD0; a suspend returns 0) and
// decides again; 3 returns 1.
#include "ps2x_decomp.h"
namespace fn_0020a1d8 {
PS2X_DECOMP(0x20A1D8, ResyncToRestart, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), desired = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{16, 0x90}, {17, 0x80}, {19, 0x60}, {20, 0x50}, {21, 0x40}, {22, 0x30}, {23, 0x20}, {30, 0x10}, {18, 0x70}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    // err->msg_code / msg_parm.i[0..1], then emit_message(cinfo, level)
    const auto message = [&](uint32_t code, uint32_t p0, uint32_t p1, uint32_t level, bool fnInV0) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        g.st32(g.ld32(cinfo) + 0x18u, p0);
        g.st32(g.ld32(cinfo) + 0x1Cu, p1);
        const uint32_t err = g.ld32(cinfo);
        const uint32_t fn = g.ld32(err + 4u);
        setReg(ctx, fnInV0 ? 2 : 3, fn);
        setReg(ctx, fnInV0 ? 3 : 2, err);
        call(rdram, ctx, runtime, fn, {cinfo, level});
    };

    int32_t marker = static_cast<int32_t>(g.ld32(cinfo + 0x1A0u));
    message(0x79u, static_cast<uint32_t>(marker), desired, 0xFFFFFFFFu, true); // JWRN_MUST_RESYNC
    const int32_t rstNext = static_cast<int32_t>(0xD0u + ((desired + 1u) & 7u));
    const int32_t rstAfter = static_cast<int32_t>(0xD0u + ((desired + 2u) & 7u));
    const int32_t rstPrev = static_cast<int32_t>(0xD0u + ((desired - 1u) & 7u));
    const int32_t rstBefore = static_cast<int32_t>(0xD0u + ((desired - 2u) & 7u));
    for (;;)
    {
        uint32_t action;
        if (marker < 0xC0)
            action = 2;
        else if (static_cast<uint32_t>(marker - 0xD0) >= 8u)
            action = 3;
        else if (marker == rstNext || marker == rstAfter)
            action = 3;
        else if (marker == rstPrev || marker == rstBefore)
            action = 2;
        else
            action = 1;
        message(0x61u, static_cast<uint32_t>(marker), action, 4u, false); // JTRC_RECOVERY_ACTION
        if (action == 1u)
        {
            g.st32(cinfo + 0x1A0u, 0u);
            return ret(ctx, 1u);
        }
        if (action == 3u)
            return ret(ctx, 1u);
        if (call(rdram, ctx, runtime, 0x209AD0u, {cinfo}) == 0) // NextMarker_209AD0
            return ret(ctx, 0u);
        marker = static_cast<int32_t>(g.ld32(cinfo + 0x1A0u));
    }
}
} // namespace fn_0020a1d8

// ===== 0x20A378 JpegInitMarkerReader (was 0020a378_JpegInitMarkerReader.cpp) =====
// 0x20A378 JpegInitMarkerReader(cinfo): libjpeg's jinit_marker_reader: allocates the 0xAC-byte marker reader
// (cinfo->mem->alloc_small, cinfo+4 method +0, pool 0) as cinfo->marker (+0x1B8) with its methods (+0
// reset_marker_reader 0x20A618, +4 read_markers 0x209C68, +8 read_restart_marker 0x20A558), process_COM
// (+0x1C) and all 16 process_APPn (+0x20..) = skip_variable 0x20A440 with 0 length limits (+0x60, +0x64..),
// APP0 and APP14 = get_interesting_appn 0x2097F8; then resets it as reset_marker_reader does. Returns the reader.
#include "ps2x_decomp.h"
namespace fn_0020a378 {
PS2X_DECOMP(0x20A378, JpegInitMarkerReader, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    constexpr uint32_t kSkipVariable = 0x20A440u, kGetInterestingAppn = 0x2097F8u;
    const uint32_t marker = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 0u, 0xACu});
    g.st32(cinfo + 0x1B8u, marker);
    g.st32(marker + 0x0u, 0x20A618u); // reset_marker_reader
    g.st32(marker + 0x4u, 0x209C68u); // read_markers
    g.st32(marker + 0x8u, 0x20A558u); // read_restart_marker
    g.st32(marker + 0x1Cu, kSkipVariable); // process_COM
    g.st32(marker + 0x60u, 0); // length_limit_COM
    for (uint32_t i = 0; i < 16; ++i)
    {
        g.st32(marker + 0x20u + i * 4u, kSkipVariable); // process_APPn[i]
        g.st32(marker + 0x64u + i * 4u, 0); // length_limit_APPn[i]
    }
    g.st32(marker + 0x58u, kGetInterestingAppn); // APP14
    g.st32(marker + 0x20u, kGetInterestingAppn); // APP0
    // reset_marker_reader
    g.st32(cinfo + 0x1A0u, 0); // unread_marker
    const uint32_t reader = g.ld32(cinfo + 0x1B8u);
    g.st32(cinfo + 0xD8u, 0); // comp_info
    g.st32(cinfo + 0x90u, 0); // input_scan_number
    g.st32(reader + 0xA4u, 0); // cur_marker
    g.st32(reader + 0xCu, 0); // saw_SOI
    g.st32(reader + 0x10u, 0); // saw_SOF
    g.st32(reader + 0x18u, 0); // discarded_bytes
    setReg(ctx, 6, marker);
    setReg(ctx, 7, kSkipVariable);
    ret(ctx, reader);
}
} // namespace fn_0020a378

// ===== 0x20A440 SkipMarker_20A440 (was 0020a440_SkipMarker_20A440.cpp) =====
// 0x20A440 SkipMarker(cinfo): libjpeg's skip_variable: reads a marker's 2-byte big-endian length from the source
// (+0x18 {+0 next byte, +4 bytes left, +0xC fill_input_buffer, +0x10 skip_input_data}; refilling when empty, and
// giving up with 0 when a refill fails), traces it (code 0x5B with the marker +0x1A0 and length - 2, the error
// manager's +4 callback at level 1), and skips the rest (skip_input_data(cinfo, length - 2) when it is above 0).
// Returns 1.
#include "ps2x_decomp.h"
namespace fn_0020a440 {
PS2X_DECOMP(0x20A440, SkipMarker, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x60);

    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t left = g.ld32(src + 4u);
    uint32_t next = g.ld32(src);
    const auto fill = [&] { return call(rdram, ctx, runtime, g.ld32(src + 0xCu), {cinfo}); };
    if (left == 0)
    {
        if (fill() == 0)
            return ret(ctx, 0);
        next = g.ld32(src);
        left = g.ld32(src + 4u);
    }
    int64_t length = static_cast<int64_t>(g.ld8(next)) << 8;
    --left;
    ++next;
    if (left == 0)
    {
        if (fill() == 0)
            return ret(ctx, 0);
        next = g.ld32(src);
        left = g.ld32(src + 4u);
    }
    length += g.ld8(next);
    --left;
    ++next;
    length -= 2;
    const uint32_t err = g.ld32(cinfo);
    g.st32(err + 0x14u, 0x5Bu);
    g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0x1A0u));
    g.st32(g.ld32(cinfo) + 0x1Cu, static_cast<uint32_t>(length));
    const uint32_t emit = g.ld32(g.ld32(cinfo) + 4u);
    setReg(ctx, 3, emit);
    setReg(ctx, 6, g.ld32(cinfo));
    setReg64(ctx, 7, sext(static_cast<uint32_t>(length)));
    call(rdram, ctx, runtime, emit, {cinfo, 1u});
    g.st32(src + 4u, left);
    g.st32(src, next);
    if (static_cast<int32_t>(length) > 0) // PS2Recomp's blez looks at the low 32 bits (the same here: a small value)
    {
        const uint32_t s = g.ld32(cinfo + 0x18u);
        setReg(ctx, 3, s);
        setReg64(ctx, 5, static_cast<uint64_t>(length));
        call(rdram, ctx, runtime, g.ld32(s + 0x10u), {cinfo});
    }
    ret(ctx, 1);
}
} // namespace fn_0020a440

// ===== 0x20A558 JpegReadRestartMarker (was 0020a558_JpegReadRestartMarker.cpp) =====
// 0x20A558 JpegReadRestartMarker(cinfo): libjpeg's read_restart_marker: gets the next marker (0x209AD0 =
// next_marker) unless one is waiting (unread_marker, +0x1A0); when it is the expected RSTn (0xD0 +
// marker->next_restart_num, cinfo->marker at +0x1B8, +0x14) it is traced (JTRC_RST 0x62, emit_message level 3) and
// used up, otherwise src->resync_to_restart (cinfo->src at +0x18, method +0x14) decides. next_restart_num then
// steps on (mod 8). Returns 1, or 0 when it must be suspended.
#include "ps2x_decomp.h"
namespace fn_0020a558 {
PS2X_DECOMP(0x20A558, JpegReadRestartMarker, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    if (g.ld32(cinfo + 0x1A0u) == 0 && call(rdram, ctx, runtime, 0x209AD0u, {}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t restartNum = g.ld32(g.ld32(cinfo + 0x1B8u) + 0x14u);
    if (g.ld32(cinfo + 0x1A0u) == 0xD0u + restartNum)
    {
        g.st32(g.ld32(cinfo) + 0x14u, 0x62u); // msg_code = JTRC_RST
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(g.ld32(cinfo + 0x1B8u) + 0x14u)); // msg_parm.i[0]
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 0x4u), {cinfo, 3u, g.ld32(cinfo)}); // emit_message (a2 = err)
        g.st32(cinfo + 0x1A0u, 0);
    }
    else if (call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x18u) + 0x14u), {cinfo, restartNum}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t marker = g.ld32(cinfo + 0x1B8u);
    g.st32(marker + 0x14u, (g.ld32(marker + 0x14u) + 1u) & 7u);
    ret(ctx, 1);
}
} // namespace fn_0020a558

// ===== 0x20A618 ResetCounters1B8 (was 0020a618_ResetCounters1B8.cpp) =====
// 0x20A618 ResetCounters1B8(obj): obj+0x1A0, +0xD8, +0x90 = 0; with s = word obj+0x1B8 (read first, returned):
// s+0xA4, +0xC, +0x10, +0x18 = 0.
#include "ps2x_decomp.h"
namespace fn_0020a618 {
PS2X_DECOMP(0x20A618, ResetCounters1B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t state = ld32(rdram, obj + 0x1B8u);
    st32(rdram, obj + 0x1A0u, 0);
    st32(rdram, obj + 0xD8u, 0);
    st32(rdram, obj + 0x90u, 0);
    st32(rdram, state + 0xA4u, 0);
    st32(rdram, state + 0xCu, 0);
    st32(rdram, state + 0x10u, 0);
    st32(rdram, state + 0x18u, 0);
    ret(ctx, state);
}
} // namespace fn_0020a618

// ===== 0x20A640 CalcOutputDimensions_20A640 (was 0020a640_CalcOutputDimensions_20A640.cpp) =====
// 0x20A640 CalcOutputDimensions(cinfo): libjpeg jdmaster jpeg_calc_output_dimensions (IDCT scaling on). Checks
// the state (JERR_BAD_STATE unless DSTATE_READY), picks the output size and min_DCT_scaled_size from the scale
// ratio (1/8, 1/4, 1/2 or 1), widens each component's DCT_scaled_size while its sampling allows, works out the
// downsampled sizes (__muldi3, jdiv_round_up 0x212180), the output colour components (RGB has 4 here, the game's
// jump table at 0x6A3F80) and rec_outbuf_height, with use_merged_upsample inline. The mult instructions leave
// their products in lo/hi as the game does.
#include "ps2x_decomp.h"
namespace fn_0020a640 {
PS2X_DECOMP(0x20A640, CalcOutputDimensions, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0x40);
    const int saves[3][2] = {{16, 0x30}, {17, 0x20}, {18, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    // mult rd, rs, rt: rd and lo get the low word, hi the high word
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<int32_t>(p);
    };
    const auto roundUp = [&](uint64_t a, uint32_t b) { // jdiv_round_up(a, b)
        setReg64(ctx, 4, a);
        setReg(ctx, 5, b);
        call(rdram, ctx, runtime, 0x212180u, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };

    if (g.ld32(cinfo + 0x14u) != 0xCAu) // global_state != DSTATE_READY
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x14u); // JERR_BAD_STATE
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0x14u));
        setReg(ctx, 5, g.ld32(cinfo));
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {}); // error_exit
    }

    const uint32_t num = g.ld32(cinfo + 0x30u), denom = g.ld32(cinfo + 0x34u);
    uint32_t minScaled;
    if (denom >= num * 8u || denom >= num * 4u || denom >= num * 2u)
    {
        const uint32_t div = denom >= num * 8u ? 8u : denom >= num * 4u ? 4u : 2u;
        g.st32(cinfo + 0x70u, roundUp(g.ld32(cinfo + 0x1Cu), div)); // output_width
        g.st32(cinfo + 0x74u, roundUp(g.ld32(cinfo + 0x20u), div)); // output_height
        minScaled = 8u / div;
    }
    else
    {
        g.st32(cinfo + 0x70u, g.ld32(cinfo + 0x1Cu));
        g.st32(cinfo + 0x74u, g.ld32(cinfo + 0x20u));
        minScaled = 8u;
    }
    g.st32(cinfo + 0x13Cu, minScaled); // min_DCT_scaled_size

    uint32_t comp = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
    {
        int32_t ssize = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu));
        if (ssize < 8)
        {
            const uint32_t h = g.ld32(comp + 8u);
            int32_t twiceH = mult(h, static_cast<uint32_t>(ssize)) << 1;
            const int32_t hLimit = mult(g.ld32(cinfo + 0x134u), static_cast<uint32_t>(ssize)); // max_h * min_DCT
            if (!(hLimit < twiceH))
            {
                const uint32_t v = g.ld32(comp + 0xCu);
                int32_t twiceV = mult(v, static_cast<uint32_t>(ssize)) << 1;
                const int32_t vLimit = mult(g.ld32(cinfo + 0x138u), static_cast<uint32_t>(ssize));
                while (!(vLimit < twiceV))
                {
                    ssize <<= 1;
                    twiceH = mult(h, static_cast<uint32_t>(ssize)) << 1;
                    if (ssize >= 8)
                        break;
                    twiceV = mult(v, static_cast<uint32_t>(ssize)) << 1;
                    if (hLimit < twiceH)
                        break;
                }
            }
        }
        g.st32(comp + 0x24u, static_cast<uint32_t>(ssize)); // DCT_scaled_size
    }

    comp = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
    {
        for (uint32_t axis = 0; axis < 2; ++axis)
        {
            const uint32_t samp = mult(g.ld32(comp + 8u + axis * 4u), g.ld32(comp + 0x24u));
            setReg64(ctx, 4, g.ld32(cinfo + 0x1Cu + axis * 4u)); // lwu
            setReg(ctx, 5, samp);
            call(rdram, ctx, runtime, 0x1F9390u, {}); // __muldi3(image size, samp * DCT_scaled_size)
            const uint64_t scaled = reg64(ctx, 2);
            g.st32(comp + 0x28u + axis * 4u, roundUp(scaled, g.ld32(cinfo + 0x134u + axis * 4u) << 3)); // downsampled
        }
    }

    const uint32_t outSpace = g.ld32(cinfo + 0x2Cu);
    static const uint32_t components[5] = {1u, 4u, 3u, 4u, 4u}; // grayscale, RGB (4 bytes), YCbCr, CMYK, YCCK
    g.st32(cinfo + 0x78u, outSpace - 1u < 5u ? components[outSpace - 1u] : g.ld32(cinfo + 0x24u));
    g.st32(cinfo + 0x7Cu, g.ld32(cinfo + 0x54u) != 0 ? 1u : g.ld32(cinfo + 0x78u)); // output_components

    // use_merged_upsample
    const uint32_t c0 = g.ld32(cinfo + 0xD8u);
    const bool merged = g.ld32(cinfo + 0x4Cu) == 0 && g.ld32(cinfo + 0x12Cu) == 0 && g.ld32(cinfo + 0x28u) == 3u &&
                        g.ld32(cinfo + 0x24u) == 3u && outSpace == 2u && g.ld32(cinfo + 0x78u) == 4u &&
                        g.ld32(c0 + 0x8u) == 2u && g.ld32(c0 + 0x5Cu) == 1u && g.ld32(c0 + 0xB0u) == 1u &&
                        static_cast<int32_t>(g.ld32(c0 + 0xCu)) < 3 && g.ld32(c0 + 0x60u) == 1u &&
                        g.ld32(c0 + 0xB4u) == 1u && g.ld32(c0 + 0x24u) == g.ld32(cinfo + 0x13Cu) &&
                        g.ld32(c0 + 0x78u) == g.ld32(c0 + 0x24u) && g.ld32(c0 + 0xCCu) == g.ld32(c0 + 0x78u);
    const uint32_t outbufHeight = merged ? g.ld32(cinfo + 0x138u) : 1u;
    g.st32(cinfo + 0x80u, outbufHeight); // rec_outbuf_height
    ret(ctx, outbufHeight);
}
} // namespace fn_0020a640

// ===== 0x20AA10 MasterSelection_20AA10 (was 0020aa10_MasterSelection_20AA10.cpp) =====
// 0x20AA10 MasterSelection(cinfo): libjpeg jdmaster master_selection, with prepare_range_limit_table and
// use_merged_upsample inline. Works out the output size (0x20A640), builds the sample range-limit table
// (alloc_small 0x580: 256 zeros, 0..255, 384 x 255, 384 zeros, then 0..127 again), checks the row width fits
// (JERR_WIDTH_OVERFLOW), decides on the merged upsampler, picks the colour quantizers (JERR_NOTIMPL for raw data
// with quantizing) and starts them, then the post-processing, colour / upsampling (or merged), IDCT, entropy
// decoder (JERR_ARITH_NOTIMPL for arithmetic coding), coefficient and main controllers; realizes the virtual
// arrays, starts the input pass and, with a progress monitor on a multi-scan single-pass file, sets its counts.
// v0 is left as the game leaves it.
#include "ps2x_decomp.h"
namespace fn_0020aa10 {
PS2X_DECOMP(0x20AA10, MasterSelection, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0x40);
    const int saves[3][2] = {{16, 0x30}, {17, 0x20}, {18, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t master = g.ld32(cinfo + 0x1A4u);
    const auto run = [&](uint32_t fn) { // fn(cinfo)
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, fn, {});
    };
    const auto errorExit = [&](uint32_t code) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, err);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {});
    };
    const auto memset0 = [&](uint32_t p, uint32_t n) {
        setReg(ctx, 4, p);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, n);
        call(rdram, ctx, runtime, 0x3124F4u, {});
    };
    const auto mul = [&](uint64_t a, uint32_t b) { // muldi3
        setReg64(ctx, 4, a);
        setReg(ctx, 5, b);
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return reg64(ctx, 2);
    };

    run(0x20A640u); // jpeg_calc_output_dimensions

    // prepare_range_limit_table
    setReg64(ctx, 4, cinfo64);
    setReg(ctx, 5, 1u);    // JPOOL_IMAGE
    setReg(ctx, 6, 0x580u);
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {}); // alloc_small
    const uint32_t table = static_cast<uint32_t>(reg64(ctx, 2)) + 0x100u;
    g.st32(cinfo + 0x144u, table); // sample_range_limit
    memset0(table - 0x100u, 0x100u);
    for (int32_t i = 0xFF; i >= 0; --i)
        g.st8(table + static_cast<uint32_t>(i), static_cast<uint8_t>(i));
    for (uint32_t i = 0x80; i < 0x200u; ++i)
        g.st8(table + 0x80u + i, 0xFFu);
    memset0(table + 0x280u, 0x180u);
    const uint32_t from = g.ld32(cinfo + 0x144u);
    for (uint32_t k = 0; k < 0x80u; ++k)
        g.st8(table + 0x400u + k, g.ld8(from + k));
    for (uint32_t r = 0; r < 3u; ++r) // the copy loop leaves the last words in a2 / a3 / t0
        setReg64(ctx, static_cast<int>(6u + r), g.ldu64(from + 0x68u + 8u * r));

    // the output row (width x components) must fit in 32 bits
    const uint64_t width = mul(g.ld32(cinfo + 0x70u), g.ld32(cinfo + 0x78u));
    if ((width & 0xFFFFFFFFull) != width)
        errorExit(0x46u); // JERR_WIDTH_OVERFLOW
    g.st32(master + 0xCu, 0u); // pass_number

    // use_merged_upsample
    bool merged = false;
    const uint32_t comp = g.ld32(cinfo + 0xD8u);
    if (g.ld32(cinfo + 0x4Cu) == 0 && g.ld32(cinfo + 0x12Cu) == 0 && g.ld32(cinfo + 0x28u) == 3u &&
        g.ld32(cinfo + 0x24u) == 3u && g.ld32(cinfo + 0x2Cu) == 2u && g.ld32(cinfo + 0x78u) == 4u &&
        g.ld32(comp + 8u) == 2u && g.ld32(comp + 0x5Cu) == 1u && g.ld32(comp + 0xB0u) == 1u &&
        static_cast<int32_t>(g.ld32(comp + 0xCu)) < 3 && g.ld32(comp + 0x60u) == 1u && g.ld32(comp + 0xB4u) == 1u &&
        g.ld32(comp + 0x24u) == g.ld32(cinfo + 0x13Cu) && g.ld32(comp + 0x78u) == g.ld32(comp + 0x24u) &&
        g.ld32(comp + 0xCCu) == g.ld32(comp + 0x24u))
        merged = true;
    g.st32(master + 0x10u, merged ? 1u : 0u);
    g.st32(master + 0x14u, 0u); // quantizer_1pass
    g.st32(master + 0x18u, 0u); // quantizer_2pass

    if (g.ld32(cinfo + 0x54u) == 0 || g.ld32(cinfo + 0x40u) == 0) // !quantize_colors || !buffered_image
    {
        g.st32(cinfo + 0x64u, 0u); // enable_1pass_quant
        g.st32(cinfo + 0x68u, 0u); // enable_external_quant
        g.st32(cinfo + 0x6Cu, 0u); // enable_2pass_quant
    }
    if (g.ld32(cinfo + 0x54u) != 0) // quantize_colors
    {
        if (g.ld32(cinfo + 0x44u) != 0)
            errorExit(0x2Fu); // JERR_NOTIMPL
        if (g.ld32(cinfo + 0x78u) != 3u)
        {
            g.st32(cinfo + 0x68u, 0u);
            g.st32(cinfo + 0x64u, 1u);
            g.st32(cinfo + 0x6Cu, 0u);
            g.st32(cinfo + 0x88u, 0u); // colormap
        }
        else if (g.ld32(cinfo + 0x88u) != 0)
            g.st32(cinfo + 0x68u, 1u);
        else if (g.ld32(cinfo + 0x5Cu) != 0) // two_pass_quantize
            g.st32(cinfo + 0x6Cu, 1u);
        else
            g.st32(cinfo + 0x64u, 1u);
        if (g.ld32(cinfo + 0x64u) != 0)
        {
            run(0x2100D0u); // jinit_1pass_quantizer
            g.st32(master + 0x14u, g.ld32(cinfo + 0x1CCu));
        }
        if (g.ldu64(cinfo + 0x68u) != 0) // enable_external_quant or enable_2pass_quant
        {
            run(0x211BD0u); // jinit_2pass_quantizer
            g.st32(master + 0x18u, g.ld32(cinfo + 0x1CCu));
        }
    }

    if (g.ld32(cinfo + 0x44u) == 0) // !raw_data_out
    {
        if (g.ld32(master + 0x10u) != 0)
            run(0x20B720u); // jinit_merged_upsampler
        else
        {
            run(0x21D650u); // jinit_color_deconverter
            run(0x20D200u); // jinit_upsampler
        }
        setReg(ctx, 5, g.ld32(cinfo + 0x6Cu));
        run(0x20CB60u); // jinit_d_post_controller(cinfo, enable_2pass_quant)
    }
    run(0x21E088u); // jinit_inverse_dct
    if (g.ld32(cinfo + 0xE0u) != 0)
        errorExit(1u); // JERR_ARITH_NOTIMPL
    else if (g.ld32(cinfo + 0xDCu) != 0)
        run(0x20CA90u); // jinit_phuff_decoder
    else
        run(0x21F7F0u); // jinit_huff_decoder
    const bool multiScan = g.ld32(g.ld32(cinfo + 0x1B4u) + 0x10u) != 0;
    setReg(ctx, 5, multiScan || g.ld32(cinfo + 0x40u) != 0 ? 1u : 0u);
    run(0x21D2A0u); // jinit_d_coef_controller(cinfo, has_multiple_scans || buffered_image)
    if (g.ld32(cinfo + 0x44u) == 0)
    {
        setReg(ctx, 5, 0u);
        run(0x21FF50u); // jinit_d_main_controller(cinfo, FALSE)
    }
    run(g.ld32(g.ld32(cinfo + 4u) + 0x18u));      // mem->realize_virt_arrays
    run(g.ld32(g.ld32(cinfo + 0x1B4u) + 8u)); // inputctl->start_input_pass

    const uint32_t progress = g.ld32(cinfo + 8u);
    if (progress == 0)
        return retVoid(ctx);
    if (g.ld32(cinfo + 0x40u) != 0)
        return ret(ctx, g.ld32(cinfo + 0x40u));
    if (g.ld32(g.ld32(cinfo + 0x1B4u) + 0x10u) == 0)
        return ret(ctx, g.ld32(cinfo + 0x1B4u));
    const uint32_t components = g.ld32(cinfo + 0x24u);
    const uint32_t scans = g.ld32(cinfo + 0xDCu) != 0 ? components * 3u + 2u : components;
    g.st64(g.ld32(cinfo + 8u) + 8u, 0u); // pass_counter
    const uint64_t limit = mul(static_cast<uint64_t>(g.ld32(cinfo + 0x140u)), scans);
    g.st64(progress + 0x10u, limit); // pass_limit = total_iMCU_rows * nscans
    g.st32(g.ld32(cinfo + 8u) + 0x18u, 0u); // completed_passes
    g.st32(g.ld32(cinfo + 8u) + 0x1Cu, g.ld32(cinfo + 0x6Cu) != 0 ? 3u : 2u); // total_passes
    const uint32_t pass = g.ld32(master + 0xCu) + 1u;
    g.st32(master + 0xCu, pass);
    ret(ctx, pass);
}
} // namespace fn_0020aa10

// ===== 0x20AEE8 PrepareForOutputPass_20AEE8 (was 0020aee8_PrepareForOutputPass_20AEE8.cpp) =====
// 0x20AEE8 PrepareForOutputPass(cinfo): libjpeg jdmaster prepare_for_output_pass. After a dummy pass, the
// quantizer's final pass with the post / main controllers cranking (2). Otherwise picks the 2-pass (+0x18, a
// dummy pass first) or 1-pass (+0x14) quantizer when colours are quantized without a colormap (neither enabled is
// error 0x2E, JERR_MODE_CHANGE), starts the IDCT and coefficient output, and unless raw data out the colour
// converter (not with merged upsampling), upsampler, quantizer and the post / main controllers. The progress
// monitor gets the pass counts. Returns what the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_0020aee8 {
PS2X_DECOMP(0x20AEE8, PrepareForOutputPass, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t master = g.ld32(cinfo + 0x1A4u);
    const auto method = [&](uint32_t objOff, uint32_t slot) { return g.ld32(g.ld32(cinfo + objOff) + slot); };
    const auto startPost = [&](uint32_t mode) { // post->start_pass: the game has the controller in a2
        setReg(ctx, 6, g.ld32(cinfo + 0x1B0u));
        call(rdram, ctx, runtime, method(0x1B0u, 0), {cinfo, mode});
    };
    if (g.ld32(master + 8u) != 0) // is_dummy_pass
    {
        g.st32(master + 8u, 0u);
        call(rdram, ctx, runtime, method(0x1CCu, 0), {cinfo, 0u}); // cquantize->start_pass(FALSE)
        startPost(2u); // JBUF_CRANK_DEST
        call(rdram, ctx, runtime, method(0x1A8u, 0), {cinfo, 2u}); // main->start_pass
    }
    else
    {
        if (g.ld32(cinfo + 0x54u) != 0 && g.ld32(cinfo + 0x88u) == 0) // quantize_colors, no colormap
        {
            if (g.ld32(cinfo + 0x5Cu) != 0 && g.ld32(cinfo + 0x6Cu) != 0) // two_pass_quantize, enable_2pass_quant
            {
                g.st32(cinfo + 0x1CCu, g.ld32(master + 0x18u));
                g.st32(master + 8u, 1u);
            }
            else if (g.ld32(cinfo + 0x64u) != 0) // enable_1pass_quant
                g.st32(cinfo + 0x1CCu, g.ld32(master + 0x14u));
            else
            {
                const uint32_t err = g.ld32(cinfo);
                g.st32(err + 0x14u, 0x2Eu); // JERR_MODE_CHANGE
                call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo, err}); // error_exit
            }
        }
        call(rdram, ctx, runtime, method(0x1C0u, 0), {cinfo});  // idct->start_pass
        call(rdram, ctx, runtime, method(0x1ACu, 8u), {cinfo}); // coef->start_output_pass
        if (g.ld32(cinfo + 0x44u) == 0) // not raw_data_out
        {
            if (g.ld32(master + 0x10u) == 0) // not using_merged_upsample
                call(rdram, ctx, runtime, method(0x1C8u, 0), {cinfo}); // cconvert->start_pass
            call(rdram, ctx, runtime, method(0x1C4u, 0), {cinfo});     // upsample->start_pass
            if (g.ld32(cinfo + 0x54u) != 0)
                call(rdram, ctx, runtime, method(0x1CCu, 0), {cinfo, g.ld32(master + 8u)}); // cquantize->start_pass
            startPost(g.ld32(master + 8u) != 0 ? 3u : 0u); // JBUF_SAVE_AND_PASS / JBUF_PASS_THRU
            call(rdram, ctx, runtime, method(0x1A8u, 0), {cinfo, 0u}); // main->start_pass
        }
    }

    const uint32_t progress = g.ld32(cinfo + 8u);
    if (progress == 0)
        return ret(ctx, 0u);
    g.st32(progress + 0x18u, g.ld32(master + 0xCu)); // completed_passes = pass_number
    uint32_t total = g.ld32(master + 0xCu) + (g.ld32(master + 8u) != 0 ? 2u : 1u);
    g.st32(g.ld32(cinfo + 8u) + 0x1Cu, total);
    if (g.ld32(cinfo + 0x40u) == 0) // not buffered_image
        return ret(ctx, total);
    const uint32_t inputctl = g.ld32(cinfo + 0x1B4u);
    if (g.ld32(inputctl + 0x14u) != 0) // eoi_reached
        return ret(ctx, inputctl);
    const uint32_t p = g.ld32(cinfo + 8u);
    total = g.ld32(p + 0x1Cu) + (g.ld32(cinfo + 0x6Cu) != 0 ? 2u : 1u);
    g.st32(p + 0x1Cu, total);
    ret(ctx, total);
}
} // namespace fn_0020aee8

// ===== 0x20B0E0 CreateHandlers1A4 (was 0020b0e0_CreateHandlers1A4.cpp) =====
// 0x20B0E0 CreateHandlers1A4(obj): h = obj's allocator (first function of the table at obj+4) called with (obj, 1,
// 0x1C); obj+0x1A4 = h, h {+0 0x20AEE8, +4 0x20B140, +8 0}; then 0x20AA10(obj) (tail).
#include "ps2x_decomp.h"
namespace fn_0020b0e0 {
PS2X_DECOMP(0x20B0E0, CreateHandlers1A4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // the new block may sit at any address, special ones included
    const uint32_t obj = arg(ctx, 0);
    const uint32_t table = ld32(rdram, obj + 4u);
    const uint32_t allocFn = ld32(rdram, table);
    setReg(ctx, 3, table);
    setReg(ctx, 2, allocFn);
    const uint32_t handlers = call(rdram, ctx, runtime, allocFn, {obj, 1u, 0x1Cu});
    st32(rdram, obj + 0x1A4u, handlers);
    g.st32(handlers, 0x20AEE8u);
    g.st32(handlers + 4u, 0x20B140u);
    g.st32(handlers + 8u, 0);
    setReg(ctx, 3, 0x20AEE8u);
    call(rdram, ctx, runtime, 0x20AA10u, {obj, 0x20B140u});
    retVoid(ctx);
}
} // namespace fn_0020b0e0

// ===== 0x20B140 NotifyAndCount1A4 (was 0020b140_NotifyAndCount1A4.cpp) =====
// 0x20B140 NotifyAndCount1A4(obj): when obj+0x54 is set, calls the function at (word obj+0x1CC)+8 (obj passed on);
// then the count at (word obj+0x1A4)+0xC goes up by 1 (the new count is returned).
#include "ps2x_decomp.h"
namespace fn_0020b140 {
PS2X_DECOMP(0x20B140, NotifyAndCount1A4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t counter = ld32(rdram, obj + 0x1A4u);
    if (ld32(rdram, obj + 0x54u) != 0)
    {
        const uint32_t handlers = ld32(rdram, obj + 0x1CCu);
        const uint32_t fn = ld32(rdram, handlers + 8u);
        setReg(ctx, 3, handlers);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn);
    }
    const uint32_t count = ld32(rdram, counter + 0xCu) + 1u;
    st32(rdram, counter + 0xCu, count);
    ret(ctx, count);
}
} // namespace fn_0020b140

// ===== 0x20B188 BuildYccRgbTable_20B188 (was 0020b188_BuildYccRgbTable_20B188.cpp) =====
// 0x20B188 BuildYccRgbTable(cinfo): libjpeg's build_ycc_rgb_table for the merged upsampler (+0x1C4): four tables are allocated (the
// memory manager +4's first callback(cinfo, 1, size) for 0x400, 0x400, 0x800 and 0x800 bytes, kept at +0x10, +0x14,
// +0x18, +0x1C) and filled for x = i - 128, i = 0..255: Cr->R and Cb->B as 32-bit (FIX(1.402) x + 0.5) >> 16 and
// (FIX(1.772) x + 0.5) >> 16, Cr->G and Cb->G as 64-bit -FIX(0.71414) x and -FIX(0.34414) x + 0.5 (16.16 fixed
// point). Returns the last table.
#include "ps2x_decomp.h"
namespace fn_0020b188 {
PS2X_DECOMP(0x20B188, BuildYccRgbTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x30);

    const uint32_t state = g.ld32(cinfo + 0x1C4u);
    static const uint32_t kOffsets[4] = {0x10u, 0x14u, 0x18u, 0x1Cu};
    static const uint32_t kSizes[4] = {0x400u, 0x400u, 0x800u, 0x800u};
    for (int k = 0; k < 4; ++k)
    {
        const uint32_t mem = g.ld32(cinfo + 4u);
        const uint32_t fn = g.ld32(mem);
        setReg(ctx, 2, fn);
        setReg(ctx, 3, mem);
        g.st32(state + kOffsets[k], call(rdram, ctx, runtime, fn, {cinfo, 1u, kSizes[k]}));
    }
    // the four running sums, 64-bit as the game keeps them: x = -128 to start
    int64_t crR = static_cast<int32_t>(0xFF4D0B80u), cbB = static_cast<int32_t>(0xFF1DAF00u);
    int64_t crG = 0x5B6900, cbG = 0x2C8D00;
    const auto high = [](int64_t v) { return static_cast<uint32_t>(static_cast<int64_t>(static_cast<uint64_t>(v) << 16) >> 32); };
    uint32_t last = 0;
    for (uint32_t i = 0; i < 256; ++i)
    {
        g.st32(g.ld32(state + 0x10u) + i * 4u, high(crR));
        crR += 0x166E9;
        g.st32(g.ld32(state + 0x14u) + i * 4u, high(cbB));
        cbB += 0x1C5A2;
        g.st64(g.ld32(state + 0x18u) + i * 8u, static_cast<uint64_t>(crG));
        crG += static_cast<int32_t>(0xFFFF492Eu);
        last = g.ld32(state + 0x1Cu);
        g.st64(last + i * 8u, static_cast<uint64_t>(cbG));
        cbG -= 0x581A;
    }
    ret(ctx, last);
}
} // namespace fn_0020b188

// ===== 0x20B2C0 H2v1MergedUpsample_20B2C0 (was 0020b2c0_H2v1MergedUpsample_20B2C0.cpp) =====
// 0x20B2C0 H2v1MergedUpsample(cinfo, inputBuf, inRowGroup, outputBuf): libjpeg jdmerge h2v1_merged_upsample. One
// row of Cb / Cr per two Y samples, converted straight to 4-byte RGB pixels through the upsampler's (+0x1C4) tables:
// Cr -> red (+0x10), Cb -> blue (+0x14), and green from the 64-bit Cr (+0x18) and Cb (+0x1C) terms summed and
// shifted down 16, all through range_limit (+0x144). An odd last column takes one pixel. A leaf that saves its
// s-registers on the stack. Returns what the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_0020b2c0 {
PS2X_DECOMP(0x20B2C0, H2v1MergedUpsample, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), inputBuf = arg(ctx, 1), row = arg(ctx, 2) * 4u, outputBuf = arg(ctx, 3);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x00)), &ctx->r[18], 16);

    const uint32_t ups = g.ld32(cinfo + 0x1C4u);
    const uint32_t rangeLimit = g.ld32(cinfo + 0x144u);
    const uint32_t crrTab = g.ld32(ups + 0x10u), cbbTab = g.ld32(ups + 0x14u);
    const uint32_t crgTab = g.ld32(ups + 0x18u), cbgTab = g.ld32(ups + 0x1Cu);
    uint32_t y = g.ld32(g.ld32(inputBuf) + row);
    uint32_t cb = g.ld32(g.ld32(inputBuf + 4u) + row);
    uint32_t cr = g.ld32(g.ld32(inputBuf + 8u) + row);
    uint32_t out = g.ld32(outputBuf);
    const uint32_t width = g.ld32(cinfo + 0x70u);

    uint32_t red = 0, green = 0, blue = 0;
    const auto chroma = [&]() {
        const uint32_t vcb = g.ld8(cb++), vcr = g.ld8(cr++);
        red = g.ld32(crrTab + vcr * 4u);
        const uint64_t sum = g.ld64(cbgTab + vcb * 8u) + g.ld64(crgTab + vcr * 8u);
        green = static_cast<uint32_t>(sum >> 16); // dsll 16 / dsra32
        blue = g.ld32(cbbTab + vcb * 4u);
    };
    uint8_t last = 0;
    const auto pixel = [&]() {
        const uint32_t vy = g.ld8(y++);
        g.st8(out, g.ld8(rangeLimit + (vy + red)));
        g.st8(out + 1u, g.ld8(rangeLimit + (vy + green)));
        last = g.ld8(rangeLimit + (vy + blue));
        g.st8(out + 2u, last);
        out += 4u;
    };
    for (uint32_t col = width >> 1; col != 0; --col)
    {
        chroma();
        pixel();
        pixel();
    }
    if ((g.ld32(cinfo + 0x70u) & 1u) == 0)
        return ret(ctx, 0u);
    chroma();
    pixel();
    ret(ctx, last);
}
} // namespace fn_0020b2c0

// ===== 0x20B490 H2v2MergedUpsample_20B490 (was 0020b490_H2v2MergedUpsample_20B490.cpp) =====
// 0x20B490 H2v2MergedUpsample(cinfo, inputBuf, inRowGroup, outputBuf): libjpeg jdmerge h2v2_merged_upsample. One
// row of Cb / Cr per two rows of two Y samples, converted straight to two rows of 4-byte RGB pixels through the
// upsampler's (+0x1C4) tables: Cr -> red (+0x10), Cb -> blue (+0x14), and green from the 64-bit Cr (+0x18) and Cb
// (+0x1C) terms summed and shifted down 16, all through range_limit (+0x144). An odd last column takes one pixel
// in each row. A leaf that saves its s-registers on the stack. Returns what the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_0020b490 {
PS2X_DECOMP(0x20B490, H2v2MergedUpsample, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), inputBuf = arg(ctx, 1), group = arg(ctx, 2), outputBuf = arg(ctx, 3);
    const Frame frame(ctx, 0x50);
    const int saves[5][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {19, 0x10}, {20, 0x00}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);

    const uint32_t ups = g.ld32(cinfo + 0x1C4u);
    const uint32_t rangeLimit = g.ld32(cinfo + 0x144u);
    const uint32_t crrTab = g.ld32(ups + 0x10u), cbbTab = g.ld32(ups + 0x14u);
    const uint32_t crgTab = g.ld32(ups + 0x18u), cbgTab = g.ld32(ups + 0x1Cu);
    const uint32_t yRows = g.ld32(inputBuf) + group * 8u;
    uint32_t y0 = g.ld32(yRows), y1 = g.ld32(yRows + 4u);
    uint32_t cb = g.ld32(g.ld32(inputBuf + 4u) + group * 4u);
    uint32_t cr = g.ld32(g.ld32(inputBuf + 8u) + group * 4u);
    uint32_t out0 = g.ld32(outputBuf), out1 = g.ld32(outputBuf + 4u);
    const uint32_t width = g.ld32(cinfo + 0x70u);

    uint32_t red = 0, green = 0, blue = 0;
    const auto chroma = [&]() {
        const uint32_t vcb = g.ld8(cb++), vcr = g.ld8(cr++);
        red = g.ld32(crrTab + vcr * 4u);
        const uint64_t sum = g.ld64(cbgTab + vcb * 8u) + g.ld64(crgTab + vcr * 8u);
        green = static_cast<uint32_t>(sum >> 16); // dsll 16 / dsra32
        blue = g.ld32(cbbTab + vcb * 4u);
    };
    uint8_t lastGreen = 0;
    const auto pixel = [&](uint32_t &y, uint32_t &out) {
        const uint32_t vy = g.ld8(y++);
        g.st8(out, g.ld8(rangeLimit + (vy + red)));
        lastGreen = g.ld8(rangeLimit + (vy + green));
        g.st8(out + 1u, lastGreen);
        g.st8(out + 2u, g.ld8(rangeLimit + (vy + blue)));
        out += 4u;
    };
    for (uint32_t col = width >> 1; col != 0; --col)
    {
        chroma();
        pixel(y0, out0);
        pixel(y0, out0);
        pixel(y1, out1);
        pixel(y1, out1);
    }
    if ((g.ld32(cinfo + 0x70u) & 1u) == 0)
        return ret(ctx, 0u);
    chroma();
    pixel(y0, out0);
    pixel(y1, out1);
    ret(ctx, lastGreen);
}
} // namespace fn_0020b490

// ===== 0x20B720 InitState1C4 (was 0020b720_InitState1C4.cpp) =====
// 0x20B720 InitState1C4(cinfo): a libjpeg-style module init: allocates the 0x30-byte state (cinfo->mem->alloc_small,
// pool 1 = JPOOL_IMAGE) as cinfo+0x1C4 with start_pass 0x20B7E8, +8 = 0 and the row width output_width (+0x70) *
// out_color_components (+0x78) at +0x28. With two passes (cinfo+0x138 == 2) the methods are 0x20B800 / 0x20B490
// and a row buffer of that width comes from alloc_large (method +4) into +0x20; otherwise 0x20B918 / 0x20B2C0 and
// no buffer. Then 0x20B188(cinfo), whose result is returned.
#include "ps2x_decomp.h"
namespace fn_0020b720 {
PS2X_DECOMP(0x20B720, InitState1C4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const uint32_t state = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 1u, 0x30u});
    g.st32(cinfo + 0x1C4u, state);
    g.st32(state + 0x8u, 0);
    g.st32(state + 0x0u, 0x20B7E8u);
    const uint32_t rowWidth = g.ld32(cinfo + 0x70u) * g.ld32(cinfo + 0x78u);
    g.st32(state + 0x28u, rowWidth);
    setReg(ctx, 6, rowWidth); // the game's mult leaves it in a2 (0x20B188 still sees it)
    if (g.ld32(cinfo + 0x138u) == 2)
    {
        g.st32(state + 0x4u, 0x20B800u);
        g.st32(state + 0xCu, 0x20B490u);
        g.st32(state + 0x20u, call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u) + 0x4u), {cinfo, 1u, rowWidth}));
    }
    else
    {
        g.st32(state + 0x4u, 0x20B918u);
        g.st32(state + 0xCu, 0x20B2C0u);
        g.st32(state + 0x20u, 0);
    }
    call(rdram, ctx, runtime, 0x20B188u, {cinfo});
    retVoid(ctx);
}
} // namespace fn_0020b720

// ===== 0x20B7E8 ResetState1C4 (was 0020b7e8_ResetState1C4.cpp) =====
// 0x20B7E8 ResetState1C4(obj): with s = word obj+0x1C4: s+0x24 = 0, s+0x2C = word obj+0x74 (left in v0).
#include "ps2x_decomp.h"
namespace fn_0020b7e8 {
PS2X_DECOMP(0x20B7E8, ResetState1C4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t state = ld32(rdram, obj + 0x1C4u);
    st32(rdram, state + 0x24u, 0);
    const uint32_t value = ld32(rdram, obj + 0x74u);
    st32(rdram, state + 0x2Cu, value);
    setReg(ctx, 3, state);
    ret(ctx, value);
}
} // namespace fn_0020b7e8

// ===== 0x20B800 MergedUpsample2v_20B800 (was 0020b800_MergedUpsample2v_20B800.cpp) =====
// 0x20B800 MergedUpsample2v(cinfo, input, &inRowGroup, inRowGroups, output t0, &outRow t1, outRowsAvail t2):
// libjpeg's merged_2v_upsample (upsampler +0x1C4: {+0xC upmethod, +0x20 spare row, +0x24 spare full, +0x28 row
// width, +0x2C rows to go}). A full spare row is copied out (Call1D7F70ForPairs = jcopy_sample_rows) as the one row
// of this call. Otherwise up to two rows (no more than the rows to go and the room) are made by upmethod(cinfo,
// input, inRowGroup, rows) into the output, the second into the spare row when there is room for only one (then
// marked full). The output row and the rows to go move on; the input row group only when no spare row is left full.
// Returns the new row group, or the spare-full flag.
#include "ps2x_decomp.h"
namespace fn_0020b800 {
PS2X_DECOMP(0x20B800, MergedUpsample2v, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), input = arg(ctx, 1), inRowGroupAt = arg(ctx, 2);
    const uint32_t output = arg(ctx, 4), outRowAt = arg(ctx, 5), outRowsAvail = arg(ctx, 6);
    const Frame frame(ctx, 0x60);
    const uint32_t rows = frame.at(0);

    const uint32_t up = g.ld32(cinfo + 0x1C4u);
    uint32_t count;
    if (g.ld32(up + 0x24u) != 0)
    {
        count = 1;
        setReg(ctx, 8, 1);
        setReg(ctx, 9, g.ld32(up + 0x28u));
        call(rdram, ctx, runtime, 0x2121D0u, {up + 0x20u, 0u, output + g.ld32(outRowAt) * 4u, 0u}); // Call1D7F70ForPairs
        g.st32(up + 0x24u, 0);
    }
    else
    {
        const uint32_t toGo = g.ld32(up + 0x2Cu), outRow = g.ld32(outRowAt);
        count = 1u < toGo ? 2u : toGo;
        const uint32_t room = outRowsAvail - outRow;
        if (room < count)
            count = room;
        const uint32_t at = outRow * 4u + output;
        g.st32(rows, g.ld32(at));
        if (count >= 2)
            g.st32(rows + 4u, g.ld32(at + 4u));
        else
        {
            g.st32(rows + 4u, g.ld32(up + 0x20u));
            g.st32(up + 0x24u, 1);
        }
        const uint32_t fn = g.ld32(up + 0xCu);
        setReg(ctx, 2, fn);
        setReg(ctx, 3, g.ld32(at));
        setReg(ctx, 9, 1);
        setReg(ctx, 10, room);
        setReg(ctx, 11, input);
        call(rdram, ctx, runtime, fn, {cinfo, input, g.ld32(inRowGroupAt), rows});
    }
    g.st32(outRowAt, g.ld32(outRowAt) + count);
    g.st32(up + 0x2Cu, g.ld32(up + 0x2Cu) - count);
    const uint32_t spareFull = g.ld32(up + 0x24u);
    if (spareFull != 0)
        return ret(ctx, spareFull);
    const uint32_t group = g.ld32(inRowGroupAt) + 1u;
    g.st32(inRowGroupAt, group);
    ret(ctx, group);
}
} // namespace fn_0020b800

// ===== 0x20B918 EmitAndAdvance (was 0020b918_EmitAndAdvance.cpp) =====
// 0x20B918 EmitAndAdvance(obj, a, &count, unused, table, &index): calls the function at (word obj+0x1C4)+0xC with
// (obj, a, count, &table[index]) (t0 / t1 passed on), then index and count both go up by 1 (the new index is
// returned).
#include "ps2x_decomp.h"
namespace fn_0020b918 {
PS2X_DECOMP(0x20B918, EmitAndAdvance, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), countPtr = arg(ctx, 2), table = arg(ctx, 4), indexPtr = arg(ctx, 5);
    const uint32_t state = ld32(rdram, obj + 0x1C4u);
    const uint32_t index = ld32(rdram, indexPtr);
    const uint32_t fn = ld32(rdram, state + 0xCu);
    setReg(ctx, 2, state);
    setReg(ctx, 3, fn);
    call(rdram, ctx, runtime, fn, {obj, arg(ctx, 1), ld32(rdram, countPtr), table + (index << 2), table, indexPtr});
    const uint32_t newIndex = ld32(rdram, indexPtr) + 1u;
    st32(rdram, indexPtr, newIndex);
    const uint32_t newCount = ld32(rdram, countPtr) + 1u;
    st32(rdram, countPtr, newCount);
    setReg(ctx, 3, newCount);
    ret(ctx, newIndex);
}
} // namespace fn_0020b918

// ===== 0x20B978 StartPassPhuffDecoder_20B978 (was 0020b978_StartPassPhuffDecoder_20B978.cpp) =====
// 0x20B978 StartPassPhuffDecoder(cinfo): libjpeg jdphuff start_pass_phuff_decoder. Checks the progressive scan's
// Ss / Se / Ah / Al (+0x190..+0x19C; error 0x10), warns (0x73) about coefficient bits (coef_bits +0xA0, 64 ints per
// component) that do not follow on and records Al for the scan's coefficients, picks decode_mcu (DC / AC, first /
// refine), builds the derived Huffman tables (jpeg_make_d_derived_tbl 0x21E2F8) the scan needs, and resets the bit
// reader, EOB run and restart count. Entropy decoder: cinfo +0x1BC.
#include "ps2x_decomp.h"
namespace fn_0020b978 {
PS2X_DECOMP(0x20B978, StartPassPhuffDecoder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0xB0);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const auto i32 = [&](uint32_t off) { return static_cast<int32_t>(g.ld32(cinfo + off)); };
    const auto err = [&]() { return g.ld32(cinfo); };
    const uint32_t entropy = g.ld32(cinfo + 0x1BCu);

    const bool isDcBand = i32(0x190) == 0;
    bool bad = false;
    if (isDcBand)
        bad = i32(0x194) != 0;
    else
    {
        if (i32(0x194) < i32(0x190) || !(i32(0x194) < 64))
            bad = true;
        if (i32(0x148) != 1)
            bad = true;
    }
    const int32_t al = i32(0x19C);
    setReg(ctx, 5, static_cast<uint32_t>(al));
    if (i32(0x198) != 0 && al != i32(0x198) - 1)
        bad = true;
    if (!(al < 14))
        bad = true;
    if (bad)
    {
        g.st32(err() + 0x14u, 0x10); // JERR_BAD_PROGRESSION
        g.st32(err() + 0x18u, g.ld32(cinfo + 0x190u));
        g.st32(err() + 0x1Cu, g.ld32(cinfo + 0x194u));
        g.st32(err() + 0x20u, g.ld32(cinfo + 0x198u));
        g.st32(err() + 0x24u, g.ld32(cinfo + 0x19Cu));
        setReg(ctx, 5, err());
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, g.ld32(err()), {}); // error_exit
    }
    const auto warn = [&](uint32_t cindex, uint32_t coefi) {
        g.st32(err() + 0x14u, 0x73); // JWRN_BOGUS_PROGRESSION
        g.st32(err() + 0x18u, cindex);
        g.st32(err() + 0x1Cu, coefi);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, static_cast<uint32_t>(-1));
        call(rdram, ctx, runtime, g.ld32(err() + 4u), {}); // emit_message(cinfo, -1)
    };

    for (int32_t ci = 0; ci < i32(0x148); ++ci)
    {
        const uint32_t cindex = g.ld32(g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u) + 4u);
        const uint32_t coefBits = g.ld32(cinfo + 0xA0u) + (cindex << 8);
        if (!isDcBand && static_cast<int32_t>(g.ld32(coefBits)) < 0)
            warn(cindex, 0);
        for (int32_t coefi = i32(0x190); !(i32(0x194) < coefi); ++coefi)
        {
            const uint32_t at = coefBits + static_cast<uint32_t>(coefi) * 4u;
            const int32_t bits = static_cast<int32_t>(g.ld32(at));
            const int32_t expected = -1 < bits ? bits : 0;
            if (i32(0x198) != expected)
                warn(cindex, static_cast<uint32_t>(coefi));
            g.st32(at, g.ld32(cinfo + 0x19Cu));
        }
    }

    uint32_t method;
    if (i32(0x198) == 0)
        method = isDcBand ? 0x20BCA0u : 0x20BFE0u; // decode_mcu_DC_first / decode_mcu_AC_first
    else
        method = isDcBand ? 0x20C340u : 0x20C518u; // decode_mcu_DC_refine / decode_mcu_AC_refine
    g.st32(entropy + 4u, method);

    for (int32_t ci = 0; ci < i32(0x148); ++ci)
    {
        const uint32_t comp = g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u);
        if (!isDcBand)
        {
            const uint32_t tbl = g.ld32(comp + 0x18u);
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, tbl);
            setReg(ctx, 7, entropy + 0x38u + (tbl << 2));
            call(rdram, ctx, runtime, 0x21E2F8u, {}); // jpeg_make_d_derived_tbl
            g.st32(entropy + 0x48u, g.ld32(entropy + 0x38u + (tbl << 2))); // ac_derived_tbl
        }
        else if (i32(0x198) == 0)
        {
            const uint32_t tbl = g.ld32(comp + 0x14u);
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, 1u);
            setReg(ctx, 6, tbl);
            setReg(ctx, 7, entropy + 0x38u + (tbl << 2));
            call(rdram, ctx, runtime, 0x21E2F8u, {}); // jpeg_make_d_derived_tbl
        }
        g.st32(entropy + 0x24u + static_cast<uint32_t>(ci) * 4u, 0); // last_dc_val
    }
    g.st32(entropy + 0x18u, 0);
    g.st64(entropy + 0x10u, 0);
    g.st32(entropy + 8u, 0);
    g.st32(entropy + 0x20u, 0);
    const uint32_t restarts = g.ld32(cinfo + 0x114u);
    g.st32(entropy + 0x34u, restarts);
    ret(ctx, restarts);
}
} // namespace fn_0020b978

// ===== 0x20BCA0 DecodeMcuDcFirst_20BCA0 (was 0020bca0_DecodeMcuDcFirst_20BCA0.cpp) =====
// 0x20BCA0 DecodeMcuDcFirst(cinfo, mcuData): libjpeg jdphuff decode_mcu_DC_first. With restarts on and none left
// to go, process_restart first (as in 0x20C340). Unless the data ran short before, decodes each MCU block's DC
// difference with the component's DC table (HUFF_DECODE inline: 8-bit lookahead through look_nbits +0x11C /
// look_sym +0x51C, else jpeg_huff_decode 0x21E6D0; refills by jpeg_fill_bit_buffer 0x21F860), extends it
// (tables 0x6A3FA0 / 0x6A3FE0), adds the component's last DC value and stores it << Al in the block. Returns 1,
// or 0 when the restart marker or the bits ran out.
#include "ps2x_decomp.h"
namespace fn_0020bca0 {
PS2X_DECOMP(0x20BCA0, DecodeMcuDcFirst, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64), mcuData = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const int saves[9][2] = {{16, 0xD0}, {17, 0xC0}, {18, 0xB0}, {19, 0xA0}, {20, 0x90},
                             {21, 0x80}, {22, 0x70}, {23, 0x60}, {30, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t entropy = g.ld32(cinfo + 0x1BCu), al = g.ld32(cinfo + 0x19Cu);
    const uint32_t extendTest = 0x6A3FA0u, extendOffset = 0x6A3FE0u;

    if (g.ld32(cinfo + 0x114u) != 0 && g.ld32(entropy + 0x34u) == 0)
    {
        // process_restart
        const int32_t bitsLeft = static_cast<int32_t>(g.ld32(entropy + 0x18u));
        const uint32_t marker = g.ld32(cinfo + 0x1B8u);
        g.st32(marker + 0x18u, g.ld32(marker + 0x18u) + static_cast<uint32_t>((bitsLeft < 0 ? bitsLeft + 7 : bitsLeft) >> 3));
        g.st32(entropy + 0x18u, 0u);
        setReg(ctx, 5, -1 < bitsLeft ? 1u : 0u);
        setReg(ctx, 6, static_cast<uint32_t>(bitsLeft));
        setReg(ctx, 7, marker);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1B8u) + 8u), {}); // read_restart_marker(cinfo)
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0u);
        for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
            g.st32(entropy + 0x24u + static_cast<uint32_t>(ci) * 4u, 0u); // last_dc_val
        g.st32(entropy + 0x20u, 0u); // EOBRUN
        g.st32(entropy + 0x34u, g.ld32(cinfo + 0x114u));
        if (g.ld32(cinfo + 0x1A0u) == 0) // unread_marker
            g.st32(entropy + 8u, 0u);    // insufficient_data
    }

    if (g.ld32(entropy + 8u) == 0)
    {
        // bitread_working_state on the stack: next byte, bytes left, (get buffer +8, bits left +0x10), cinfo
        const uint32_t br = frame.at(0), state = frame.at(0x20);
        g.st32(br + 0x14u, cinfo);
        const uint32_t src = g.ld32(cinfo + 0x18u);
        g.st32(br, g.ld32(src));
        g.st32(br + 4u, g.ld32(src + 4u));
        uint64_t get = g.ld64(entropy + 0x10u);
        int32_t bits = static_cast<int32_t>(g.ld32(entropy + 0x18u));
        setReg64(ctx, 9, get); // t1 holds the get buffer
        g.stu64(state, g.ldu64(entropy + 0x20u)); // saved: EOBRUN, last_dc_val[4]
        g.stu64(state + 8u, g.ldu64(entropy + 0x28u));
        g.st32(state + 0x10u, g.ld32(entropy + 0x30u));
        const auto fill = [&](uint32_t need) {
            setReg(ctx, 4, br);
            setReg64(ctx, 5, get);
            setReg(ctx, 6, static_cast<uint32_t>(bits));
            setReg(ctx, 7, need);
            call(rdram, ctx, runtime, 0x21F860u, {}); // jpeg_fill_bit_buffer
            const bool ok = reg64(ctx, 2) != 0;
            bits = static_cast<int32_t>(g.ld32(br + 0x10u));
            get = g.ld64(br + 8u);
            setReg64(ctx, 9, get);
            return ok;
        };

        for (int32_t blkn = 0; blkn < static_cast<int32_t>(g.ld32(cinfo + 0x164u)); ++blkn)
        {
            const uint32_t block = g.ld32(mcuData + static_cast<uint32_t>(blkn) * 4u);
            const uint32_t ci = g.ld32(cinfo + 0x168u + static_cast<uint32_t>(blkn) * 4u);
            const uint32_t comp = g.ld32(cinfo + 0x14Cu + ci * 4u);
            const uint32_t tbl = g.ld32(entropy + 0x38u + (g.ld32(comp + 0x14u) << 2));

            // HUFF_DECODE
            int64_t s;
            bool slow = false;
            uint32_t nb = 0;
            if (bits < 8)
            {
                if (!fill(0))
                    return ret(ctx, 0u);
                if (bits < 8)
                {
                    slow = true;
                    nb = 1;
                    setReg(ctx, 8, nb);
                }
            }
            if (!slow)
            {
                const uint32_t look = static_cast<uint32_t>(get >> ((static_cast<uint32_t>(bits) - 8u) & 63u)) & 0xFFu;
                nb = g.ld32(tbl + 0x11Cu + look * 4u);
                setReg(ctx, 8, nb);
                if (nb != 0)
                {
                    bits -= static_cast<int32_t>(nb);
                    s = g.ld8(tbl + 0x51Cu + look);
                }
                else
                {
                    slow = true;
                    nb = 9;
                    setReg(ctx, 8, nb);
                }
            }
            if (slow)
            {
                setReg(ctx, 4, br);
                setReg64(ctx, 5, get);
                setReg(ctx, 6, static_cast<uint32_t>(bits));
                setReg(ctx, 7, tbl);
                setReg64(ctx, 9, get);
                call(rdram, ctx, runtime, 0x21E6D0u, {}); // jpeg_huff_decode(br, get, bits, tbl, nb)
                s = static_cast<int64_t>(reg64(ctx, 2));
                get = g.ld64(br + 8u);
                setReg64(ctx, 9, get);
                // PS2RECOMP-QUIRK: bltz on the 64-bit symbol looks at its low 32 bits
                if (static_cast<int32_t>(s) < 0)
                    return ret(ctx, 0u);
                bits = static_cast<int32_t>(g.ld32(br + 0x10u));
            }

            uint32_t diff = static_cast<uint32_t>(s);
            if (s != 0)
            {
                const int32_t n = static_cast<int32_t>(s);
                if (static_cast<int64_t>(bits) < s)
                {
                    if (!fill(static_cast<uint32_t>(s)))
                        return ret(ctx, 0u);
                }
                setReg(ctx, 8, static_cast<uint32_t>(s) << 2);
                bits -= n;
                const uint32_t r = static_cast<uint32_t>(get >> (static_cast<uint32_t>(bits) & 63u)) &
                                   ((1u << (static_cast<uint32_t>(s) & 31u)) - 1u);
                diff = r;
                const uint32_t k = static_cast<uint32_t>(s) << 2;
                if (static_cast<int32_t>(r) < static_cast<int32_t>(g.ld32(extendTest + k)))
                    diff = r + g.ld32(extendOffset + k); // HUFF_EXTEND
            }
            const uint32_t last = state + 4u + ci * 4u;
            const uint32_t dc = diff + g.ld32(last);
            g.st32(last, dc);
            g.st16(block, static_cast<uint16_t>(dc << (al & 31u)));
        }
        g.st32(g.ld32(cinfo + 0x18u), g.ld32(br));
        g.st32(g.ld32(cinfo + 0x18u) + 4u, g.ld32(br + 4u));
        g.st64(entropy + 0x10u, get);
        g.st32(entropy + 0x18u, static_cast<uint32_t>(bits));
        g.stu64(entropy + 0x20u, g.ldu64(state));
        g.stu64(entropy + 0x28u, g.ldu64(state + 8u));
        g.st32(entropy + 0x30u, g.ld32(state + 0x10u));
    }
    g.st32(entropy + 0x34u, g.ld32(entropy + 0x34u) - 1u); // restarts_to_go
    ret(ctx, 1u);
}
} // namespace fn_0020bca0

// ===== 0x20BFE0 DecodeMcuAcFirst_20BFE0 (was 0020bfe0_DecodeMcuAcFirst_20BFE0.cpp) =====
// 0x20BFE0 DecodeMcuAcFirst(cinfo, mcuData): libjpeg jdphuff decode_mcu_AC_first. With restarts on and none left
// to go, process_restart first (as in 0x20BCA0). Unless the data ran short before, either counts down a pending
// EOB run, or decodes the block's AC coefficients Ss..Se with the scan's AC table (HUFF_DECODE inline: 8-bit
// lookahead through look_nbits +0x11C / look_sym +0x51C, else jpeg_huff_decode 0x21E6D0; refills by
// jpeg_fill_bit_buffer 0x21F860): each symbol is a zero run r and a size s; s != 0 reads and extends a value
// (tables 0x6A3FA0 / 0x6A3FE0) and stores it << Al at jpeg_natural_order (0x6A56B8) [k]; s == 0 with r == 15
// skips 16, else starts an EOB run of (1 << r) - 1 plus r more bits. Returns 1, or 0 when the restart marker or
// the bits ran out.
#include "ps2x_decomp.h"
namespace fn_0020bfe0 {
PS2X_DECOMP(0x20BFE0, DecodeMcuAcFirst, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), mcuData = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    const int saves[9][2] = {{16, 0xC0}, {20, 0x80}, {17, 0xB0}, {18, 0xA0}, {19, 0x90},
                             {21, 0x70}, {22, 0x60}, {23, 0x50}, {30, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    const uint32_t entropy = g.ld32(cinfo + 0x1BCu);
    const int32_t se = static_cast<int32_t>(g.ld32(cinfo + 0x194u));
    const uint32_t al = g.ld32(cinfo + 0x19Cu);
    const uint32_t br = frame.at(0);
    g.st32(br + 0x20u, al);
    const uint32_t extendTest = 0x6A3FA0u, extendOffset = 0x6A3FE0u, naturalOrder = 0x6A56B8u;

    if (g.ld32(cinfo + 0x114u) != 0 && g.ld32(entropy + 0x34u) == 0)
    {
        // process_restart
        const int32_t bitsLeft = static_cast<int32_t>(g.ld32(entropy + 0x18u));
        const uint32_t marker = g.ld32(cinfo + 0x1B8u);
        g.st32(marker + 0x18u, g.ld32(marker + 0x18u) + static_cast<uint32_t>((bitsLeft < 0 ? bitsLeft + 7 : bitsLeft) >> 3));
        g.st32(entropy + 0x18u, 0u);
        setReg(ctx, 5, -1 < bitsLeft ? 1u : 0u);
        setReg(ctx, 6, static_cast<uint32_t>(bitsLeft));
        setReg(ctx, 7, marker);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1B8u) + 8u), {}); // read_restart_marker(cinfo)
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0u);
        for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
            g.st32(entropy + 0x24u + static_cast<uint32_t>(ci) * 4u, 0u); // last_dc_val
        g.st32(entropy + 0x20u, 0u); // EOBRUN
        g.st32(entropy + 0x34u, g.ld32(cinfo + 0x114u));
        if (g.ld32(cinfo + 0x1A0u) == 0) // unread_marker
            g.st32(entropy + 8u, 0u);    // insufficient_data
    }

    if (g.ld32(entropy + 8u) == 0)
    {
        uint32_t eobrun = g.ld32(entropy + 0x20u);
        if (eobrun != 0)
            --eobrun; // still in an EOB run: nothing to decode for this block
        else
        {
            // bitread_working_state on the stack: next byte, bytes left, (get buffer +8, bits left +0x10), cinfo
            g.st32(br + 0x14u, cinfo);
            const uint32_t src = g.ld32(cinfo + 0x18u);
            const uint32_t block = g.ld32(mcuData);
            int32_t k = static_cast<int32_t>(g.ld32(cinfo + 0x190u)); // Ss
            g.st32(br + 0x24u, block);
            g.st32(br, g.ld32(src));
            g.st32(br + 4u, g.ld32(src + 4u));
            const uint32_t tbl = g.ld32(entropy + 0x48u); // ac_derived_tbl
            uint64_t get = g.ld64(entropy + 0x10u);
            int32_t bits = static_cast<int32_t>(g.ld32(entropy + 0x18u));
            const auto fill = [&](uint32_t need) {
                setReg(ctx, 4, br);
                setReg64(ctx, 5, get);
                setReg(ctx, 6, static_cast<uint32_t>(bits));
                setReg(ctx, 7, need);
                call(rdram, ctx, runtime, 0x21F860u, {}); // jpeg_fill_bit_buffer
                const bool ok = reg64(ctx, 2) != 0;
                get = g.ld64(br + 8u);
                bits = static_cast<int32_t>(g.ld32(br + 0x10u));
                return ok;
            };
            const auto peek = [&](uint32_t n) { // GET_BITS after bits -= n
                return static_cast<uint32_t>(static_cast<int64_t>(get) >> (static_cast<uint32_t>(bits) & 63u)) &
                       ((1u << (n & 31u)) - 1u);
            };

            for (; k <= se; ++k)
            {
                // HUFF_DECODE
                uint32_t sym = 0;
                bool slow = false;
                if (bits < 8)
                {
                    if (!fill(0))
                        return ret(ctx, 0u);
                    if (bits < 8)
                    {
                        slow = true;
                        setReg(ctx, 8, 1u);
                    }
                }
                if (!slow)
                {
                    const uint32_t look =
                        static_cast<uint32_t>(static_cast<int64_t>(get) >> ((static_cast<uint32_t>(bits) - 8u) & 63u)) & 0xFFu;
                    const uint32_t nb = g.ld32(tbl + 0x11Cu + look * 4u);
                    setReg(ctx, 8, nb);
                    if (nb != 0)
                    {
                        bits -= static_cast<int32_t>(nb);
                        sym = g.ld8(tbl + 0x51Cu + look);
                    }
                    else
                    {
                        slow = true;
                        setReg(ctx, 8, 9u);
                    }
                }
                if (slow)
                {
                    setReg(ctx, 4, br);
                    setReg64(ctx, 5, get);
                    setReg(ctx, 6, static_cast<uint32_t>(bits));
                    setReg(ctx, 7, tbl);
                    call(rdram, ctx, runtime, 0x21E6D0u, {}); // jpeg_huff_decode(br, get, bits, tbl, nb)
                    sym = static_cast<uint32_t>(reg64(ctx, 2));
                    get = g.ld64(br + 8u);
                    // PS2RECOMP-QUIRK: bltz on the 64-bit symbol looks at its low 32 bits
                    if (static_cast<int32_t>(sym) < 0)
                        return ret(ctx, 0u);
                    bits = static_cast<int32_t>(g.ld32(br + 0x10u));
                }

                const uint32_t r = static_cast<uint32_t>(static_cast<int32_t>(sym) >> 4);
                const uint32_t s = sym & 0xFu;
                if (s != 0)
                {
                    k += static_cast<int32_t>(r);
                    if (bits < static_cast<int32_t>(s) && !fill(s))
                        return ret(ctx, 0u);
                    setReg(ctx, 8, s << 2);
                    bits -= static_cast<int32_t>(s);
                    uint32_t v = peek(s);
                    if (static_cast<int32_t>(v) < static_cast<int32_t>(g.ld32(extendTest + (s << 2))))
                        v += g.ld32(extendOffset + (s << 2)); // HUFF_EXTEND
                    const uint32_t pos = g.ld32(naturalOrder + static_cast<uint32_t>(k) * 4u);
                    g.st16(block + pos * 2u, static_cast<uint16_t>(v << (al & 31u)));
                }
                else
                {
                    k += 15;
                    if (r != 15)
                    {
                        // EOBr: run of 2^r blocks, this one included
                        eobrun = 1u << (r & 31u);
                        if (r != 0)
                        {
                            if (bits < static_cast<int32_t>(r) && !fill(r))
                                return ret(ctx, 0u);
                            bits -= static_cast<int32_t>(r);
                            eobrun += peek(r);
                        }
                        --eobrun;
                        break;
                    }
                }
            }
            g.st32(g.ld32(cinfo + 0x18u), g.ld32(br));
            g.st32(g.ld32(cinfo + 0x18u) + 4u, g.ld32(br + 4u));
            g.st64(entropy + 0x10u, get);
            g.st32(entropy + 0x18u, static_cast<uint32_t>(bits));
        }
        g.st32(entropy + 0x20u, eobrun);
    }
    g.st32(entropy + 0x34u, g.ld32(entropy + 0x34u) - 1u); // restarts_to_go
    ret(ctx, 1u);
}
} // namespace fn_0020bfe0

// ===== 0x20C340 DecodeMcuDcRefine_20C340 (was 0020c340_DecodeMcuDcRefine_20C340.cpp) =====
// 0x20C340 DecodeMcuDcRefine(cinfo, mcuData): libjpeg jdphuff decode_mcu_DC_refine. With restarts on and none left
// to go, process_restart first (discards the buffered bits, reads the marker, clears the DC predictions and EOBRUN,
// restarts_to_go back to restart_interval). Then one bit per MCU block (bit reader on the stack, refilled through
// jpeg_fill_bit_buffer 0x21F860), which sets 1 << Al (+0x19C) in the block's DC coefficient. Returns 1, or 0 when
// the restart marker or the bits ran out.
#include "ps2x_decomp.h"
namespace fn_0020c340 {
PS2X_DECOMP(0x20C340, DecodeMcuDcRefine, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), mcuData = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const int saves[6][2] = {{16, 0x80}, {17, 0x70}, {21, 0x30}, {18, 0x60}, {19, 0x50}, {20, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));

    const uint32_t p1 = 1u << (g.ld32(cinfo + 0x19Cu) & 31u); // 1 << Al
    const uint32_t entropy = g.ld32(cinfo + 0x1BCu);
    if (g.ld32(cinfo + 0x114u) != 0 && g.ld32(entropy + 0x34u) == 0) // restart_interval, restarts_to_go
    {
        // process_restart
        const int32_t bitsLeft = static_cast<int32_t>(g.ld32(entropy + 0x18u));
        const uint32_t marker = g.ld32(cinfo + 0x1B8u);
        g.st32(marker + 0x18u, g.ld32(marker + 0x18u) + static_cast<uint32_t>((bitsLeft < 0 ? bitsLeft + 7 : bitsLeft) >> 3));
        g.st32(entropy + 0x18u, 0u);
        setReg(ctx, 5, -1 < bitsLeft ? 1u : 0u);
        setReg(ctx, 6, static_cast<uint32_t>(bitsLeft));
        setReg(ctx, 7, marker);
        const uint32_t ok = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1B8u) + 8u), {cinfo}); // read_restart_marker
        if (ok == 0)
            return ret(ctx, 0u);
        for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
            g.st32(entropy + 0x24u + static_cast<uint32_t>(ci) * 4u, 0u); // last_dc_val
        g.st32(entropy + 0x20u, 0u); // EOBRUN
        g.st32(entropy + 0x34u, g.ld32(cinfo + 0x114u));
        if (g.ld32(cinfo + 0x1A0u) == 0) // unread_marker
            g.st32(entropy + 8u, 0u); // insufficient_data
    }

    // bitread_working_state: next_input_byte, bytes_in_buffer, get_buffer, bits_left, cinfo
    const uint32_t br = frame.at(0);
    g.st32(br + 0x14u, cinfo);
    const uint32_t src = g.ld32(cinfo + 0x18u);
    g.st32(br, g.ld32(src));
    g.st32(br + 4u, g.ld32(src + 4u));
    uint64_t getBuffer = g.ld64(entropy + 0x10u);
    int32_t bits = static_cast<int32_t>(g.ld32(entropy + 0x18u));
    for (int32_t b = 0; b < static_cast<int32_t>(g.ld32(cinfo + 0x164u)); ++b)
    {
        const uint32_t block = g.ld32(mcuData + static_cast<uint32_t>(b) * 4u);
        if (bits <= 0)
        {
            setReg(ctx, 4, br);
            setReg64(ctx, 5, getBuffer);
            setReg(ctx, 6, static_cast<uint32_t>(bits));
            setReg(ctx, 7, 1u);
            const uint32_t filled = call(rdram, ctx, runtime, 0x21F860u, {}); // jpeg_fill_bit_buffer(br, get, bits, 1)
            getBuffer = g.ld64(br + 8u);
            if (filled == 0)
                return ret(ctx, 0u);
            bits = static_cast<int32_t>(g.ld32(br + 0x10u));
        }
        --bits;
        if ((getBuffer >> (static_cast<uint32_t>(bits) & 63u)) & 1u)
            g.st16(block, static_cast<uint16_t>(g.ld16(block) | p1));
    }
    g.st32(g.ld32(cinfo + 0x18u), g.ld32(br));
    g.st32(g.ld32(cinfo + 0x18u) + 4u, g.ld32(br + 4u));
    g.st64(entropy + 0x10u, getBuffer);
    g.st32(entropy + 0x18u, static_cast<uint32_t>(bits));
    g.st32(entropy + 0x34u, g.ld32(entropy + 0x34u) - 1u); // restarts_to_go
    ret(ctx, 1u);
}
} // namespace fn_0020c340

// ===== 0x20C518 DecodeMcuAcRefine_20C518 (was 0020c518_DecodeMcuAcRefine_20C518.cpp) =====
// 0x20C518 DecodeMcuAcRefine(cinfo, MCU_data): libjpeg jdphuff decode_mcu_AC_refine, with process_restart inline.
// Successive-approximation refinement of AC coefficients Ss..Se (zig-zag order from jpeg_natural_order at
// 0x6A56B8) of the one block: each Huffman symbol (lookahead table, or jpeg_huff_decode 0x21E6D0) gives a run r and
// a size s (anything but 0 / 1 warns JWRN_HUFF_BAD_CODE); a new coefficient gets +/-(1 << Al) by its sign bit, and
// every coefficient already non-zero that is passed gets a correction bit. A symbol with s = 0 and r < 15 starts an
// end-of-band run of 2^r plus r more bits; while one is running the band only gets correction bits. Bits come
// through jpeg_fill_bit_buffer (0x21F860); the bit buffer is shifted arithmetically (dsrav), as the game does.
// Running out of data undoes the new coefficients and returns 0; else the bit state and run are saved, the
// restart count goes down and it returns 1.
#include "ps2x_decomp.h"
namespace fn_0020c518 {
PS2X_DECOMP(0x20C518, DecodeMcuAcRefine, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64), mcuData = arg(ctx, 1);
    const Frame frame(ctx, 0x1E0);
    const int saves[9][2] = {{16, 0x1D0}, {23, 0x160}, {17, 0x1C0}, {18, 0x1B0}, {19, 0x1A0},
                             {20, 0x190}, {21, 0x180}, {22, 0x170}, {30, 0x150}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x140), reg64(ctx, 31));

    constexpr uint32_t kNaturalOrder = 0x6A56B8u;
    const uint32_t entropy = g.ld32(cinfo + 0x1BCu);
    // locals in the frame: the bit-reader state {next, left, get_buffer, bits_left, cinfo} at 0, newnz_pos at
    // 0x20, then Se, p1, m1, EOBRUN, block, tbl, num_newnz
    const uint32_t state = frame.at(0), newnz = frame.at(0x20), seAt = frame.at(0x120), p1At = frame.at(0x124);
    const uint32_t m1At = frame.at(0x128), eobAt = frame.at(0x12C), blockAt = frame.at(0x130);
    const uint32_t tblAt = frame.at(0x134), countAt = frame.at(0x138);
    g.st32(seAt, g.ld32(cinfo + 0x194u));
    const uint32_t al = g.ld32(cinfo + 0x19Cu);
    g.st32(p1At, 1u << (al & 31u));
    g.st32(m1At, 0xFFFFFFFFu << (al & 31u));
    const auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };

    if (g.ld32(cinfo + 0x114u) != 0 && g.ld32(entropy + 0x34u) == 0) // process_restart
    {
        const uint32_t bitsLeft = g.ld32(entropy + 0x18u);
        const uint32_t reader = g.ld32(cinfo + 0x1B8u);
        g.st32(reader + 0x18u, g.ld32(reader + 0x18u) +
                                    static_cast<uint32_t>(static_cast<int32_t>(bitsLeft) / 8)); // discarded_bytes
        g.st32(entropy + 0x18u, 0u);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, bitsLeft);
        setReg(ctx, 6, lt(0xFFFFFFFFu, bitsLeft) ? 1u : 0u);
        setReg(ctx, 7, reader);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1B8u) + 8u), {}); // read_restart_marker
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0u);
        for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
            g.st32(entropy + 0x24u + static_cast<uint32_t>(ci) * 4u, 0u); // last_dc_val
        g.st32(entropy + 0x20u, 0u); // EOBRUN
        g.st32(entropy + 0x34u, g.ld32(cinfo + 0x114u));
        if (g.ld32(cinfo + 0x1A0u) == 0)
            g.st32(entropy + 8u, 0u); // insufficient_data
    }

    if (g.ld32(entropy + 8u) == 0)
    {
        g.st32(state + 0x14u, cinfo);
        g.st32(countAt, 0u);
        g.st32(blockAt, g.ld32(mcuData));
        const uint32_t src = g.ld32(cinfo + 0x18u);
        g.st32(state, g.ld32(src));
        g.st32(state + 4u, g.ld32(src + 4u));
        uint32_t k = g.ld32(cinfo + 0x190u); // Ss
        g.st32(tblAt, g.ld32(entropy + 0x48u));
        g.st32(eobAt, g.ld32(entropy + 0x20u));
        uint64_t buffer = g.ld64(entropy + 0x10u);
        uint32_t bits = g.ld32(entropy + 0x18u);

        const auto fill = [&](uint32_t nbits) { // jpeg_fill_bit_buffer(&state, buffer, bits, nbits)
            setReg(ctx, 4, state);
            setReg64(ctx, 5, buffer);
            setReg(ctx, 6, bits);
            setReg(ctx, 7, nbits);
            call(rdram, ctx, runtime, 0x21F860u, {});
            return reg64(ctx, 2) != 0;
        };
        const auto peek = [&](uint32_t shift, uint32_t mask) {
            return static_cast<uint32_t>(static_cast<int64_t>(buffer) >> (shift & 63u)) & mask;
        };
        const auto undo = [&]() {
            while (static_cast<int32_t>(g.ld32(countAt)) > 0)
            {
                const uint32_t n = g.ld32(countAt) - 1u;
                g.st32(countAt, n);
                g.st16(g.ld32(blockAt) + g.ld32(newnz + n * 4u) * 2u, 0u);
            }
            ret(ctx, 0u);
        };
        // one correction bit for a coefficient already non-zero; false when the data ran out
        const auto correct = [&](uint32_t coef) {
            if (static_cast<int32_t>(bits) > 0)
                --bits;
            else
            {
                if (!fill(1u))
                    return false;
                buffer = g.ld64(state + 8u);
                bits = g.ld32(state + 0x10u) - 1u;
            }
            if (peek(bits, 1u) != 0)
            {
                const int16_t v = static_cast<int16_t>(g.ld16(coef));
                if ((static_cast<uint32_t>(static_cast<int32_t>(v)) & g.ld32(p1At)) == 0)
                    g.st16(coef, static_cast<uint16_t>(g.ld16(coef) + (v >= 0 ? g.ld32(p1At) : g.ld32(m1At))));
            }
            return true;
        };
        const auto coefAt = [&](uint32_t kk) { return g.ld32(blockAt) + g.ld32(kNaturalOrder + kk * 4u) * 2u; };

        if (g.ld32(eobAt) == 0)
        {
            while (!lt(g.ld32(seAt), k))
            {
                // HUFF_DECODE
                uint32_t sym;
                bool slow = false;
                if (lt(bits, 8u))
                {
                    if (!fill(0u))
                        return undo();
                    bits = g.ld32(state + 0x10u);
                    buffer = g.ld64(state + 8u);
                    if (lt(bits, 8u))
                    {
                        setReg(ctx, 8, 1u);
                        slow = true;
                    }
                }
                if (!slow)
                {
                    const uint32_t look = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int64_t>(buffer) >> ((bits - 8u) & 63u))) & 0xFFu;
                    const uint32_t tbl = g.ld32(tblAt);
                    const uint32_t nb = g.ld32(tbl + 0x11Cu + look * 4u);
                    setReg(ctx, 8, nb != 0 ? nb : 9u);
                    if (nb != 0)
                    {
                        bits -= nb;
                        sym = g.ld8(tbl + 0x51Cu + look);
                    }
                    else
                        slow = true;
                }
                if (slow)
                {
                    setReg(ctx, 4, state);
                    setReg64(ctx, 5, buffer);
                    setReg(ctx, 6, bits);
                    setReg(ctx, 7, g.ld32(tblAt));
                    call(rdram, ctx, runtime, 0x21E6D0u, {}); // jpeg_huff_decode
                    sym = static_cast<uint32_t>(reg64(ctx, 2));
                    buffer = g.ld64(state + 8u);
                    if (static_cast<int32_t>(sym) < 0)
                        return undo();
                    bits = g.ld32(state + 0x10u);
                }
                int32_t r = static_cast<int32_t>(sym) >> 4;
                uint32_t s = sym & 0xFu;
                bool endOfBand = false;
                if (s != 0)
                {
                    if (s != 1u)
                    {
                        const uint32_t e = g.ld32(cinfo);
                        g.st32(e + 0x14u, 0x76u); // WARNMS(cinfo, JWRN_HUFF_BAD_CODE)
                        setReg64(ctx, 4, cinfo64);
                        setReg(ctx, 5, 0xFFFFFFFFu);
                        setReg(ctx, 6, e);
                        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {});
                    }
                    if (static_cast<int32_t>(bits) > 0)
                        --bits;
                    else
                    {
                        if (!fill(1u))
                            return undo();
                        buffer = g.ld64(state + 8u);
                        bits = g.ld32(state + 0x10u) - 1u;
                    }
                    s = peek(bits, 1u) != 0 ? g.ld32(p1At) : g.ld32(m1At);
                }
                else if (r != 15)
                {
                    const uint32_t run = 1u << (static_cast<uint32_t>(r) & 31u);
                    g.st32(eobAt, run);
                    if (r != 0)
                    {
                        if (lt(bits, static_cast<uint32_t>(r)))
                        {
                            if (!fill(static_cast<uint32_t>(r)))
                                return undo();
                            buffer = g.ld64(state + 8u);
                            bits = g.ld32(state + 0x10u);
                        }
                        bits -= static_cast<uint32_t>(r);
                        const uint32_t more = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int64_t>(buffer) >> (bits & 63u))) &
                                              (g.ld32(eobAt) - 1u);
                        g.st32(eobAt, g.ld32(eobAt) + more);
                    }
                    endOfBand = true;
                }
                if (endOfBand)
                    break;
                // skip r zero coefficients (correcting the non-zero ones on the way)
                do
                {
                    const uint32_t coef = coefAt(k);
                    if (g.ld16(coef) != 0)
                    {
                        if (!correct(coef))
                            return undo();
                    }
                    else if (--r < 0)
                        break;
                    ++k;
                } while (!lt(g.ld32(seAt), k));
                if (s != 0)
                {
                    const uint32_t pos = g.ld32(kNaturalOrder + k * 4u);
                    const uint32_t n = g.ld32(countAt);
                    g.st32(countAt, n + 1u);
                    g.st16(g.ld32(blockAt) + pos * 2u, static_cast<uint16_t>(s));
                    g.st32(newnz + n * 4u, pos);
                }
                ++k;
            }
        }
        if (g.ld32(eobAt) != 0)
        {
            for (; !lt(g.ld32(seAt), k); ++k)
            {
                const uint32_t coef = coefAt(k);
                if (g.ld16(coef) != 0 && !correct(coef))
                    return undo();
            }
            g.st32(eobAt, g.ld32(eobAt) - 1u);
        }
        const uint32_t src2 = g.ld32(cinfo + 0x18u);
        g.st32(src2, g.ld32(state));
        g.st32(g.ld32(cinfo + 0x18u) + 4u, g.ld32(state + 4u));
        g.st64(entropy + 0x10u, buffer);
        g.st32(entropy + 0x18u, bits);
        g.st32(entropy + 0x20u, g.ld32(eobAt));
    }
    g.st32(entropy + 0x34u, g.ld32(entropy + 0x34u) - 1u); // restarts_to_go
    ret(ctx, 1u);
}
} // namespace fn_0020c518

// ===== 0x20CA90 JpegInitPhuffDecoder (was 0020ca90_JpegInitPhuffDecoder.cpp) =====
// 0x20CA90 JpegInitPhuffDecoder(cinfo): libjpeg's jinit_phuff_decoder (jdphuff.c): the 0x50-byte entropy decoder
// (alloc_small, pool 1) goes to cinfo+0x1BC with start_pass 0x20B978 and its four derived_tbls (+0x38..+0x44) cleared;
// then coef_bits (cinfo+0xA0) gets num_components (+0x24) * 64 ints (alloc_small), all -1. v0 is what the game
// leaves there: 0 after the fill, or the coef_bits pointer when there are no components.
#include "ps2x_decomp.h"
namespace fn_0020ca90 {
PS2X_DECOMP(0x20CA90, JpegInitPhuffDecoder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    Frame frame(ctx, 0x20);
    // the game's frame: what its prologue saved, read back by its epilogue (a fill through a stray pointer can
    // overwrite it, and then the game returns with those values)
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x0), reg64(ctx, 31));
    const auto restore = [&]
    {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10)), 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x0)));
    };
    const uint32_t entropy = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 1u, 0x50u});
    g.st32(cinfo + 0x1BCu, entropy);
    g.st32(entropy + 0x0u, 0x20B978u);
    for (int i = 3; i >= 0; --i) // derived_tbls[i] = NULL, from the last one down
        g.st32(entropy + 0x38u + 4u * static_cast<uint32_t>(i), 0);
    const uint32_t coefBits =
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 1u, g.ld32(cinfo + 0x24u) << 8});
    g.st32(cinfo + 0xA0u, coefBits);
    if (static_cast<int32_t>(g.ld32(cinfo + 0x24u)) <= 0)
    {
        restore();
        ret(ctx, coefBits);
        return;
    }
    uint32_t out = coefBits;
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci)
        for (int i = 0; i < 64; ++i, out += 4u)
            g.st32(out, 0xFFFFFFFFu);
    restore();
    ret(ctx, 0);
}
} // namespace fn_0020ca90

// ===== 0x20CB60 CreateBuffers_20CB60 (was 0020cb60_CreateBuffers_20CB60.cpp) =====
// 0x20CB60 CreateBuffers(obj, withData): makes the object's 0x1C-byte buffer record through its allocator
// (allocator = obj+4: rec = allocator[0](obj, 1, 0x1C)), keeps it at +0x1B0 and sets it up {+0 = 0x20CC58, +8 = 0,
// +0xC = 0}. When the object has a count (+0x54): the record's +0x10 = obj+0x138, and either (withData) +8 =
// allocator[4](obj, 1, 0, width * height (+0x70 * +0x78), RoundDownVia329360(+0x74, +0x138), +0x10), or +0xC =
// allocator[2](obj, 1, width * height). Returns what the last call or load leaves.
#include "ps2x_decomp.h"
namespace fn_0020cb60 {
PS2X_DECOMP(0x20CB60, CreateBuffers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), withData = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const auto multiply = [&](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };

    const uint32_t record = call(rdram, ctx, runtime, g.ld32(g.ld32(obj + 4u)), {obj, 1u, 0x1Cu});
    g.st32(obj + 0x1B0u, record);
    g.st32(record + 8u, 0);
    g.st32(record + 0u, 0x20CC58u);
    g.st32(record + 0xCu, 0);
    const uint32_t count = g.ld32(obj + 0x54u);
    if (count == 0)
        return ret(ctx, count);
    const uint32_t bits = g.ld32(obj + 0x138u);
    g.st32(record + 0x10u, bits);
    if (withData != 0)
    {
        const uint32_t pixels = multiply(g.ld32(obj + 0x70u), g.ld32(obj + 0x78u));
        const uint32_t allocator = g.ld32(obj + 4u);
        // the width and bits go in zero-extended (lwu, dsll32 / dsrl32)
        setReg64(ctx, 4, g.ld32(obj + 0x74u));
        setReg64(ctx, 5, bits);
        setReg64(ctx, 7, sext(bits));
        const uint32_t rowBytes = call(rdram, ctx, runtime, 0x2121A0u); // RoundDownVia329360
        const uint32_t fn = g.ld32(allocator + 0x10u);
        setReg(ctx, 3, fn);
        setReg64(ctx, 8, sext(rowBytes));
        setReg(ctx, 9, g.ld32(record + 0x10u));
        const uint32_t data = call(rdram, ctx, runtime, fn, {obj, 1u, 0u, pixels});
        g.st32(record + 8u, data);
        return ret(ctx, data);
    }
    const uint32_t pixels = multiply(g.ld32(obj + 0x70u), g.ld32(obj + 0x78u));
    const uint32_t allocator = g.ld32(obj + 4u);
    setReg(ctx, 3, allocator);
    setReg(ctx, 7, bits);
    const uint32_t extra = call(rdram, ctx, runtime, g.ld32(allocator + 8u), {obj, 1u, pixels});
    g.st32(record + 0xCu, extra);
    ret(ctx, extra);
}
} // namespace fn_0020cb60

// ===== 0x20CC58 StartPassMain_20CC58 (was 0020cc58_StartPassMain_20CC58.cpp) =====
// 0x20CC58 StartPassMain(cinfo, mode): libjpeg's start_pass_main for the buffered main controller (+0x1B0: {+4
// process_data, +8 whole image, +0xC buffer, +0x10 rows, +0x14 / +0x18 counters}). Mode 0 (pass through): with
// +0x54 set it uses its own row buffer (process_data 0x20CD90, the buffer fetched once through the memory manager
// +4's +0x1C callback(cinfo, whole, 0, rows, 1)), else the next stage's (+0x1C4's +4). Mode 2: needs the whole
// image (else error 4), process_data 0x20CF48 (FeedRows). Mode 3: the same check, 0x20CE38 (PullRows). Mode 1 and
// any other: error 4 (bad buffer mode). Then both counters are cleared. Returns what the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_0020cc58 {
PS2X_DECOMP(0x20CC58, StartPassMain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), mode = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    const uint32_t main = g.ld32(cinfo + 0x1B0u);
    const auto badMode = [&] {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 4u);
        const uint32_t e = g.ld32(cinfo);
        const uint32_t fn = g.ld32(e);
        setReg(ctx, 3, fn);
        setReg(ctx, 5, err);
        return call(rdram, ctx, runtime, fn, {cinfo, err, cinfo}); // a2 keeps cinfo (the game's copy of it)
    };

    setReg(ctx, 6, cinfo);
    uint32_t result;
    if (mode == 2u)
    {
        if (g.ld32(main + 8u) == 0)
            badMode();
        result = 0x20CF48u;
        g.st32(main + 4u, result);
    }
    else if (mode == 0u)
    {
        if (g.ld32(cinfo + 0x54u) == 0)
        {
            result = g.ld32(cinfo + 0x1C4u);
            g.st32(main + 4u, g.ld32(result + 4u));
        }
        else
        {
            result = 0x20CD90u;
            g.st32(main + 4u, result);
            if (g.ld32(main + 0xCu) == 0)
            {
                const uint32_t mem = g.ld32(cinfo + 4u);
                const uint32_t fn = g.ld32(mem + 0x1Cu);
                setReg(ctx, 3, mem);
                setReg(ctx, 8, 1);
                result = call(rdram, ctx, runtime, fn, {cinfo, g.ld32(main + 8u), 0u, g.ld32(main + 0x10u)});
                g.st32(main + 0xCu, result);
            }
        }
    }
    else if (mode == 3u)
    {
        if (g.ld32(main + 8u) == 0)
            badMode();
        result = 0x20CE38u;
        g.st32(main + 4u, result);
    }
    else
        result = badMode();
    g.st32(main + 0x14u, 0);
    g.st32(main + 0x18u, 0);
    ret(ctx, result);
}
} // namespace fn_0020cc58

// ===== 0x20CD90 JpegPostProcess1Pass (was 0020cd90_JpegPostProcess1Pass.cpp) =====
// 0x20CD90 JpegPostProcess1Pass(cinfo, input_buf, in_row_group_ctr, in_row_groups_avail, output_buf, out_row_ctr,
// out_rows_avail): libjpeg's post_process_1pass: upsamples at most post->strip_height (cinfo->post at +0x1B0:
// +0xC buffer, +0x10 strip_height) rows into the strip buffer (cinfo->upsample at +0x1C4, method +4), colour-
// quantizes them into output_buf + *out_row_ctr (cinfo->cquantize at +0x1CC, method +4), and advances
// *out_row_ctr by the rows made (returned).
#include "ps2x_decomp.h"
namespace fn_0020cd90 {
PS2X_DECOMP(0x20CD90, JpegPostProcess1Pass, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t cinfo = arg(ctx, 0), outputBuf = arg(ctx, 4), outRowCtr = arg(ctx, 5), outRowsAvail = arg(ctx, 6);
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16); // s2
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16); // s3
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16); // s1
    const uint32_t post = g.ld32(cinfo + 0x1B0u);
    const uint32_t numRows = frame.at(0x0);
    const uint32_t stripHeight = g.ld32(post + 0x10u);
    g.st32(numRows, 0);
    uint32_t maxRows = outRowsAvail - g.ld32(outRowCtr);
    if (stripHeight < maxRows)
        maxRows = stripHeight;
    const uint32_t upsample = g.ld32(cinfo + 0x1C4u);
    const uint32_t upsampleFn = g.ld32(upsample + 0x4u);
    call(rdram, ctx, runtime, upsampleFn, // (t3 holds the method's address, as in the game)
         {cinfo, arg(ctx, 1), arg(ctx, 2), arg(ctx, 3), g.ld32(post + 0xCu), numRows, maxRows, upsampleFn});
    const uint32_t cquantize = g.ld32(cinfo + 0x1CCu);
    call(rdram, ctx, runtime, g.ld32(cquantize + 0x4u),
         {cinfo, g.ld32(post + 0xCu), outputBuf + g.ld32(outRowCtr) * 4u, g.ld32(numRows)});
    const uint32_t rows = g.ld32(outRowCtr) + g.ld32(numRows);
    g.st32(outRowCtr, rows);
    ret(ctx, rows);
}
} // namespace fn_0020cd90

// ===== 0x20CE38 PullRows_20CE38 (was 0020ce38_PullRows_20CE38.cpp) =====
// 0x20CE38 PullRows(cinfo, a1, a2, a3, &outRow t1): the decompressing side of FeedRows. At a strip's start its rows
// are fetched (the memory manager +4's +0x1C callback(cinfo, array, start, rows, 1)). The +0x1C4 stage's +4
// callback(cinfo, a1, a2, a3, rowPointers, &fill, rows per strip) fills rows; the rows it added go on to the +0x1CC
// stage's +4 callback(cinfo, rowPointers + oldFill * 4, 0, n) and the output row moves on by them. A full strip
// starts the next one. Returns 1 while the strip is not full, else the new strip start.
#include "ps2x_decomp.h"
namespace fn_0020ce38 {
PS2X_DECOMP(0x20CE38, PullRows, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), a1 = arg(ctx, 1), a2 = arg(ctx, 2), a3 = arg(ctx, 3);
    const uint32_t outRowAt = arg(ctx, 5);
    const Frame frame(ctx, 0x70);

    const uint32_t rec = g.ld32(cinfo + 0x1B0u);
    if (g.ld32(rec + 0x18u) == 0)
    {
        const uint32_t mem = g.ld32(cinfo + 4u);
        setReg(ctx, 3, mem);
        setReg(ctx, 8, 1);
        g.st32(rec + 0xCu, call(rdram, ctx, runtime, g.ld32(mem + 0x1Cu), {cinfo, g.ld32(rec + 8u),
                                                                           g.ld32(rec + 0x14u), g.ld32(rec + 0x10u)}));
    }
    const uint32_t fillStage = g.ld32(cinfo + 0x1C4u);
    const uint32_t fn = g.ld32(fillStage + 4u);
    setReg(ctx, 2, fillStage);
    setReg(ctx, 3, fn);
    setReg(ctx, 8, g.ld32(rec + 0xCu));
    setReg(ctx, 10, g.ld32(rec + 0x10u));
    const uint32_t before = g.ld32(rec + 0x18u);
    setReg(ctx, 9, rec + 0x18u);
    call(rdram, ctx, runtime, fn, {cinfo, a1, a2, a3});
    const uint32_t after = g.ld32(rec + 0x18u);
    if (before < after)
    {
        const uint32_t n = after - before;
        const uint32_t stage = g.ld32(cinfo + 0x1CCu);
        const uint32_t fn2 = g.ld32(stage + 4u);
        setReg(ctx, 3, g.ld32(rec + 0xCu));
        setReg(ctx, 8, fn2);
        call(rdram, ctx, runtime, fn2, {cinfo, g.ld32(rec + 0xCu) + before * 4u, 0u, n});
        g.st32(outRowAt, g.ld32(outRowAt) + n);
    }
    const uint32_t strip = g.ld32(rec + 0x10u);
    if (g.ld32(rec + 0x18u) < strip)
        return ret(ctx, 1);
    const uint32_t start = g.ld32(rec + 0x14u) + strip;
    g.st32(rec + 0x18u, 0);
    g.st32(rec + 0x14u, start);
    ret(ctx, start);
}
} // namespace fn_0020ce38

// ===== 0x20CF48 FeedRows_20CF48 (was 0020cf48_FeedRows_20CF48.cpp) =====
// 0x20CF48 FeedRows(cinfo, a1, a2, a3, input t0, &inRow t1, rowsAvail t2): passes rows on through the buffer record
// (+0x1B0: {+8 array, +0xC row pointers, +0x10 rows per strip, +0x14 strip start, +0x18 rows in strip}). At a strip's
// start its rows are fetched (the memory manager +4's +0x1C callback(cinfo, array, start, rows, 0)). As many rows as
// fit (what is left of the strip, of the input, and of the image height +0x74) go to the +0x1CC stage's +4
// callback(cinfo, rowPointers + filled * 4, input + inRow * 4, n); the input row and the strip fill move on, and a
// full strip starts the next one. Returns the new fill, or the new strip start when the strip was full.
#include "ps2x_decomp.h"
namespace fn_0020cf48 {
PS2X_DECOMP(0x20CF48, FeedRows, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), input = arg(ctx, 4), inRowAt = arg(ctx, 5), rowsAvail = arg(ctx, 6);
    const Frame frame(ctx, 0x70);

    const uint32_t rec = g.ld32(cinfo + 0x1B0u);
    if (g.ld32(rec + 0x18u) == 0)
    {
        const uint32_t mem = g.ld32(cinfo + 4u);
        const uint32_t fn = g.ld32(mem + 0x1Cu);
        setReg(ctx, 3, mem);
        setReg(ctx, 8, 0);
        g.st32(rec + 0xCu, call(rdram, ctx, runtime, fn, {cinfo, g.ld32(rec + 8u), g.ld32(rec + 0x14u),
                                                          g.ld32(rec + 0x10u)}));
    }
    const uint32_t filled = g.ld32(rec + 0x18u);
    const uint32_t inRow = g.ld32(inRowAt);
    uint32_t n = g.ld32(rec + 0x10u) - filled;
    uint32_t limit = rowsAvail - inRow;
    if (limit < n)
        n = limit;
    const uint32_t height = g.ld32(cinfo + 0x74u);
    limit = height - g.ld32(rec + 0x14u);
    if (limit < n)
        n = limit;
    const uint32_t stage = g.ld32(cinfo + 0x1CCu);
    const uint32_t fn = g.ld32(stage + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 8, height);
    setReg(ctx, 9, filled * 4u);
    setReg(ctx, 10, limit);
    call(rdram, ctx, runtime, fn, {cinfo, g.ld32(rec + 0xCu) + filled * 4u, input + inRow * 4u, n});
    g.st32(inRowAt, g.ld32(inRowAt) + n);
    const uint32_t now = g.ld32(rec + 0x18u) + n;
    g.st32(rec + 0x18u, now);
    const uint32_t strip = g.ld32(rec + 0x10u);
    if (now < strip)
        return ret(ctx, now);
    g.st32(rec + 0x18u, 0);
    const uint32_t start = g.ld32(rec + 0x14u) + strip;
    g.st32(rec + 0x14u, start);
    ret(ctx, start);
}
} // namespace fn_0020cf48

// ===== 0x20D058 H2v2FancyUpsample_20D058 (was 0020d058_H2v2FancyUpsample_20D058.cpp) =====
// 0x20D058 H2v2FancyUpsample(cinfo, comp, in, out*): libjpeg jdsample h2v2_fancy_upsample. Each input row makes two
// output rows, mixing it 3:1 with the row above, then the row below (column sums), and each sum 3:1 with its
// neighbours across (+8 / +7 rounding, >> 4); the first and last columns use the sum alone. Rows until
// max_v_samp_factor (+0x138); the width is comp +0x28 (counted down from width - 2 until 0). A leaf that saves its
// s-registers on the stack. Returns 0, or max_v_samp_factor when it is not positive.
#include "ps2x_decomp.h"
namespace fn_0020d058 {
PS2X_DECOMP(0x20D058, H2v2FancyUpsample, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), comp = arg(ctx, 1), in = arg(ctx, 2);
    const uint32_t out = g.ld32(arg(ctx, 3));
    const Frame frame(ctx, 0x40);
    for (int s = 0; s <= 3; ++s)
        std::memcpy(mem(rdram, frame.at(0x30u - 0x10u * static_cast<uint32_t>(s))), &ctx->r[16 + s], 16);

    const int32_t maxV = static_cast<int32_t>(g.ld32(cinfo + 0x138u));
    if (maxV <= 0)
        return ret(ctx, static_cast<uint32_t>(maxV));
    uint32_t outRow = 0;
    for (uint32_t inRow = 0; static_cast<int32_t>(outRow) < static_cast<int32_t>(g.ld32(cinfo + 0x138u)); ++inRow)
    {
        const uint32_t rowSlot = in + inRow * 4u;
        uint32_t outSlot = out + outRow * 4u;
        for (int v = 0; v < 2; ++v, outSlot += 4u)
        {
            uint32_t p0 = g.ld32(rowSlot);
            uint32_t p1 = g.ld32(v == 0 ? rowSlot - 4u : rowSlot + 4u);
            uint32_t dst = g.ld32(outSlot);
            ++outRow;
            int32_t thisSum = static_cast<int32_t>(g.ld8(p0) * 3u + g.ld8(p1));
            int32_t nextSum = static_cast<int32_t>(g.ld8(p0 + 1u) * 3u + g.ld8(p1 + 1u));
            g.st8(dst, static_cast<uint8_t>((thisSum * 4 + 8) >> 4));
            g.st8(dst + 1u, static_cast<uint8_t>((thisSum * 3 + nextSum + 7) >> 4));
            int32_t lastSum = thisSum;
            thisSum = nextSum;
            p0 += 2u;
            p1 += 2u;
            dst += 2u;
            for (uint32_t n = g.ld32(comp + 0x28u) - 2u; n != 0; --n)
            {
                nextSum = static_cast<int32_t>(g.ld8(p0) * 3u + g.ld8(p1));
                g.st8(dst, static_cast<uint8_t>((thisSum * 3 + lastSum + 8) >> 4));
                g.st8(dst + 1u, static_cast<uint8_t>((thisSum * 3 + nextSum + 7) >> 4));
                lastSum = thisSum;
                thisSum = nextSum;
                ++p0;
                ++p1;
                dst += 2u;
            }
            g.st8(dst + 1u, static_cast<uint8_t>((thisSum * 4 + 7) >> 4));
            g.st8(dst, static_cast<uint8_t>((thisSum * 3 + lastSum + 8) >> 4));
        }
    }
    ret(ctx, 0u);
}
} // namespace fn_0020d058
