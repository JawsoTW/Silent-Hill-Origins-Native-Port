// Hand-written game functions 0x1E4908 to 0x1EC6F8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1E4908 SetGlobal33E704_1E4908
//   0x1E4918 Nothing_1E4918
//   0x1E4928 ReturnArg0_1E4928
//   0x1E4930 DeletingDtor_1E4930
//   0x1E4958 ClearScreenTiles_1E7438
//   0x1E4AC0 DrawBlurStrips_1E4AC0
//   0x1E4CC0 DrawLetterbox
//   0x1E5000 DrawGlowGrid_1E5000
//   0x1E5218 DrawLightRays
//   0x1E55B8 DrawGlowEffect
//   0x1E59C8 TimeSetup1E59C8
//   0x1E5A80 DrawScreenSplit
//   0x1E5E00 InitGlow_1E5E00
//   0x1E5F98 DrawTinted_1E5F98
//   0x1E61C8 SetTriple_1E61C8
//   0x1E61E8 SetupTiles_1E61E8
//   0x1E6330 SetFog_1E6330
//   0x1E6450 InitNoise_1E6450
//   0x1E6640 DrawScreenShake
//   0x1E69C8 SendNoiseFx
//   0x1E6C70 DrawScreenNoise
//   0x1E71F0 SetColorAndAlpha
//   0x1E7240 Reset246AF8AndGet247788
//   0x1E7280 FlushPacket_1E7280
//   0x1E73B8 PushPacketBuffer
//   0x1E73D0 PopPacketBuffer
//   0x1E73E8 PacketBegin
//   0x1E7438 PacketAddQword
//   0x1E7458 DrawScreenStrips
//   0x1E7700 DrawScreenBlur
//   0x1E7AA8 DrawFullScreen_1E7AA8
//   0x1E7CA0 SetPair_1E7CA0
//   0x1E7CB8 MakeBasis_1E7CB8
//   0x1E7EC8 SetKeyTiming_1E7EC8
//   0x1E8098 SeekKeyTiming_1E8098
//   0x1E8270 UpdateParticles
//   0x1E86D8 EmitParticles
//   0x1E89C8 ScatterParticles_1E89C8
//   0x1E8C18 EmitSphereParticles
//   0x1E9000 EmitRingParticles
//   0x1E93F8 EmitMeshParticles
//   0x1E9768 GetBoneFrame_1E9768
//   0x1E9930 EmitConeParticles
//   0x1E9C68 SetupMotion_1EC080
//   0x1E9D90 GatherValues_1E9D90
//   0x1E9E08 SphereFalloffPush
//   0x1E9EB8 SphereFalloffSide
//   0x1E9F70 NewKeyTable
//   0x1EA058 VcallOf24CB50Slot4
//   0x1EA090 BuildNodeTree
//   0x1EA3B0 BakeColourFrames
//   0x1EAC28 MergeDuplicates_1EAC28
//   0x1EAE50 BakeTrackFrames
//   0x1EB6C0 LoadPathFloats_1EB6C0
//   0x1EB808 LoadTracks_1EB808
//   0x1EB9C8 LoadPath_1EB9C8
//   0x1EBB00 SampleKeys_1EBB00
//   0x1EBD48 DestroyByType_1EBD48
//   0x1EBF70 TreeMarkAll50
//   0x1EBFC8 TreeClearAll50
//   0x1EC020 Call226528Of1C
//   0x1EC058 GetPart1CData
//   0x1EC080 Call226528Of20
//   0x1EC0B8 GetChildRoot
//   0x1EC0D8 NewArrayHeader
//   0x1EC150 FreePtrArray
//   0x1EC1D0 FreeTree1EC1D0
//   0x1EC260 CloneNode_1EC260
//   0x1EC378 AddEffect_1EC378
//   0x1EC4E8 Run1EA090IfBelow4
//   0x1EC538 FreeNode_1EC538
//   0x1EC5C0 KindRecord_1EC5C0
//   0x1EC668 SetFlag10AndRestart
//   0x1EC6B8 SetFlag10AndRestart_2
//   0x1EC6F8 UpdateMotion_1EC6F8

// ===== 0x1E4908 SetGlobal33E704_1E4908 (was 001e4908_SetGlobal33E704_1E4908.cpp) =====
// 0x1E4908 SetGlobal33E704_1E4908(value): the word at 0x33E704 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_001e4908 {
PS2X_DECOMP(0x1E4908, SetGlobal33E704_1E4908, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x33E704u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_001e4908

// ===== 0x1E4918 Nothing_1E4918 (was 001e4918_Nothing_1E4918.cpp) =====
// 0x1E4918 Nothing_1E4918(): does nothing.
#include "ps2x_decomp.h"
namespace fn_001e4918 {
PS2X_DECOMP(0x1E4918, Nothing_1E4918, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001e4918

// ===== 0x1E4928 ReturnArg0_1E4928 (was 001e4928_ReturnArg0_1E4928.cpp) =====
// 0x1E4928 ReturnArg0_1E4928(): returns its argument 0 unchanged.
#include "ps2x_decomp.h"
namespace fn_001e4928 {
PS2X_DECOMP(0x1E4928, ReturnArg0_1E4928, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (argument 0, the whole register)
    retVoid(ctx);
}
} // namespace fn_001e4928

// ===== 0x1E4930 DeletingDtor_1E4930 (was 001e4930_DeletingDtor_1E4930.cpp) =====
// 0x1E4930 DeletingDtor_1E4930(obj, flags): frees obj (0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_001e4930 {
PS2X_DECOMP(0x1E4930, DeletingDtor_1E4930, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001e4930

// ===== 0x1E4958 ClearScreenTiles_1E7438 (was 001e4958_ClearScreenTiles_1E7438.cpp) =====
// 0x1E4958 ClearScreenTiles_1E7438(w, h): PacketAddQword(0, 0x116), then for each 64 x 64 tile (w, h rounded toward 0
// to tiles) four more qwords: (3, xy of the corner + 16), (5, ...), (3, ... + 0x410), (5, ...) with the tile's
// coordinates packed in the upper bits as the game builds them (64-bit shifts).
#include "ps2x_decomp.h"
namespace fn_001e4958 {
PS2X_DECOMP(0x1E4958, ClearScreenTiles_1E7438, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const int64_t w = static_cast<int64_t>(reg64(ctx, 4)), h = static_cast<int64_t>(reg64(ctx, 5));
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x116);
    call(rdram, ctx, runtime, 0x1E7438u);
    const uint32_t hr = h > -1 ? static_cast<uint32_t>(h) : static_cast<uint32_t>(h) + 0x3Fu;
    const uint32_t wr = w > -1 ? static_cast<uint32_t>(w) : static_cast<uint32_t>(w) + 0x3Fu;
    const int32_t rows = static_cast<int32_t>(hr) >> 6, cols = static_cast<int32_t>(wr) >> 6;
    if (rows <= 0)
        return ret(ctx, static_cast<uint32_t>(rows));
    auto put = [&](uint32_t kind, uint64_t v) {
        setReg(ctx, 4, kind);
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u);
    };
    for (int32_t row = 0; row < rows; ++row)
    {
        if (cols <= 0)
            continue;
        const uint32_t r = static_cast<uint32_t>(row);
        const uint64_t hiA = static_cast<uint64_t>(sext((r << 10) + 0x10u)) << 16;
        const uint64_t hiB = static_cast<uint64_t>(sext(r << 9)) << 16;
        const uint64_t hiC = static_cast<uint64_t>(sext((r << 10) + 0x410u)) << 16;
        const uint64_t hiD = static_cast<uint64_t>(sext(((r << 5) + 0x20u) << 4)) << 16;
        setReg(ctx, 6, static_cast<uint32_t>(cols));
        for (int32_t c = 0; c < cols; ++c)
        {
            const uint32_t k = static_cast<uint32_t>(c);
            put(3, sext(0x10u + k * 0x400u) | hiA);
            put(5, sext(k << 9) | hiB);
            put(3, sext(0x410u + k * 0x400u) | hiC);
            put(5, sext(0x200u + k * 0x200u) | hiD);
        }
    }
    ret(ctx, wr); // the game's last delay slot reloads the rounded width into v0
}
} // namespace fn_001e4958

// ===== 0x1E4AC0 DrawBlurStrips_1E4AC0 (was 001e4ac0_DrawBlurStrips_1E4AC0.cpp) =====
// 0x1E4AC0 DrawBlurStrips_1E4AC0(w, h): adds GS register writes (0x1E7438(register, 64-bit value)): 0x00 = 0x106;
// for each 128-pixel column k (w / 128, toward zero) the XYZ 0x05 pair 0x1400 + 0x200k and 0x1600 + 0x200k | (h / 4)
// << 20; 0x42 = 0x94, 0x00 = 0x156, 0x01 = 0x80808080; then for bands b = 0..3 (len = h - b, at most 32) and each
// column the UV / XYZ pairs 0x03 = 0x10 + 0x400k | (b << 10 + 0x10) << 16, 0x05 = 0x1400 + 0x200k | b << 25, 0x03 =
// 0x410 + 0x400k | ((64b + 2 len) * 16 + 0x10) << 16, 0x05 = 0x1600 + 0x200k | (32b + len) << 20. Returns 0.
#include "ps2x_decomp.h"
namespace fn_001e4ac0 {
PS2X_DECOMP(0x1E4AC0, DrawBlurStrips_1E4AC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const int32_t w = static_cast<int32_t>(arg(ctx, 0)), h = static_cast<int32_t>(arg(ctx, 1));
    auto gsWrite = [&](uint32_t reg, uint64_t value)
    {
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    gsWrite(0x00u, 0x106u);
    setReg(ctx, 6, static_cast<uint32_t>(h));
    const int32_t rows = (h < 0 ? h + 3 : h) >> 2;
    const int32_t cols = (w < 0 ? w + 127 : w) >> 7;
    if (cols > 0)
    {
        const uint64_t y = sext(static_cast<uint32_t>(rows) << 4) << 16;
        for (int32_t k = 0; k < cols; ++k)
        {
            gsWrite(0x05u, 0x1400u + static_cast<uint32_t>(k) * 0x200u);
            gsWrite(0x05u, (0x1600u + static_cast<uint32_t>(k) * 0x200u) | y);
        }
    }
    gsWrite(0x42u, 0x94u);
    gsWrite(0x00u, 0x156u);
    gsWrite(0x01u, 0x80808080ull);
    for (int32_t band = 0; band < 4; ++band)
    {
        int32_t len = h - band;
        if (!(len < 0x21))
            len = 0x20;
        const uint32_t b = static_cast<uint32_t>(band), n = static_cast<uint32_t>(len);
        setReg(ctx, 5, n); // left as the game leaves them when no column is drawn (and seen by the first call)
        setReg(ctx, 6, b << 5);
        setReg(ctx, 7, static_cast<uint32_t>(cols));
        if (cols > 0)
        {
            const uint64_t v0 = sext((b << 10) + 0x10u) << 16;
            const uint64_t v1 = sext(((b << 6) + (n << 1)) * 16u + 0x10u) << 16;
            const uint64_t y0 = sext(b << 9) << 16;
            const uint64_t y1 = sext(((b << 5) + n) << 4) << 16;
            for (int32_t k = 0; k < cols; ++k)
            {
                const uint32_t i = static_cast<uint32_t>(k);
                gsWrite(0x03u, (0x10u + i * 0x400u) | v0);
                gsWrite(0x05u, (0x1400u + i * 0x200u) | y0);
                gsWrite(0x03u, (0x410u + i * 0x400u) | v1);
                gsWrite(0x05u, (0x1600u + i * 0x200u) | y1);
            }
        }
        setReg(ctx, 4, b + 1u);
        setReg(ctx, 6, static_cast<uint32_t>(h));
    }
    ret(ctx, 0);
}
} // namespace fn_001e4ac0

// ===== 0x1E4CC0 DrawLetterbox (was 001e4cc0_DrawLetterbox.cpp) =====
// 0x1E4CC0 DrawLetterbox(width, height): sends GS sprite corners (0x1E7438(register, value); 3 = uv, 5 = xy, each
// value x | y << 16 in 1/16 pixels) for the two halves (i = 0, 1) of a bordered screen copy, after prim 0x116.
// Per half: x range from 0xA00 / 0xB00 / 0x210 stepped 0x200 / 0x400 per half, y from the height: the second half's
// strip size comes from (height - 0x180) / 8 + 0x10 and (height - 0x180 or - 0x17D) / 4 + 0x20 (divisions rounded
// toward zero, as the original's sra tricks); a third strip is added when width > 0x200. The locals live on the
// stack as in the original (it was built without optimisation): width +0, height +4, i +8, strip +0xC, h-0x180
// +0x10, h/8 base +0x14, a doubleword +0x18, sign flag +0x20, x values +0x24..+0x30. Returns 0.
// 0xE0-byte frame: return address at +0x40, fp +0x50, s7..s0 at +0x60..+0xD0.
#include "ps2x_decomp.h"
namespace fn_001e4cc0 {
PS2X_DECOMP(0x1E4CC0, DrawLetterbox, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0xE0);
    const auto L = [&](uint32_t o) { return f.at(o); };
    g.st32(L(4), arg(ctx, 1));
    g.st32(L(0), arg(ctx, 0));
    const uint32_t h = g.ld32(L(4));
    g.st32(L(0x10), arg(ctx, 1) - 0x180u);
    g.st32(L(0x14), h - 0x179u);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xD0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xD8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x50), s[16]);
    g.st64(f.at(0x58), s[17]);
    g.st64(f.at(0x40), reg64(ctx, 31));
    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto hi = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v)) << 16); };

    gs(0u, 0x116u);
    const uint32_t nonneg = static_cast<int32_t>(g.ld32(L(0x10))) > -1 ? 1u : 0u;
    g.st32(L(0x24), 0xB00u);
    g.st32(L(0x20), nonneg);
    g.st32(L(0x2C), 0xA00u);
    g.st32(L(0x28), 0x210u);
    const uint32_t base8 = g.ld32(L(0x20)) != 0 ? g.ld32(L(0x10)) : g.ld32(L(0x14));
    g.st32(L(8), 0u);
    g.st32(L(0x30), 0xA0u);
    g.st32(L(0x14), base8);
    do
    {
        const uint32_t i = g.ld32(L(8));
        g.st32(L(0xC), 0x20u);
        uint32_t y0 = 0x40u;
        const uint32_t row = i << 6;
        if (i == 1u)
        {
            const uint32_t viaH = g.ld32(L(4)) - 0x17Du;
            g.st32(L(0xC), static_cast<uint32_t>((static_cast<int32_t>(g.ld32(L(0x14))) >> 3) + 0x10));
            const uint32_t v = g.ld32(L(0x20)) != 0 ? g.ld32(L(0x10)) : viaH;
            y0 = static_cast<uint32_t>((static_cast<int32_t>(v) >> 2) + 0x20);
        }
        const uint64_t a = hi((g.ld32(L(8)) << 10) + 0x10u);
        setReg64(ctx, 23, a);
        gs(3u, a | 0x1410u);
        const uint64_t b = hi(g.ld32(L(0x2C)));
        setReg64(ctx, 22, b);
        gs(5u, b | 0x1800u);
        const uint64_t c = hi(g.ld32(L(0x28)));
        setReg64(ctx, 21, c);
        g.st64(L(0x18), c | 0x1C10u);
        const uint64_t c1810 = c | 0x1810u;
        setReg64(ctx, 17, c1810);
        gs(3u, c1810);
        const uint64_t d = hi(g.ld32(L(0x24)));
        const uint64_t d1A00 = d | 0x1A00u, d1C00 = d | 0x1C00u;
        setReg64(ctx, 20, d);
        setReg64(ctx, 16, d1A00);
        setReg64(ctx, 30, d1C00);
        gs(5u, d1A00);
        gs(3u, a | 0x1810u);
        gs(5u, b | 0x1A00u);
        gs(3u, g.ld64(L(0x18)));
        gs(5u, d1C00);
        gs(3u, c | 0x1410u);
        gs(5u, d | 0x1800u);
        const uint64_t e = hi(((row + y0) << 4) + 0x10u);
        setReg64(ctx, 19, e);
        gs(3u, e | 0x1810u);
        const uint64_t k = hi((g.ld32(L(0x30)) + g.ld32(L(0xC))) << 4);
        setReg64(ctx, 18, k);
        gs(5u, k | 0x1A00u);
        gs(3u, c1810);
        gs(5u, d1A00);
        gs(3u, e | 0x1C10u);
        gs(5u, k | 0x1C00u);
        if (static_cast<int32_t>(g.ld32(L(0))) >= 0x201)
        {
            gs(3u, a | 0x1C10u);
            gs(5u, b | 0x1C00u);
            gs(3u, c | 0x1E10u);
            gs(5u, d | 0x1D00u);
            gs(3u, g.ld64(L(0x18)));
            gs(5u, d1C00);
            gs(3u, e | 0x1E10u);
            gs(5u, k | 0x1D00u);
        }
        g.st32(L(8), g.ld32(L(8)) + 1u);
        g.st32(L(0x24), g.ld32(L(0x24)) + 0x200u);
        g.st32(L(0x28), g.ld32(L(0x28)) + 0x400u);
        g.st32(L(0x2C), g.ld32(L(0x2C)) + 0x200u);
        g.st32(L(0x30), g.ld32(L(0x30)) + 0x20u);
    } while (static_cast<int32_t>(g.ld32(L(8))) < 2);
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    setReg64(ctx, 31, g.ldu64(f.at(0x40)));
    ret(ctx, 0u);
}
} // namespace fn_001e4cc0

// ===== 0x1E5000 DrawGlowGrid_1E5000 (was 001e5000_DrawGlowGrid_1E5000.cpp) =====
// 0x1E5000 DrawGlowGrid_1E5000(w, h): GS register writes (0x1E7438(register, 64-bit value)): 0x00 = 0x156, the
// scissor 0x08 = (w / 4 + 0x13F) << 14 | (h / 4 - 1) << 34 | 0x140A; then for 4 rows i (128 lines each, drawn when
// 128i < h), 3 groups j and 8 cells k (32 pixels wide, drawn while 256j + 32k < w) a sprite: UV 0x03 = ((64j + 0x140
// + 8k) * 16 + 8) | (512i + 8) << 16, XYZ 0x05 = (256j + 32k) * 16 | 2048i << 16, UV 0x03 = ((64j + 0x140 + 8(k + 1))
// * 16 + 8) | ((32i + n / 4) * 16 + 8) << 16, XYZ 0x05 = ((256j + 32k) * 16 + 0x200) | (128i + n) * 16 << 16 (n = h -
// 128i, at most 128); then 0x08 = 0. Returns what the last write returned.
#include "ps2x_decomp.h"
namespace fn_001e5000 {
PS2X_DECOMP(0x1E5000, DrawGlowGrid_1E5000, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xC0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const int32_t w = static_cast<int32_t>(arg(ctx, 0)), h = static_cast<int32_t>(arg(ctx, 1));
    auto gsWrite = [&](uint32_t reg, uint64_t value)
    {
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    gsWrite(0x00u, 0x156u);
    {
        const int32_t rows = ((h < 0 ? h + 3 : h) >> 2) - 1;
        const int32_t cols = ((w < 0 ? w + 3 : w) >> 2) + 0x13F;
        gsWrite(0x08u, (sext(static_cast<uint32_t>(cols)) << 14) | (sext(static_cast<uint32_t>(rows)) << 34) | 0x140Au);
    }
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t top = i << 7;
        const uint64_t v0 = sext((i << 9) + 8u) << 16, y0 = sext(i << 11) << 16;
        const bool rowShown = static_cast<int32_t>(top) < h;
        for (uint32_t j = 0; j < 3; ++j)
        {
            const uint32_t u = (j << 6) + 0x140u;
            for (uint32_t k = 0; k < 8; ++k)
            {
                int32_t n = h - static_cast<int32_t>(top);
                if (!(n < 0x81))
                    n = 0x80;
                const uint32_t x = (j << 8) + (k << 5);
                if (!(static_cast<int32_t>(x) < w) || !rowShown)
                    continue;
                gsWrite(0x03u, sext(((u + (k << 3)) << 4) + 8u) | v0);
                gsWrite(0x05u, sext(x << 4) | y0);
                const uint32_t quarter = static_cast<uint32_t>((n < 0 ? n + 3 : n) >> 2);
                gsWrite(0x03u, sext(((u + ((k + 1u) << 3)) << 4) + 8u) | (sext((((i << 5) + quarter) << 4) + 8u) << 16));
                gsWrite(0x05u, sext((x << 4) + 0x200u) | (sext((top + static_cast<uint32_t>(n)) << 4) << 16));
            }
        }
    }
    gsWrite(0x08u, 0);
    retVoid(ctx);
}
} // namespace fn_001e5000

// ===== 0x1E5218 DrawLightRays (was 001e5218_DrawLightRays.cpp) =====
// 0x1E5218 DrawLightRays(screen): draws n = round(0x33E758) rays (sprites, through 0x1E7438(register, value))
// around the screen centre. 0x33E758 is raised to at least 1. Alpha = 2π * 0x33E75C * 0x33E760 / n * 128, clamped
// to 0..0xFF, colour (a, a, a, 0x80); alpha 0x42 = 0x8000000068, prim 0x156 and a scissor 0x08 from the screen
// size (+0 / +4, divided by 8 rounded toward zero). Ray k is at angle 2π * 0x33E764 + 0.1 + k * 2π / n with radius
// 0x33E760 (y) and 0x33E760 / (aspect / 1.333) (x; aspect = width / height, also / 1.333 when the word at
// (0x33830C)+0x198 is set): corners from sin / cos (0x26C590 / 0x26C3A0) * 16 around (0x180, 0xA0) and the screen
// size / 4 at 0x1400. Ends with scissor 8 = 0. v0 is the last call's.
// 0xD0-byte frame: return address at +0, fp +0x10, s7 +0x20, s6 +0x30, s5..s0 +0x40..+0x90, f20..f24 +0xA0..+0xC0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e5218 {
PS2X_DECOMP(0x1E5218, DrawLightRays, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kCount = 0x33E758u, kA = 0x33E75Cu, kRadius = 0x33E760u, kAngle = 0x33E764u;
    const uint32_t screen = arg(ctx, 0);
    Frame f(ctx, 0xD0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), s[16]);
    g.st64(f.at(0x18), s[17]);
    g.st64(f.at(0), reg64(ctx, 31));
    for (int i = 0; i < 5; ++i)
        g.stf(f.at(0xA0u + 8u * i), ctx->f[20 + i]);
    setReg64(ctx, 19, screen);
    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto x64 = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto trunc = [](uint32_t v, int sh) // v / 2^sh rounded toward zero
    {
        const int32_t i = static_cast<int32_t>(v);
        return static_cast<uint32_t>((i > -1 ? i : i + ((1 << sh) - 1)) >> sh);
    };
    const float one = fbits(0x3F800000u), pi = fbits(0x40490FD0u);

    float strength = mul_s(g.ldf(kA), g.ldf(kRadius));
    strength = mul_s(add_s(strength, strength), pi);
    if (lt_s(g.ldf(kCount), one))
        g.stf(kCount, one);
    const int32_t raw = cvtws(mul_s(div_s(strength, g.ldf(kCount)), fbits(0x43000000u)));
    const uint32_t alpha = raw < 0 ? 0u : raw < 0x100 ? static_cast<uint32_t>(raw) : 0xFFu;
    const uint32_t sx = trunc(g.ld32(screen), 3), sy = trunc(g.ld32(screen + 4u), 3);
    gs(0x42u, 0x8000000068ull);
    const uint32_t cx = sx + 0x180u, cy = sy + 0xA0u;
    setReg64(ctx, 6, 0x80000000ull);
    gs(1u, alpha | (static_cast<uint64_t>(alpha) << 8) | (static_cast<uint64_t>(alpha) << 16) | 0x80000000ull);
    gs(0u, 0x156u);
    const uint64_t scissor = (x64(sx + 0x17Fu) << 14) | 0xAu | 0x1800u | 0xA0000000ull;
    gs(8u, scissor | (x64(sy + 0x9Fu) << 34));

    const float aspect = div_s(cvtsw(static_cast<int32_t>(g.ld32(screen))), cvtsw(static_cast<int32_t>(g.ld32(screen + 4u))));
    float angle = mul_s(g.ldf(kAngle), pi);
    const float radius = g.ldf(kRadius);
    const float count = g.ldf(kCount);
    float ry = radius;
    angle = add_s(angle, angle);
    const uint32_t wide = g.ld32(g.ld32(0x33830Cu) + 0x198u);
    const float aspect2 = div_s(aspect, fbits(0x3FAAAAABu));
    const float step = div_s(fbits(0x40C90FD0u), count);
    const float rx = div_s(radius, aspect2);
    angle = add_s(angle, fbits(0x3DCCCCCDu));
    if (wide != 0)
        ry = div_s(ry, fbits(0x3FAAAAA8u));
    int32_t n = cvtws(add_s(count, fbits(0x3F000000u)));
    if (n > 0)
    {
        const float sixteen = fbits(0x41800000u);
        do
        {
            --n;
            ctx->f[12] = angle;
            call(rdram, ctx, runtime, 0x26C590u);
            uint32_t s1 = static_cast<uint32_t>(cvtws(mul_s(mul_s(ctx->f[0], ry), sixteen)));
            ctx->f[12] = angle;
            angle = add_s(angle, step);
            call(rdram, ctx, runtime, 0x26C3A0u);
            uint32_t s0 = static_cast<uint32_t>(cvtws(mul_s(mul_s(ctx->f[0], rx), sixteen)));
            s1 += 4u;
            s0 += 4u;
            gs(3u, x64(s1 + 8u + 0x1800u) | (x64(s0 + 0xA00u + 8u) << 16));
            gs(5u, 0x1400u);
            s0 = s0 - 8u + (cy << 4);
            s1 = s1 - 8u + (cx << 4);
            gs(3u, x64(s1) | (x64(s0) << 16));
            const uint32_t h = g.ld32(screen + 4u), w = g.ld32(screen);
            setReg64(ctx, 6, x64(w));
            gs(5u, x64((trunc(w, 2) << 4) + 0x1400u) | (x64(trunc(h, 2) << 4) << 16));
            ctx->f[12] = angle; // the loop branch's delay slot
        } while (n != 0);
    }
    gs(8u, 0u);
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    for (int i = 0; i < 5; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0xA0u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
} // namespace fn_001e5218

// ===== 0x1E55B8 DrawGlowEffect (was 001e55b8_DrawGlowEffect.cpp) =====
// 0x1E55B8 DrawGlowEffect(screen, scene): sets the glow parameters (0x33E758 ray count 6, 0x33E75C 1, 0x33E760 1.5,
// colour scale 0x33E748..0x33E754 = 1, alphas 0x33E740 = 0.6 / 0x33E744 = 0.3, angle 0x33E764 = 0), calls
// 0x161660(scene+4 -> +0x10), then four GS packets (0x1E73E8(1) .. 0x1E7280(0), registers by 0x1E7438):
// 1) copy the screen into the work buffer (scissor from screen +0 / +4, frame 0x4C at width * height / 1024 |
//    0x80000, tex0 6 from the saved base 0x6B34C8 and width / 64, colour 0x80808080), then 0x22E3E0(screen+0xC, 0x101);
// 2) tex0 = the work buffer (width * height / 32 | 0x24020000 | 0x600000000), colour from the two alphas
//    (0x33E740 * 255 three times, 0x33E744 * 128), then 0x22E3E0(screen+0x10, 0x101);
// 3) DrawLightRays 0x1E5218(screen), 0x4C back, the work buffer texture, prim 0x11E, colour (r, g, b, 0x80) from
//    0x33E748..0x33E750 * 0x33E754 * 128, alpha 0x8000000068, then 0x22E3E0(screen+0x14, 0x101), whose v0 is returned.
// Colour parts are clamped to 0..0xFF; divisions round toward zero. 0xA0-byte frame: return address at +0, fp +0x10,
// s7..s0 at +0x20..+0x90.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e55b8 {
PS2X_DECOMP(0x1E55B8, DrawGlowEffect, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t screen = arg(ctx, 0), scene = arg(ctx, 1);
    Frame f(ctx, 0xA0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    const float one = fbits(0x3F800000u);
    g.stf(0x33E758u, fbits(0x40C00000u));
    g.stf(0x33E75Cu, one);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), s[16]);
    g.st64(f.at(0x18), s[17]);
    g.stf(0x33E760u, fbits(0x3FC00000u));
    g.stf(0x33E748u, one);
    g.stf(0x33E74Cu, one);
    g.stf(0x33E750u, one);
    g.stf(0x33E754u, one);
    g.st64(f.at(0), reg64(ctx, 31));
    g.stf(0x33E740u, fbits(0x3F19999Au));
    g.stf(0x33E744u, fbits(0x3E99999Au));
    g.st32(0x33E764u, 0u);
    setReg64(ctx, 21, screen);
    setReg(ctx, 23, 0x6B0000u);
    setReg(ctx, 30, 0x340000u);
    setReg(ctx, 20, 0x340000u);
    setReg(ctx, 19, 0x340000u);
    setReg64(ctx, 18, ~0ull);
    for (int r = 6; r <= 11; ++r)
        setReg(ctx, r, 0x340000u);
    call(rdram, ctx, runtime, 0x161660u, {g.ld32(scene + 4u) + 0x10u});

    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto x64 = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto clampByte = [](int32_t v) { return v < 0 ? 0u : v < 0x100 ? static_cast<uint32_t>(v) : 0xFFu; };

    const int32_t area = static_cast<int32_t>(g.ld32(screen) * g.ld32(screen + 4u));
    const int32_t areaR = area > -1 ? area : area + 0x1F;
    const uint64_t base = (g.ld64(0x6B34C8u) & 0x1FFu) << 5;
    const uint64_t workTex = x64(static_cast<uint32_t>(areaR >> 5) | 0x24020000u) | 0x600000000ull;
    setReg64(ctx, 22, workTex);
    setReg64(ctx, 5, x64(static_cast<uint32_t>(area)));
    setReg64(ctx, 6, 0x600000000ull);
    setReg(ctx, 7, 0x24020000u);
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x18u, 0u);
    gs(0x40u, (x64(g.ld32(screen)) << 16) | (x64(g.ld32(screen + 4u)) << 48));
    gs(0x4Eu, g.ld64(0x6B34C0u) | 0x100000000ull);
    gs(0x42u, 0x58u);
    gs(0x47u, 0x30002u);
    gs(0x4Cu, x64(static_cast<uint32_t>(areaR >> 10) | 0x80000u));
    const int32_t w = static_cast<int32_t>(g.ld32(screen));
    gs(6u, base | (x64(static_cast<uint32_t>((w > -1 ? w : w + 0x3F) >> 6)) << 14) | 0x668000000ull);
    gs(0x14u, 0x261u);
    gs(1u, 0x80808080u);
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x22E3E0u, {g.ld32(screen + 0xCu), 0x101u});

    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(6u, workTex);
    const uint64_t a = clampByte(cvtws(mul_s(g.ldf(0x33E740u), fbits(0x437F0000u))));
    const int32_t rawB = cvtws(mul_s(g.ldf(0x33E744u), fbits(0x43000000u)));
    setReg64(ctx, 19, x64(static_cast<uint32_t>(rawB)));
    const uint64_t b = clampByte(rawB);
    gs(1u, a | (a << 8) | (a << 16) | (b << 24));
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x22E3E0u, {g.ld32(screen + 0x10u), 0x101u});

    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    call(rdram, ctx, runtime, 0x1E5218u, {screen});
    gs(0x4Cu, g.ld64(0x6B34C8u));
    gs(6u, workTex);
    gs(0x47u, 0x30002u);
    gs(0u, 0x11Eu);
    const float scale = g.ldf(0x33E754u);
    const float cr = g.ldf(0x33E748u), cg = g.ldf(0x33E74Cu), cb = g.ldf(0x33E750u);
    const float k128 = fbits(0x43000000u);
    const int32_t rr = cvtws(mul_s(mul_s(cr, scale), k128));
    const int32_t rg = cvtws(mul_s(mul_s(cg, scale), k128));
    const int32_t rb = cvtws(mul_s(mul_s(cb, scale), k128));
    const uint64_t r8 = clampByte(rr), g8 = clampByte(rg), b8 = clampByte(rb);
    setReg64(ctx, 8, x64(static_cast<uint32_t>(rb)));
    setReg64(ctx, 11, r8);
    gs(1u, r8 | (g8 << 8) | (b8 << 16) | 0x80000000ull);
    gs(0x42u, 0x8000000068ull);
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x22E3E0u, {g.ld32(screen + 0x14u), 0x101u});
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
} // namespace fn_001e55b8

// ===== 0x1E59C8 TimeSetup1E59C8 (was 001e59c8_TimeSetup1E59C8.cpp) =====
// 0x1E59C8 TimeSetup1E59C8(rec, a, b): rec = {a, b, 0, ...}; times three steps with the clock 0x1E73E8(0) (and
// 0x1E7280(0) after each): rec+0xC = time before 0x1E4958(a, b); rec+0x10 = time before 0x1E4AC0(a, b) and 0x1E4CC0(a,
// b) (a and b read back from rec); rec+0x14 = time before 0x1E5000(a, b). Returns rec (whole register).
#include "ps2x_decomp.h"
namespace fn_001e59c8 {
PS2X_DECOMP(0x1E59C8, TimeSetup1E59C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t rec64 = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6);
    const uint32_t rec = static_cast<uint32_t>(rec64);
    g.st32(rec + 4u, static_cast<uint32_t>(b));
    g.st32(rec, static_cast<uint32_t>(a));
    g.st32(rec + 8u, 0);
    call(rdram, ctx, runtime, 0x1E73E8u, {0u});
    uint32_t t = reg(ctx, 2);
    setReg(ctx, 5, g.ld32(rec + 4u));
    setReg(ctx, 4, g.ld32(rec));
    g.st32(rec + 0xCu, t);
    call(rdram, ctx, runtime, 0x1E4958u);
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x1E73E8u, {0u});
    t = reg(ctx, 2);
    setReg(ctx, 4, g.ld32(rec));
    setReg(ctx, 5, g.ld32(rec + 4u));
    g.st32(rec + 0x10u, t);
    call(rdram, ctx, runtime, 0x1E4AC0u);
    setReg(ctx, 5, g.ld32(rec + 4u));
    setReg(ctx, 4, g.ld32(rec));
    call(rdram, ctx, runtime, 0x1E4CC0u);
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x1E73E8u, {0u});
    g.st32(rec + 0x14u, reg(ctx, 2));
    setReg64(ctx, 4, a);
    setReg64(ctx, 5, b);
    call(rdram, ctx, runtime, 0x1E5000u);
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    setReg64(ctx, 2, rec64);
    retVoid(ctx);
}
} // namespace fn_001e59c8

// ===== 0x1E5A80 DrawScreenSplit (was 001e5a80_DrawScreenSplit.cpp) =====
// 0x1E5A80 DrawScreenSplit(screen, a1, amount, colour): pulls the screen apart. 0x246A20(screen+8) and
// 0x246AF8(screen+8, 0) first; then q = amount * 0x1C0 / 17 (the vertical shift) and h = q * 0.857 (0.643 when
// the word at (0x33830C)+0x198 is set) as an int (the horizontal shift), and sends through 0x1E7438(register,
// value), after 0x1E73E8(1): 0x18 0, the scissor 0x40 from screen+0 / +4, the saved frame register 0x6B34C0 | 1 << 32,
// alpha 0x44, 0x47 0x30002, prim 0x156, colour 1 = the colour's four bytes halved, then the uv (3) / xy (5) corners
// of eight sprites copying the four screen quarters shifted by h and q, and puts back 0x18 / 0x42 from 0x6B34D8 /
// 0x6B3500 and ends with 0x1E7280(0), whose v0 is returned.
// 0x90-byte frame: colour at +0, return address +0x10, s6 +0x20, s5 +0x30, s4..s0 at +0x40..+0x80.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e5a80 {
PS2X_DECOMP(0x1E5A80, DrawScreenSplit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t screen = arg(ctx, 0), amount = arg(ctx, 2);
    Frame f(ctx, 0x90);
    uint64_t s[14];
    std::memcpy(s, &ctx->r[16], sizeof s);
    const uint32_t slotOff[7] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u};
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(slotOff[i]), s[2 * i]);
        g.st64(f.at(slotOff[i] + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(f.at(0), arg(ctx, 3));
    setReg64(ctx, 17, amount);
    setReg64(ctx, 20, screen);
    call(rdram, ctx, runtime, 0x246A20u, {g.ld32(screen + 8u)});
    call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(screen + 8u), 0u});
    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto x64 = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };

    const float ratio = g.ld32(g.ld32(0x33830Cu) + 0x198u) != 0 ? fbits(0x3F24924Au) : fbits(0x3F5B6DB7u);
    const int32_t q = static_cast<int32_t>(amount * 0x1C0u) / 17;
    const int32_t hshift = cvtws(mul_s(cvtsw(q), ratio));
    const uint64_t qy = x64(static_cast<uint32_t>(q)) << 16;
    const uint64_t y2 = x64(0x1C00u - static_cast<uint32_t>(q)) << 16;
    const uint64_t hx = x64(static_cast<uint32_t>(hshift));
    const uint64_t hx2 = x64(0x2000u - static_cast<uint32_t>(hshift));
    setReg64(ctx, 16, x64(static_cast<uint32_t>(q)));
    setReg64(ctx, 17, x64(0x1C00u - static_cast<uint32_t>(q)));
    setReg64(ctx, 18, hx);
    setReg64(ctx, 19, hx2);
    setReg(ctx, 21, 0x2000u);
    setReg(ctx, 22, 0x1C000000u);
    setReg(ctx, 2, 0x11u);
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x18u, 0u);
    gs(0x40u, (x64(g.ld32(screen)) << 16) | (x64(g.ld32(screen + 4u)) << 48));
    gs(0x4Eu, g.ld64(0x6B34C0u) | 0x100000000ull);
    gs(0x42u, 0x44u);
    gs(0x47u, 0x30002u);
    gs(0u, 0x156u);
    const uint64_t c0 = g.ld8(f.at(0)), c1 = g.ld8(f.at(1)), c2 = g.ld8(f.at(2)), c3 = g.ld8(f.at(3));
    const uint64_t a2 = (c3 >> 1) << 24;
    setReg64(ctx, 6, a2);
    gs(1u, (c0 >> 1) | ((c1 >> 1) << 8) | ((c2 >> 1) << 16) | a2);
    const uint64_t s4 = hx2 | qy;
    gs(3u, 0u);
    gs(5u, 0u);
    gs(3u, 0x800080u);
    gs(5u, hx | qy);
    gs(3u, 0x80u);
    gs(5u, hx);
    gs(3u, 0x800080u);
    gs(5u, s4);
    gs(3u, 0x80u);
    gs(5u, hx2);
    gs(3u, 0x800100u);
    gs(5u, qy | 0x2000u);
    gs(3u, 0x800000u);
    gs(5u, qy);
    gs(3u, 0x800080u);
    const uint64_t s0 = hx | y2;
    gs(5u, s0);
    gs(3u, 0x800080u);
    gs(5u, s4);
    gs(3u, 0x800100u);
    gs(5u, y2 | 0x2000u);
    gs(3u, 0x800000u);
    gs(5u, y2);
    gs(3u, 0x1000080u);
    gs(5u, hx | 0x1C000000u);
    gs(3u, 0x800080u);
    gs(5u, s0);
    gs(3u, 0x1000080u);
    gs(5u, hx2 | 0x1C000000u);
    gs(3u, 0x800080u);
    gs(5u, hx2 | y2);
    gs(3u, 0x1000100u);
    gs(5u, 0x1C002000u);
    gs(0x18u, g.ld64(0x6B34D8u));
    gs(0x42u, g.ld64(0x6B3500u));
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0x10)));
    retVoid(ctx);
}
} // namespace fn_001e5a80

// ===== 0x1E5E00 InitGlow_1E5E00 (was 001e5e00_InitGlow_1E5E00.cpp) =====
// 0x1E5E00 InitGlow_1E5E00(glow, w, h): +0 = w, +4 = h, +8 = a 16x16 texture 0x2286C0(0x10, 0x10, 0x20, 0x504);
// its pixels (0x2287C8(tex, 0, 1)) become white with alpha 128 * distance from the centre - 32 (0..255), then
// 0x2282C0(tex); 0x22AD40(tex) whenever there is a texture. Returns glow.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e5e00 {
PS2X_DECOMP(0x1E5E00, InitGlow_1E5E00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t glow = arg(ctx, 0);
    g.st32(glow, arg(ctx, 1));
    g.st32(glow + 4u, arg(ctx, 2));
    const uint32_t tex = call(rdram, ctx, runtime, 0x2286C0u, {0x10u, 0x10u, 0x20u, 0x504u});
    g.st32(glow + 8u, tex);
    if (tex == 0)
    {
        ret(ctx, glow);
        return;
    }
    uint32_t pix = call(rdram, ctx, runtime, 0x2287C8u, {tex, 0, 1});
    if (pix != 0)
    {
        for (int32_t y = 0; y < 16; ++y)
        {
            const float dy = FPU_SUB_S(FPU_MUL_S(static_cast<float>(y), 0.125f), 1.0f);
            const float dy2 = FPU_MUL_S(dy, dy);
            for (int32_t x = 0; x < 16; ++x)
            {
                const float dx = FPU_SUB_S(FPU_MUL_S(static_cast<float>(x), 0.125f), 1.0f);
                const float sum = FPU_ADD_S(FPU_MUL_S(dx, dx), dy2);
                ctx->f[12] = sum;
                float dist = FPU_SQRT_S(sum);
                if (!FPU_C_EQ_S(dist, dist)) // NaN: the library sqrtf
                {
                    call(rdram, ctx, runtime, 0x26D4B8u, {});
                    dist = ctx->f[0];
                }
                dist = FPU_MUL_S(dist, 128.0f);
                ctx->f[0] = dist;
                g.st8(pix, 0xFF);
                g.st8(pix + 1u, 0xFF);
                g.st8(pix + 2u, 0xFF);
                int32_t alpha = cvtWS(dist) - 0x20;
                if (!(alpha < 0x100))
                    alpha = 0xFF;
                setReg(ctx, 4, -1 < alpha ? 1u : 0u);
                if (!(-1 < alpha))
                    alpha = 0;
                g.st8(pix + 3u, static_cast<uint8_t>(alpha));
                setReg(ctx, 5, x + 1 < 16 ? 1u : 0u);
                pix += 4u;
            }
        }
        call(rdram, ctx, runtime, 0x2282C0u, {g.ld32(glow + 8u)});
    }
    call(rdram, ctx, runtime, 0x22AD40u, {g.ld32(glow + 8u)});
    ret(ctx, glow);
}
} // namespace fn_001e5e00

// ===== 0x1E5F98 DrawTinted_1E5F98 (was 001e5f98_DrawTinted_1E5F98.cpp) =====
// 0x1E5F98 DrawTinted_1E5F98(screen, unused, palette): loads the palette (0x247AA8(0), 0x247CF8(palette, screen +8,
// 0x100)) and draws the screen through it in one packet (0x1E73E8(1), 0x1E7438(register, 64-bit value), 0x1E7280(0)):
// 0x18 = 0, the scissor 0x40 = +0 << 16 | +4 << 48, 0x4E = *0x6B34C0 | 1 << 32, 0x42 = 0x44, 0x47 = 0x30002, 0x00 =
// 0x156, 0x01 = 0x40808080, the texture 0x06 = (*0x6B34C8 & 0x1FF) << 5 | (w / 64) << 14 | +8 << 37 | 0x6A9B00000 |
// 1 << 61, 0x14 = 0x241, and for each 32-pixel column k a sprite: UV 0x03 = 0x200k | 0x80000, XYZ 0x05 = 0x200k,
// UV 0x03 = 0x200(k + 1) | (16h + 8) << 16, XYZ 0x05 = 0x200(k + 1) | 16h << 16; then 0x18 / 0x42 put back from
// 0x6B34D8 / 0x6B3500.
#include "ps2x_decomp.h"
namespace fn_001e5f98 {
PS2X_DECOMP(0x1E5F98, DrawTinted_1E5F98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t screen = arg(ctx, 0), palette = arg(ctx, 2);
    auto gsWrite = [&](uint32_t reg, uint64_t value)
    {
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    call(rdram, ctx, runtime, 0x247AA8u, {0});
    call(rdram, ctx, runtime, 0x247CF8u, {palette, g.ld32(screen + 8u), 0x100u});
    const uint64_t tbp = sext(static_cast<uint32_t>(g.ld64(0x6B34C8u) & 0x1FFu) << 5);
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    gsWrite(0x18u, 0);
    gsWrite(0x40u, (sext(g.ld32(screen)) << 16) | (sext(g.ld32(screen + 4u)) << 48));
    gsWrite(0x4Eu, g.ld64(0x6B34C0u) | (0x8000ull << 17));
    gsWrite(0x42u, 0x44u);
    gsWrite(0x47u, 0x30002u);
    gsWrite(0x00u, 0x156u);
    gsWrite(0x01u, 0x40808080u);
    {
        const int32_t w = static_cast<int32_t>(g.ld32(screen));
        const uint64_t fixed = 0xD536ull << 19;
        const uint64_t psm = (sext(g.ld32(screen + 8u)) << 37) | fixed;
        setReg64(ctx, 6, psm);
        setReg64(ctx, 7, fixed);
        const int32_t pages = (w < 0 ? w + 63 : w) >> 6;
        gsWrite(0x06u, tbp | (sext(static_cast<uint32_t>(pages)) << 14) | psm | (0x8000ull << 46));
    }
    gsWrite(0x14u, 0x241u);
    auto columns = [&]()
    {
        const int32_t w = static_cast<int32_t>(g.ld32(screen));
        return (w < 0 ? w + 31 : w) >> 5;
    };
    for (int32_t k = 0; k < columns(); ++k)
    {
        const uint32_t x = static_cast<uint32_t>(k) << 9, x1 = x + 0x200u;
        gsWrite(0x03u, sext(x | 0x80000u));
        gsWrite(0x05u, sext(x));
        gsWrite(0x03u, sext(x1) | (sext((g.ld32(screen + 4u) << 4) + 8u) << 16));
        gsWrite(0x05u, sext(x1) | (sext(g.ld32(screen + 4u) << 4) << 16));
    }
    gsWrite(0x18u, g.ld64(0x6B34D8u));
    gsWrite(0x42u, g.ld64(0x6B3500u));
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    retVoid(ctx);
}
} // namespace fn_001e5f98

// ===== 0x1E61C8 SetTriple_1E61C8 (was 001e61c8_SetTriple_1E61C8.cpp) =====
// 0x1E61C8 SetTriple_1E61C8(p, a, b, c): p {+0 a, +4 b, +8 c}; returns p (all 64 bits of a0).
#include "ps2x_decomp.h"
namespace fn_001e61c8 {
PS2X_DECOMP(0x1E61C8, SetTriple_1E61C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t p = reg64(ctx, 4);
    g.st32(static_cast<uint32_t>(p), arg(ctx, 1));
    g.st32(static_cast<uint32_t>(p) + 4u, arg(ctx, 2));
    g.st32(static_cast<uint32_t>(p) + 8u, arg(ctx, 3));
    setReg64(ctx, 2, p);
    retVoid(ctx);
}
} // namespace fn_001e61c8

// ===== 0x1E61E8 SetupTiles_1E61E8 (was 001e61e8_SetupTiles_1E61E8.cpp) =====
// 0x1E61E8 SetupTiles_1E61E8(buf, width, height): buf = {width, height, ?, 0x1E73E8(0)}; then GS register writes
// through 0x1E7438: 0 = 0x156, 1 = 0x80808080, and for each 32-pixel column k: 3 = 8+k*0x200 | 0x80000, 5 =
// k*0x200, 3 = 0x208+k*0x200 | (height*16+8) << 16 and 5 = 0x200+k*0x200 | height*16 << 16; then 0x1E7280(0).
// Returns buf.
#include "ps2x_decomp.h"
namespace fn_001e61e8 {
PS2X_DECOMP(0x1E61E8, SetupTiles_1E61E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buf = arg(ctx, 0), width = arg(ctx, 1), height = arg(ctx, 2);
    g.st32(buf + 4u, height);
    g.st32(buf, width);
    g.st32(buf + 0xCu, call(rdram, ctx, runtime, 0x1E73E8u, {0}));
    auto gs = [&](uint32_t reg, uint64_t value)
    {
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    gs(0, 0x156u);
    gs(1, 0x80808080u);
    const uint64_t top = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(height << 4))) << 16;
    const uint64_t bottom = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>((height << 4) + 8u))) << 16;
    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(buf)) / 32; ++k)
    {
        const uint32_t x = static_cast<uint32_t>(k) << 9;
        gs(3, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>((x + 8u) | 0x80000u))));
        gs(5, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(x))));
        gs(3, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(x + 0x208u))) | bottom);
        gs(5, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(x + 0x200u))) | top);
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    ret(ctx, buf);
}
} // namespace fn_001e61e8

// ===== 0x1E6330 SetFog_1E6330 (was 001e6330_SetFog_1E6330.cpp) =====
// 0x1E6330 SetFog_1E6330(obj, f12 = level): 0x246AF8(0x23AAD0(obj), 0); for a level above 0 the strength
// 128 - 128/(level+1) (truncated, at most 125) when it is above 0 goes to the GS registers through 0x1E73E8(1) and
// 0x1E7438: 0x18 = 0, 0x40 = obj+0 << 16 | obj+4 << 48, 0x4E = *0x6B34C0 | 1 << 32, 0x42 = strength << 32 | 100,
// 0x47 = 0x30002, 0x14 = 0x201; then 0x1E7280(0) and 0x22E3E0(obj+0xC, 0x101).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e6330 {
PS2X_DECOMP(0x1E6330, SetFog_1E6330, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float level = ctx->f[12];
    call(rdram, ctx, runtime, 0x246AF8u, {call(rdram, ctx, runtime, 0x23AAD0u, {}), 0});
    ctx->f[0] = 0.0f;
    if (FPU_C_OLE_S(level, 0.0f))
    {
        retVoid(ctx);
        return;
    }
    const int32_t raw = cvtWS(FPU_SUB_S(128.0f, FPU_DIV_S(128.0f, FPU_ADD_S(level, 1.0f))));
    ctx->f[0] = asFloat(static_cast<uint32_t>(raw));
    setReg(ctx, 3, raw < 0x7E ? 1u : 0u);
    if (raw <= 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t strength = static_cast<uint32_t>(raw < 0x7E ? raw : 0x7D);
    auto gs = [&](uint32_t reg, uint64_t value)
    {
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    gs(0x18u, 0);
    const uint64_t lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(obj))));
    gs(0x40u, (lo << 16) | (static_cast<uint64_t>(g.ld32(obj + 4u)) << 48));
    gs(0x4Eu, g.ld64(0x6B34C0u) | (1ull << 32));
    gs(0x42u, (static_cast<uint64_t>(strength) << 32) | 0x64u);
    gs(0x47u, 0x30002u);
    gs(0x14u, 0x201u);
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    call(rdram, ctx, runtime, 0x22E3E0u, {g.ld32(obj + 0xCu), 0x101u});
    retVoid(ctx);
}
} // namespace fn_001e6330

// ===== 0x1E6450 InitNoise_1E6450 (was 001e6450_InitNoise_1E6450.cpp) =====
// 0x1E6450 InitNoise_1E6450(noise, w, h): +0 = w, +4 = h, +0x28 = 0x1E73E8(0); sets draw registers 0x1E7438(0,
// 0x156), (1, 0x80808080), and for each 32-pixel column k (w / 32, rounded toward zero) the pairs (3, 8 + 0x200k |
// 0x80000), (5, 0x200k), (3, 0x208 + 0x200k | (16h + 8) << 16), (5, 0x200 + 0x200k | 16h << 16); 0x1E7280(0). Then
// +0x10 = a 128x128 texture 0x2286C0(0x80, 0x80, 0, 0x4504): its 0x2000 pixel bytes (0x2287C8(tex, 0, 1)) take
// random bytes 0x281D28() and 0x2282C0(tex); its 16-entry palette (0x2284C0(tex, 1)) becomes grey ramp 16k in all
// four bytes and 0x228340(tex). Returns noise.
#include "ps2x_decomp.h"
namespace fn_001e6450 {
PS2X_DECOMP(0x1E6450, InitNoise_1E6450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t noise = arg(ctx, 0), h = arg(ctx, 2);
    g.st32(noise + 4u, h);
    g.st32(noise, arg(ctx, 1));
    g.st32(noise + 0x28u, call(rdram, ctx, runtime, 0x1E73E8u, {0}));
    call(rdram, ctx, runtime, 0x1E7438u, {0, 0x156u});
    setReg64(ctx, 5, 0x80808080ull);
    call(rdram, ctx, runtime, 0x1E7438u, {1});
    auto columns = [&](uint32_t &v1)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(noise));
        v1 = n;
        return (n < 0 ? n + 31 : n) >> 5;
    };
    uint32_t v1 = 0;
    const int32_t first = columns(v1);
    v1 = -1 < static_cast<int32_t>(v1) ? 1u : 0u;
    if (first > 0)
    {
        const uint64_t top = static_cast<uint64_t>(sext(h << 4)) << 16;
        const uint64_t bottom = static_cast<uint64_t>(sext((h << 4) + 8u)) << 16;
        int32_t k = 0;
        do
        {
            const uint32_t x = static_cast<uint32_t>(k) * 0x200u;
            call(rdram, ctx, runtime, 0x1E7438u, {3, (8u + x) | 0x80000u});
            call(rdram, ctx, runtime, 0x1E7438u, {5, x});
            setReg64(ctx, 5, sext(0x208u + x) | bottom);
            call(rdram, ctx, runtime, 0x1E7438u, {3});
            setReg64(ctx, 5, sext(0x200u + x) | top);
            call(rdram, ctx, runtime, 0x1E7438u, {5});
            ++k;
        } while (k < columns(v1));
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    const uint32_t tex = call(rdram, ctx, runtime, 0x2286C0u, {0x80u, 0x80u, 0, 0x4504u});
    g.st32(noise + 0x10u, tex);
    const uint32_t pixels = call(rdram, ctx, runtime, 0x2287C8u, {tex, 0, 1});
    if (pixels != 0)
    {
        for (uint32_t k = 0; k < 0x2000u; ++k)
        {
            const uint32_t b = call(rdram, ctx, runtime, 0x281D28u, {});
            v1 = pixels + k;
            g.st8(pixels + k, static_cast<uint8_t>(b));
        }
        call(rdram, ctx, runtime, 0x2282C0u, {g.ld32(noise + 0x10u)});
    }
    uint32_t pal = call(rdram, ctx, runtime, 0x2284C0u, {g.ld32(noise + 0x10u), 1});
    if (pal == 0)
    {
        setReg(ctx, 4, 0);
        setReg(ctx, 5, 0);
        setReg(ctx, 3, v1);
        ret(ctx, noise);
        return;
    }
    for (uint32_t k = 0; k < 0x10u; ++k, pal += 4u)
    {
        const uint8_t grey = static_cast<uint8_t>(k << 4);
        g.st8(pal + 3u, grey);
        g.st8(pal, grey);
        g.st8(pal + 1u, grey);
        g.st8(pal + 2u, grey);
    }
    setReg(ctx, 5, 0x10u); // the palette loop's count
    call(rdram, ctx, runtime, 0x228340u, {g.ld32(noise + 0x10u)});
    setReg(ctx, 3, 0);
    ret(ctx, noise);
}
} // namespace fn_001e6450

// ===== 0x1E6640 DrawScreenShake (was 001e6640_DrawScreenShake.cpp) =====
// 0x1E6640 DrawScreenShake(size, frame): n = 0x168A50(); n <= 0: returns 0x29. Else the strength s = n * 0x29 >>
// 10, and through 0x1E7438(register, value) after 0x1E73E8(1): the frame register 0x4C (frame's upper bits with
// the base of the saved 0x6B34C0), 0x18 0, scissor 0x40, 0x4E saved frame | 1 << 32, alpha 0x44, 0x47, 0x14 0x261,
// tex0 6 from frame's base, prim 0x116, colour 0x80808080, then size+0 / 32 strips copying the screen at half
// height; then two random offsets (0x281D28() & 0x3FF, squared twice >> 10, * s >> 10: dx, and 0x1C0 - dy), prim
// 0x156, alpha 0x44, tex0 from the saved base, 0x4C frame, colour 0x50808080 and the strips again shifted by
// (dx, dy) * 8. Puts back 0x18 / 0x42 / 0x4C from 0x6B34D8 / 0x6B3500 / 0x6B34C8 and ends with 0x1E7280(0), whose
// v0 is returned. (Strip counts are size+0 / 32 rounded toward zero.)
// 0xA0-byte frame: return address at +0, fp +0x10, s7..s0 at +0x20..+0x90.
#include "ps2x_decomp.h"
namespace fn_001e6640 {
PS2X_DECOMP(0x1E6640, DrawScreenShake, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 0);
    const uint64_t frame = reg64(ctx, 5);
    Frame f(ctx, 0xA0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), s[16]);
    g.st64(f.at(0x18), s[17]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 22, size);
    setReg64(ctx, 23, frame);
    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto x64 = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    // size+0 / 32, rounded toward zero; a0 is left as the width at the first test, as the sign flag at the others
    const auto strips = [&](bool first)
    {
        const int32_t w = static_cast<int32_t>(g.ld32(size));
        setReg(ctx, 4, first ? static_cast<uint32_t>(w) : (w > -1 ? 1u : 0u));
        return (w > -1 ? w : w + 0x1F) >> 5;
    };
    const auto mul32 = [](int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) * static_cast<uint32_t>(b)); };
    const auto shake = [&](int32_t strength)
    {
        call(rdram, ctx, runtime, 0x281D28u);
        int32_t v = static_cast<int32_t>(reg(ctx, 2) & 0x3FFu);
        v = mul32(v, v) >> 10;
        v = mul32(v, v) >> 10;
        return mul32(v, strength) >> 10;
    };

    call(rdram, ctx, runtime, 0x168A50u);
    const int32_t n = static_cast<int32_t>(reg(ctx, 2));
    if (n <= 0)
    {
        std::memcpy(&ctx->r[16], s, 16 * 8);
        std::memcpy(&ctx->r[30], s + 16, 16);
        setReg64(ctx, 31, g.ldu64(f.at(0)));
        ret(ctx, 0x29u);
        return;
    }
    const int32_t strength = mul32(n, 0x29) >> 10;
    setReg64(ctx, 21, x64(static_cast<uint32_t>(strength)));
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x4Cu, (frame & ~0x1FFull) | (g.ld64(0x6B34C0u) & 0x1FFu));
    gs(0x18u, 0u);
    gs(0x40u, ((0xE000ull << 31) | 0x8000u) << 10);
    gs(0x4Eu, g.ld64(0x6B34C0u) | 0x100000000ull);
    gs(0x42u, 0x44u);
    gs(0x47u, 0x30002u);
    gs(0x14u, 0x261u);
    const uint64_t tex0 = ((0x9900ull << 16) | 0x8000u) << 2;
    gs(6u, ((frame & 0x1FFu) << 5) | tex0);
    gs(0x47u, 0x30002u);
    gs(0u, 0x116u);
    gs(1u, 0x80808080u);
    int32_t i = 0;
    if (strips(true) > 0)
    {
        uint32_t u = 7u, u2 = 0x207u, x2 = 0x200u;
        do
        {
            const uint32_t x = static_cast<uint32_t>(i) << 9;
            ++i;
            gs(3u, u | 0x70000u);
            u += 0x200u;
            gs(5u, x64(x));
            gs(3u, u2 | 0x1C070000u);
            u2 += 0x200u;
            gs(5u, x2 | 0xE000000u);
            x2 += 0x200u;
        } while (i < strips(false));
    }

    setReg64(ctx, 16, 0u);
    const int32_t dx = shake(strength);
    setReg64(ctx, 18, x64(static_cast<uint32_t>(dx)));
    const int32_t dy = 0x1C0 - shake(strength);
    setReg64(ctx, 17, x64(static_cast<uint32_t>(dy)));
    setReg(ctx, 6, 0x1C0u);
    gs(0u, 0x156u);
    gs(0x42u, 0x44u);
    gs(6u, ((g.ld64(0x6B34C0u) & 0x1FFu) << 5) | tex0);
    gs(0x4Cu, frame);
    gs(1u, 0x50808080u);
    int32_t k = 0;
    if (strips(true) > 0)
    {
        const uint64_t yA = x64(static_cast<uint32_t>(dx) << 3) << 16, yB = x64(static_cast<uint32_t>(dy) << 3) << 16;
        uint32_t u = 7u, u2 = 0x207u, x2 = 0x200u;
        do
        {
            gs(3u, u | yA);
            u += 0x200u;
            const uint32_t x = static_cast<uint32_t>(k) << 9;
            ++k;
            gs(5u, x64(x));
            gs(3u, u2 | yB);
            u2 += 0x200u;
            gs(5u, x2 | 0x1C000000u);
            x2 += 0x200u;
        } while (k < strips(false));
    }
    gs(0x18u, g.ld64(0x6B34D8u));
    gs(0x42u, g.ld64(0x6B3500u));
    gs(0x4Cu, g.ld64(0x6B34C8u));
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
} // namespace fn_001e6640

// ===== 0x1E69C8 SendNoiseFx (was 001e69c8_SendNoiseFx.cpp) =====
// 0x1E69C8 SendNoiseFx(fx): sends a GS register list through 0x1E7438(register, 64-bit value) for a full-screen
// noise / flash effect. Four random numbers from 0x281D28 (each & 0x7FF): the first two are the draw offset kept
// at fx+8 / fx+0xC, the last two the offset of the second pass. Registers sent: 0x42 alpha (fx+0x24 byte / 7 in
// the high word, 0x64), 0x47 0x30002, 0x14 0x241, 6 tex0 (fx+0x18 high, fx+0x1C low), 8 0, 0 prim 0x156, 1 rgbaq
// from the 7-bit colour parts of fx+0x20 | 0x80000000, then two corners (3 / 5) of a 0x2000 x 0x1C00 rectangle at
// the offset. When fx+0x14 > 0: a second pass with alpha min(fx+0x14 >> 8, 0x80), colour 0x805A5A5A, the same
// rectangle, then alpha / 4 over a 0x1000 x 0xE00 rectangle at the second offset. v0 = the last call's, or the
// fx+0x14 word when there is no second pass.
// 0x60-byte frame: return address at +0, s4 +0x10, s3 +0x20, s2 +0x30, s1 +0x40, s0 +0x50.
#include "ps2x_decomp.h"
namespace fn_001e69c8 {
PS2X_DECOMP(0x1E69C8, SendNoiseFx, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0);
    Frame f(ctx, 0x60);
    uint64_t s[10];
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(f.at(0x50), s[0]);
    g.st64(f.at(0x58), s[1]);
    for (int i = 1; i < 5; ++i)
    {
        g.st64(f.at(0x50u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x58u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 17, fx);
    setReg(ctx, 18, 0x64u);
    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto lw = [&](uint32_t a) { return static_cast<uint64_t>(sext(g.ld32(a))); };
    const auto rect = [&]()
    {
        gs(3u, lw(fx + 8u) | (lw(fx + 0xCu) << 16));
        gs(5u, 0u);
        const uint64_t x = static_cast<uint64_t>(sext(g.ld32(fx + 8u) + 0x2000u));
        const uint64_t y = static_cast<uint64_t>(sext(g.ld32(fx + 0xCu) + 0x1C00u));
        gs(3u, x | (y << 16));
        gs(5u, 0x1C002000u);
    };

    call(rdram, ctx, runtime, 0x281D28u);
    g.st32(fx + 8u, reg(ctx, 2) & 0x7FFu);
    call(rdram, ctx, runtime, 0x281D28u);
    g.st32(fx + 0xCu, reg(ctx, 2) & 0x7FFu);
    call(rdram, ctx, runtime, 0x281D28u);
    const uint64_t x2 = reg(ctx, 2) & 0x7FFu;
    setReg64(ctx, 20, x2);
    call(rdram, ctx, runtime, 0x281D28u);
    const uint64_t y2 = reg(ctx, 2) & 0x7FFu;
    setReg64(ctx, 19, y2);

    setReg(ctx, 2, 7u);
    gs(0x42u, (static_cast<uint64_t>(g.ld8(fx + 0x24u) / 7u) << 32) | 0x64u);
    gs(0x47u, 0x30002u);
    gs(0x14u, 0x241u);
    const auto tex0 = [&]() { return (static_cast<uint64_t>(g.ld32(fx + 0x18u)) << 32) | g.ld32(fx + 0x1Cu); };
    gs(6u, tex0());
    gs(8u, 0u);
    gs(0u, 0x156u);
    const uint32_t c = g.ld32(fx + 0x20u);
    setReg64(ctx, 6, 0x80000000ull);
    gs(1u, ((c >> 1) & 0x7Fu) | (static_cast<uint64_t>((c >> 9) & 0x7Fu) << 8) |
               (static_cast<uint64_t>((c >> 17) & 0x7Fu) << 16) | 0x80000000ull);
    rect();
    const uint32_t level = g.ld32(fx + 0x14u);
    if (static_cast<int32_t>(level) <= 0)
        setReg(ctx, 2, level); // v0 keeps the word the branch tested
    else
    {
        gs(6u, tex0());
        int32_t alpha = static_cast<int32_t>(g.ld32(fx + 0x14u)) >> 8;
        if (alpha >= 0x81)
            alpha = 0x80;
        gs(0x42u, (static_cast<uint64_t>(static_cast<int64_t>(alpha)) << 32) | 0x64u);
        gs(0x47u, 0x30002u);
        gs(0x14u, 0x241u);
        gs(0u, 0x156u);
        gs(1u, 0x805A5A5Au);
        rect();
        alpha >>= 2;
        setReg64(ctx, 16, static_cast<uint64_t>(static_cast<int64_t>(alpha)) << 32);
        gs(0x42u, (static_cast<uint64_t>(static_cast<int64_t>(alpha)) << 32) | 0x64u);
        gs(3u, x2 | (y2 << 16));
        gs(5u, 0u);
        gs(3u, (x2 + 0x1000u) | ((y2 + 0xE00u) << 16));
        gs(5u, 0x1C002000u);
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
} // namespace fn_001e69c8

// ===== 0x1E6C70 DrawScreenNoise (was 001e6c70_DrawScreenNoise.cpp) =====
// 0x1E6C70 DrawScreenNoise(fx, f12 amount, shake): screen-space noise / flash pass drawn as 32-pixel GS sprite strips.
// 0x246AF8(fx+0x10, 0); a positive amount picks a new random offset fx+8 / +0xC (0x281D28 & 0x7FF). Pass 1
// (0x1E73E8(1)): frame from 0x6B34C8 with mask 0xFF << 56, scissor (fx+0, fx+4), test, alpha (fx+0x24 / 7), colour
// from fx+0x20 (7 bits per channel, top bit set); strips of 512 texels over fx+0 / 32 columns; then the saved
// registers 0x6B34D8 / 0x6B3500 / 0x6B34C8 come back and 0x1E7280(0). shake: 0x1E6640(fx) and 0x168458(amount),
// else 0x168458(0). While fx+0x14 > 0 a flash pass follows: alpha min(fx+0x14 >> 8, 0x80), colour 0x805A5A5A, the
// same strips, then alpha / 2 with strips at a new random offset (256 texels a step); fx+0x14 then drops by 0x333
// (down to 0), returned. 0xB0-byte frame: ra at +0, fp +0x10, s7..s0 at +0x20..+0x90, f20 at +0xA0.
#include "upper_fpu.h"
namespace fn_001e6c70 {
PS2X_DECOMP(0x1E6C70, DrawScreenNoise, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0), shake = arg(ctx, 2);
    const float amount = ctx->f[12];
    Frame f(ctx, 0xB0);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10u), fpSave[0]);
    g.st64(f.at(0x18u), fpSave[1]);
    g.st64(f.at(0), reg64(ctx, 31));
    g.stf(f.at(0xA0u), ctx->f[20]);
    setReg64(ctx, 18, fx);
    const auto gs = [&](uint32_t r, uint64_t v) {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto columns = [&]() { return static_cast<int32_t>(g.ld32(fx)) / 32; };
    const auto scissor = [&]() { gs(0x40u, (sx(g.ld32(fx)) << 16) | (sx(g.ld32(fx + 4u)) << 48)); };
    const auto strips = [&]() {
        uint32_t right = 0x200u;
        for (int32_t k = 0; k < columns(); ++k, right += 0x200u)
        {
            const uint32_t left = static_cast<uint32_t>(k) << 9;
            gs(3u, sx(left + g.ld32(fx + 8u)) | (sx(g.ld32(fx + 0xCu)) << 16));
            gs(5u, sx(left));
            gs(3u, sx(right + g.ld32(fx + 8u)) | (sx((g.ld32(fx + 4u) << 4) + g.ld32(fx + 0xCu)) << 16));
            gs(5u, sx(right) | (sx(g.ld32(fx + 4u) << 4) << 16));
        }
        // a0 as the loop leaves it: the last width test, or the width itself when no strip was drawn
        const uint32_t width = g.ld32(fx);
        if (right != 0x200u)
            setReg(ctx, 4, static_cast<int32_t>(width) > -1 ? 1u : 0u);
        else
            setReg(ctx, 4, width);
    };

    call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(fx + 0x10u), 0u});
    if (lt_s(0.0f, amount))
    {
        call(rdram, ctx, runtime, 0x281D28u, {});
        g.st32(fx + 8u, static_cast<uint32_t>(reg64(ctx, 2)) & 0x7FFu);
        call(rdram, ctx, runtime, 0x281D28u, {});
        g.st32(fx + 0xCu, static_cast<uint32_t>(reg64(ctx, 2)) & 0x7FFu);
    }
    const uint32_t alpha = static_cast<uint32_t>(g.ld8(fx + 0x24u)) / 7u;
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x4Cu, static_cast<uint64_t>(g.ld32(0x6B34C8u)) | (~0ull << 56));
    gs(0x18u, 0);
    scissor();
    gs(0x4Eu, g.ld64(0x6B34C0u) | (0x8000ull << 17));
    gs(0x42u, (static_cast<uint64_t>(alpha) << 32) | 0x64u);
    gs(0x47u, 0x30002u);
    gs(8u, 0);
    gs(0x14u, 0x241u);
    gs(0u, 0x156u);
    gs(1u, 0x80808080u);
    const uint32_t colour = g.ld32(fx + 0x20u);
    setReg64(ctx, 6, 0x80000000u);
    gs(1u, ((colour >> 1) & 0x7Fu) | (static_cast<uint64_t>((colour >> 9) & 0x7Fu) << 8) |
               (static_cast<uint64_t>((colour >> 17) & 0x7Fu) << 16) | 0x80000000u);
    strips();
    gs(0x18u, g.ld64(0x6B34D8u));
    gs(0x42u, g.ld64(0x6B3500u));
    gs(0x4Cu, g.ld64(0x6B34C8u));
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    setReg64(ctx, 5, g.ld64(0x6B34C8u));
    if (shake != 0)
    {
        call(rdram, ctx, runtime, 0x1E6640u, {fx});
        ctx->f[12] = amount;
        call(rdram, ctx, runtime, 0x168458u, {});
    }
    else
    {
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x168458u, {});
    }
    if (static_cast<int32_t>(g.ld32(fx + 0x14u)) > 0)
    {
        call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(fx + 0x10u), 0u});
        int32_t flash = static_cast<int32_t>(g.ld32(fx + 0x14u)) >> 8;
        if (!(flash < 0x81))
            flash = 0x80;
        call(rdram, ctx, runtime, 0x1E73E8u, {1u, 0x80u});
        gs(0x18u, 0);
        scissor();
        gs(0x4Eu, g.ld64(0x6B34C0u) | (0x8000ull << 17));
        gs(0x42u, (static_cast<uint64_t>(static_cast<uint32_t>(flash)) << 32) | 0x64u);
        gs(0x47u, 0x30002u);
        gs(0x14u, 0x241u);
        gs(0u, 0x156u);
        gs(1u, 0x805A5A5Au);
        strips();
        call(rdram, ctx, runtime, 0x281D28u, {});
        const uint32_t u0 = static_cast<uint32_t>(reg64(ctx, 2)) & 0x7FFu;
        call(rdram, ctx, runtime, 0x281D28u, {});
        const uint32_t v0 = static_cast<uint32_t>(reg64(ctx, 2)) & 0x7FFu;
        gs(0x42u, (static_cast<uint64_t>(static_cast<uint32_t>(flash >> 1)) << 32) | 0x64u);
        uint32_t a = u0, b = u0 + 0x100u, right = 0x200u;
        for (int32_t k = 0; k < columns(); ++k, right += 0x200u)
        {
            gs(3u, sx(a) | (static_cast<uint64_t>(v0) << 16));
            a += 0x100u;
            gs(5u, sx(static_cast<uint32_t>(k) << 9));
            gs(3u, sx(b) | (sx((g.ld32(fx + 4u) << 3) + v0) << 16));
            b += 0x100u;
            gs(5u, sx(right) | (sx(g.ld32(fx + 4u) << 4) << 16));
        }
        gs(0x18u, g.ld64(0x6B34D8u));
        gs(0x42u, g.ld64(0x6B3500u));
        call(rdram, ctx, runtime, 0x1E7280u, {0u});
    }
    else
        setReg(ctx, 5, 0);
    const uint32_t left = g.ld32(fx + 0x14u) - 0x333u;
    g.st32(fx + 0x14u, left);
    if (static_cast<int32_t>(left) <= 0)
        g.st32(fx + 0x14u, 0);
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    ctx->f[20] = g.ldf(f.at(0xA0u));
    ret(ctx, left);
}
} // namespace fn_001e6c70

// ===== 0x1E71F0 SetColorAndAlpha (was 001e71f0_SetColorAndAlpha.cpp) =====
// 0x1E71F0 SetColorAndAlpha(obj, rgba): obj+0x20 = the low 3 bytes of rgba, obj+0x24 = its top byte repeated in
// all 4 bytes (returned too). (The game goes through a word on the stack to split the bytes.)
#include "ps2x_decomp.h"
namespace fn_001e71f0 {
PS2X_DECOMP(0x1E71F0, SetColorAndAlpha, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), c = arg(ctx, 1);
    const uint32_t a = c >> 24;
    const uint32_t aaaa = (a << 24) | (a << 16) | (a << 8) | a;
    g.st32(obj + 0x20u, c & 0xFFFFFFu);
    g.st32(obj + 0x24u, aaaa);
    ret(ctx, aaaa);
}
} // namespace fn_001e71f0

// ===== 0x1E7240 Reset246AF8AndGet247788 (was 001e7240_Reset246AF8AndGet247788.cpp) =====
// 0x1E7240 Reset246AF8AndGet247788(obj): 0x246AF8(word at obj+0x10, 0), then 0x247788(word at obj+0x10, obj + 0x18,
// obj + 0x1C).
#include "ps2x_decomp.h"
namespace fn_001e7240 {
PS2X_DECOMP(0x1E7240, Reset246AF8AndGet247788, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(obj + 0x10u), 0u});
    const uint32_t h = g.ld32(obj + 0x10u);
    setReg(ctx, 4, h);
    setReg(ctx, 6, obj + 0x1Cu);
    setReg(ctx, 5, obj + 0x18u);
    call(rdram, ctx, runtime, 0x247788u);
    retVoid(ctx);
}
} // namespace fn_001e7240

// ===== 0x1E7280 FlushPacket_1E7280 (was 001e7280_FlushPacket_1E7280.cpp) =====
// 0x1E7280 FlushEffectPacket(keep): closes the GS packet being built: n = qwords from the start *0x33E774 to the
// cursor *0x33E76C (which is cleared; without keep and with a DMA tag pending it is saved at *0x33E768 first); the
// start gets the GIF tag (n-1 | EOP | 1 << 60, A+D reg 0xE). With a pending DMA tag (*0x33E77C) that tag becomes
// qwords-since-*0x33E778 | 0xF0000000 (and is cleared), the words at *0x33E778 get {0, 0, 0, 0x50000000 | n};
// otherwise room for n qwords is asked from 0x22EF58(0x80000000, n) and the packet copied to the DMA cursor
// *0x6B412C, which moves on.
#include "ps2x_decomp.h"
#include "ps2x_fx_12412.h" // port 12412
namespace fn_001e7280 {
PS2X_DECOMP(0x1E7280, FlushEffectPacket, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t keep = reg64(ctx, 4);
    const uint32_t kCur = 0x33E76Cu, kStart = 0x33E774u, kMark = 0x33E778u, kTag = 0x33E77Cu;
    const uint32_t cur = g.ld32(kCur);
    const uint32_t n = (cur - g.ld32(kStart)) >> 4;
    const uint32_t sinceMark = (cur - g.ld32(kMark)) >> 4;
    if (g.ld32(kTag) != 0 && keep == 0)
        g.st32(0x33E768u, cur);
    g.st32(kCur, 0);
    g.st64(g.ld32(kStart), static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>((n - 1u) | 0x8000u))) | (1ull << 60));
    g.st64(g.ld32(kStart) + 8u, 0xEu);
    const uint32_t tag = g.ld32(kTag);
    setReg(ctx, 7, cur);
    setReg(ctx, 8, 0x340000u);
    setReg(ctx, 9, 0x340000u);
    setReg(ctx, 10, sinceMark);
    setReg(ctx, 11, 0x340000u);
    setReg(ctx, 3, g.ld32(kStart));
    if (tag != 0)
    {
        g.st64(tag, static_cast<uint64_t>(sinceMark) | 0xFFFFFFFFF0000000ull);
        g.st64(g.ld32(kTag) + 8u, 0);
        g.st32(g.ld32(kMark), 0);
        g.st32(g.ld32(kMark) + 4u, 0);
        g.st32(g.ld32(kMark) + 8u, 0);
        const uint32_t mark = g.ld32(kMark);
        setReg(ctx, 3, mark);
        g.st32(mark + 0xCu, 0x50000000u | n);
        setReg(ctx, 2, g.ld32(kMark));
        setReg(ctx, 4, 0x50000000u | n);
        setReg(ctx, 6, tag);
        g.st32(kTag, 0);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 6, 0);
    setReg64(ctx, 4, 0xFFFFFFFF80000000ull);
    setReg(ctx, 5, n);
    if (ps2x_fx_12412::skipEffectPacketCopy()) // port 12412: the PC draws the effect from its settings; no copy for the GS
    {
        setReg(ctx, 2, 0x6B0000u); // (as when the driver has no room)
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x22EF58u, {});
    const uint64_t ok = reg64(ctx, 2);
    setReg(ctx, 2, 0x6B0000u);
    if (ok == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t src = g.ld32(kStart), dst = g.ld32(0x6B412Cu);
    for (uint32_t k = n; k != 0; --k, src += 16u, dst += 16u)
    {
        const uint64_t lo = g.ld64(src), hi = g.ld64(src + 8u);
        g.st64(dst, lo);
        g.st64(dst + 8u, hi);
        std::memcpy(&ctx->r[2], &lo, 8);
        std::memcpy(reinterpret_cast<uint8_t *>(&ctx->r[2]) + 8, &hi, 8);
    }
    g.st32(0x6B412Cu, dst);
    setReg(ctx, 3, dst);
    retVoid(ctx);
}
} // namespace fn_001e7280

// ===== 0x1E73B8 PushPacketBuffer (was 001e73b8_PushPacketBuffer.cpp) =====
// 0x1E73B8 PushPacketBuffer(value): the word at 0x33E770 = the one at 0x33E768, then 0x33E768 = value (see
// PacketBegin).
#include "ps2x_decomp.h"
namespace fn_001e73b8 {
PS2X_DECOMP(0x1E73B8, PushPacketBuffer, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    const uint32_t t1 = g.ld32(0x33E768u);
    g.st32(0x33E768u, value);
    g.st32(0x33E770u, t1);
    ret(ctx, 0x340000u);
}
} // namespace fn_001e73b8

// ===== 0x1E73D0 PopPacketBuffer (was 001e73d0_PopPacketBuffer.cpp) =====
// 0x1E73D0 PopPacketBuffer(): the word at 0x33E768 = the one at 0x33E770, then 0x33E770 = 0.
#include "ps2x_decomp.h"
namespace fn_001e73d0 {
PS2X_DECOMP(0x1E73D0, PopPacketBuffer, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t1 = g.ld32(0x33E770u);
    g.st32(0x33E770u, 0);
    g.st32(0x33E768u, t1);
    ret(ctx, 0x340000u);
}
} // namespace fn_001e73d0

// ===== 0x1E73E8 PacketBegin (was 001e73e8_PacketBegin.cpp) =====
// 0x1E73E8 PacketBegin(keepHeader): starts a packet at the buffer start kept at 0x33E768 (write pointer 0x33E76C).
// keepHeader = 0: two qwords are kept free first (their addresses go to 0x33E77C and 0x33E778). Then the next qword
// is kept for the packet's tag (address to 0x33E774). Returns the word at 0x33E77C. (Names are guesses.)
#include "ps2x_decomp.h"
namespace fn_001e73e8 {
PS2X_DECOMP(0x1E73E8, PacketBegin, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t start = g.ld32(0x33E768u);
    g.st32(0x33E76Cu, start);
    if (arg(ctx, 0) == 0)
    {
        g.st32(0x33E76Cu, start + 0x20);
        g.st32(0x33E778u, start + 0x10);
        g.st32(0x33E77Cu, start);
    }
    const uint32_t tag = g.ld32(0x33E76Cu);
    const uint32_t result = g.ld32(0x33E77Cu);
    g.st32(0x33E774u, tag);
    g.st32(0x33E76Cu, tag + 0x10);
    ret(ctx, result);
}
} // namespace fn_001e73e8

// ===== 0x1E7438 PacketAddQword (was 001e7438_PacketAddQword.cpp) =====
// 0x1E7438 PacketAddQword(hi, lo): adds 16 bytes (lo then hi, two 64-bit words) at the packet write pointer kept at
// 0x33E76C and moves it on; returns the new pointer. The game's most called packet helper (437 call sites).
#include "ps2x_decomp.h"
namespace fn_001e7438 {
PS2X_DECOMP(0x1E7438, PacketAddQword, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ptrAt = 0x33E76Cu;
    const uint32_t p = g.ld32(ptrAt);
    g.st64(p + 8, reg64(ctx, 4));
    g.st64(p + 0, reg64(ctx, 5));
    const uint32_t next = g.ld32(ptrAt) + 0x10;
    g.st32(ptrAt, next);
    ret(ctx, next);
}
} // namespace fn_001e7438

// ===== 0x1E7458 DrawScreenStrips (was 001e7458_DrawScreenStrips.cpp) =====
// 0x1E7458 DrawScreenStrips(size, mode): copies the frame buffer back onto itself as 32-pixel-wide sprite strips
// through GS registers sent with 0x1E7438(register, 64-bit value), after 0x1E73E8(1) starts the packet:
// 0x18 0; 0x40 the scissor from size (width +0 << 16, height +4 << 48); 0x4E the saved frame register at
// 0x6B34C0 | 1 << 32; 0x47 0x30002; 6 tex0 (width / 64 << 14, base 0x6B34C8 & 0x1FF << 5, 0x664000000); 0x14 0x201;
// by mode: 0 prim 0x156 + alpha 0x89, 1 prim 0x156 + alpha 0x80000000A9, 2 prim 0x146 + alpha 0x98, else nothing;
// 1 colour 0x80808080; then width / 32 strips (two corner pairs each: uv 3/5 then xy 3/5, heights from +4 << 4).
// Then puts back 0x18 / 0x42 / 0x40 / 0x4E from 0x6B34D8 / 0x6B3500 / 0x6B34E0 / 0x6B34C0 and ends with
// 0x1E7280(0), whose v0 is returned. Divisions round toward zero as the original's.
// 0xA0-byte frame: return address at +0, fp +0x10, s7..s0 at +0x20..+0x90.
#include "ps2x_decomp.h"
namespace fn_001e7458 {
PS2X_DECOMP(0x1E7458, DrawScreenStrips, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 0);
    const int64_t mode = static_cast<int64_t>(reg64(ctx, 5));
    Frame f(ctx, 0xA0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), s[16]);
    g.st64(f.at(0x18), s[17]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 18, size);
    setReg64(ctx, 17, static_cast<uint64_t>(mode));
    setReg(ctx, 16, 0x6B0000u);
    setReg(ctx, 30, 0x6B0000u);
    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto lw = [&](uint32_t a) { return static_cast<uint64_t>(sext(g.ld32(a))); };
    const auto divTrunc = [](uint32_t w, int sh, uint32_t add) // (w < 0 ? w + add : w) >> sh, as 32-bit
    {
        const int32_t v = static_cast<int32_t>(static_cast<int32_t>(w) > -1 ? w : w + add);
        return v >> sh;
    };

    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x18u, 0u);
    gs(0x40u, (lw(size) << 16) | (lw(size + 4u) << 48));
    gs(0x4Eu, g.ld64(0x6B34C0u) | 0x100000000ull);
    gs(0x47u, 0x30002u);
    const int32_t pages = divTrunc(g.ld32(size), 6, 0x3Fu);
    gs(6u, ((g.ld64(0x6B34C8u) & 0x1FFu) << 5) | (static_cast<uint64_t>(static_cast<int64_t>(pages)) << 14) |
               0x664000000ull);
    gs(0x14u, 0x201u);
    setReg(ctx, 4, 0u);
    if (mode == 1)
    {
        gs(0u, 0x156u);
        gs(0x42u, 0x80000000A9ull);
    }
    else if (mode < 2)
    {
        if (mode == 0)
        {
            gs(0u, 0x156u);
            gs(0x42u, 0x89u);
        }
    }
    else if (mode == 2)
    {
        gs(0u, 0x146u);
        gs(0x42u, 0x98u);
    }
    gs(1u, 0x80808080u);

    int32_t i = 0;
    if (divTrunc(g.ld32(size), 5, 0x1Fu) > 0)
    {
        uint32_t u = 8u, x = 0x208u, x0 = 0x200u;
        do
        {
            const uint32_t u0 = static_cast<uint32_t>(i) << 9;
            gs(3u, u | 0x80000u);
            ++i;
            gs(5u, static_cast<uint64_t>(sext(u0)));
            u += 0x200u;
            gs(3u, x | (static_cast<uint64_t>(sext((g.ld32(size + 4u) << 4) + 8u)) << 16));
            x += 0x200u;
            gs(5u, x0 | (static_cast<uint64_t>(sext(g.ld32(size + 4u) << 4)) << 16));
            x0 += 0x200u;
        } while (i < divTrunc(g.ld32(size), 5, 0x1Fu));
    }
    gs(0x18u, g.ld64(0x6B34D8u));
    gs(0x42u, g.ld64(0x6B3500u));
    gs(0x40u, g.ld64(0x6B34E0u));
    gs(0x4Eu, g.ld64(0x6B34C0u));
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
} // namespace fn_001e7458

// ===== 0x1E7700 DrawScreenBlur (was 001e7700_DrawScreenBlur.cpp) =====
// 0x1E7700 DrawScreenBlur(size): blurs the frame buffer by drawing it at half size into a work buffer and back,
// as four GS packets through 0x1E73E8(1) .. 0x1E7280(0) with registers sent by 0x1E7438(register, value):
// 1) 0x18 0, scissor 0x40 from size (+0 width, +4 height), 0x4E saved frame 0x6B34C0 | 1 << 32, 0x47, 0x14 0x261,
//    tex0 6 from the saved base 0x6B34C8 and width / 64;
// 2) frame 0x4C at (width * height rounded toward zero / 1024) | 0x80000, colour 0x80808080, prim 0x116 and
//    width / 64 sprites, each 64 pixels of the screen into 32 of the work buffer at half height;
// 3) 0x4C back to 0x6B34C8, tex0 from the work buffer (width * height / 32 | 0x20020000 | 0x600000000), 0x08 5 and
//    width / 32 sprites stretching it back;
// 4) puts back 0x4A 0, 0x4C / 0x4E / 0x42 / 0x18 / 0x40 / 0x08 from 0x6B34C8 / C0 / 3500 / D8 / E0 / F0.
// Divisions round toward zero as the original's. v0 is the last call's.
// 0xA0-byte frame: return address at +0, fp +0x10, s7..s0 at +0x20..+0x90.
#include "ps2x_decomp.h"
namespace fn_001e7700 {
PS2X_DECOMP(0x1E7700, DrawScreenBlur, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 0);
    Frame f(ctx, 0xA0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), s[16]);
    g.st64(f.at(0x18), s[17]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 20, size);
    setReg(ctx, 30, 0x6B0000u);
    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto x64 = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto trunc = [](uint32_t v, int sh) // v / 2^sh rounded toward zero
    {
        const int32_t i = static_cast<int32_t>(v);
        return (i > -1 ? i : i + ((1 << sh) - 1)) >> sh;
    };
    const auto half = [](uint32_t v) { return static_cast<uint32_t>(static_cast<int32_t>(v + (v >> 31)) >> 1); };

    const int32_t area = static_cast<int32_t>(g.ld32(size) * g.ld32(size + 4u));
    const int32_t areaR = area > -1 ? area : area + 0x1F;
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    const uint32_t work = static_cast<uint32_t>(areaR >> 5);
    setReg64(ctx, 23, x64(work));
    gs(0x18u, 0u);
    gs(0x40u, (x64(g.ld32(size)) << 16) | (x64(g.ld32(size + 4u)) << 48));
    gs(0x4Eu, g.ld64(0x6B34C0u) | 0x100000000ull);
    gs(0x47u, 0x30002u);
    gs(0x14u, 0x261u);
    const uint32_t w = g.ld32(size);
    setReg64(ctx, 6, x64(w));
    setReg64(ctx, 7, 0x664000000ull);
    gs(6u, ((g.ld64(0x6B34C8u) & 0x1FFu) << 5) | (x64(static_cast<uint32_t>(trunc(w, 6))) << 14) | 0x664000000ull);
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x4Cu, x64(static_cast<uint32_t>(areaR >> 10) | 0x80000u));
    gs(1u, 0x80808080u);
    gs(0u, 0x116u);
    int32_t i = 0;
    if (trunc(g.ld32(size), 6) > 0)
    {
        uint32_t u = 0x10u, u2 = 0x410u, x2 = 0x200u;
        do
        {
            gs(3u, u | 0x100000u);
            u += 0x400u;
            const uint32_t x = static_cast<uint32_t>(i) << 9;
            ++i;
            gs(5u, x64(x));
            gs(3u, u2 | (x64((g.ld32(size + 4u) << 4) + 0x10u) << 16));
            u2 += 0x400u;
            gs(5u, x2 | (x64(half(g.ld32(size + 4u)) << 4) << 16));
            x2 += 0x200u;
        } while (i < trunc(g.ld32(size), 6));
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x4Cu, g.ld64(0x6B34C8u));
    gs(6u, (x64(work) | 0x20020000u) | 0x600000000ull);
    gs(8u, 5u);
    int32_t k = 0;
    if (trunc(g.ld32(size), 5) > 0)
    {
        uint32_t u = 8u, u2 = 0x108u, x2 = 0x200u;
        do
        {
            gs(3u, u | 0x80000u);
            u += 0x100u;
            const uint32_t x = static_cast<uint32_t>(k) << 9;
            ++k;
            gs(5u, x64(x));
            gs(3u, u2 | (x64(half(g.ld32(size + 4u)) << 4) << 16));
            u2 += 0x100u;
            gs(5u, x2 | (x64(g.ld32(size + 4u) << 4) << 16));
            x2 += 0x200u;
        } while (k < trunc(g.ld32(size), 5));
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x4Au, 0u);
    gs(0x4Cu, g.ld64(0x6B34C8u));
    gs(0x4Eu, g.ld64(0x6B34C0u));
    gs(0x42u, g.ld64(0x6B3500u));
    gs(0x18u, g.ld64(0x6B34D8u));
    gs(0x40u, g.ld64(0x6B34E0u));
    gs(8u, g.ld64(0x6B34F0u));
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
} // namespace fn_001e7700

// ===== 0x1E7AA8 DrawFullScreen_1E7AA8 (was 001e7aa8_DrawFullScreen_1E7AA8.cpp) =====
// 0x1E7AA8 DrawFullScreen_1E7AA8(screen, slot, f12 u, f13 v): starts a packet (0x1E73E8(1)) and adds the GS
// register writes (0x1E7438(register, 64-bit value)) for one sprite over the screen: 0x3F / 0x18 = 0, the scissor
// 0x40 from screen +0 / +4 (width << 16, height << 48), 0x4E = *0x6B34C0 | 1 << 32, 0x47 = 0x30002, 0x14 = 0x201,
// 0x4C = 0x80000 | +8 >> 5, 0x06 = the texture (*0x6B34C8 & 0x1FF) << 5 | (width / 64) << 14 | 0x664000000,
// 0x00 = 0x116, 0x01 = 0x80808080, the UV 0x03 = (int)(16 u) | (int)(16 v) << 16 and the XYZ 0x05 pair slot << 7,
// (slot + 1) << 7 | 0x2000000; then puts back 0x18 / 0x42 / 0x40 / 0x4E / 0x4C from 0x6B34D8 / 0x6B3500 / 0x6B34E0
// / 0x6B34C0 / 0x6B34C8 and ends the packet (0x1E7280(0)). Returns 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e7aa8 {
PS2X_DECOMP(0x1E7AA8, DrawFullScreen_1E7AA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t screen = arg(ctx, 0), slot = arg(ctx, 1);
    const float u = ctx->f[12], v = ctx->f[13];
    auto gsWrite = [&](uint32_t reg, uint64_t value)
    {
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    gsWrite(0x3Fu, 0);
    gsWrite(0x18u, 0);
    gsWrite(0x40u, (sext(g.ld32(screen)) << 16) | (sext(g.ld32(screen + 4u)) << 48));
    gsWrite(0x4Eu, g.ld64(0x6B34C0u) | (0x8000ull << 17));
    gsWrite(0x47u, 0x30002u);
    gsWrite(0x14u, 0x201u);
    gsWrite(0x4Cu, sext(0x80000u | static_cast<uint32_t>(static_cast<int32_t>(g.ld32(screen + 8u)) >> 5)));
    {
        const int32_t width = static_cast<int32_t>(g.ld32(screen));
        const uint64_t extra = 0xCC80ull << 19;
        setReg(ctx, 3, -1 < width ? 1u : 0u);
        setReg64(ctx, 6, extra);
        const int32_t pages = (width < 0 ? width + 63 : width) >> 6;
        gsWrite(0x06u, ((g.ld64(0x6B34C8u) & 0x1FFu) << 5) | (sext(static_cast<uint32_t>(pages)) << 14) | extra);
    }
    gsWrite(0x00u, 0x116u);
    gsWrite(0x01u, 0x80808080ull);
    const float v16 = FPU_MUL_S(v, 16.0f), u16 = FPU_MUL_S(u, 16.0f);
    gsWrite(0x03u, sext(static_cast<uint32_t>(cvtWS(u16))) | (sext(static_cast<uint32_t>(cvtWS(v16))) << 16));
    gsWrite(0x05u, sext(slot << 7));
    gsWrite(0x05u, sext(((slot + 1u) << 7) | 0x2000000u));
    gsWrite(0x18u, g.ld64(0x6B34D8u));
    gsWrite(0x42u, g.ld64(0x6B3500u));
    gsWrite(0x40u, g.ld64(0x6B34E0u));
    gsWrite(0x4Eu, g.ld64(0x6B34C0u));
    gsWrite(0x4Cu, g.ld64(0x6B34C8u));
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    ret(ctx, 0);
}
} // namespace fn_001e7aa8

// ===== 0x1E7CA0 SetPair_1E7CA0 (was 001e7ca0_SetPair_1E7CA0.cpp) =====
// 0x1E7CA0 SetPair_1E7CA0(p, a, b): p {+0 a, +4 b}; returns p (all 64 bits of a0).
#include "ps2x_decomp.h"
namespace fn_001e7ca0 {
PS2X_DECOMP(0x1E7CA0, SetPair_1E7CA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t p = reg64(ctx, 4);
    g.st32(static_cast<uint32_t>(p), arg(ctx, 1));
    g.st32(static_cast<uint32_t>(p) + 4u, arg(ctx, 2));
    setReg64(ctx, 2, p);
    retVoid(ctx);
}
} // namespace fn_001e7ca0

// ===== 0x1E7CB8 MakeBasis_1E7CB8 (was 001e7cb8_MakeBasis_1E7CB8.cpp) =====
// 0x1E7CB8 MakeBasis_1E7CB8(n, v, u): two axes at right angles to direction n: u = n x A and v = n x B for the fixed
// axes A = 0x6A1D18 and B = 0x6A1D28 (x, y, z). The longer one (by |length^2|; v when u is shorter) is normalized
// (0x24EA20) and the other is rebuilt as that one x n.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e7cb8 {
PS2X_DECOMP(0x1E7CB8, MakeBasis_1E7CB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = arg(ctx, 0), v = arg(ctx, 1), u = arg(ctx, 2);
    auto cross = [&](uint32_t to, uint32_t a, uint32_t b) // to = a x b, in the game's order of operations
    {
        g.stf(to, FPU_SUB_S(FPU_MUL_S(g.ldf(a + 4u), g.ldf(b + 8u)), FPU_MUL_S(g.ldf(a + 8u), g.ldf(b + 4u))));
        g.stf(to + 4u, FPU_SUB_S(FPU_MUL_S(g.ldf(a + 8u), g.ldf(b)), FPU_MUL_S(g.ldf(a), g.ldf(b + 8u))));
        const float zb = FPU_MUL_S(g.ldf(a + 4u), g.ldf(b));
        const float za = FPU_MUL_S(g.ldf(a), g.ldf(b + 4u));
        ctx->f[0] = FPU_SUB_S(za, zb);
        ctx->f[1] = zb;
        ctx->f[2] = g.ldf(b + 4u);
        ctx->f[3] = g.ldf(b);
        g.stf(to + 8u, ctx->f[0]);
    };
    const float nx = g.ldf(n), ny = g.ldf(n + 4u), nz = g.ldf(n + 8u);
    const uint32_t A = 0x6A1D18u, B = 0x6A1D28u;
    g.stf(u, FPU_SUB_S(FPU_MUL_S(ny, g.ldf(A + 8u)), FPU_MUL_S(nz, g.ldf(A + 4u))));
    g.stf(u + 4u, FPU_SUB_S(FPU_MUL_S(g.ldf(n + 8u), g.ldf(A)), FPU_MUL_S(g.ldf(n), g.ldf(A + 8u))));
    g.stf(u + 8u, FPU_SUB_S(FPU_MUL_S(g.ldf(n), g.ldf(A + 4u)), FPU_MUL_S(g.ldf(n + 4u), g.ldf(A))));
    const float vx = FPU_SUB_S(FPU_MUL_S(g.ldf(n + 4u), g.ldf(B + 8u)), FPU_MUL_S(g.ldf(n + 8u), g.ldf(B + 4u)));
    g.stf(v, vx);
    const float vy = FPU_SUB_S(FPU_MUL_S(g.ldf(n + 8u), g.ldf(B)), FPU_MUL_S(g.ldf(n), g.ldf(B + 8u)));
    g.stf(v + 4u, vy);
    const float vz = FPU_SUB_S(FPU_MUL_S(g.ldf(n), g.ldf(B + 4u)), FPU_MUL_S(g.ldf(n + 4u), g.ldf(B)));
    g.stf(v + 8u, vz);
    (void)nx; (void)ny; (void)nz;
    float lenU = FPU_MUL_S(g.ldf(u), g.ldf(u));
    const float lenV0 = FPU_MUL_S(vx, vx);
    lenU = FPU_ADD_S(FPU_ADD_S(lenU, FPU_MUL_S(g.ldf(u + 4u), g.ldf(u + 4u))), FPU_MUL_S(g.ldf(u + 8u), g.ldf(u + 8u)));
    const float lenV = FPU_ADD_S(FPU_ADD_S(lenV0, FPU_MUL_S(vy, vy)), FPU_MUL_S(vz, vz));
    if (setCC(ctx, FPU_C_LT_S(FPU_ABS_S(lenU), FPU_ABS_S(lenV))))
    {
        call(rdram, ctx, runtime, 0x24EA20u, {v});
        cross(u, v, n);
    }
    else
    {
        call(rdram, ctx, runtime, 0x24EA20u, {u, u});
        cross(v, u, n);
    }
    retVoid(ctx); // v0 as 0x24EA20 left it
}
} // namespace fn_001e7cb8

// ===== 0x1E7EC8 SetKeyTiming_1E7EC8 (was 001e7ec8_SetKeyTiming_1E7EC8.cpp) =====
// 0x1E7EC8 SetKeyTiming_1E7EC8(anim, ?, state, keep): from the first key (*(anim+0x18)[0]; [count - 1] when the
// count +0x10 is 0 or less) sets the state's in/out speeds at 24 frames a second: +0x3C/+0x30 from the key's in
// time +0x24 (kept when 1 or more, else 1 with speed 1/(24 t); a time under 0.001 uses the key's frame count +0x34,
// or the whole count when that is -1) and +0x40/+0x34 likewise from +0x28; +0x44/+0x48 = the key's +0x2C/+0x30 / 24.
// Clears +0x24/+0x28/+0x2C/+0x38 first. Unless keep is set it then clears +4 and starts it (0x1ECDA0(state)).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e7ec8 {
PS2X_DECOMP(0x1E7EC8, SetKeyTiming_1E7EC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t anim = arg(ctx, 0), state = arg(ctx, 2), keep = arg(ctx, 3);
    const float perFrame = asFloat(0x3D2AAAABu); // 1/24
    const float tiny = asFloat(0x3A83126Fu);      // 0.001
    g.st32(state + 0x24u, 0);
    g.st32(state + 0x28u, 0);
    g.st32(state + 0x2Cu, 0);
    g.st32(state + 0x38u, 0);
    const int32_t last = static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1;
    const int32_t index = last > -1 ? 0 : last;
    const uint32_t keys = g.ld32(anim + 0x18u);
    const uint32_t slot = keys + static_cast<uint32_t>(index) * 4u;
    const uint32_t key = g.ld32(slot);
    uint32_t v0 = slot;
    const float in = g.ldf(key + 0x24u);
    float out = g.ldf(key + 0x28u);
    if (FPU_C_OLE_S(1.0f, in))
    {
        g.stf(state + 0x3Cu, in);
        g.st32(state + 0x30u, 0);
    }
    else
    {
        g.stf(state + 0x3Cu, 1.0f);
        if (!FPU_C_OLT_S(in, tiny))
        {
            const float speed = FPU_MUL_S(FPU_DIV_S(1.0f, in), perFrame);
            g.stf(state + 0x30u, speed);
            g.stf(state + 0x2Cu, FPU_ADD_S(speed, g.ldf(state + 0x24u)));
        }
        else
        {
            v0 = g.ld32(key + 0x34u);
            const float start = g.ldf(state + 0x24u);
            if (static_cast<int32_t>(v0) == -1)
            {
                g.stf(state + 0x3Cu, start);
                g.stf(state + 0x30u, FPU_MUL_S(static_cast<float>(static_cast<int32_t>(g.ld32(anim + 0x10u))), perFrame));
            }
            else
            {
                g.stf(state + 0x38u, start);
                const float length = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(g.ld32(key + 0x34u))), perFrame);
                g.stf(state + 0x30u, length);
                g.stf(state + 0x2Cu, FPU_ADD_S(length, start));
            }
        }
    }
    if (FPU_C_OLE_S(1.0f, out))
    {
        g.stf(state + 0x40u, out);
        g.st32(state + 0x34u, 0);
    }
    else
    {
        out = FPU_C_OLT_S(out, tiny) ? 0.0f : FPU_DIV_S(1.0f, out);
        g.st32(state + 0x40u, 0);
        g.stf(state + 0x34u, FPU_MUL_S(out, perFrame));
    }
    ctx->f[0] = FPU_MUL_S(g.ldf(key + 0x2Cu), perFrame);
    g.stf(state + 0x44u, ctx->f[0]);
    ctx->f[1] = FPU_MUL_S(g.ldf(key + 0x30u), perFrame);
    ctx->f[2] = perFrame;
    ctx->f[3] = out;
    g.stf(state + 0x48u, ctx->f[1]);
    setReg(ctx, 4, keys);
    setReg(ctx, 5, anim);
    setReg(ctx, 8, 0xFFFFFFFFu);
    if (keep != 0)
    {
        setReg(ctx, 3, key);
        ret(ctx, v0);
        return;
    }
    g.st32(state + 4u, 0);
    (static_cast<void>(call(rdram, ctx, runtime, 0x1ECDA0u, {state})), retVoid(ctx));
}
} // namespace fn_001e7ec8

// ===== 0x1E8098 SeekKeyTiming_1E8098 (was 001e8098_SeekKeyTiming_1E8098.cpp) =====
// 0x1E8098 SeekKeyTiming_1E8098(anim, ?, state): like 0x1E7EC8 but for the key at the current time: frame =
// trunc(*(*state + 0x12C) * 24), clamped to the last key (count +0x10 - 1, also for a negative frame). Sets the
// in part +0x3C/+0x30/+0x2C (kept when the key's in time +0x24 is 1 or more, starting at +0x24; else 1/(24 t), or
// for a time under 0.001 the frames left to the key's end +0x34, or the whole count when that is -1 with +0x3C = 0)
// and the out part +0x40/+0x34 from +0x28, and +0x44/+0x48 = the key's +0x2C/+0x30 / 24.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e8098 {
PS2X_DECOMP(0x1E8098, SeekKeyTiming_1E8098, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t anim = arg(ctx, 0), state = arg(ctx, 2);
    const float perFrame = asFloat(0x3D2AAAABu); // 1/24
    const float tiny = asFloat(0x3A83126Fu);      // 0.001
    const int32_t frame = cvtWS(FPU_MUL_S(g.ldf(g.ld32(state) + 0x12Cu), 24.0f));
    setReg(ctx, 7, static_cast<uint32_t>(frame));
    const int32_t lastKey = static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1;
    const int32_t index = (frame < 0 || lastKey < frame) ? lastKey : frame;
    const uint32_t slot = g.ld32(anim + 0x18u) + static_cast<uint32_t>(index) * 4u;
    const uint32_t key = g.ld32(slot);
    setReg(ctx, 5, key);
    uint32_t v0 = slot;
    const float in = g.ldf(key + 0x24u);
    const float outTime = g.ldf(key + 0x28u);
    if (FPU_C_OLE_S(1.0f, in))
    {
        g.stf(state + 0x3Cu, in);
        g.stf(state + 0x2Cu, g.ldf(state + 0x24u));
        g.st32(state + 0x30u, 0);
    }
    else
    {
        g.stf(state + 0x3Cu, 1.0f);
        float speed;
        if (!FPU_C_OLT_S(in, tiny))
            speed = FPU_MUL_S(FPU_DIV_S(1.0f, in), perFrame);
        else
        {
            const int32_t end = static_cast<int32_t>(g.ld32(key + 0x34u));
            if (end == -1)
            {
                v0 = 0xFFFFFFFFu;
                g.st32(state + 0x3Cu, 0);
                speed = FPU_MUL_S(perFrame, static_cast<float>(static_cast<int32_t>(g.ld32(anim + 0x10u))));
            }
            else
            {
                g.stf(state + 0x38u, g.ldf(state + 0x24u));
                v0 = static_cast<uint32_t>(end) - static_cast<uint32_t>(frame);
                speed = FPU_MUL_S(perFrame, static_cast<float>(static_cast<int32_t>(v0)));
            }
        }
        g.stf(state + 0x30u, speed);
        g.stf(state + 0x2Cu, FPU_ADD_S(g.ldf(state + 0x38u), g.ldf(state + 0x30u)));
    }
    if (FPU_C_OLE_S(1.0f, outTime))
    {
        g.stf(state + 0x40u, outTime);
        g.st32(state + 0x34u, 0);
    }
    else
    {
        const float rate = FPU_C_OLT_S(outTime, tiny) ? 0.0f : FPU_DIV_S(1.0f, outTime);
        g.st32(state + 0x40u, 0);
        g.stf(state + 0x34u, FPU_MUL_S(rate, perFrame));
    }
    ctx->f[0] = FPU_MUL_S(g.ldf(key + 0x2Cu), perFrame);
    g.stf(state + 0x44u, ctx->f[0]);
    ctx->f[1] = FPU_MUL_S(g.ldf(key + 0x30u), perFrame);
    g.stf(state + 0x48u, ctx->f[1]);
    ctx->f[2] = perFrame;
    ctx->f[3] = 1.0f;
    ret(ctx, v0);
}
} // namespace fn_001e8098

// ===== 0x1E8270 UpdateParticles (was 001e8270_UpdateParticles.cpp) =====
// 0x1E8270 UpdateParticles(f12 dt, sys, list, matrix, emitter): steps a particle list one frame and packs the live
// ones to the front. sys+0x14 set: gravity = 0x24EC28 of the vector at 0x33E798 by the inverse (0x24B9F0) of
// matrix, else that vector as is. 0x1E9C68(emitter, (int)(list+0x24 * 24)) first. For each of list+8 particles
// (list+0x14, next +0x3C; src and dst walk the same list) with age +0x1C < life +0x20: dst age = age + dt,
// frame = sys+0x34[(int)src+0x24] (last of sys+0x2C when out of range), dst+0x24 = src+0x24 + dt * 24,
// k = dt * frame+0x14; velocity +0x10 += gravity * frame+0x18 * k; then for each of the emitter+0x24 field set's
// +0x6C force fields (+0x70, 0x50 bytes each; type 6 = 0x1E9E08, 7 = 0x1E9EB8) the force (field+0xC applied,
// and the matrix when sys+0x14 is set) * dt * 100 is added; velocity -= velocity * clamp(1 - frame+0x1C) * k * 24;
// dst position = src position + velocity * k. list+8 = the live count.
// 0x160-byte frame: return address at +0xA0, fp at +0xB0, s7..s0 at +0xC0..+0x130, f20/f21/f22 at +0x140/48/50.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e8270 {
PS2X_DECOMP(0x1E8270, UpdateParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sys = arg(ctx, 1), list = arg(ctx, 2), matrix = arg(ctx, 4), emitter = arg(ctx, 5);
    const float dt = ctx->f[12];
    Frame f(ctx, 0x160);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x130u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x138u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0xB0u), fpSave[0]);
    g.st64(f.at(0xB8u), fpSave[1]);
    g.st64(f.at(0xA0u), reg64(ctx, 31));
    const float f20s = ctx->f[20], f21s = ctx->f[21], f22s = ctx->f[22];
    g.stf(f.at(0x148u), f21s);
    g.stf(f.at(0x150u), f22s);
    g.stf(f.at(0x140u), f20s);
    g.st32(f.at(0x84u), list);
    g.st32(f.at(0x80u), sys);
    const int32_t count = static_cast<int32_t>(g.ld32(list + 8u));
    g.st32(f.at(0x88u), matrix);
    g.st32(f.at(0x8Cu), static_cast<uint32_t>(count));
    uint32_t dst = g.ld32(list + 0x14u), src = dst;
    const uint32_t useMatrix = g.ld32(sys + 0x14u);
    g.st32(f.at(0x94u), useMatrix);
    constexpr uint32_t kGravity = 0x33E798u;
    if (useMatrix != 0)
    {
        call(rdram, ctx, runtime, 0x24B9F0u, {sp, matrix});
        call(rdram, ctx, runtime, 0x24EC28u, {f.at(0x40u), kGravity, sp});
    }
    else
    {
        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 3, kGravity);
        g.st64(f.at(0x40u), g.ldu64(kGravity));
        g.st32(f.at(0x48u), g.ld32(kGravity + 8u));
    }
    const float k24 = fbits(0x41C00000u), k100 = fbits(0x42C80000u);
    const int32_t emitFrame = cvtws(mul_s(g.ldf(list + 0x24u), k24));
    const uint32_t fields = g.ld32(emitter + 0x24u);
    g.st32(f.at(0x90u), 0);
    g.st32(f.at(0x98u), fields);
    call(rdram, ctx, runtime, 0x1E9C68u, {emitter, static_cast<uint32_t>(emitFrame)});
    if (count > 0)
    {
        uint32_t alive = 0;
        float lastF0 = 0.0f, lastF1 = 0.0f;
        for (int32_t n = 0; n < count; ++n)
        {
            const float age = g.ldf(src + 0x1Cu), life = g.ldf(src + 0x20u);
            if (!lt_s(age, life))
            {
                lastF0 = life;
                lastF1 = age;
                src = g.ld32(src + 0x3Cu);
                continue;
            }
            g.st32(f.at(0x90u), ++alive);
            g.stf(dst + 0x1Cu, add_s(age, dt));
            g.stf(dst + 0x20u, g.ldf(src + 0x20u));
            int32_t index = cvtws(g.ldf(src + 0x24u));
            const int32_t last = static_cast<int32_t>(g.ld32(sys + 0x2Cu)) - 1;
            if (index < 0 || last < index)
                index = last;
            const float frameNo = add_s(mul_s(dt, k24), g.ldf(src + 0x24u));
            const uint32_t frame = g.ld32((static_cast<uint32_t>(index) << 2) + g.ld32(sys + 0x34u));
            g.stf(dst + 0x24u, frameNo);
            const float k = mul_s(dt, g.ldf(frame + 0x14u));
            g.stf(dst + 0x28u, g.ldf(src + 0x28u));
            g.stf(dst + 0x2Cu, g.ldf(src + 0x2Cu));
            const float pull = mul_s(g.ldf(frame + 0x18u), k);
            for (uint32_t c = 0; c < 3; ++c)
                g.stf(src + 0x10u + 4u * c, add_s(g.ldf(src + 0x10u + 4u * c), mul_s(g.ldf(f.at(0x40u + 4u * c)), pull)));
            const uint32_t fieldSet = g.ld32(f.at(0x98u));
            if (g.ld32(fieldSet + 0x6Cu) != 0)
            {
                if (g.ld32(f.at(0x94u)) != 0)
                    call(rdram, ctx, runtime, 0x24EBA8u, {f.at(0x50u), src, g.ld32(f.at(0x88u))});
                else
                {
                    setReg64(ctx, 3, g.ldu64(src));
                    setReg(ctx, 4, g.ld32(src + 8u));
                    g.st64(f.at(0x50u), g.ldu64(src));
                    g.st32(f.at(0x58u), g.ld32(src + 8u));
                }
                uint32_t field = g.ld32(fieldSet + 0x70u);
                const uint32_t local = f.at(0x60u), force = f.at(0x70u);
                for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(fieldSet + 0x6Cu)); ++i, field += 0x50u)
                {
                    call(rdram, ctx, runtime, 0x24EBA8u, {local, f.at(0x50u), field + 0x10u});
                    const uint32_t type = g.ld32(field);
                    if (type == 6u)
                        call(rdram, ctx, runtime, 0x1E9E08u,
                             {local, force, field, static_cast<uint32_t>(cvtws(g.ldf(src + 0x24u)))});
                    else if (type == 7u)
                        call(rdram, ctx, runtime, 0x1E9EB8u,
                             {local, force, field, static_cast<uint32_t>(cvtws(g.ldf(src + 0x24u)))});
                    call(rdram, ctx, runtime, 0x24EC28u, {force, force, g.ld32(field + 0xCu)});
                    if (g.ld32(f.at(0x94u)) != 0)
                        call(rdram, ctx, runtime, 0x24EC28u, {force, force, sp});
                    const float m = mul_s(dt, k100);
                    for (uint32_t c = 0; c < 3; ++c)
                        g.stf(src + 0x10u + 4u * c, add_s(g.ldf(src + 0x10u + 4u * c), mul_s(g.ldf(force + 4u * c), m)));
                    setReg(ctx, 3, g.ld32(f.at(0x98u)));
                }
            }
            float drag = sub_s(fbits(0x3F800000u), g.ldf(frame + 0x1Cu));
            if (lt_s(drag, 0.0f))
                drag = 0.0f;
            if (lt_s(fbits(0x3F800000u), drag))
                drag = fbits(0x3F800000u);
            const float d = mul_s(mul_s(neg_s(drag), k), k24);
            const float vx = g.ldf(src + 0x10u), vy = g.ldf(src + 0x14u), vz = g.ldf(src + 0x18u);
            g.stf(src + 0x10u, add_s(vx, mul_s(vx, d)));
            g.stf(src + 0x14u, add_s(vy, mul_s(vy, d)));
            g.stf(src + 0x18u, add_s(vz, mul_s(vz, d)));
            const uint64_t v01 = g.ldu64(src + 0x10u);
            const uint32_t v2 = g.ld32(src + 0x18u);
            g.st64(dst + 0x10u, v01);
            g.st32(dst + 0x18u, v2);
            for (uint32_t c = 0; c < 3; ++c)
            {
                lastF0 = mul_s(g.ldf(src + 0x10u + 4u * c), k);
                lastF1 = add_s(g.ldf(src + 4u * c), lastF0);
                g.stf(dst + 4u * c, lastF1);
            }
            dst = g.ld32(dst + 0x3Cu);
            src = g.ld32(src + 0x3Cu);
        }
        setReg(ctx, 2, 0);
        setReg(ctx, 3, static_cast<uint32_t>(count));
        ctx->f[0] = lastF0;
        ctx->f[1] = lastF1;
    }
    else
        setReg(ctx, 2, static_cast<uint32_t>(count));
    const uint32_t liveCount = g.ld32(f.at(0x90u));
    setReg(ctx, 5, liveCount);
    setReg(ctx, 4, list);
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, g.ldu64(f.at(0xA0u)));
    ctx->f[22] = g.ldf(f.at(0x150u));
    ctx->f[21] = g.ldf(f.at(0x148u));
    ctx->f[20] = g.ldf(f.at(0x140u));
    g.st32(list + 8u, liveCount);
    retVoid(ctx);
}
} // namespace fn_001e8270

// ===== 0x1E86D8 EmitParticles (was 001e86d8_EmitParticles.cpp) =====
// 0x1E86D8 EmitParticles(emitter, matrix, a2, state): (re)starts the emitter's particles from the current frame of
// its animation. Frame index = state+0x12C * 24 (cvt.w.s), taken as the last frame when negative or past the end;
// frame = anim->frames[index] with anim = state+4 -> +8 table [state+8]. Calls 0x1EC058(state, index, a2). When
// the table entry [state+0xC] has a +0x14 word, 0x24B9F0(sp, a2) makes a second matrix.
// Each of the emitter's +0x1C particles (list from +0x18, next at +0x3C) gets, with r = the sum of three entries
// of the random table at 0x33A230 (indices at 0x33A630 / 34 / 38 stepped by 1, 9, 0x1B, & 0xFF):
// its +0x10 vector scaled by frame+0xC + frame+0x10 * r and transformed (0x24EC28 by matrix, then 0x24EBA8 and
// 0x24EC28 by the second matrix when there is one); +0xC = (frame+0x14 + frame+0x18 * r) * state+0x130;
// +0x2C = (frame+0x1C + frame+0x20 * r) * 0.0174533 (degrees to radians); +0x28 = frame+4 + r * frame+8;
// +0x1C, +0x24 = 0; +0x20 = emitter+0x44 + r2 * emitter+0x48 (r2 a second random sum).
// v0 = 0x340000 without particles, else the address of the last random entry used; f0 = the last +0x20.
// 0x100-byte frame: second matrix at +0, emitter / matrix / flag at +0x40 / +0x44 / +0x48, return address +0x50,
// fp +0x60, s7..s0 at +0x70..+0xE0, f20 +0xF0, f21 +0xF8.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e86d8 {
PS2X_DECOMP(0x1E86D8, EmitParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kRand = 0x33A230u, kI0 = 0x33A630u, kI1 = 0x33A634u, kI2 = 0x33A638u;
    const uint32_t a2 = arg(ctx, 2), state = arg(ctx, 3);
    Frame f(ctx, 0x100);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    const uint32_t slotOff[8] = {0xE0u, 0xD0u, 0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u};
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(slotOff[i]), s[2 * i]);
        g.st64(f.at(slotOff[i] + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0x60), s[16]);
    g.st64(f.at(0x68), s[17]);
    g.st64(f.at(0x50), reg64(ctx, 31));
    g.stf(f.at(0xF8), ctx->f[21]);
    g.stf(f.at(0xF0), ctx->f[20]);
    g.st32(f.at(0x40), arg(ctx, 0));
    g.st32(f.at(0x44), arg(ctx, 1));
    setReg64(ctx, 19, a2);
    setReg64(ctx, 20, state);

    const int32_t want = cvtws(mul_s(g.ldf(state + 0x12Cu), fbits(0x41C00000u)));
    const uint32_t anim = g.ld32((g.ld32(state + 8u) << 2) + g.ld32(g.ld32(state + 4u) + 8u));
    int32_t index = want;
    if (want < 0 || static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1 < want)
        index = static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1;
    const uint32_t frame = g.ld32((static_cast<uint32_t>(index) << 2) + g.ld32(anim + 0x18u));
    setReg64(ctx, 18, frame);
    call(rdram, ctx, runtime, 0x1EC058u, {state, static_cast<uint32_t>(index), a2});

    const uint32_t emitter = g.ld32(f.at(0x40));
    const uint32_t table = g.ld32(g.ld32(state + 4u) + 8u);
    int32_t count = static_cast<int32_t>(g.ld32(emitter + 0x1Cu));
    const uint32_t entry = g.ld32((g.ld32(state + 0xCu) << 2) + table);
    uint32_t p = g.ld32(g.ld32(f.at(0x40)) + 0x18u);
    const uint32_t twoMatrices = g.ld32(entry + 0x14u);
    g.st32(f.at(0x48), twoMatrices);
    if (twoMatrices != 0)
        call(rdram, ctx, runtime, 0x24B9F0u, {f.at(0), a2});
    setReg(ctx, 2, 0x340000u);
    if (count > 0)
    {
        // r = three entries of the random table, the indices stepped and stored back
        uint32_t last = 0;
        const auto random3 = [&]() -> float
        {
            const uint32_t i0 = (g.ld32(kI0) + 1u) & 0xFFu, i1 = (g.ld32(kI1) + 9u) & 0xFFu;
            const uint32_t i2 = (g.ld32(kI2) + 0x1Bu) & 0xFFu;
            const float r0 = g.ldf(kRand + i0 * 4u), r1 = g.ldf(kRand + i1 * 4u);
            g.st32(kI0, i0);
            const float r01 = add_s(r0, r1);
            const float r2 = g.ldf(kRand + i2 * 4u);
            g.st32(kI1, i1);
            g.st32(kI2, i2);
            last = kRand + i2 * 4u;
            return add_s(r01, r2);
        };
        float out20 = 0.0f;
        do
        {
            const float r = random3();
            const float scale = add_s(g.ldf(frame + 0xCu), mul_s(g.ldf(frame + 0x10u), r));
            const float spin = add_s(g.ldf(frame + 0x1Cu), mul_s(g.ldf(frame + 0x20u), r));
            const float vx = g.ldf(p + 0x10u), vy = g.ldf(p + 0x14u), vz = g.ldf(p + 0x18u);
            g.stf(p + 0x10u, mul_s(vx, scale));
            g.stf(p + 0x14u, mul_s(vy, scale));
            g.stf(p + 0x18u, mul_s(vz, scale));
            setReg64(ctx, 16, p + 0x10u);
            setReg64(ctx, 17, p);
            call(rdram, ctx, runtime, 0x24EC28u, {p + 0x10u, p + 0x10u, g.ld32(f.at(0x44))});
            if (g.ld32(f.at(0x48)) != 0)
            {
                call(rdram, ctx, runtime, 0x24EBA8u, {p, p, f.at(0)});
                call(rdram, ctx, runtime, 0x24EC28u, {p + 0x10u, p + 0x10u, f.at(0)});
            }
            --count;
            const float speed = mul_s(add_s(g.ldf(frame + 0x14u), mul_s(g.ldf(frame + 0x18u), r)),
                                      g.ldf(state + 0x130u));
            g.st32(p + 0x24u, 0u);
            g.stf(p + 0xCu, speed);
            const float life = add_s(g.ldf(frame + 4u), mul_s(r, g.ldf(frame + 8u)));
            g.stf(p + 0x2Cu, mul_s(spin, fbits(0x3C8E8A72u)));
            g.st32(p + 0x1Cu, 0u);
            g.stf(p + 0x28u, life);
            const float r2 = random3();
            const uint32_t e = g.ld32(f.at(0x40));
            out20 = add_s(g.ldf(e + 0x44u), mul_s(r2, g.ldf(e + 0x48u)));
            g.stf(p + 0x20u, out20);
            p = g.ld32(p + 0x3Cu);
        } while (count != 0);
        setReg(ctx, 2, last);
        ctx->f[0] = out20;
    }
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    ctx->f[21] = g.ldf(f.at(0xF8));
    ctx->f[20] = g.ldf(f.at(0xF0));
    setReg64(ctx, 31, g.ldu64(f.at(0x50)));
    retVoid(ctx);
}
} // namespace fn_001e86d8

// ===== 0x1E89C8 ScatterParticles_1E89C8 (was 001e89c8_ScatterParticles_1E89C8.cpp) =====
// 0x1E89C8 ScatterParticles_1E89C8(emitter, source, unused, anim): samples the spread angle (degrees) from the anim's
// current track (track list *(anim +4)+8, entry anim +8) at key (anim +0x12C * 24), the key clamped to the last one
// when it is past the end or negative. Half of it, in radians, is the cone. When 0x1EC058(anim) says the anim is
// active, each of the emitter's +0x1C particles (list +0x18, next +0x3C) starts at the source's +0x30 position and
// gets a direction: two angles, each a sum of three entries of the random table 0x33A230 (cursors 0x33A630/34/38
// stepping by 1, 9 and 27, wrapping at 256), become indices into the 256-entry sine table 0x339E30 (cos = +0xC0).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e89c8 {
PS2X_DECOMP(0x1E89C8, ScatterParticles_1E89C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t emitter = arg(ctx, 0), source = arg(ctx, 1), anim = arg(ctx, 3);
    Frame f(ctx, 0x40);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), q[2]);
        g.st64(f.at(0x18u), q[3]);
        g.st64(f.at(0u), reg64(ctx, 31));
        g.stf(f.at(0x30u), ctx->f[20]);
    }
    const uint32_t track = g.ld32(g.ld32(g.ld32(anim + 4u) + 8u) + g.ld32(anim + 8u) * 4u);
    int32_t key = cvtWS(FPU_MUL_S(g.ldf(anim + 0x12Cu), 24.0f));
    const int32_t last = static_cast<int32_t>(g.ld32(track + 0x10u)) - 1;
    if (key < 0 || last < key)
        key = last;
    const float degrees = g.ldf(g.ld32(g.ld32(track + 0x18u) + static_cast<uint32_t>(key) * 4u));
    const float cone = FPU_MUL_S(FPU_MUL_S(degrees, 0.5f), asFloat(0x3C8E8A72u)); // pi / 180
    const uint32_t active = call(rdram, ctx, runtime, 0x1EC058u, {anim, track});
    int32_t count = static_cast<int32_t>(g.ld32(emitter + 0x1Cu));
    if (active == 0 || count <= 0)
    {
        ret(ctx, active);
        return;
    }
    const uint32_t randomTable = 0x33A230u, sineTable = 0x339E30u;
    const float toIndex = asFloat(0x4222F983u); // 256 / (2 pi)
    const float twoPi = asFloat(0x40C90E56u);
    auto rnd = [&](uint32_t i) { return g.ldf(randomTable + i * 4u); };
    auto sine = [&](uint32_t i) { return g.ldf(sineTable + (i & 0xFFu) * 4u); };
    uint32_t particle = g.ld32(emitter + 0x18u);
    uint32_t last0 = 0;
    float lastSin = 0.0f;
    do
    {
        const uint32_t a0 = (g.ld32(0x33A630u) + 1u) & 0xFFu, b0 = (g.ld32(0x33A634u) + 9u) & 0xFFu;
        const uint32_t a1 = (a0 + 1u) & 0xFFu, b1 = (b0 + 9u) & 0xFFu;
        const uint32_t c0 = (g.ld32(0x33A638u) + 0x1Bu) & 0xFFu, c1 = (c0 + 0x1Bu) & 0xFFu;
        const float sumA = FPU_ADD_S(FPU_ADD_S(rnd(a0), rnd(b0)), rnd(c0));
        const float sumB = FPU_ADD_S(FPU_ADD_S(rnd(a1), rnd(b1)), rnd(c1));
        g.st32(0x33A630u, a1);
        g.st32(0x33A634u, b1);
        g.st32(0x33A638u, c1);
        const float tilt = FPU_MUL_S(cone, sumA);
        g.st64(particle, g.ld64(source + 0x30u));
        g.st32(particle + 8u, g.ld32(source + 0x38u));
        const float spin = FPU_MUL_S(sumB, twoPi);
        const uint32_t t = static_cast<uint32_t>(cvtWS(FPU_MUL_S(FPU_ABS_S(tilt), toIndex)));
        const uint32_t s = static_cast<uint32_t>(cvtWS(FPU_MUL_S(FPU_ABS_S(spin), toIndex)));
        const float cosT = sine(t + 0xC0u);
        g.stf(particle + 0x14u, FPU_MUL_S(cosT, sine(s + 0xC0u)));
        lastSin = sine(t);
        g.stf(particle + 0x10u, lastSin);
        g.stf(particle + 0x18u, FPU_MUL_S(cosT, sine(s)));
        last0 = sineTable + ((t + 0xC0u) & 0xFFu) * 4u;
        particle = g.ld32(particle + 0x3Cu);
    } while (--count != 0);
    ctx->f[0] = lastSin;
    ret(ctx, last0);
}
} // namespace fn_001e89c8

// ===== 0x1E8C18 EmitSphereParticles (was 001e8c18_EmitSphereParticles.cpp) =====
// 0x1E8C18 EmitSphereParticles(emitter, matrix, a2, state): the shell sibling of EmitParticles (0x1E86D8). Frame
// index = state+0x12C * 24 (last frame when negative or past the end); half-angle = frame+0 / 2 in radians, radius
// range frame+0x38 .. +0x3C. 0x1EC058(state) == 0: returns 0. For each of the emitter's +0x1C particles (list from
// +0x18, next +0x3C) three random sums r1, r2, r3 from the table at 0x33A230 (indices at 0x33A630 / 34 / 38
// stepped by 1, 9, 0x1B three times) and, with the sine table at 0x339E30 (cosine = +0xC0 entries, angles * 256/2π):
// radius = min + r3 * (max - min); position = radius * (sin |3.14199 r1|, sin |h r1 - π/2| sin |2π r2 - π/2|,
// sin |h r1 - π/2| sin |2π r2|), turned by matrix (0x24EBA8(p, p, matrix)); direction +0x10 = (sin a, cos a cos b,
// cos a sin b) with a = |h r1|, b = |2π r2|. v0 = the 0x1EC058 result without particles, else the address of the
// last cos a entry; f0 = the last sin a.
// 0xD0-byte frame: return address at +0, s7..s0 at +0x10..+0x80, f20..f26 at +0x90..+0xC0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e8c18 {
PS2X_DECOMP(0x1E8C18, EmitSphereParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kRand = 0x33A230u, kSin = 0x339E30u, kI0 = 0x33A630u, kI1 = 0x33A634u, kI2 = 0x33A638u;
    const uint32_t emitter = arg(ctx, 0), matrix = arg(ctx, 1), state = arg(ctx, 3);
    Frame f(ctx, 0xD0);
    uint64_t s[16];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x80u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x88u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));
    for (int i = 0; i < 7; ++i)
        g.stf(f.at(0x90u + 8u * i), ctx->f[20 + i]);
    setReg64(ctx, 17, emitter);
    setReg64(ctx, 23, matrix);

    const int32_t want = cvtws(mul_s(g.ldf(state + 0x12Cu), fbits(0x41C00000u)));
    const uint32_t anim = g.ld32((g.ld32(state + 8u) << 2) + g.ld32(g.ld32(state + 4u) + 8u));
    int32_t index = want;
    if (want < 0 || static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1 < want)
        index = static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1;
    const uint32_t frame = g.ld32((static_cast<uint32_t>(index) << 2) + g.ld32(anim + 0x18u));
    setReg64(ctx, 16, frame);
    const float half = mul_s(mul_s(g.ldf(frame), fbits(0x3F000000u)), fbits(0x3C8E8A72u));
    call(rdram, ctx, runtime, 0x1EC058u, {state});
    if (reg64(ctx, 2) != 0)
    {
        int32_t count = static_cast<int32_t>(g.ld32(emitter + 0x1Cu));
        const float rmax = g.ldf(frame + 0x3Cu);
        uint32_t p = g.ld32(emitter + 0x18u);
        const float rmin = g.ldf(frame + 0x38u);
        if (count > 0)
        {
            const float k = fbits(0x4222F983u), quarter = fbits(0x3FC90FDBu);
            const auto T = [&](uint32_t i) { return g.ldf(kRand + i * 4u); };
            const auto S = [&](int32_t i) { return g.ldf(kSin + (static_cast<uint32_t>(i) & 0xFFu) * 4u); };
            uint32_t lastCos = 0;
            float lastSin = 0.0f;
            do
            {
                const float span = sub_s(rmax, rmin);
                uint32_t i0 = (g.ld32(kI0) + 1u) & 0xFFu, i1 = (g.ld32(kI1) + 9u) & 0xFFu;
                uint32_t i2 = (g.ld32(kI2) + 0x1Bu) & 0xFFu;
                const float r1 = add_s(add_s(T(i0), T(i1)), T(i2));
                i0 = (i0 + 1u) & 0xFFu;
                i1 = (i1 + 9u) & 0xFFu;
                i2 = (i2 + 0x1Bu) & 0xFFu;
                const float r2 = add_s(add_s(T(i0), T(i1)), T(i2));
                i0 = (i0 + 1u) & 0xFFu;
                i1 = (i1 + 9u) & 0xFFu;
                const float a1 = abs_s(mul_s(r1, fbits(0x40491687u)));
                const float r3a = add_s(T(i0), T(i1));
                i2 = (i2 + 0x1Bu) & 0xFFu;
                const float hr1 = mul_s(half, r1);
                const float r2pi = mul_s(r2, fbits(0x40C90E56u));
                g.st32(kI0, i0);
                g.st32(kI2, i2);
                g.st32(kI1, i1);
                const float r3 = add_s(r3a, T(i2));
                const float t = sub_s(hr1, quarter);
                const int32_t A = cvtws(mul_s(a1, k));
                const int32_t B = cvtws(mul_s(abs_s(t), k));
                const int32_t C = cvtws(mul_s(abs_s(sub_s(r2pi, quarter)), k));
                const float radius = add_s(rmin, mul_s(r3, span));
                g.stf(p, mul_s(radius, S(A)));
                const int32_t E = cvtws(mul_s(abs_s(r2pi), k));
                g.stf(p + 4u, mul_s(mul_s(radius, S(B)), S(C)));
                g.stf(p + 8u, mul_s(mul_s(radius, S(B)), S(E)));
                --count;
                setReg64(ctx, 18, kRand);
                setReg64(ctx, 19, static_cast<uint64_t>(count));
                setReg64(ctx, 16, kSin);
                setReg(ctx, 7, i0);
                setReg(ctx, 8, i1);
                call(rdram, ctx, runtime, 0x24EBA8u, {p, p, matrix});

                const int32_t F = cvtws(mul_s(abs_s(hr1), k));
                const int32_t G = cvtws(mul_s(abs_s(r2pi), k));
                const float cosF = S(F + 0xC0), cosG = S(G + 0xC0), sinG = S(G);
                const float d1 = mul_s(cosF, cosG), d2 = mul_s(cosF, sinG);
                lastSin = S(F);
                g.stf(p + 0x14u, d1);
                g.stf(p + 0x10u, lastSin);
                g.stf(p + 0x18u, d2);
                lastCos = kSin + ((static_cast<uint32_t>(F) + 0xC0u) & 0xFFu) * 4u;
                p = g.ld32(p + 0x3Cu);
            } while (count != 0);
            setReg(ctx, 2, lastCos);
            ctx->f[0] = lastSin;
        }
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    for (int i = 0; i < 7; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0x90u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
} // namespace fn_001e8c18

// ===== 0x1E9000 EmitRingParticles (was 001e9000_EmitRingParticles.cpp) =====
// 0x1E9000 EmitRingParticles(emitter, matrix, a2, state): the torus sibling of EmitSphereParticles (0x1E8C18).
// Frame index = state+0x12C * 24 (last frame when negative or past the end); half-angle = frame+0 / 2 in radians,
// ring radius R = frame+0x38, tube radius range frame+0x3C .. +0x40. 0x1EC058(state) == 0: returns 0. For each of
// the emitter's +0x1C particles (list from +0x18, next +0x3C) three random sums r1, r2, r3 from the table at
// 0x33A230 (indices stepped by 1, 9, 0x1B three times) and, with the sine table at 0x339E30 (cosine = +0xC0
// entries, angles * 256/2π): r = min + r3 * (max - min); position = (R sin|2π r1 - π/2| + r sin|2π r2|,
// r sin|2π r2 - π/2|, R sin|2π r1| + r sin|2π r2|), turned by matrix (0x24EBA8(p, p, matrix)); direction
// +0x10 = (sin a, cos a cos b, cos a sin b) with a = |h r1|, b = |2π r2|. v0 = the 0x1EC058 result without
// particles, else the address of the last cos a entry; f0 = the last sin a.
// 0xE0-byte frame: return address at +0, s7..s0 at +0x10..+0x80, f20..f28 at +0x90..+0xD0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e9000 {
PS2X_DECOMP(0x1E9000, EmitRingParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kRand = 0x33A230u, kSin = 0x339E30u, kI0 = 0x33A630u, kI1 = 0x33A634u, kI2 = 0x33A638u;
    const uint32_t emitter = arg(ctx, 0), matrix = arg(ctx, 1), state = arg(ctx, 3);
    Frame f(ctx, 0xE0);
    uint64_t s[16];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x80u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x88u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));
    for (int i = 0; i < 9; ++i)
        g.stf(f.at(0x90u + 8u * i), ctx->f[20 + i]);
    setReg64(ctx, 17, emitter);
    setReg64(ctx, 23, matrix);

    const int32_t want = cvtws(mul_s(g.ldf(state + 0x12Cu), fbits(0x41C00000u)));
    const uint32_t anim = g.ld32((g.ld32(state + 8u) << 2) + g.ld32(g.ld32(state + 4u) + 8u));
    int32_t index = want;
    if (want < 0 || static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1 < want)
        index = static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1;
    const uint32_t frame = g.ld32((static_cast<uint32_t>(index) << 2) + g.ld32(anim + 0x18u));
    setReg64(ctx, 16, frame);
    const float half = mul_s(mul_s(g.ldf(frame), fbits(0x3F000000u)), fbits(0x3C8E8A72u));
    call(rdram, ctx, runtime, 0x1EC058u, {state});
    if (reg64(ctx, 2) != 0)
    {
        int32_t count = static_cast<int32_t>(g.ld32(emitter + 0x1Cu));
        const float rmax = g.ldf(frame + 0x40u);
        uint32_t p = g.ld32(emitter + 0x18u);
        const float ring = g.ldf(frame + 0x38u);
        const float rmin = g.ldf(frame + 0x3Cu);
        if (count > 0)
        {
            const float k = fbits(0x4222F983u), quarter = fbits(0x3FC90FDBu), twoPi = fbits(0x40C90E56u);
            const auto T = [&](uint32_t i) { return g.ldf(kRand + i * 4u); };
            const auto S = [&](int32_t i) { return g.ldf(kSin + (static_cast<uint32_t>(i) & 0xFFu) * 4u); };
            uint32_t lastCos = 0;
            float lastSin = 0.0f;
            do
            {
                const float span = sub_s(rmax, rmin);
                uint32_t i0 = (g.ld32(kI0) + 1u) & 0xFFu, i1 = (g.ld32(kI1) + 9u) & 0xFFu;
                uint32_t i2 = (g.ld32(kI2) + 0x1Bu) & 0xFFu;
                const float r1 = add_s(add_s(T(i0), T(i1)), T(i2));
                i0 = (i0 + 1u) & 0xFFu;
                i1 = (i1 + 9u) & 0xFFu;
                const uint32_t t0 = kRand + i1 * 4u;
                i2 = (i2 + 0x1Bu) & 0xFFu;
                const float r2 = add_s(add_s(T(i0), T(i1)), T(i2));
                const float a1 = mul_s(r1, twoPi);
                i0 = (i0 + 1u) & 0xFFu;
                i1 = (i1 + 9u) & 0xFFu;
                const float b1 = mul_s(r2, twoPi);
                i2 = (i2 + 0x1Bu) & 0xFFu;
                const float r3 = add_s(add_s(T(i0), T(i1)), T(i2));
                g.st32(kI0, i0);
                g.st32(kI1, i1);
                g.st32(kI2, i2);
                const int32_t A = cvtws(mul_s(abs_s(sub_s(a1, quarter)), k));
                const int32_t B = cvtws(mul_s(abs_s(b1), k));
                --count;
                const float r = add_s(rmin, mul_s(r3, span));
                const int32_t C = cvtws(mul_s(abs_s(sub_s(b1, quarter)), k));
                g.stf(p, add_s(mul_s(ring, S(A)), mul_s(r, S(B))));
                const int32_t D = cvtws(mul_s(abs_s(a1), k));
                const int32_t E = cvtws(mul_s(abs_s(b1), k));
                g.stf(p + 4u, mul_s(r, S(C)));
                g.stf(p + 8u, add_s(mul_s(ring, S(D)), mul_s(r, S(E))));
                setReg64(ctx, 18, kRand);
                setReg64(ctx, 19, static_cast<uint64_t>(count));
                setReg64(ctx, 16, kSin);
                setReg(ctx, 7, i1);
                setReg(ctx, 8, t0);
                call(rdram, ctx, runtime, 0x24EBA8u, {p, p, matrix});

                const int32_t G = cvtws(mul_s(abs_s(b1), k));
                const int32_t F = cvtws(mul_s(abs_s(mul_s(half, r1)), k));
                const float cosG = S(G + 0xC0), cosF = S(F + 0xC0), sinG = S(G);
                const float d1 = mul_s(cosF, cosG), d2 = mul_s(cosF, sinG);
                lastSin = S(F);
                g.stf(p + 0x14u, d1);
                g.stf(p + 0x10u, lastSin);
                g.stf(p + 0x18u, d2);
                lastCos = kSin + ((static_cast<uint32_t>(F) + 0xC0u) & 0xFFu) * 4u;
                p = g.ld32(p + 0x3Cu);
            } while (count != 0);
            setReg(ctx, 2, lastCos);
            ctx->f[0] = lastSin;
        }
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    for (int i = 0; i < 9; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0x90u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
} // namespace fn_001e9000

// ===== 0x1E93F8 EmitMeshParticles (was 001e93f8_EmitMeshParticles.cpp) =====
// 0x1E93F8 EmitMeshParticles(emitter, matrix, a2, state): the mesh-vertex sibling of EmitConeParticles (0x1E9930).
// Frame index = state+0x12C * 24 (last frame when negative or past the end), half-angle = frame+0 / 2 in radians.
// 0x1EC058(state) == 0: returns 0. For each of the emitter's +0x1C particles (list from +0x18, next +0x3C), with
// r1 / r2 two random sums from the table at 0x33A230 (indices at 0x33A630 / 34 / 38 stepped by 1, 9, 0x1B twice):
// a random vertex of the animation (0x281D28() % anim+0x30, 0x18-byte vertices from anim+0x34) is transformed by
// matrix into the particle (0x24EBA8(particle, vertex, matrix)), its normal at vertex+0xC (maybe unaligned) copied
// to sp, and 0x1E7CB8(&n, &u, &w) gives two axes. Then, with the sine table at 0x339E30 (cosine = +0xC0 entries),
// a = |half-angle * r1| * 256/2π, b = |r2 * 2π| * 256/2π: particle+0x10 = n sin a + (w cos b + u sin b) cos a.
// v0 = the 0x1EC058 result without particles, else the last sine entry's address; f0 = the last u * sin b term.
// 0x100-byte frame: n / u / w at +0 / +0x10 / +0x20, matrix +0x30, return address +0x40, fp +0x50,
// s7..s0 at +0x60..+0xD0, f20..f23 at +0xE0..+0xF8.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e93f8 {
PS2X_DECOMP(0x1E93F8, EmitMeshParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kRand = 0x33A230u, kSin = 0x339E30u, kI0 = 0x33A630u, kI1 = 0x33A634u, kI2 = 0x33A638u;
    const uint32_t emitter = arg(ctx, 0), state = arg(ctx, 3);
    Frame f(ctx, 0x100);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xD0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xD8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x50), s[16]);
    g.st64(f.at(0x58), s[17]);
    g.st64(f.at(0x40), reg64(ctx, 31));
    for (int i = 0; i < 4; ++i)
        g.stf(f.at(0xE0u + 8u * i), ctx->f[20 + i]);
    g.st32(f.at(0x30), arg(ctx, 1));
    setReg64(ctx, 16, emitter);

    const int32_t want = cvtws(mul_s(g.ldf(state + 0x12Cu), fbits(0x41C00000u)));
    const uint32_t anim = g.ld32((g.ld32(state + 8u) << 2) + g.ld32(g.ld32(state + 4u) + 8u));
    setReg64(ctx, 22, anim);
    int32_t index = want;
    if (want < 0 || static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1 < want)
        index = static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1;
    const uint32_t frame = g.ld32((static_cast<uint32_t>(index) << 2) + g.ld32(anim + 0x18u));
    const float half = mul_s(mul_s(g.ldf(frame), fbits(0x3F000000u)), fbits(0x3C8E8A72u));
    call(rdram, ctx, runtime, 0x1EC058u, {state});
    if (reg64(ctx, 2) != 0)
    {
        int32_t count = static_cast<int32_t>(g.ld32(emitter + 0x1Cu));
        uint32_t p = g.ld32(emitter + 0x18u);
        const uint32_t verts = g.ld32(anim + 0x30u);
        if (count > 0)
        {
            const float k = fbits(0x4222F983u);
            const uint32_t n = f.at(0), u = f.at(0x10), w = f.at(0x20);
            const auto T = [&](uint32_t i) { return g.ldf(kRand + i * 4u); };
            const auto S = [&](uint32_t i) { return g.ldf(kSin + i * 4u); };
            uint32_t lastSin = 0;
            float lastTerm = 0.0f;
            do
            {
                const uint32_t i2 = (g.ld32(kI2) + 0x1Bu) & 0xFFu, i0 = (g.ld32(kI0) + 1u) & 0xFFu;
                const uint32_t i1 = (g.ld32(kI1) + 9u) & 0xFFu;
                const uint32_t j0 = (i0 + 1u) & 0xFFu, j1 = (i1 + 9u) & 0xFFu, j2 = (i2 + 0x1Bu) & 0xFFu;
                float r1 = add_s(T(i0), T(i1));
                float r2 = add_s(T(j0), T(j1));
                r1 = add_s(r1, T(i2));
                g.st32(kI0, j0);
                r2 = add_s(r2, T(j2));
                g.st32(kI2, j2);
                g.st32(kI1, j1);
                setReg64(ctx, 17, p);
                setReg64(ctx, 18, kRand);
                setReg64(ctx, 19, static_cast<uint64_t>(count));
                setReg64(ctx, 20, kSin);
                setReg64(ctx, 21, verts);
                setReg(ctx, 4, kRand + i2 * 4u);
                setReg(ctx, 5, 0x340000u);
                setReg(ctx, 6, kRand + j1 * 4u);
                setReg(ctx, 7, j2);
                setReg(ctx, 8, j0);
                setReg(ctx, 9, j1);
                call(rdram, ctx, runtime, 0x281D28u);
                // a zero vertex count traps in the original (break 7 after divu); not reached in the tests
                const uint32_t pick = verts != 0 ? reg(ctx, 2) % verts : reg(ctx, 2);
                const uint32_t vtx = g.ld32(anim + 0x34u) + pick * 0x18u;
                setReg64(ctx, 16, vtx);
                call(rdram, ctx, runtime, 0x24EBA8u, {p, vtx, g.ld32(f.at(0x30))});
                uint8_t nb[8];
                for (uint32_t i = 0; i < 8; ++i)
                    nb[i] = g.ld8(vtx + 0xCu + i);
                const uint32_t nz = g.ld32(vtx + 0x14u);
                for (uint32_t i = 0; i < 8; ++i)
                    g.st8(n + i, nb[i]);
                g.st32(n + 8u, nz);
                call(rdram, ctx, runtime, 0x1E7CB8u, {n, u, w});

                const int32_t a = cvtws(mul_s(abs_s(mul_s(half, r1)), k));
                const float cosA = S((static_cast<uint32_t>(a) + 0xC0u) & 0xFFu), sinA = S(static_cast<uint32_t>(a) & 0xFFu);
                float x = mul_s(g.ldf(n), sinA);
                g.stf(p + 0x10u, x);
                float y = mul_s(g.ldf(n + 4u), sinA);
                g.stf(p + 0x14u, y);
                float z = mul_s(g.ldf(n + 8u), sinA);
                g.stf(p + 0x18u, z);
                const int32_t b = cvtws(mul_s(abs_s(mul_s(r2, fbits(0x40C90E56u))), k));
                const uint32_t sb = static_cast<uint32_t>(b) & 0xFFu, cb = (static_cast<uint32_t>(b) + 0xC0u) & 0xFFu;
                const float su = mul_s(S(sb), cosA), cw = mul_s(S(cb), cosA);
                x = add_s(x, mul_s(g.ldf(w), cw));
                g.stf(p + 0x10u, x);
                y = add_s(y, mul_s(g.ldf(w + 4u), cw));
                g.stf(p + 0x14u, y);
                z = add_s(z, mul_s(g.ldf(w + 8u), cw));
                g.stf(p + 0x18u, z);
                x = add_s(x, mul_s(g.ldf(u), su));
                g.stf(p + 0x10u, x);
                y = add_s(y, mul_s(g.ldf(u + 4u), su));
                g.stf(p + 0x14u, y);
                lastTerm = mul_s(g.ldf(u + 8u), su);
                z = add_s(z, lastTerm);
                g.stf(p + 0x18u, z);
                lastSin = kSin + sb * 4u;
                --count;
                p = g.ld32(p + 0x3Cu);
            } while (count != 0);
            setReg(ctx, 2, lastSin);
            ctx->f[0] = lastTerm;
        }
    }
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    for (int i = 0; i < 4; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0xE0u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0x40)));
    retVoid(ctx);
}
} // namespace fn_001e93f8

// ===== 0x1E9768 GetBoneFrame_1E9768 (was 001e9768_GetBoneFrame_1E9768.cpp) =====
// 0x1E9768 GetBoneFrame_1E9768(obj, pos, dir): with no skeleton (+0x18) gives the defaults (pos from 0x6A1D38,
// dir from 0x33E788). Else picks a random frame (0x281D28() % frame count +8) of the skeleton's first set
// (0x1ECDF8), takes its direction +0x10 normalized (0x24EA20; the default when its squared length is under
// 0.0001) and, when the current bone (list *(+4)+8, index +0xC) is moving (+0x14), moves pos and turns dir by the
// bone's matrix (0x1EC080, then 0x1EC020; 0x24EBA8 / 0x24EC28), else copies the frame's position into pos.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// PS2RECOMP-QUIRK: divu by 0 leaves the dividend in HI and the game's break 7 does not stop it; the PS2 traps.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e9768 {
PS2X_DECOMP(0x1E9768, GetBoneFrame_1E9768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pos = arg(ctx, 1), dir = arg(ctx, 2);
    const uint32_t skeleton = g.ld32(arg(ctx, 0) + 0x18u);
    const uint32_t set = g.ld32(skeleton); // read even with no skeleton (from address 0), as the game does
    auto copy12 = [&](uint32_t to, uint32_t from)
    {
        g.st32(to, g.ld32(from));
        g.st32(to + 4u, g.ld32(from + 4u));
        g.st32(to + 8u, g.ld32(from + 8u));
    };
    auto ld64 = [&](uint32_t a) { return static_cast<uint64_t>(g.ld32(a)) | (static_cast<uint64_t>(g.ld32(a + 4u)) << 32); };
    const uint32_t defaultPos = 0x6A1D38u, defaultDir = 0x33E788u;
    if (skeleton == 0)
    {
        copy12(pos, defaultPos);
        copy12(dir, defaultDir);
        setReg(ctx, 3, 0x340000u);
        setReg(ctx, 4, g.ld32(defaultDir + 8u));
        setReg(ctx, 5, g.ld32(defaultPos + 8u));
        setReg(ctx, 6, defaultDir);
        setReg(ctx, 7, defaultPos);
        setReg64(ctx, 2, ld64(defaultDir));
        retVoid(ctx);
        return;
    }
    const uint32_t r = call(rdram, ctx, runtime, 0x281D28u, {});
    const uint32_t frames = g.ld32(set + 8u);
    const uint32_t frame = call(rdram, ctx, runtime, 0x1ECDF8u, {set, frames != 0 ? r % frames : r});
    const float x = g.ldf(frame + 0x10u), y = g.ldf(frame + 0x14u), z = g.ldf(frame + 0x18u);
    const float len2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
    if (FPU_C_OLT_S(len2, asFloat(0x38D1B717u)))
    {
        copy12(dir, defaultDir);
        setReg(ctx, 6, defaultDir);
    }
    else
    {
        copy12(dir, frame + 0x10u);
        setReg64(ctx, 7, ld64(frame + 0x10u));
        call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
    }
    const uint32_t bones = g.ld32(skeleton + 4u);
    const uint32_t bone = g.ld32(g.ld32(bones + 8u) + g.ld32(skeleton + 0xCu) * 4u);
    setReg(ctx, 5, bones);
    const uint32_t matrix = call(rdram, ctx, runtime, 0x1EC080u, {skeleton});
    call(rdram, ctx, runtime, 0x1EC020u, {skeleton});
    if (g.ld32(bone + 0x14u) != 0)
    {
        call(rdram, ctx, runtime, 0x24EBA8u, {pos, frame, matrix});
        call(rdram, ctx, runtime, 0x24EC28u, {dir, dir, matrix});
        retVoid(ctx);
        return;
    }
    copy12(pos, frame);
    setReg(ctx, 3, 0);
    setReg(ctx, 4, pos);
    setReg64(ctx, 5, ld64(frame));
    setReg(ctx, 6, g.ld32(frame + 8u));
    retVoid(ctx); // v0 keeps 0x1EC020's value
}
} // namespace fn_001e9768

// ===== 0x1E9930 EmitConeParticles (was 001e9930_EmitConeParticles.cpp) =====
// 0x1E9930 EmitConeParticles(emitter, a1, a2, state): the cone sibling of EmitParticles (0x1E86D8). Frame index =
// state+0x12C * 24 (last frame when negative or past the end), half-angle = frame+0 / 2 in radians. m =
// 0x1EC058(state); none: returns 0. For each of the emitter's +0x1C particles (list from +0x18, next +0x3C), with
// r1 / r2 two sums of three entries of the random table at 0x33A230 (indices at 0x33A630 / 34 / 38 stepped by 1,
// 9, 0x1B twice, & 0xFF): 0x1E9768(state, particle, &d) gives a direction d at sp, turned by m (0x24EC28), and
// 0x1E7CB8(&d, &u, &w) two axes at sp+0x10 / sp+0x20. Then with the 256-entry sine table at 0x339E30 (cosine =
// +0xC0 entries), a = |half-angle * r1| * 256/2π and b = |r2 * 2π| * 256/2π:
// particle+0x10 = d * sin a + (w * cos b + u * sin b) * cos a, adding term by term as the original does.
// v0 = m without particles, else the address of the last sine entry used; f0 = the last u * sin b term.
// 0xF0-byte frame: d / u / w at +0 / +0x10 / +0x20, return address +0x30, fp +0x40, s7..s0 at +0x50..+0xC0,
// f20..f23 at +0xD0..+0xE8.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e9930 {
PS2X_DECOMP(0x1E9930, EmitConeParticles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kRand = 0x33A230u, kSin = 0x339E30u, kI0 = 0x33A630u, kI1 = 0x33A634u, kI2 = 0x33A638u;
    const uint32_t emitter = arg(ctx, 0), state = arg(ctx, 3);
    Frame f(ctx, 0xF0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xC0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xC8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x40), s[16]);
    g.st64(f.at(0x48), s[17]);
    g.st64(f.at(0x30), reg64(ctx, 31));
    for (int i = 0; i < 4; ++i)
        g.stf(f.at(0xD0u + 8u * i), ctx->f[20 + i]);
    setReg64(ctx, 16, emitter);
    setReg64(ctx, 20, state);

    const int32_t want = cvtws(mul_s(g.ldf(state + 0x12Cu), fbits(0x41C00000u)));
    const uint32_t anim = g.ld32((g.ld32(state + 8u) << 2) + g.ld32(g.ld32(state + 4u) + 8u));
    int32_t index = want;
    if (want < 0 || static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1 < want)
        index = static_cast<int32_t>(g.ld32(anim + 0x10u)) - 1;
    const uint32_t frame = g.ld32((static_cast<uint32_t>(index) << 2) + g.ld32(anim + 0x18u));
    const float half = mul_s(mul_s(g.ldf(frame), fbits(0x3F000000u)), fbits(0x3C8E8A72u));
    call(rdram, ctx, runtime, 0x1EC058u, {state});
    const uint64_t m64 = reg64(ctx, 2);
    const uint32_t m = static_cast<uint32_t>(m64);
    if (m64 != 0)
    {
        int32_t count = static_cast<int32_t>(g.ld32(emitter + 0x1Cu));
        uint32_t p = g.ld32(emitter + 0x18u);
        if (count > 0)
        {
            const float k = fbits(0x4222F983u);
            const uint32_t d = f.at(0), u = f.at(0x10), w = f.at(0x20);
            const auto T = [&](uint32_t i) { return g.ldf(kRand + i * 4u); };
            const auto S = [&](uint32_t i) { return g.ldf(kSin + i * 4u); };
            uint32_t lastSin = 0;
            float lastTerm = 0.0f;
            do
            {
                const uint32_t i0 = (g.ld32(kI0) + 1u) & 0xFFu, i1 = (g.ld32(kI1) + 9u) & 0xFFu;
                const uint32_t j0 = (i0 + 1u) & 0xFFu, j1 = (i1 + 9u) & 0xFFu;
                const uint32_t i2 = (g.ld32(kI2) + 0x1Bu) & 0xFFu, j2 = (i2 + 0x1Bu) & 0xFFu;
                const float tj1 = T(j1), ti1 = T(i1), tj0 = T(j0), ti0 = T(i0);
                float r2 = add_s(tj0, tj1);
                float r1 = add_s(ti0, ti1);
                const float ti2 = T(i2), tj2 = T(j2);
                r1 = add_s(r1, ti2);
                g.st32(kI0, j0);
                r2 = add_s(r2, tj2);
                g.st32(kI1, j1);
                g.st32(kI2, j2);
                setReg64(ctx, 17, kRand);
                setReg64(ctx, 18, static_cast<uint64_t>(count));
                setReg64(ctx, 19, kSin);
                setReg(ctx, 7, kRand + j0 * 4u);
                setReg(ctx, 8, kRand + j1 * 4u);
                setReg(ctx, 9, j2);
                setReg(ctx, 10, j0);
                setReg(ctx, 11, j1);
                call(rdram, ctx, runtime, 0x1E9768u, {state, p, d});
                call(rdram, ctx, runtime, 0x24EC28u, {d, d, m});
                call(rdram, ctx, runtime, 0x1E7CB8u, {d, u, w});

                const int32_t a = cvtws(mul_s(abs_s(mul_s(half, r1)), k));
                const float cosA = S((static_cast<uint32_t>(a) + 0xC0u) & 0xFFu), sinA = S(static_cast<uint32_t>(a) & 0xFFu);
                float x = mul_s(g.ldf(d), sinA);
                g.stf(p + 0x10u, x);
                float y = mul_s(g.ldf(d + 4u), sinA);
                g.stf(p + 0x14u, y);
                float z = mul_s(g.ldf(d + 8u), sinA);
                g.stf(p + 0x18u, z);
                const int32_t b = cvtws(mul_s(abs_s(mul_s(r2, fbits(0x40C90E56u))), k));
                const uint32_t sb = static_cast<uint32_t>(b) & 0xFFu, cb = (static_cast<uint32_t>(b) + 0xC0u) & 0xFFu;
                const float su = mul_s(S(sb), cosA), cw = mul_s(S(cb), cosA);
                x = add_s(x, mul_s(g.ldf(w), cw));
                g.stf(p + 0x10u, x);
                y = add_s(y, mul_s(g.ldf(w + 4u), cw));
                g.stf(p + 0x14u, y);
                z = add_s(z, mul_s(g.ldf(w + 8u), cw));
                g.stf(p + 0x18u, z);
                x = add_s(x, mul_s(g.ldf(u), su));
                g.stf(p + 0x10u, x);
                y = add_s(y, mul_s(g.ldf(u + 4u), su));
                g.stf(p + 0x14u, y);
                lastTerm = mul_s(g.ldf(u + 8u), su);
                z = add_s(z, lastTerm);
                g.stf(p + 0x18u, z);
                lastSin = kSin + sb * 4u;
                --count;
                p = g.ld32(p + 0x3Cu);
            } while (count != 0);
            setReg(ctx, 2, lastSin);
            ctx->f[0] = lastTerm;
        }
    }
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    for (int i = 0; i < 4; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0xD0u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0x30)));
    retVoid(ctx);
}
} // namespace fn_001e9930

// ===== 0x1E9C68 SetupMotion_1EC080 (was 001e9c68_SetupMotion_1EC080.cpp) =====
// 0x1E9C68 SetupMotion_1EC080(obj, arg): nothing without obj+0x24 (state). state+4 = motion (table (obj+4)+8,
// index obj+0xC), state+0x58 = arg, state+0 = motion+0x14, state+8 = 0x1EC080(obj, table, arg), then
// 0x24B9F0(state+0x10, that); state+0x50 = 1. Then for every second k below state+0x6C, the item (0xA0 bytes from
// state+0x70) gets +0 = *(rec+4), +8 = rec+4's word... (rec = 8-byte record k of (src+0x28)+0x1C, src = table[obj+8])
// and +0xC = 0x226528(item+4's +4, rec, item+4), then 0x24B9F0(item+0x10, it).
#include "ps2x_decomp.h"
namespace fn_001e9c68 {
PS2X_DECOMP(0x1E9C68, SetupMotion_1EC080, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), arg64 = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const uint32_t state = g.ld32(obj + 0x24u);
    setReg64(ctx, 6, arg64);
    if (state == 0)
        return retVoid(ctx);
    const uint32_t table = g.ld32(g.ld32(obj + 4u) + 8u);
    const uint32_t motion = g.ld32((g.ld32(obj + 0xCu) << 2) + table);
    g.st32(state + 4u, motion);
    const uint32_t first = g.ld32(motion + 0x14u);
    g.st32(state + 0x58u, static_cast<uint32_t>(arg64));
    g.st32(state, first);
    setReg(ctx, 5, table);
    call(rdram, ctx, runtime, 0x1EC080u);
    const uint32_t r = reg(ctx, 2);
    g.st32(state + 8u, r);
    setReg(ctx, 4, state + 0x10u);
    setReg64(ctx, 5, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x24B9F0u);
    const int32_t count = static_cast<int32_t>(g.ld32(state + 0x6Cu));
    g.st32(state + 0x50u, 1);
    const uint32_t items = g.ld32(state + 0x70u);
    const uint32_t srcAt = (g.ld32(obj + 8u) << 2) + g.ld32(g.ld32(obj + 4u) + 8u);
    const uint32_t src = g.ld32(srcAt);
    if (count <= 0)
        return ret(ctx, srcAt);
    uint32_t item = items;
    for (int32_t k = 0; k < count; k += 2, item += 0xA0u)
    {
        const uint32_t off = static_cast<uint32_t>(k) << 3;
        const uint32_t other = g.ld32(item + 4u);
        g.st32(item, g.ld32(g.ld32(off + g.ld32(g.ld32(src + 0x28u) + 0x1Cu) + 4u)));
        const uint32_t rec = off + g.ld32(g.ld32(src + 0x28u) + 0x1Cu);
        g.st32(item + 8u, g.ld32(rec + 4u));
        setReg(ctx, 4, g.ld32(other + 4u));
        setReg(ctx, 5, rec);
        setReg(ctx, 6, other);
        call(rdram, ctx, runtime, 0x226528u);
        g.st32(item + 0xCu, reg(ctx, 2));
        setReg(ctx, 4, item + 0x10u);
        setReg64(ctx, 5, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x24B9F0u);
    }
    ret(ctx, 0);
}
} // namespace fn_001e9c68

// ===== 0x1E9D90 GatherValues_1E9D90 (was 001e9d90_GatherValues_1E9D90.cpp) =====
// 0x1E9D90 GatherValues_1E9D90(obj, table): m = obj+0x24 (nothing without it, v0 unchanged); entry = word
// (obj+8) of the list at (obj+4)+8; for i < m+0x6C (count): word 1 of the i-th 0x50-byte record at m+0x70 =
// table[the first word of pair i (8 bytes each) at (entry+0x28)+0x1C]. Returns the last table address read (m+0x70
// when the count is not above 0), as in the game.
#include "ps2x_decomp.h"
namespace fn_001e9d90 {
PS2X_DECOMP(0x1E9D90, GatherValues_1E9D90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), table = arg(ctx, 1);
    const uint32_t m = g.ld32(obj + 0x24u);
    if (m == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t entry = g.ld32((g.ld32(obj + 8u) << 2) + g.ld32(g.ld32(obj + 4u) + 8u));
    const int32_t count = static_cast<int32_t>(g.ld32(m + 0x6Cu));
    const uint32_t records = g.ld32(m + 0x70u);
    if (count <= 0)
    {
        ret(ctx, records);
        return;
    }
    uint32_t at = 0;
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t pairs = g.ld32(g.ld32(entry + 0x28u) + 0x1Cu);
        at = (g.ld32(pairs + static_cast<uint32_t>(i) * 8u) << 2) + table;
        g.st32(records + 4u + static_cast<uint32_t>(i) * 0x50u, g.ld32(at));
    }
    ret(ctx, at);
}
} // namespace fn_001e9d90

// ===== 0x1E9E08 SphereFalloffPush (was 001e9e08_SphereFalloffPush.cpp) =====
// 0x1E9E08 SphereFalloffPush(v, out, obj, i): t = word obj+8; i is clamped to count - 1 (count = word t+0x10) when
// negative or past the end (whole register); s = 16-byte entry i of the array at t+0x14 {?, r2, k1, k2}. If
// |v|^2 >= s.r2 returns 1; else out = v * -((s.r2 - |v|^2) * s.k2 * s.k1) and returns 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e9e08 {
PS2X_DECOMP(0x1E9E08, SphereFalloffPush, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t t = g.ld32(arg(ctx, 2) + 8u);
    const int64_t i = static_cast<int64_t>(reg64(ctx, 7));
    uint32_t idx = arg(ctx, 3);
    if (i < 0 || static_cast<int64_t>(sext(g.ld32(t + 0x10u) - 1u)) < i)
        idx = g.ld32(t + 0x10u) - 1u;
    const float x = g.ldf(v);
    const float yy = g.ldf(v + 4u);
    const float xx = FPU_MUL_S(x, x);
    const float zz0 = g.ldf(v + 8u);
    const float y2 = FPU_MUL_S(yy, yy);
    const uint32_t e = g.ld32(t + 0x14u) + (idx << 4);
    const float z2 = FPU_MUL_S(zz0, zz0);
    const float d2 = FPU_ADD_S(FPU_ADD_S(xx, y2), z2);
    const float r2 = g.ldf(e + 4u);
    if (FPU_C_OLE_S(r2, d2))
    {
        ctx->f[0] = r2;
        return ret(ctx, 1);
    }
    const float k1 = g.ldf(e + 8u);
    const float k2 = g.ldf(e + 0xCu);
    const float f = FPU_NEG_S(FPU_MUL_S(FPU_MUL_S(FPU_SUB_S(r2, d2), k2), k1));
    g.stf(out, FPU_MUL_S(x, f));
    const float oy = FPU_MUL_S(g.ldf(v + 4u), f);
    g.stf(out + 4u, oy);
    ctx->f[0] = oy;
    g.stf(out + 8u, FPU_MUL_S(g.ldf(v + 8u), f));
    ret(ctx, 0);
}
} // namespace fn_001e9e08

// ===== 0x1E9EB8 SphereFalloffSide (was 001e9eb8_SphereFalloffSide.cpp) =====
// 0x1E9EB8 SphereFalloffSide(v, out, obj, i): as 0x1E9E08 (same entry pick and test, returns 1 when |v|^2 >= r2),
// but with f = (r2 - |v|^2) * k2 * k1 it writes out = (-(v.z * f), 0, v.x * f) (out[1] first gets v.y * f, then 0;
// v.z is read after those stores). Returns 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e9eb8 {
PS2X_DECOMP(0x1E9EB8, SphereFalloffSide, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t t = g.ld32(arg(ctx, 2) + 8u);
    const int64_t i = static_cast<int64_t>(reg64(ctx, 7));
    uint32_t idx = arg(ctx, 3);
    if (i < 0 || static_cast<int64_t>(sext(g.ld32(t + 0x10u) - 1u)) < i)
        idx = g.ld32(t + 0x10u) - 1u;
    const float x = g.ldf(v);
    const float yy = g.ldf(v + 4u);
    const float xx = FPU_MUL_S(x, x);
    const float zz0 = g.ldf(v + 8u);
    const float y2 = FPU_MUL_S(yy, yy);
    const uint32_t e = g.ld32(t + 0x14u) + (idx << 4);
    const float z2 = FPU_MUL_S(zz0, zz0);
    const float d2 = FPU_ADD_S(FPU_ADD_S(xx, y2), z2);
    const float r2 = g.ldf(e + 4u);
    if (FPU_C_OLE_S(r2, d2))
    {
        ctx->f[0] = r2;
        return ret(ctx, 1);
    }
    const float k1 = g.ldf(e + 8u);
    const float k2 = g.ldf(e + 0xCu);
    const float f = FPU_MUL_S(FPU_MUL_S(FPU_SUB_S(r2, d2), k2), k1);
    const float ox = FPU_MUL_S(x, f);
    g.stf(out, ox);
    const float oy = FPU_MUL_S(g.ldf(v + 4u), f);
    g.stf(out + 4u, oy);
    const float z = g.ldf(v + 8u);
    g.stf(out + 8u, ox);
    g.st32(out + 4u, 0);
    g.stf(out, FPU_NEG_S(FPU_MUL_S(z, f)));
    ctx->f[0] = oy;
    ret(ctx, 0);
}
} // namespace fn_001e9eb8

// ===== 0x1E9F70 NewKeyTable (was 001e9f70_NewKeyTable.cpp) =====
// 0x1E9F70 NewKeyTable(count): allocates 0x80 + count * 0x50 bytes through the allocator whose function is the first
// word of what 0x24CB50() gives (called with (size, 0)); returns 0 when that fails. Clears +0..+8, +0x50..+0x68, sets
// +0x6C = count (a negative count counts as 0) and +0x70 = the entries right after the 0x80-byte header (0 when there
// are none), clearing +0..+0xC of each 0x50-byte entry. Returns the table. 0x20-byte frame: return address at +0, s0
// at +0x10.
#include "ps2x_decomp.h"
namespace fn_001e9f70 {
PS2X_DECOMP(0x1E9F70, NewKeyTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t n64 = static_cast<int64_t>(reg64(ctx, 4));
    const uint64_t count64 = n64 > -1 ? static_cast<uint64_t>(n64) : 0u;
    const int32_t count = static_cast<int32_t>(count64);
    Frame f(ctx, 0x20);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x10), s0[0]);
    g.st64(f.at(0x18), s0[1]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, count64);
    setReg(ctx, 2, n64 > -1 ? 1u : 0u);
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t alloc = g.ld32(reg(ctx, 2));
    setReg(ctx, 2, alloc);
    call(rdram, ctx, runtime, alloc, {static_cast<uint32_t>(count) * 0x50u + 0x80u, 0u});
    const uint64_t t64 = reg64(ctx, 2);
    const uint32_t t = static_cast<uint32_t>(t64);
    setReg64(ctx, 5, t64);
    if (t64 != 0)
    {
        for (const uint32_t off : {0u, 4u, 8u, 0x54u, 0x58u, 0x5Cu, 0x60u, 0x64u, 0x68u})
            g.st32(t + off, 0);
        g.st32(t + 0x6Cu, static_cast<uint32_t>(count));
        g.st32(t + 0x50u, 0);
        if (count > 0)
        {
            g.st32(t + 0x70u, t + 0x80u);
            setReg(ctx, 2, t + 0x80u);
            uint32_t at = 0;
            for (int32_t left = count; left != 0; --left, at += 0x50u)
            {
                g.st32(at + g.ld32(t + 0x70u) + 4u, 0);
                g.st32(at + g.ld32(t + 0x70u), 0);
                g.st32(at + g.ld32(t + 0x70u) + 0xCu, 0);
                const uint32_t e = at + g.ld32(t + 0x70u);
                g.st32(e + 8u, 0);
                setReg(ctx, 2, e);
                setReg(ctx, 3, at + g.ld32(t + 0x70u));
            }
            setReg(ctx, 4, 0);
            setReg(ctx, 6, at);
        }
        else
            g.st32(t + 0x70u, 0);
    }
    std::memcpy(&ctx->r[16], s0, 16);
    setReg64(ctx, 2, t64);
    retVoid(ctx);
}
} // namespace fn_001e9f70

// ===== 0x1EA058 VcallOf24CB50Slot4 (was 001ea058_VcallOf24CB50Slot4.cpp) =====
// 0x1EA058 VcallOf24CB50Slot4(obj, ...): for a non-null obj (whole register): t = 0x24CB50(obj, ...), then the
// function at t+4 is called with obj. Else returns at once (v0 untouched).
#include "ps2x_decomp.h"
namespace fn_001ea058 {
PS2X_DECOMP(0x1EA058, VcallOf24CB50Slot4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    if (obj == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t t = call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(t + 4u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001ea058

// ===== 0x1EA090 BuildNodeTree (was 001ea090_BuildNodeTree.cpp) =====
// 0x1EA090 BuildNodeTree(model, index, link): builds the runtime tree for node `index` of the model's node table
// (+8; each node: type +0, child list key +8). link = {index, parent link} on the caller's stack (this frame's own is
// at sp+0 / +4), so the chain of indices up to the root can be searched.
// A type-5 node under a parent gets a 0x20-byte record from the allocator (0x24CB50()'s first function):
// {model, parent's index, index, first child +0xC, next +0x10, parent +0x14, count +0x18, table +0x1C} (zeroed).
// For each child index (count 0x1E3B20(key, 1), list 0x1E3B50(key, 1), kept at sp+0x10) the child is built
// recursively; under such a record each built child chain is hooked under it (each one's parent = record, the last
// one's next = the record's first child, first child = chain) and each child that built nothing is counted (s7).
// Otherwise the built children are chained together (+0x10, the newest first), except that a type-4 node whose index
// is already on the link chain is not hooked. Returns the record or the chain head.
// A record with uncounted children gets a table of count*8 bytes (allocated, zeroed by 0x3124F4) of {position,
// child node} for each child of its own node of type 6 or more (up to count entries).
// 0xC0-byte frame: link at +0, the child list at +0x10, ra at +0x20, fp at +0x30, s7..s0 at +0x40..+0xB0.

// The body; the recursion calls it directly, as the game's jal does, with the return address 0x1EA1A8 (saved in the
// child's frame like the original's).
#include "ps2x_decomp.h"
namespace fn_001ea090 {
static void buildNodeTree(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t model64 = reg64(ctx, 4), index64 = reg64(ctx, 5), link64 = reg64(ctx, 6);
    const uint32_t model = static_cast<uint32_t>(model64), index = static_cast<uint32_t>(index64);
    const uint32_t link = static_cast<uint32_t>(link64);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t s[18]; // s0-s7, then fp
    std::memcpy(s, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(s + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xB0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xB8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x30u), s[16]);
    g.st64(f.at(0x38u), s[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x20u), ra);
    const auto finish = [&](uint64_t v0) {
        std::memcpy(&ctx->r[16], s, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], s + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    // the s registers the original keeps its state in (a callee sees them; set as it sets them)
    setReg64(ctx, 17, link64);
    setReg(ctx, 18, 0);
    setReg64(ctx, 19, model64);
    setReg64(ctx, 20, index64);
    g.st32(sp, index);
    g.st32(sp + 4u, link);
    setReg(ctx, 4, 5);
    const uint32_t slot = index << 2;
    const uint32_t type = g.ld32(g.ld32(g.ld32(model + 8u) + slot));
    setReg(ctx, 30, type);
    setReg(ctx, 23, 0);
    uint64_t rec64 = 0; // s2: the whole register (a callee's v0)
    uint32_t rec = 0, missing = 0;
    const bool underParent = type == 5u && link64 != 0;
    if (underParent)
    {
        const uint32_t parentIndex = g.ld32(link);
        setReg(ctx, 16, parentIndex);
        call(rdram, ctx, runtime, 0x24CB50u);
        const uint32_t alloc = g.ld32(reg(ctx, 2));
        call(rdram, ctx, runtime, alloc, {0x20u, 0u});
        rec64 = reg64(ctx, 2);
        rec = static_cast<uint32_t>(rec64);
        setReg64(ctx, 18, rec64);
        if (rec64 != 0)
        {
            g.st32(rec + 4u, parentIndex);
            g.st32(rec, model);
            g.st32(rec + 8u, index);
            for (const uint32_t off : {0x14u, 0x10u, 0xCu, 0x1Cu, 0x18u})
                g.st32(rec + off, 0);
        }
    }
    setReg(ctx, 22, slot);
    {
        const uint32_t node = g.ld32(g.ld32(model + 8u) + slot);
        setReg(ctx, 6, node);
        call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(node + 8u), 1u});
    }
    const int64_t count = static_cast<int64_t>(reg64(ctx, 2));
    setReg64(ctx, 21, static_cast<uint64_t>(count));
    setReg(ctx, 5, 1);
    if (count > 0)
    {
        setReg(ctx, 16, 0);
        call(rdram, ctx, runtime, 0x1E3B50u, {g.ld32(g.ld32(g.ld32(model + 8u) + slot) + 8u), 1u});
        g.st32(sp + 0x10u, reg(ctx, 2));
        int64_t i = 0;
        do
        {
            const uint32_t kids = g.ld32(sp + 0x10u);
            setReg(ctx, 3, kids);
            setReg64(ctx, 4, model64);
            setReg(ctx, 6, sp);
            setReg(ctx, 5, g.ld32(kids + static_cast<uint32_t>(i) * 4u));
            setReg(ctx, 31, 0x1EA1A8u);
            buildNodeTree(rdram, ctx, runtime);
            const uint64_t built64 = reg64(ctx, 2);
            const uint32_t built = static_cast<uint32_t>(built64);
            setReg64(ctx, 5, built64);
            setReg(ctx, 2, 5);
            const int64_t next = static_cast<int32_t>(static_cast<uint32_t>(i) + 1u);
            setReg(ctx, 4, static_cast<uint32_t>(next));
            if (underParent)
            {
                if (built64 == 0)
                    setReg(ctx, 23, ++missing);
                else
                {
                    // hook the built chain under the record
                    uint32_t last = built;
                    setReg(ctx, 3, last);
                    if (g.ld32(built + 0x10u) != 0)
                    {
                        g.st32(built + 0x14u, rec);
                        last = g.ld32(built + 0x10u);
                        while (g.ld32(last + 0x10u) != 0)
                        {
                            g.st32(last + 0x14u, rec);
                            last = g.ld32(last + 0x10u);
                        }
                        setReg(ctx, 3, last);
                    }
                    g.st32(last + 0x14u, rec);
                    const uint32_t first = g.ld32(rec + 0xCu);
                    setReg(ctx, 2, first);
                    g.st32(last + 0x10u, first);
                    g.st32(rec + 0xCu, built);
                }
            }
            else
            {
                const uint32_t node = g.ld32(g.ld32(model + 8u) + slot);
                setReg(ctx, 2, g.ld32(model + 8u) + slot);
                bool hook = true;
                if (g.ld32(node) != 4u)
                    setReg(ctx, 3, 4);
                else if (link64 == 0)
                    setReg(ctx, 3, 0);
                else
                {
                    // a type-4 node whose index is already on the link chain is not hooked
                    uint32_t l = link;
                    for (;;)
                    {
                        if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(l)))) == index64)
                        {
                            hook = false;
                            break;
                        }
                        l = g.ld32(l + 4u);
                        if (l == 0)
                            break;
                    }
                    setReg(ctx, 3, l);
                }
                if (hook && built64 != 0)
                {
                    g.st32(built + 0x10u, rec);
                    rec64 = built64;
                    rec = built;
                    setReg64(ctx, 18, rec64);
                }
            }
            i = next;
            setReg(ctx, 16, static_cast<uint32_t>(i));
            setReg(ctx, 2, 0);
        } while (i < count);
    }
    if (!underParent || missing == 0)
    {
        if (underParent)
            g.st32(rec + 0x18u, 0);
        finish(rec64);
        return;
    }
    g.st32(rec + 0x18u, missing);
    const uint32_t bytes = missing << 3;
    setReg(ctx, 16, bytes);
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t alloc = g.ld32(reg(ctx, 2));
    setReg(ctx, 19, 0);
    call(rdram, ctx, runtime, alloc, {bytes, 0u});
    const uint64_t table = reg64(ctx, 2);
    setReg(ctx, 17, 0);
    g.st32(rec + 0x1Cu, static_cast<uint32_t>(table));
    setReg64(ctx, 4, table);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, bytes);
    call(rdram, ctx, runtime, 0x3124F4u);
    const uint32_t recModel = g.ld32(rec);
    const uint32_t key = g.ld32(g.ld32(g.ld32(recModel + 8u) + (g.ld32(rec + 8u) << 2)) + 8u);
    setReg(ctx, 20, key);
    call(rdram, ctx, runtime, 0x1E3B20u, {key, 1u});
    const int64_t n = static_cast<int64_t>(reg64(ctx, 2));
    setReg64(ctx, 16, static_cast<uint64_t>(n));
    if (n > 0)
    {
        uint32_t k = 0, used = 0;
        do
        {
            call(rdram, ctx, runtime, 0x1E3B50u, {key, 1u});
            const uint32_t at = (k << 2) + reg(ctx, 2);
            const uint32_t m = g.ld32(rec);
            const uint32_t child = g.ld32(g.ld32(m + 8u) + (g.ld32(at) << 2));
            setReg(ctx, 5, child);
            setReg(ctx, 4, at);
            setReg(ctx, 3, g.ld32(m + 8u) + (g.ld32(at) << 2));
            if (static_cast<int32_t>(g.ld32(child)) >= 6)
            {
                const uint32_t off = used << 3;
                ++used;
                g.st32(off + g.ld32(rec + 0x1Cu), k);
                setReg(ctx, 3, g.ld32(rec + 0x1Cu));
                g.st32(off + g.ld32(rec + 0x1Cu) + 4u, child);
                setReg(ctx, 4, off + g.ld32(rec + 0x1Cu));
                setReg(ctx, 17, used);
            }
            ++k;
            setReg(ctx, 19, k);
            if (!(static_cast<int64_t>(static_cast<int32_t>(k)) < n))
                break;
            setReg(ctx, 4, key);
        } while (static_cast<int32_t>(used) < static_cast<int32_t>(missing));
    }
    finish(rec64);
}

PS2X_DECOMP(0x1EA090, BuildNodeTree, ps2x_decomp::Calls)
{
    buildNodeTree(rdram, ctx, runtime);
}
} // namespace fn_001ea090

// ===== 0x1EA3B0 BakeColourFrames (was 001ea3b0_BakeColourFrames.cpp) =====
// 0x1EA3B0 BakeColourFrames(obj): samples an effect track's colour / size channels into 0x20-byte records and
// merges repeats. obj+0x14 = (0x1E3B80(track, 4) != 0), +0x10 / +0x18 / +0x1C = 0x1E3B80 of channels 7, 0x14,
// 0x13 (the last two at least 1), +0x28 = +0x18 * +0x1C, +0x24 = 1 / +0x1C, +0x20 = 1 / +0x18. obj+0x2C grows to
// the largest key count (0x1E3B20) of channels 0x19, 0x1A, 0x1B, 0x17, 0xF, 0x1C, 0x1D, 0x18, 0x12, 0x16, 0x11,
// 0x10; the allocator [0x24CB50()]+0 gives obj+0x34 (count * 4: one record pointer per frame) and obj+0x30
// (count * 0x20, cleared). Record r: rgb bytes = channels 0x19..0x1B * 255, alpha byte = (1 - 0x17) * 255, +4 =
// 0x18, +8 / +0xC = 0xF / 2 * 0x1C / 0x1D, +0x10..+0x1C = 0x12, 0x16, 0x11, 0x10 (each channel's value r, or its
// last). Then records equal (0x312364, 32 bytes) to the last kept one are dropped: obj+0x34[r] points at the kept
// copy; when fewer remain, they move to a new block (0x1D7F70 copy, pointers rebased) and the old one is freed
// through allocator+4. 0x120-byte frame: ra at +0xC0, s3..s0 at +0xD0..+0x100, f20 at +0x110, pairs at +0..+0xBF.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001ea3b0 {
PS2X_DECOMP(0x1EA3B0, BakeColourFrames, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x120);
    const uint32_t sp = f.at(0);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 4; ++i)
    {
        g.st64(f.at(0x100u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x108u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0xC0u), reg64(ctx, 31));
    g.stf(f.at(0x110u), ctx->f[20]);
    const auto track = [&]() { return g.ld32(obj + 4u); };
    const auto result = [&]() { return static_cast<uint32_t>(reg64(ctx, 2)); };

    call(rdram, ctx, runtime, 0x1E3B80u, {track(), 4u});
    const uint32_t has4 = result() != 0 ? 1u : 0u;
    call(rdram, ctx, runtime, 0x1E3B80u, {track(), 7u});
    g.st32(obj + 0x14u, has4);
    const uint32_t c7 = result();
    call(rdram, ctx, runtime, 0x1E3B80u, {track(), 0x14u});
    g.st32(obj + 0x10u, c7);
    const uint32_t c14 = result();
    call(rdram, ctx, runtime, 0x1E3B80u, {track(), 0x13u});
    g.st32(obj + 0x18u, c14);
    g.st32(obj + 0x1Cu, result());
    if (!(static_cast<int32_t>(g.ld32(obj + 0x18u)) > 0))
        g.st32(obj + 0x18u, 1u);
    if (!(static_cast<int32_t>(g.ld32(obj + 0x1Cu)) > 0))
        g.st32(obj + 0x1Cu, 1u);
    const int32_t cols = static_cast<int32_t>(g.ld32(obj + 0x1Cu)), rows = static_cast<int32_t>(g.ld32(obj + 0x18u));
    const float one = fbits(0x3F800000u);
    g.st32(obj + 0x28u, static_cast<uint32_t>(rows) * static_cast<uint32_t>(cols));
    g.stf(obj + 0x24u, div_s(one, cvtsw(cols)));
    g.stf(obj + 0x20u, div_s(one, cvtsw(rows)));

    static constexpr uint32_t kChannels[12] = {0x19u, 0x1Au, 0x1Bu, 0x17u, 0xFu, 0x1Cu, 0x1Du, 0x18u, 0x12u, 0x16u, 0x11u, 0x10u};
    call(rdram, ctx, runtime, 0x1E3B20u, {track(), kChannels[0]});
    for (int k = 1; k < 12; ++k)
    {
        int32_t most = static_cast<int32_t>(g.ld32(obj + 0x2Cu));
        const int32_t n = static_cast<int32_t>(result());
        if (!(n < most))
            most = n;
        g.st32(obj + 0x2Cu, static_cast<uint32_t>(most));
        setReg(ctx, 6, static_cast<uint32_t>(most));
        call(rdram, ctx, runtime, 0x1E3B20u, {track(), kChannels[k]});
    }
    const uint32_t before = g.ld32(obj + 0x2Cu);
    int32_t count = static_cast<int32_t>(result());
    if (count < static_cast<int32_t>(before))
        count = static_cast<int32_t>(before);
    const uint32_t bytes = static_cast<uint32_t>(count) << 5;
    g.st32(obj + 0x2Cu, static_cast<uint32_t>(count));
    const auto allocator = [&](uint32_t slot) {
        const uint32_t fn = g.ld32(result() + slot);
        setReg(ctx, 2, fn);
        return fn;
    };
    call(rdram, ctx, runtime, 0x24CB50u, {before});
    uint32_t fn = allocator(0);
    call(rdram, ctx, runtime, fn, {g.ld32(obj + 0x2Cu) << 2, 0u});
    g.st32(obj + 0x34u, result());
    call(rdram, ctx, runtime, 0x24CB50u, {});
    fn = allocator(0);
    call(rdram, ctx, runtime, fn, {bytes, 0u});
    const uint32_t block = result();
    g.st32(obj + 0x30u, block);
    call(rdram, ctx, runtime, 0x3124F4u, {block, 0u, bytes});
    for (uint32_t k = 0; k < 12u; ++k)
        call(rdram, ctx, runtime, 0x1E3B98u, {track(), kChannels[k], sp + 0x10u * k});

    const float k255 = fbits(0x437F0000u), half = fbits(0x3F000000u);
    const auto value = [&](uint32_t k, int32_t r) {
        const uint32_t pair = sp + 0x10u * k;
        const int32_t n = static_cast<int32_t>(g.ld32(pair + 4u));
        const uint32_t data = g.ld32(pair);
        return (r >= 0 && r < n) ? g.ldf((static_cast<uint32_t>(r) << 2) + data) : g.ldf((static_cast<uint32_t>(n) << 2) + data - 4u);
    };
    if (static_cast<int32_t>(g.ld32(obj + 0x2Cu)) > 0)
    {
        int32_t r = 0;
        uint32_t rec = 0;
        do
        {
            const uint32_t off = static_cast<uint32_t>(r) << 5;
            const auto R = [&]() { return off + g.ld32(obj + 0x30u); };
            rec = R();
            g.st8(rec, static_cast<uint8_t>(cvtws(mul_s(value(0, r), k255))));
            rec = R();
            g.st8(rec + 1u, static_cast<uint8_t>(cvtws(mul_s(value(1, r), k255))));
            rec = R();
            g.st8(rec + 2u, static_cast<uint8_t>(cvtws(mul_s(value(2, r), k255))));
            rec = R();
            g.st8(rec + 3u, static_cast<uint8_t>(cvtws(mul_s(sub_s(one, value(3, r)), k255))));
            rec = R();
            g.stf(rec + 4u, value(7, r));
            rec = R();
            g.stf(rec + 8u, mul_s(mul_s(value(4, r), half), value(5, r)));
            rec = R();
            g.stf(rec + 0xCu, mul_s(mul_s(value(4, r), half), value(6, r)));
            rec = R();
            g.stf(rec + 0x10u, value(8, r));
            rec = R();
            g.stf(rec + 0x14u, value(9, r));
            rec = R();
            g.stf(rec + 0x18u, value(10, r));
            rec = R();
            g.stf(rec + 0x1Cu, value(11, r));
            ++r;
        } while (r < static_cast<int32_t>(g.ld32(obj + 0x2Cu)));
        setReg(ctx, 5, rec);
        setReg(ctx, 6, static_cast<uint32_t>(r) << 5);
    }

    // merge runs of equal records
    int32_t kept = 0, r = 1;
    g.st32(g.ld32(obj + 0x34u), g.ld32(obj + 0x30u));
    setReg(ctx, 4, g.ld32(obj + 0x34u));
    while (r < static_cast<int32_t>(g.ld32(obj + 0x2Cu)))
    {
        const uint32_t base = g.ld32(obj + 0x30u);
        call(rdram, ctx, runtime, 0x312364u, {base + (static_cast<uint32_t>(r) << 5), base + (static_cast<uint32_t>(kept) << 5), 0x20u});
        if (reg64(ctx, 2) != 0)
        {
            ++kept;
            const uint32_t from = (static_cast<uint32_t>(r) << 5) + g.ld32(obj + 0x30u);
            const uint32_t to = (static_cast<uint32_t>(kept) << 5) + g.ld32(obj + 0x30u);
            uint64_t w[4];
            for (uint32_t k = 0; k < 4u; ++k)
                w[k] = g.ldu64(from + 8u * k);
            for (uint32_t k = 0; k < 4u; ++k)
                g.st64(to + 8u * k, w[k]);
            setReg64(ctx, 6, w[2]);
            setReg64(ctx, 7, w[3]);
        }
        const uint32_t index = g.ld32(obj + 0x34u);
        setReg(ctx, 5, index);
        setReg(ctx, 4, (static_cast<uint32_t>(r) << 2) + index);
        g.st32((static_cast<uint32_t>(r) << 2) + index, g.ld32(obj + 0x30u) + (static_cast<uint32_t>(kept) << 5));
        ++r;
    }
    const int32_t total = static_cast<int32_t>(g.ld32(obj + 0x2Cu));
    if (total == kept + 1)
    {
        setReg(ctx, 2, static_cast<uint32_t>(total));
    }
    else
    {
        const uint32_t size = static_cast<uint32_t>(kept + 1) << 5;
        const uint32_t old = g.ld32(obj + 0x30u);
        call(rdram, ctx, runtime, 0x24CB50u, {});
        fn = allocator(0);
        call(rdram, ctx, runtime, fn, {size, 0u});
        const uint32_t fresh = result();
        g.st32(obj + 0x30u, fresh);
        call(rdram, ctx, runtime, 0x1D7F70u, {fresh, old, size});
        if (static_cast<int32_t>(g.ld32(obj + 0x2Cu)) > 0)
        {
            int32_t i = 0;
            do
            {
                const uint32_t slot = (static_cast<uint32_t>(i) << 2) + g.ld32(obj + 0x34u);
                const uint32_t moved = g.ld32(obj + 0x30u) + (g.ld32(slot) - old);
                g.st32(slot, moved);
                setReg(ctx, 4, moved);
                setReg(ctx, 5, g.ld32(obj + 0x34u));
                ++i;
            } while (i < static_cast<int32_t>(g.ld32(obj + 0x2Cu)));
        }
        call(rdram, ctx, runtime, 0x24CB50u, {});
        fn = allocator(4);
        call(rdram, ctx, runtime, fn, {old});
    }
    for (int i = 0; i < 4; ++i) // s0..s3 come back from their frame slots, as lq reloads them
    {
        s[2 * i] = g.ldu64(f.at(0x100u - 0x10u * i));
        s[2 * i + 1] = g.ldu64(f.at(0x108u - 0x10u * i));
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0xC0u)));
    ctx->f[20] = g.ldf(f.at(0x110u));
    retVoid(ctx);
}
} // namespace fn_001ea3b0

// ===== 0x1EAC28 MergeDuplicates_1EAC28 (was 001eac28_MergeDuplicates_1EAC28.cpp) =====
// 0x1EAC28 MergeDuplicates_1EAC28(set): packs the 0x44-byte items at *(+0x14) (count +0x10) so that an item equal
// (0x312364 = memcmp) to the one before it is dropped, and points each entry of the table *(+0x18) at its item's
// packed copy. When items were dropped the packed ones move to a fresh block from the allocator 0x24CB50() (its
// +0 = alloc(size, 0), +4 = free(block)): copied with 0x1D7F70, the table entries rebased and the old block freed.
// Returns the free's result, or the count when nothing was dropped.
#include "ps2x_decomp.h"
namespace fn_001eac28 {
PS2X_DECOMP(0x1EAC28, MergeDuplicates_1EAC28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0);
    Frame f(ctx, 0x90);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        const uint32_t offs[8] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u, 0x10u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    g.st32(g.ld32(set + 0x18u), g.ld32(set + 0x14u));
    setReg(ctx, 4, g.ld32(set + 0x18u));
    uint32_t kept = 0, last = 0;
    for (uint32_t i = 1; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(set + 0x10u)); ++i)
    {
        const uint32_t items = g.ld32(set + 0x14u), at = i * 0x44u;
        if (call(rdram, ctx, runtime, 0x312364u, {items + at, items + last, 0x44u}) != 0)
        {
            last += 0x44u;
            ++kept;
            const uint32_t base = g.ld32(set + 0x14u);
            uint32_t src = at + base, dst = last + base;
            uint64_t r[4] = {};
            for (uint32_t half = 0; half < 2; ++half, src += 0x20u, dst += 0x20u)
            {
                for (uint32_t k = 0; k < 4; ++k)
                    r[k] = g.ld64(src + k * 8u);
                for (uint32_t k = 0; k < 4; ++k)
                    g.st64(dst + k * 8u, r[k]);
            }
            g.st32(dst, g.ld32(src));
            for (uint32_t k = 0; k < 4; ++k)
                setReg64(ctx, 7 + static_cast<int>(k), r[k]); // a3, t0-t2 as the copy leaves them
        }
        const uint32_t entry = (i << 2) + g.ld32(set + 0x18u);
        g.st32(entry, g.ld32(set + 0x14u) + last);
        setReg(ctx, 4, entry);
        setReg(ctx, 5, i + 1u);
        setReg(ctx, 6, i << 2);
    }
    const uint32_t count = g.ld32(set + 0x10u);
    if (count == kept + 1u)
    {
        ret(ctx, count);
        return;
    }
    const uint32_t old = g.ld32(set + 0x14u), size = (kept + 1u) * 0x44u;
    const uint32_t heap = call(rdram, ctx, runtime, 0x24CB50u, {});
    const uint32_t fresh = call(rdram, ctx, runtime, g.ld32(heap), {size, 0});
    g.st32(set + 0x14u, fresh);
    call(rdram, ctx, runtime, 0x1D7F70u, {fresh, old, size});
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(set + 0x10u)); ++i)
    {
        const uint32_t table = g.ld32(set + 0x18u);
        const uint32_t entry = (i << 2) + table;
        const uint32_t moved = g.ld32(set + 0x14u) + (g.ld32(entry) - old);
        g.st32(entry, moved);
        setReg(ctx, 4, moved);
        setReg(ctx, 5, table);
    }
    const uint32_t heap2 = call(rdram, ctx, runtime, 0x24CB50u, {});
    call(rdram, ctx, runtime, g.ld32(heap2 + 4u), {old});
    retVoid(ctx);
}
} // namespace fn_001eac28

// ===== 0x1EAE50 BakeTrackFrames (was 001eae50_BakeTrackFrames.cpp) =====
// 0x1EAE50 BakeTrackFrames(obj): samples an effect track (obj+4) into per-frame 0x44-byte records.
// obj+0x1C = 0x1E3B20(track, 6) (channel 6's key count); obj+0x20 = the first key of channel 6 (the curve at
// track + track+0x20: +0 count, +8 floats, index clamped to the last) whose value is above 0.001. obj+0x10 grows to
// the largest key count of channels 5, 0xC, 0xD, 3, 4, 0xA, 0xB, 0xE, 0xF, 8, 9, 6, 7. Through the allocator
// [0x24CB50()]+0: obj+0x18 = alloc(count * 4, 0), obj+0x14 = alloc(count * 0x44, 0), cleared (0x3124F4). The 13
// channels' (data, count) pairs come from 0x1E3B98(track, channel, sp + 0x10 * k); record r gets each channel's
// value r (or its last) at +0, 4, 8, 0xC (channel 3, after a first write of 0xD), 0x14, 0x18, 0x1C, 0x20, 0x2C,
// 0x30, 0x24, 0x28 (channel 4 is read but unused). Type 3 with obj+0x2C set scales +0x24 / +0x28 by obj+0x30.
// +0x34 = the first channel-6 key from r on above 0.001, or -1 when there is none. obj+0x24 = count / 24.
// 0x190-byte frame: ra at +0xF0, fp +0x100, s7..s0 at +0x110..+0x180, the pairs at +0..+0xCF, pointers +0xD0..+0xE0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001eae50 {
PS2X_DECOMP(0x1EAE50, BakeTrackFrames, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x190);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x180u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x188u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x100u), fpSave[0]);
    g.st64(f.at(0x108u), fpSave[1]);
    g.st64(f.at(0xF0u), reg64(ctx, 31));
    const float threshold = fbits(0x3A83126Fu);
    // value of channel 6's curve at key j (clamped to the last key); also leaves a2 / a1 as the loop does
    const auto curve6 = [&](uint32_t track, int32_t j, uint32_t &data) {
        const uint32_t c = track + g.ld32(track + 0x20u);
        data = c + 8u;
        const int32_t n = static_cast<int32_t>(g.ld32(c));
        if (j < 0 || !(j < n))
            j = n - 1;
        return g.ldf(data + (static_cast<uint32_t>(j) << 2));
    };

    call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(obj + 4u), 6u});
    const uint64_t keys6wide = reg64(ctx, 2);
    const uint32_t keys6 = static_cast<uint32_t>(keys6wide);
    for (uint32_t o = 0; o < 5u; ++o)
        g.st32(f.at(0xD0u + 4u * o), f.at(0x80u + 0x10u * o));
    g.st32(obj + 0x1Cu, keys6);
    g.st32(obj + 0x20u, 0);
    if (keys6 != 0)
    {
        uint32_t track, data;
        while (true)
        {
            track = g.ld32(obj + 4u);
            const int32_t i = static_cast<int32_t>(g.ld32(obj + 0x20u));
            if (lt_s(threshold, curve6(track, i, data)))
                break;
            g.st32(obj + 0x20u, static_cast<uint32_t>(i + 1));
            if (!(static_cast<uint32_t>(i + 1) < keys6))
                break;
        }
        setReg(ctx, 6, data);
        setReg(ctx, 7, track);
        setReg64(ctx, 8, keys6wide);
    }
    static constexpr uint32_t kChannels[13] = {5u, 0xCu, 0xDu, 3u, 4u, 0xAu, 0xBu, 0xEu, 0xFu, 8u, 9u, 6u, 7u};
    call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(obj + 4u), kChannels[0]});
    for (int k = 1; k < 13; ++k)
    {
        int32_t most = static_cast<int32_t>(g.ld32(obj + 0x10u));
        const int32_t n = static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2)));
        if (!(n < most))
            most = n;
        g.st32(obj + 0x10u, static_cast<uint32_t>(most));
        setReg(ctx, 6, static_cast<uint32_t>(most));
        call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(obj + 4u), kChannels[k]});
    }
    const uint32_t before = g.ld32(obj + 0x10u);
    int32_t count = static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2)));
    if (count < static_cast<int32_t>(before))
        count = static_cast<int32_t>(before);
    const uint32_t bytes = static_cast<uint32_t>(count) * 0x44u;
    g.st32(obj + 0x10u, static_cast<uint32_t>(count));
    call(rdram, ctx, runtime, 0x24CB50u, {before});
    uint32_t fn = g.ld32(static_cast<uint32_t>(reg64(ctx, 2)));
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(obj + 0x10u) << 2, 0u});
    g.st32(obj + 0x18u, static_cast<uint32_t>(reg64(ctx, 2)));
    call(rdram, ctx, runtime, 0x24CB50u, {});
    fn = g.ld32(static_cast<uint32_t>(reg64(ctx, 2)));
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {bytes, 0u});
    const uint32_t records = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(obj + 0x14u, records);
    call(rdram, ctx, runtime, 0x3124F4u, {records, 0u, bytes});
    for (uint32_t k = 0; k < 13u; ++k)
        call(rdram, ctx, runtime, 0x1E3B98u, {g.ld32(obj + 4u), kChannels[k], k < 8u ? sp + 0x10u * k : g.ld32(f.at(0xD0u + 4u * (k - 8u)))});

    // record field written from each stack pair, in order (pair 2 twice, pair 4 never)
    static constexpr uint32_t kPair[13] = {0u, 1u, 2u, 2u, 3u, 5u, 6u, 7u, 8u, 9u, 10u, 11u, 12u};
    static constexpr uint32_t kField[13] = {0u, 4u, 8u, 0xCu, 0xCu, 0x14u, 0x18u, 0x1Cu, 0x20u, 0x2Cu, 0x30u, 0x24u, 0x28u};
    int32_t r = 0;
    uint32_t rec = 0;
    if (static_cast<int32_t>(g.ld32(obj + 0x10u)) > 0)
    {
        do
        {
            rec = g.ld32(obj + 0x14u) + static_cast<uint32_t>(r) * 0x44u;
            for (uint32_t k = 0; k < 13u; ++k)
            {
                const uint32_t pair = sp + 0x10u * kPair[k];
                const int32_t n = static_cast<int32_t>(g.ld32(pair + 4u));
                const uint32_t data = g.ld32(pair);
                const float v = (r >= 0 && r < n) ? g.ldf((static_cast<uint32_t>(r) << 2) + data)
                                                  : g.ldf((static_cast<uint32_t>(n) << 2) + data - 4u);
                g.stf(rec + kField[k], v);
            }
            ++r;
        } while (r < static_cast<int32_t>(g.ld32(obj + 0x10u)));
        setReg(ctx, 6, rec);
    }

    int32_t frames = static_cast<int32_t>(g.ld32(obj + 0x10u));
    if (frames > 0)
    {
        bool first = true;
        for (int32_t i = 0; i < frames; frames = static_cast<int32_t>(g.ld32(obj + 0x10u)))
        {
            if (g.ld32(obj) == 3u && g.ld32(obj + 0x2Cu) != 0)
            {
                const uint32_t e = static_cast<uint32_t>(i) * 0x44u;
                g.stf(g.ld32(obj + 0x14u) + e + 0x24u,
                      mul_s(g.ldf(g.ld32(obj + 0x14u) + e + 0x24u), cvtsw(static_cast<int32_t>(g.ld32(obj + 0x30u)))));
                g.stf(g.ld32(obj + 0x14u) + e + 0x28u,
                      mul_s(g.ldf(g.ld32(obj + 0x14u) + e + 0x28u), cvtsw(static_cast<int32_t>(g.ld32(obj + 0x30u)))));
            }
            if (!first)
                setReg(ctx, 8, static_cast<uint32_t>(i));
            first = false;
            call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(obj + 4u), 6u});
            const int32_t keys = static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2)));
            const uint64_t keys64 = reg64(ctx, 2);
            const uint32_t e = static_cast<uint32_t>(i) * 0x44u;
            g.st32(g.ld32(obj + 0x14u) + e + 0x34u, static_cast<uint32_t>(i));
            if (static_cast<int32_t>(g.ld32(g.ld32(obj + 0x14u) + e + 0x34u)) < keys)
            {
                setReg(ctx, 6, e);
                while (true)
                {
                    const uint32_t track = g.ld32(obj + 4u);
                    const uint32_t at = e + g.ld32(obj + 0x14u);
                    uint32_t data;
                    if (lt_s(threshold, curve6(track, static_cast<int32_t>(g.ld32(at + 0x34u)), data)))
                        break;
                    g.st32(e + g.ld32(obj + 0x14u) + 0x34u, g.ld32(e + g.ld32(obj + 0x14u) + 0x34u) + 1u);
                    if (!(static_cast<int32_t>(g.ld32(e + g.ld32(obj + 0x14u) + 0x34u)) < keys))
                        break;
                }
            }
            const uint32_t at = g.ld32(obj + 0x14u) + e;
            if (static_cast<int32_t>(g.ld32(at + 0x34u)) == keys)
                g.st32(at + 0x34u, 0xFFFFFFFFu);
            setReg64(ctx, 7, keys64);
            ++i;
            if (!(i < static_cast<int32_t>(g.ld32(obj + 0x10u))))
                break;
        }
        frames = static_cast<int32_t>(g.ld32(obj + 0x10u));
        setReg(ctx, 2, 0);
    }
    else
        setReg(ctx, 2, static_cast<uint32_t>(frames));
    ctx->f[0] = mul_s(cvtsw(frames), fbits(0x3D2AAAABu));
    g.stf(obj + 0x24u, ctx->f[0]);
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, g.ldu64(f.at(0xF0u)));
    retVoid(ctx);
}
} // namespace fn_001eae50

// ===== 0x1EB6C0 LoadPathFloats_1EB6C0 (was 001eb6c0_LoadPathFloats_1EB6C0.cpp) =====
// 0x1EB6C0 LoadPathFloats_1EB6C0(path): +0x10 = the larger of 1 and the counts 0x1E3B20(+4, 0x10) and
// 0x1E3B20(+4, 0x11); 0x1EAE50(path); the float arrays {data, count} 0x1E3B98(+4, 0x10, &a) and (+4, 0x11, &b)
// fill +0x38 and +0x3C of each 0x44-byte point at +0x14 (the last value repeats past an array's end); then
// 0x1EAC28(path).
#include "ps2x_decomp.h"
namespace fn_001eb6c0 {
PS2X_DECOMP(0x1EB6C0, LoadPathFloats_1EB6C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t path = arg(ctx, 0);
    Frame f(ctx, 0x40);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x30u), q[0]); // the prologue's saves, which 0x1E3B98 sees next to the arrays
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    g.st32(path + 0x10u, 1);
    const int32_t n1 = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(path + 4u), 0x10u}));
    int32_t count = static_cast<int32_t>(g.ld32(path + 0x10u));
    if (!(n1 < count))
        count = n1;
    g.st32(path + 0x10u, static_cast<uint32_t>(count));
    setReg(ctx, 6, static_cast<uint32_t>(count));
    const int32_t n2 = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(path + 4u), 0x11u}));
    const int32_t before = static_cast<int32_t>(g.ld32(path + 0x10u));
    count = n2 < before ? before : n2;
    g.st32(path + 0x10u, static_cast<uint32_t>(count));
    setReg(ctx, 5, n2 < before ? 1u : 0u);
    call(rdram, ctx, runtime, 0x1EAE50u, {path});
    const uint32_t a = f.at(0), b = f.at(0x10u);
    call(rdram, ctx, runtime, 0x1E3B98u, {g.ld32(path + 4u), 0x10u, a});
    call(rdram, ctx, runtime, 0x1E3B98u, {g.ld32(path + 4u), 0x11u, b});
    int32_t i = 0;
    if (static_cast<int32_t>(g.ld32(path + 0x10u)) > 0)
    {
        uint32_t last = 0;
        do
        {
            const uint32_t off = static_cast<uint32_t>(i) * 0x44u;
            const uint32_t e1 = off + g.ld32(path + 0x14u);
            const int32_t c1 = static_cast<int32_t>(g.ld32(a + 4u));
            ctx->f[0] = g.ldf(g.ld32(a) + (static_cast<uint32_t>(i < c1 ? i : c1 - 1) << 2));
            g.stf(e1 + 0x38u, ctx->f[0]);
            const uint32_t e2 = off + g.ld32(path + 0x14u);
            const int32_t c2 = static_cast<int32_t>(g.ld32(b + 4u));
            ctx->f[0] = g.ldf(g.ld32(b) + (static_cast<uint32_t>(i < c2 ? i : c2 - 1) << 2));
            g.stf(e2 + 0x3Cu, ctx->f[0]);
            last = e2;
            setReg(ctx, 6, e1);
            ++i;
        } while (i < static_cast<int32_t>(g.ld32(path + 0x10u)));
        setReg(ctx, 5, last);
        setReg(ctx, 7, static_cast<uint32_t>(i) * 0x44u);
        setReg(ctx, 8, static_cast<uint32_t>(i) * 0x44u);
    }
    call(rdram, ctx, runtime, 0x1EAC28u, {path});
    retVoid(ctx);
}
} // namespace fn_001eb6c0

// ===== 0x1EB808 LoadTracks_1EB808 (was 001eb808_LoadTracks_1EB808.cpp) =====
// 0x1EB808 LoadTracks_1EB808(anim): sets the frame count +0x10 to the largest of 1 and the lengths of tracks
// 0x10, 0x11 and 0x12 of the table at +4 (0x1E3B20), sizes the frames (0x1EAE50), gets the three tracks
// ({values, count}, 0x1E3B98) and stores each frame's three values at +0x38/+0x3C/+0x40 of the 0x44-byte frames
// at +0x14; frames past a track's end repeat its last value (the one before the array when the track is empty,
// as the game does). Ends with 0x1EAC28(anim) and returns its result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_001eb808 {
PS2X_DECOMP(0x1EB808, LoadTracks_1EB808, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t anim = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x40u), q[0]);
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), reg64(ctx, 31));
    }
    g.st32(anim + 0x10u, 1);
    uint32_t longest = arg(ctx, 2);
    int32_t slower = 0;
    for (uint32_t track = 0x10u; track <= 0x12u; ++track)
    {
        if (track != 0x10u)
            setReg(ctx, 6, longest);
        const int32_t length = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(anim + 4u), track}));
        const int32_t frames = static_cast<int32_t>(g.ld32(anim + 0x10u));
        slower = length < frames;
        longest = static_cast<uint32_t>(slower ? frames : length);
        g.st32(anim + 0x10u, static_cast<uint32_t>(slower ? frames : length));
    }
    setReg(ctx, 5, static_cast<uint32_t>(slower));
    call(rdram, ctx, runtime, 0x1EAE50u, {anim});
    for (uint32_t k = 0; k < 3; ++k)
        call(rdram, ctx, runtime, 0x1E3B98u, {g.ld32(anim + 4u), 0x10u + k, f.at(k * 0x10u)});
    int32_t i = 0;
    uint32_t at = 0;
    for (; i < static_cast<int32_t>(g.ld32(anim + 0x10u)); ++i, at += 0x44u)
    {
        for (uint32_t k = 0; k < 3; ++k)
        {
            const uint32_t values = g.ld32(f.at(k * 0x10u));
            const int32_t count = static_cast<int32_t>(g.ld32(f.at(k * 0x10u + 4u)));
            const int32_t pick = i < count ? i : count - 1;
            const uint32_t frame = g.ld32(anim + 0x14u) + at;
            if (k == 0)
                setReg(ctx, 6, frame);
            g.st32(frame + 0x38u + k * 4u, g.ld32(values + static_cast<uint32_t>(pick) * 4u));
        }
    }
    setReg(ctx, 5, static_cast<uint32_t>(i));
    if (i > 0)
    {
        setReg(ctx, 7, at);
        setReg(ctx, 8, at);
        setReg(ctx, 9, at);
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x1EAC28u, {anim})), retVoid(ctx));
}
} // namespace fn_001eb808

// ===== 0x1EB9C8 LoadPath_1EB9C8 (was 001eb9c8_LoadPath_1EB9C8.cpp) =====
// 0x1EB9C8 LoadPath_1EB9C8(path): marks it loaded (+0x10 = 1, 0x1EAE50(path)), reads its two counts 0x1E3B80(+4,
// 0x10) and 0x1E3B80(+4, 0x11) into +0x2C and +0x30, allocates +0x30 0x18-byte points (the allocator from 0x24CB50)
// into +0x34 and fills each with a position from the array 0x1E3B68(+4, 0x12) and a direction from 0x1E3B68(+4,
// 0x13); then 0x1EAC28(path).
#include "ps2x_decomp.h"
namespace fn_001eb9c8 {
PS2X_DECOMP(0x1EB9C8, LoadPath_1EB9C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t path = arg(ctx, 0);
    g.st32(path + 0x10u, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x1EAE50u, {});
    g.st32(path + 0x2Cu, call(rdram, ctx, runtime, 0x1E3B80u, {g.ld32(path + 4u), 0x10u}));
    g.st32(path + 0x30u, call(rdram, ctx, runtime, 0x1E3B80u, {g.ld32(path + 4u), 0x11u}));
    const uint32_t fn = g.ld32(call(rdram, ctx, runtime, 0x24CB50u, {}));
    const uint32_t count = g.ld32(path + 0x30u);
    setReg(ctx, 3, count);
    g.st32(path + 0x34u, call(rdram, ctx, runtime, fn, {count * 0x18u, 0}));
    const uint32_t pos = call(rdram, ctx, runtime, 0x1E3B68u, {g.ld32(path + 4u), 0x12u});
    const uint32_t dir = call(rdram, ctx, runtime, 0x1E3B68u, {g.ld32(path + 4u), 0x13u});
    setReg(ctx, 3, dir);
    int32_t i = 0;
    if (static_cast<int32_t>(g.ld32(path + 0x30u)) > 0)
    {
        uint32_t a = pos, b = dir;
        do
        {
            const uint32_t off = static_cast<uint32_t>(i) * 0x18u;
            ++i;
            for (uint32_t k = 0; k < 3; ++k)
            {
                ctx->f[0] = g.ldf(a + k * 4u);
                g.stf(g.ld32(path + 0x34u) + off + k * 4u, ctx->f[0]);
            }
            a += 0xCu;
            for (uint32_t k = 0; k < 3; ++k)
            {
                ctx->f[0] = g.ldf(b + k * 4u);
                g.stf(g.ld32(path + 0x34u) + off + 0xCu + k * 4u, ctx->f[0]);
            }
            b += 0xCu;
        } while (i < static_cast<int32_t>(g.ld32(path + 0x30u)));
        setReg(ctx, 5, a);
        setReg(ctx, 6, b);
    }
    setReg(ctx, 7, static_cast<uint32_t>(i));
    call(rdram, ctx, runtime, 0x1EAC28u, {path});
    retVoid(ctx);
}
} // namespace fn_001eb9c8

// ===== 0x1EBB00 SampleKeys_1EBB00 (was 001ebb00_SampleKeys_1EBB00.cpp) =====
// 0x1EBB00 SampleKeys_1EBB00(track): +0x10 = the longest of the four key lists 4, 6, 5, 7 of the source *(+4) (at
// least 1; lengths from 0x1E3B20(src, list)), fetches them (0x1E3B98(src, list, &{values, count})) and makes a
// table of that many 16-byte rows (allocator 0x24CB50() +0 = alloc(size, 0), cleared with 0x3124F4) at +0x14: row
// i = the four lists' value i, or a list's last value past its end.
#include "ps2x_decomp.h"
namespace fn_001ebb00 {
PS2X_DECOMP(0x1EBB00, SampleKeys_1EBB00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t track = arg(ctx, 0);
    Frame f(ctx, 0x70);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x60u), q[0]);
        g.st64(f.at(0x68u), q[1]);
        g.st64(f.at(0x50u), q[2]);
        g.st64(f.at(0x58u), q[3]);
        g.st64(f.at(0x40u), reg64(ctx, 31));
    }
    const uint32_t lists[4] = {4u, 6u, 5u, 7u};
    g.st32(track + 0x10u, 1);
    for (uint32_t k = 0; k < 4; ++k)
    {
        if (k > 0)
            setReg(ctx, 6, g.ld32(track + 0x10u));
        const int32_t n = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(track + 4u), lists[k]}));
        const int32_t longest = static_cast<int32_t>(g.ld32(track + 0x10u));
        if (k == 3)
            setReg(ctx, 7, n < longest ? 1u : 0u);
        g.st32(track + 0x10u, static_cast<uint32_t>(n < longest ? longest : n));
    }
    for (uint32_t k = 0; k < 4; ++k)
        call(rdram, ctx, runtime, 0x1E3B98u, {g.ld32(track + 4u), lists[k], f.at(k * 0x10u)});
    const uint32_t size = g.ld32(track + 0x10u) << 4;
    const uint32_t heap = call(rdram, ctx, runtime, 0x24CB50u, {});
    const uint32_t rows = call(rdram, ctx, runtime, g.ld32(heap), {size, 0});
    g.st32(track + 0x14u, rows);
    call(rdram, ctx, runtime, 0x3124F4u, {rows, 0, size});
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(track + 0x10u)); ++i)
    {
        for (uint32_t k = 0; k < 4; ++k)
        {
            const uint32_t list = f.at(k * 0x10u);
            const uint32_t dst = static_cast<uint32_t>(i) * 16u + g.ld32(track + 0x14u) + k * 4u;
            const int32_t count = static_cast<int32_t>(g.ld32(list + 4u));
            const uint32_t from = i < count ? (static_cast<uint32_t>(i) << 2) + g.ld32(list)
                                            : (static_cast<uint32_t>(count) << 2) + g.ld32(list) - 4u;
            const uint32_t bits = g.ld32(from);
            std::memcpy(&ctx->f[0], &bits, 4);
            g.st32(dst, bits);
        }
    }
    if (static_cast<int32_t>(g.ld32(track + 0x10u)) > 0)
        ret(ctx, 0); // the loop's last compare
    else
        retVoid(ctx);
}
} // namespace fn_001ebb00

// ===== 0x1EBD48 DestroyByType_1EBD48 (was 001ebd48_DestroyByType_1EBD48.cpp) =====
// 0x1EBD48 DestroyByType_1EBD48(obj): releases obj+4 and obj+8 with 0x1E3A40 (and clears them), then by the type at
// obj+0 (a jump table at 0x6A1E00) frees its parts through the allocator from 0x24CB50() (its method +4):
// types 0-4: obj+0x14, obj+0x18 and the sub-object at obj+0x28 (its +0xC and +0x10 through 0x1EC538, its +0x1C, then
// itself), type 3 also obj+0x34; type 5: obj+0x30 and obj+0x34; types 6, 7: obj+0x14. Finally obj itself is freed.
// (Each pointer is read after the allocator call, as in the game.)
#include "ps2x_decomp.h"
namespace fn_001ebd48 {
PS2X_DECOMP(0x1EBD48, DestroyByType_1EBD48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTypeTable = 0x6A1E00u;
    const uint32_t obj = arg(ctx, 0);
    auto release = [&](uint32_t field) {
        const uint32_t p = g.ld32(obj + field);
        setReg(ctx, 4, p);
        if (p == 0)
            return;
        call(rdram, ctx, runtime, 0x1E3A40u);
        g.st32(obj + field, 0);
    };
    auto freeAt = [&](uint32_t at) { // frees the block whose address is at `at`
        call(rdram, ctx, runtime, 0x24CB50u);
        const uint32_t fn = g.ld32(reg(ctx, 2) + 4u);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, g.ld32(at));
        call(rdram, ctx, runtime, fn);
    };
    auto freeSub = [&]() {
        const uint32_t sub = g.ld32(obj + 0x28u);
        if (sub == 0)
            return;
        for (uint32_t field : {0xCu, 0x10u})
        {
            const uint32_t p = g.ld32(sub + field);
            setReg(ctx, 4, p);
            if (p != 0)
                call(rdram, ctx, runtime, 0x1EC538u);
        }
        const uint32_t extra = g.ld32(sub + 0x1Cu);
        setReg(ctx, 2, extra);
        if (extra != 0)
            freeAt(sub + 0x1Cu);
        call(rdram, ctx, runtime, 0x24CB50u);
        const uint32_t fn = g.ld32(reg(ctx, 2) + 4u);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, sub);
        call(rdram, ctx, runtime, fn);
    };
    release(4u);
    release(8u);
    const uint32_t type = g.ld32(obj);
    setReg(ctx, 2, 0x6A0000u);
    if (type < 8)
    {
        setReg(ctx, 4, g.ld32(kTypeTable + type * 4u));
        switch (type)
        {
        case 5:
            freeAt(obj + 0x30u);
            freeAt(obj + 0x34u);
            break;
        case 6:
        case 7:
            freeAt(obj + 0x14u);
            break;
        default: // 0-4
            freeAt(obj + 0x14u);
            freeAt(obj + 0x18u);
            freeSub();
            if (type == 3)
                freeAt(obj + 0x34u);
            break;
        }
    }
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(reg(ctx, 2) + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, obj);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001ebd48

// ===== 0x1EBF70 TreeMarkAll50 (was 001ebf70_TreeMarkAll50.cpp) =====
// 0x1EBF70 TreeMarkAll50(node): for the children at node+0x10 and node+0x14 (if set) the same, recursively; then
// (word at node)+0x50 = 1. Returns 1.
#include "ps2x_decomp.h"
namespace fn_001ebf70 {
PS2X_DECOMP(0x1EBF70, TreeMarkAll50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    uint32_t c = g.ld32(node + 0x10u);
    if (c != 0)
    {
        call(rdram, ctx, runtime, 0x1EBF70u, {c});
    }
    c = g.ld32(node + 0x14u);
    if (c != 0)
        call(rdram, ctx, runtime, 0x1EBF70u, {c});
    g.st32(g.ld32(node) + 0x50u, 1);
    ret(ctx, 1);
}
} // namespace fn_001ebf70

// ===== 0x1EBFC8 TreeClearAll50 (was 001ebfc8_TreeClearAll50.cpp) =====
// 0x1EBFC8 TreeClearAll50(node): as 0x1EBF70 but sets (word at node)+0x50 = 0; returns the word at node.
#include "ps2x_decomp.h"
namespace fn_001ebfc8 {
PS2X_DECOMP(0x1EBFC8, TreeClearAll50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    uint32_t c = g.ld32(node + 0x10u);
    if (c != 0)
        call(rdram, ctx, runtime, 0x1EBFC8u, {c});
    c = g.ld32(node + 0x14u);
    if (c != 0)
        call(rdram, ctx, runtime, 0x1EBFC8u, {c});
    const uint32_t o = g.ld32(node);
    g.st32(o + 0x50u, 0);
    ret(ctx, o);
}
} // namespace fn_001ebfc8

// ===== 0x1EC020 Call226528Of1C (was 001ec020_Call226528Of1C.cpp) =====
// 0x1EC020 Call226528Of1C(obj): p = word at obj+0x1C; 0 if p or the word at p+4 is 0, else 0x226528(word at p+4).
#include "ps2x_decomp.h"
namespace fn_001ec020 {
PS2X_DECOMP(0x1EC020, Call226528Of1C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x1Cu);
    uint32_t x = 0;
    if (p != 0)
        x = g.ld32(p + 4u);
    if (x == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x226528u, {x});
    retVoid(ctx);
}
} // namespace fn_001ec020

// ===== 0x1EC058 GetPart1CData (was 001ec058_GetPart1CData.cpp) =====
// 0x1EC058 GetPart1CData(obj): (obj->+0x1C->+4) + 0x10, or 0 when either is 0.
#include "ps2x_decomp.h"
namespace fn_001ec058 {
PS2X_DECOMP(0x1EC058, GetPart1CData, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x1C);
    if (p == 0)
        return ret(ctx, 0);
    const uint32_t q = g.ld32(p + 4);
    ret(ctx, q == 0 ? 0 : q + 0x10);
}
} // namespace fn_001ec058

// ===== 0x1EC080 Call226528Of20 (was 001ec080_Call226528Of20.cpp) =====
// 0x1EC080 Call226528Of20(obj): as 0x1EC020 with the pointer at obj+0x20.
#include "ps2x_decomp.h"
namespace fn_001ec080 {
PS2X_DECOMP(0x1EC080, Call226528Of20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x20u);
    uint32_t x = 0;
    if (p != 0)
        x = g.ld32(p + 4u);
    if (x == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x226528u, {x});
    retVoid(ctx);
}
} // namespace fn_001ec080

// ===== 0x1EC0B8 GetChildRoot (was 001ec0b8_GetChildRoot.cpp) =====
// 0x1EC0B8 GetChildRoot(obj): with p = obj->+0x20->+0x18: p->+0x20->+0, or 0 when p is 0.
#include "ps2x_decomp.h"
namespace fn_001ec0b8 {
PS2X_DECOMP(0x1EC0B8, GetChildRoot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(g.ld32(arg(ctx, 0) + 0x20) + 0x18);
    ret(ctx, p == 0 ? 0 : g.ld32(g.ld32(p + 0x20)));
}
} // namespace fn_001ec0b8

// ===== 0x1EC0D8 NewArrayHeader (was 001ec0d8_NewArrayHeader.cpp) =====
// 0x1EC0D8 NewArrayHeader(count): bytes = count*4 + 12; the allocator returned by 0x24CB50(count) is asked for them
// through its first function, fn(bytes, 0). If that gives memory m: 0x3124F4(m, 0, bytes) (clears it), m+4 = count,
// m+8 = m+12 (the data). Returns m (or 0).
#include "ps2x_decomp.h"
namespace fn_001ec0d8 {
PS2X_DECOMP(0x1EC0D8, NewArrayHeader, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = arg(ctx, 0);
    const uint32_t bytes = (count << 2) + 0xCu;
    setReg(ctx, 2, count << 2);
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(reg(ctx, 2));
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {bytes, 0u});
    const uint64_t m64 = reg64(ctx, 2);
    const uint32_t m = static_cast<uint32_t>(m64);
    setReg(ctx, 6, bytes);
    if (m64 != 0)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {m, 0u, bytes});
        g.st32(m + 4u, count);
        g.st32(m + 8u, m + 0xCu);
    }
    setReg64(ctx, 2, m64);
    retVoid(ctx);
}
} // namespace fn_001ec0d8

// ===== 0x1EC150 FreePtrArray (was 001ec150_FreePtrArray.cpp) =====
// 0x1EC150 FreePtrArray(arr): arr = {?, count +4, items +8}: every item that is set is freed with 0x1EBD48(item) and
// cleared (count read again each step); then the array itself goes back through the second function of the allocator
// returned by 0x24CB50(): fn(arr).
#include "ps2x_decomp.h"
namespace fn_001ec150 {
PS2X_DECOMP(0x1EC150, FreePtrArray, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t arr64 = reg64(ctx, 4);
    const uint32_t arr = static_cast<uint32_t>(arr64);
    int32_t count = static_cast<int32_t>(g.ld32(arr + 4u));
    setReg(ctx, 2, static_cast<uint32_t>(count));
    uint32_t item = g.ld32(arr + 8u);
    if (count > 0)
    {
        for (int32_t i = 0; i < count; ++i, item += 4u)
        {
            const uint32_t p = g.ld32(item);
            setReg(ctx, 4, p);
            if (p != 0)
            {
                call(rdram, ctx, runtime, 0x1EBD48u);
                g.st32(item, 0);
            }
            count = static_cast<int32_t>(g.ld32(arr + 4u));
        }
    }
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(reg(ctx, 2) + 4u);
    setReg(ctx, 3, fn);
    setReg64(ctx, 4, arr64);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001ec150

// ===== 0x1EC1D0 FreeTree1EC1D0 (was 001ec1d0_FreeTree1EC1D0.cpp) =====
// 0x1EC1D0 FreeTree1EC1D0(node): frees a binary tree: first the children at +0x10 and +0x14 (recursively), then the
// item at +0 (0x1ECD58(it), cleared) and the one at +0x24 (0x1EA058(it)); +0x24, +0x10 and +0x14 = 0; then the node
// goes back through the second function of the allocator returned by 0x24CB50(): fn(node).
#include "ps2x_decomp.h"
namespace fn_001ec1d0 {
PS2X_DECOMP(0x1EC1D0, FreeTree1EC1D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node64 = reg64(ctx, 4);
    const uint32_t node = static_cast<uint32_t>(node64);
    for (const uint32_t off : {0x10u, 0x14u})
    {
        const uint32_t child = g.ld32(node + off);
        setReg(ctx, 4, child);
        if (child != 0)
            call(rdram, ctx, runtime, 0x1EC1D0u);
    }
    const uint32_t item = g.ld32(node);
    setReg(ctx, 4, item);
    if (item != 0)
    {
        call(rdram, ctx, runtime, 0x1ECD58u);
        g.st32(node, 0);
    }
    const uint32_t extra = g.ld32(node + 0x24u);
    setReg(ctx, 4, extra);
    if (extra != 0)
        call(rdram, ctx, runtime, 0x1EA058u);
    g.st32(node + 0x24u, 0);
    g.st32(node + 0x10u, 0);
    g.st32(node + 0x14u, 0);
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(reg(ctx, 2) + 4u);
    setReg(ctx, 3, fn);
    setReg64(ctx, 4, node64);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001ec1d0

// ===== 0x1EC260 CloneNode_1EC260 (was 001ec260_CloneNode_1EC260.cpp) =====
// 0x1EC260 CloneNode_1EC260(src): allocates a 0x134-byte node with the allocator from 0x24CB50 (its first word is the
// alloc function, called with (0x134, 0)). The node gets src's words +0/+4/+8 at +4/+8/+0xC, +0 and +0x10..+0x28
// cleared, bytes +0x2C..+0x12B cleared and +0x130 = 1.0. Then the children src+0xC and src+0x10 are cloned, and both
// results go to +0x10 (the game's own quirk: the first clone is overwritten), and +0x24 = 0x1E9F70(src+0x18). When the
// allocation fails the stores still go to the null node at address 0x10 and 0x24.
#include "ps2x_decomp.h"
namespace fn_001ec260 {
PS2X_DECOMP(0x1EC260, CloneNode_1EC260, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0);
    const uint32_t w0 = g.ld32(src), w1 = g.ld32(src + 4u), w2 = g.ld32(src + 8u);
    const uint32_t heap = call(rdram, ctx, runtime, 0x24CB50u, {});
    const uint32_t node = call(rdram, ctx, runtime, g.ld32(heap), {0x134u, 0});
    if (node != 0)
    {
        g.st32(node + 4u, w0);
        g.st32(node + 8u, w1);
        g.st32(node + 0xCu, w2);
        g.st32(node, 0);
        g.st32(node + 0x18u, 0);
        g.st32(node + 0x14u, 0);
        g.st32(node + 0x10u, 0);
        g.st32(node + 0x12Cu, 0);
        g.st32(node + 0x24u, 0);
        g.st32(node + 0x1Cu, 0);
        g.st32(node + 0x20u, 0);
        g.st32(node + 0x28u, 0);
        for (uint32_t k = 0x12Bu; k >= 0x2Cu; --k)
            g.st8(node + k, 0);
        g.st32(node + 0x130u, 0x3F800000u);
    }
    const uint32_t left = g.ld32(src + 0xCu);
    if (left != 0)
        g.st32(node + 0x10u, call(rdram, ctx, runtime, 0x1EC260u, {left}));
    const uint32_t right = g.ld32(src + 0x10u);
    if (right != 0)
        g.st32(node + 0x10u, call(rdram, ctx, runtime, 0x1EC260u, {right}));
    g.st32(node + 0x24u, call(rdram, ctx, runtime, 0x1E9F70u, {g.ld32(src + 0x18u)}));
    ret(ctx, node);
}
} // namespace fn_001ec260

// ===== 0x1EC378 AddEffect_1EC378 (was 001ec378_AddEffect_1EC378.cpp) =====
// 0x1EC378 AddEffect_1EC378(idx, value, name, table): with all of value, name and table, finds the effect set
// 0x2EEB08(name, 0x6A1D50); table[idx] = value; when entry idx of the set (+8) has a kind below 4, allocates a
// 0x134-byte effect (the allocator of 0x24CB50) from its template (+0x28: three words to +4/+8/+0xC, the rest
// cleared, +0x130 = 1.0), gives it the shapes 0x1EC260(+0xC) / 0x1EC260(+0x10) at +0x10 and 0x1E9F70(+0x18) at
// +0x24, and returns it (the shapes are stored even when the allocation failed). Otherwise returns 0.
#include "ps2x_decomp.h"
namespace fn_001ec378 {
PS2X_DECOMP(0x1EC378, AddEffect_1EC378, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t idx = arg(ctx, 0), value = arg(ctx, 1), name = arg(ctx, 2), table = arg(ctx, 3);
    if (reg64(ctx, 6) == 0 || reg64(ctx, 5) == 0 || reg64(ctx, 7) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t set = call(rdram, ctx, runtime, 0x2EEB08u, {name, 0x6A1D50u});
    if (set == 0)
    {
        setReg(ctx, 3, idx << 2);
        ret(ctx, 0);
        return;
    }
    g.st32(table + (idx << 2), value);
    const uint32_t entries = g.ld32(set + 8u);
    const uint32_t entry = g.ld32(entries + (idx << 2));
    setReg(ctx, 3, entry);
    if (static_cast<int32_t>(g.ld32(entry)) >= 4)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t tmpl = g.ld32(entry + 0x28u);
    const uint32_t w0 = g.ld32(tmpl), w1 = g.ld32(tmpl + 4u), w2 = g.ld32(tmpl + 8u);
    const uint32_t alloc = call(rdram, ctx, runtime, 0x24CB50u, {entries});
    const uint32_t fx = call(rdram, ctx, runtime, g.ld32(alloc), {0x134u, 0});
    if (fx != 0)
    {
        g.st32(fx + 4u, w0);
        g.st32(fx + 8u, w1);
        g.st32(fx + 0xCu, w2);
        g.st32(fx, 0);
        g.st32(fx + 0x18u, 0);
        g.st32(fx + 0x14u, 0);
        g.st32(fx + 0x10u, 0);
        g.st32(fx + 0x12Cu, 0);
        g.st32(fx + 0x24u, 0);
        g.st32(fx + 0x1Cu, 0);
        g.st32(fx + 0x20u, 0);
        g.st32(fx + 0x28u, 0);
        for (uint32_t i = 0; i < 0x100u; ++i)
            g.st8(fx + 0x2Cu + i, 0);
        g.stf(fx + 0x130u, 1.0f);
        ctx->f[0] = 1.0f;
    }
    if (g.ld32(tmpl + 0xCu) != 0)
        g.st32(fx + 0x10u, call(rdram, ctx, runtime, 0x1EC260u, {g.ld32(tmpl + 0xCu)}));
    if (g.ld32(tmpl + 0x10u) != 0)
        g.st32(fx + 0x10u, call(rdram, ctx, runtime, 0x1EC260u, {g.ld32(tmpl + 0x10u)}));
    g.st32(fx + 0x24u, call(rdram, ctx, runtime, 0x1E9F70u, {g.ld32(tmpl + 0x18u)}));
    ret(ctx, fx);
}
} // namespace fn_001ec378

// ===== 0x1EC4E8 Run1EA090IfBelow4 (was 001ec4e8_Run1EA090IfBelow4.cpp) =====
// 0x1EC4E8 Run1EA090IfBelow4(i, obj): when the first word (int) of entry i (table at obj+8) is below 4, returns
// 0x1EA090(obj, i, 0); otherwise 0.
#include "ps2x_decomp.h"
namespace fn_001ec4e8 {
PS2X_DECOMP(0x1EC4E8, Run1EA090IfBelow4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t i64 = reg64(ctx, 4), obj64 = reg64(ctx, 5);
    const uint32_t i = static_cast<uint32_t>(i64), obj = static_cast<uint32_t>(obj64);
    const uint32_t entry = g.ld32((i << 2) + g.ld32(obj + 8u));
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, i64);
    setReg64(ctx, 6, obj64);
    if (static_cast<int32_t>(g.ld32(entry)) >= 4)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x1EA090u);
    retVoid(ctx);
}
} // namespace fn_001ec4e8

// ===== 0x1EC538 FreeNode_1EC538 (was 001ec538_FreeNode_1EC538.cpp) =====
// 0x1EC538 FreeNode_1EC538(node): frees the children +0xC and +0x10 first (recursively), then the node's data +0x1C
// (when set) and the node itself with the free function (+4) of the allocator from 0x24CB50.
#include "ps2x_decomp.h"
namespace fn_001ec538 {
PS2X_DECOMP(0x1EC538, FreeNode_1EC538, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    const uint32_t left = g.ld32(node + 0xCu);
    setReg(ctx, 4, left);
    if (left != 0)
        call(rdram, ctx, runtime, 0x1EC538u, {left});
    const uint32_t right = g.ld32(node + 0x10u);
    setReg(ctx, 4, right);
    if (right != 0)
        call(rdram, ctx, runtime, 0x1EC538u, {right});
    const uint32_t data = g.ld32(node + 0x1Cu);
    setReg(ctx, 2, data);
    if (data != 0)
    {
        const uint32_t fn = g.ld32(call(rdram, ctx, runtime, 0x24CB50u, {}) + 4u);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {g.ld32(node + 0x1Cu)});
    }
    const uint32_t fn = g.ld32(call(rdram, ctx, runtime, 0x24CB50u, {}) + 4u);
    setReg(ctx, 3, fn);
    call(rdram, ctx, runtime, fn, {node});
    retVoid(ctx);
}
} // namespace fn_001ec538

// ===== 0x1EC5C0 KindRecord_1EC5C0 (was 001ec5c0_KindRecord_1EC5C0.cpp) =====
// 0x1EC5C0 KindRecord_1EC5C0(obj): the static record for the kind word at obj+0: kinds 0-7 give 0x6A1D70,
// 0x6A1D80, 0x6A1D90, 0x6A1DA0, 0x6A1DB0, 0x6A1DC8, 0x6A1DD8 and 0x6A1DE8 (the game goes through the jump table at
// 0x6A1E20), anything else gives 0x6A1D60. Starts past two dead instructions of the 0x1EC5B8 entry.
#include "ps2x_decomp.h"
namespace fn_001ec5c0 {
PS2X_DECOMP(0x1EC5C0, KindRecord_1EC5C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    static constexpr uint32_t kRecords[8] = {0x6A1D70u, 0x6A1D80u, 0x6A1D90u, 0x6A1DA0u,
                                             0x6A1DB0u, 0x6A1DC8u, 0x6A1DD8u, 0x6A1DE8u};
    const uint32_t kind = g.ld32(arg(ctx, 0));
    setReg(ctx, 4, kind);
    if (kind >= 8u)
    {
        setReg(ctx, 3, 0u);
        return ret(ctx, 0x6A1D60u);
    }
    const uint32_t slot = 0x6A1E20u + kind * 4u;
    setReg(ctx, 3, slot);
    setReg(ctx, 4, g.ld32(slot)); // the case's address
    ret(ctx, kRecords[kind]);
}
} // namespace fn_001ec5c0

// ===== 0x1EC668 SetFlag10AndRestart (was 001ec668_SetFlag10AndRestart.cpp) =====
// 0x1EC668 SetFlag10AndRestart(obj, ...): obj+0x10 = 1, then 0x1EAE50(obj, ...) and 0x1EAC28(obj).
#include "ps2x_decomp.h"
namespace fn_001ec668 {
PS2X_DECOMP(0x1EC668, SetFlag10AndRestart, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg(ctx, 2, 1);
    g.st32(static_cast<uint32_t>(obj) + 0x10u, 1);
    call(rdram, ctx, runtime, 0x1EAE50u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1EAC28u);
    retVoid(ctx);
}
} // namespace fn_001ec668

// ===== 0x1EC6B8 SetFlag10AndRestart_2 (was 001ec6b8_SetFlag10AndRestart_2.cpp) =====
// 0x1EC6B8 SetFlag10AndRestart_2(obj, ...): obj+0x10 = 1, then 0x1EAE50(obj, ...) and 0x1EAC28(obj). The same code as 0x1EC668.
#include "ps2x_decomp.h"
namespace fn_001ec6b8 {
PS2X_DECOMP(0x1EC6B8, SetFlag10AndRestart_2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg(ctx, 2, 1);
    g.st32(static_cast<uint32_t>(obj) + 0x10u, 1);
    call(rdram, ctx, runtime, 0x1EAE50u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1EAC28u);
    retVoid(ctx);
}
} // namespace fn_001ec6b8

// ===== 0x1EC6F8 UpdateMotion_1EC6F8 (was 001ec6f8_UpdateMotion_1EC6F8.cpp) =====
// 0x1EC6F8 UpdateMotion_1EC6F8(obj, clock {+0 scale, +4 dt}): obj {+0 motion m, +8 restart, +0xC, +0x10 idle count,
// +0x24 time, +0x2C next tick, +0x30 tick length, +0x38 last tick, +0x3C base rate, +0x40 jitter, +0x4C frame
// accumulator, +0x50 running}; m {+4 set (its +8 = pose table), +8 pose a, +0xC pose b}.
// With restart set: idle count = 0, 0x1E8098(a, b, obj, set), s = 0x1EC020(m), e = 0x1EC080(m),
// 0x1E8270(a, b, obj, s, e, m, dt). Otherwise the idle count goes up and past 20 0x1ECDA0(obj) runs when obj+0xC is set.
// When running: s and e are fetched if needed, 0x1E8098(a, b, obj, table) again; at a tick (next tick <= time) the
// next tick moves on and the accumulator grows by (base rate + jitter * (sum of three entries of the 256-float noise
// table at 0x33A230, whose indices at 0x33A630.. step by 1, 9 and 27)) * scale * 60. When the accumulator reaches
// 1.0, n = 0x1ECA40(obj, its whole part) frames are taken off it and, when n is not 0, the handler for pose a's kind
// (a jump table at 0x6A1E70: 0x1E89C8, 0x1E8C18, 0x1E9000, 0x1E93F8, 0x1E9930) and then 0x1E86D8 run with
// (obj, s, e, m). Finally time += dt.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001ec6f8 {
PS2X_DECOMP(0x1EC6F8, UpdateMotion_1EC6F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kNoise = 0x33A230u, kNoiseIdx = 0x33A630u;
    const uint32_t obj = arg(ctx, 0), clock = arg(ctx, 1);
    uint32_t s = 0, e = 0, poseA = 0;
    uint64_t sFull = 0;
    auto poseTable = [&](uint32_t m) { return g.ld32(g.ld32(m + 4u) + 8u); };
    auto fetchSE = [&]() {
        call(rdram, ctx, runtime, 0x1EC020u, {g.ld32(obj)});
        s = reg(ctx, 2);
        sFull = reg64(ctx, 2);
        call(rdram, ctx, runtime, 0x1EC080u, {g.ld32(obj)});
        e = reg(ctx, 2);
    };
    auto finish = [&]() {
        const float t = FPU_ADD_S(g.ldf(obj + 0x24u), g.ldf(clock + 4u));
        ctx->f[1] = g.ldf(clock + 4u);
        ctx->f[0] = t;
        g.stf(obj + 0x24u, t);
        retVoid(ctx);
    };
    if (g.ld32(obj + 8u) != 0)
    {
        g.st32(obj + 0x10u, 0);
        const uint32_t m = g.ld32(obj);
        const uint32_t set = g.ld32(m + 4u);
        const uint32_t table = g.ld32(set + 8u);
        poseA = g.ld32((g.ld32(m + 8u) << 2) + table);
        const uint32_t poseB = g.ld32((g.ld32(m + 0xCu) << 2) + table);
        setReg(ctx, 6, obj);
        setReg(ctx, 7, set);
        call(rdram, ctx, runtime, 0x1E8098u, {poseA, poseB});
        fetchSE();
        setReg(ctx, 9, g.ld32(obj));
        ctx->f[12] = g.ldf(clock + 4u);
        call(rdram, ctx, runtime, 0x1E8270u, {poseA, poseB, obj, s, e});
    }
    else
    {
        const uint32_t idle = g.ld32(obj + 0x10u) + 1u;
        g.st32(obj + 0x10u, idle);
        if (static_cast<int32_t>(idle) >= 21 && g.ld32(obj + 0xCu) != 0)
            call(rdram, ctx, runtime, 0x1ECDA0u, {obj});
    }
    if (g.ld32(obj + 0x50u) == 0)
    {
        setReg(ctx, 2, 0);
        finish();
        return;
    }
    if (sFull == 0)
        fetchSE();
    {
        const uint32_t m = g.ld32(obj);
        const uint32_t table = poseTable(m);
        poseA = g.ld32((g.ld32(m + 8u) << 2) + table);
        setReg(ctx, 6, obj);
        setReg(ctx, 7, table);
        call(rdram, ctx, runtime, 0x1E8098u, {poseA, g.ld32((g.ld32(m + 0xCu) << 2) + table)});
    }
    const float time = g.ldf(obj + 0x24u);
    const float next = g.ldf(obj + 0x2Cu);
    ctx->f[1] = time;
    ctx->f[0] = next;
    setReg(ctx, 8, 0x340000u);
    if (FPU_C_OLE_S(next, time))
    {
        g.stf(obj + 0x38u, time);
        const float nextTick = FPU_ADD_S(time, g.ldf(obj + 0x30u));
        g.stf(obj + 0x2Cu, nextTick);
        const uint32_t i0 = (g.ld32(kNoiseIdx) + 1u) & 0xFFu;
        const uint32_t i2 = (g.ld32(kNoiseIdx + 4u) + 9u) & 0xFFu;
        const uint32_t i1 = (g.ld32(kNoiseIdx + 8u) + 0x1Bu) & 0xFFu;
        const float n0 = g.ldf(kNoise + i0 * 4u), n2 = g.ldf(kNoise + i2 * 4u);
        g.st32(kNoiseIdx, i0);
        const float sum01 = FPU_ADD_S(n0, n2);
        const float n1 = g.ldf(kNoise + i1 * 4u);
        g.st32(kNoiseIdx + 4u, i2);
        g.st32(kNoiseIdx + 8u, i1);
        const float noise = FPU_ADD_S(sum01, n1);
        const float jitter = FPU_MUL_S(noise, g.ldf(obj + 0x40u));
        const float scale = g.ldf(clock);
        const float rate = FPU_MUL_S(FPU_MUL_S(FPU_ADD_S(g.ldf(obj + 0x3Cu), jitter), scale), asFloat(0x42700000u));
        const float acc = FPU_ADD_S(g.ldf(obj + 0x4Cu), rate);
        ctx->f[0] = rate;
        ctx->f[1] = jitter;
        ctx->f[2] = acc;
        ctx->f[3] = scale;
        ctx->f[4] = asFloat(0x42700000u);
        g.stf(obj + 0x4Cu, acc);
        setReg(ctx, 2, kNoise + i1 * 4u);
        setReg(ctx, 6, i2);
        setReg(ctx, 7, kNoise);
        setReg(ctx, 9, 0x340000u);
        setReg(ctx, 10, 0x340000u);
    }
    const float acc = g.ldf(obj + 0x4Cu);
    ctx->f[1] = acc;
    ctx->f[0] = asFloat(0x3F800000u);
    if (!FPU_C_OLE_S(asFloat(0x3F800000u), acc))
    {
        finish();
        return;
    }
    const int32_t whole = cvtWS(acc);
    ctx->f[0] = asFloat(static_cast<uint32_t>(whole));
    call(rdram, ctx, runtime, 0x1ECA40u, {obj, static_cast<uint32_t>(whole)});
    const uint64_t frames = reg64(ctx, 2);
    const float taken = static_cast<float>(static_cast<int32_t>(reg(ctx, 2)));
    ctx->f[1] = taken;
    ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0x4Cu), taken);
    g.stf(obj + 0x4Cu, ctx->f[0]);
    if (frames != 0)
    {
        const uint32_t kind = g.ld32(poseA);
        if (kind < 5)
        {
            static const uint32_t kHandlers[] = {0x1E89C8u, 0x1E8C18u, 0x1E9000u, 0x1E93F8u, 0x1E9930u};
            call(rdram, ctx, runtime, kHandlers[kind], {obj, s, e, g.ld32(obj)});
        }
        call(rdram, ctx, runtime, 0x1E86D8u, {obj, s, e, g.ld32(obj)});
    }
    finish();
}
} // namespace fn_001ec6f8
