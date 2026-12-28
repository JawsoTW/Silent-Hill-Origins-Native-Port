// Hand-written game functions 0x2E2D78 to 0x2E83A8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2E2D78 CreateSoundTypeF
//   0x2E2E48 ResetViewVectors
//   0x2E2F68 SetVectorProp40Flagged
//   0x2E2F98 GetVectorProp40_2E2F98
//   0x2E2FC0 SetVectorProp4CFlagged
//   0x2E2FF0 GetVectorProp4C_2E2FF0
//   0x2E3018 SetVectors58
//   0x2E3078 GetVectors58
//   0x2E30D0 SetAxisAAndCross
//   0x2E3148 GetVectorProp58_2E3148
//   0x2E3170 SetAxisBAndCross
//   0x2E31E8 GetVectorProp64_2E31E8
//   0x2E3210 GetVectorProp70_2E3210
//   0x2E3238 SetFloatProp80Flagged
//   0x2E3258 GetFloatProp80_2E3258
//   0x2E3268 SetFloatProp84Flagged
//   0x2E3288 GetFloatProp84_2E3288
//   0x2E3298 SetFloatProp7CFlagged
//   0x2E32B8 GetFloatProp7C_2E32B8
//   0x2E32C8 CreateSoundType
//   0x2E3350 Check7082C0With2DDFC8
//   0x2E3378 InitSoundInstance
//   0x2E3408 FreeField4C
//   0x2E3430 WriteBuffer4C
//   0x2E3468 ReadBuffer4C
//   0x2E34B8 StartSoundStreams
//   0x2E34D8 Forward2E34D8To2E3520
//   0x2E34F8 SampleCounter
//   0x2E3520 GetTicksSince6FA0
//   0x2E3568 ReadCycleCount_2E3568
//   0x2E3578 ReturnTicksPerSecond
//   0x2E3580 InitSoundPools
//   0x2E36C0 ResetChannel2E36C0
//   0x2E37C0 DestroyNode2E37C0
//   0x2E39A0 SetExtArrays2E39A0
//   0x2E3B40 BindVoices2E3B40
//   0x2E3C58 CreateNode2E3C58
//   0x2E3DF0 Attach4C
//   0x2E3E48 InitWithTwo2E3E48
//   0x2E3E90 FindByKey
//   0x2E3F00 ContainsItem
//   0x2E3F50 ShutDownSoundBanks
//   0x2E3FA0 RunAllUntilFail2E3FA0
//   0x2E4018 FindInTree
//   0x2E4130 AllocSoundVoices
//   0x2E41F8 AllocFromSource
//   0x2E4258 FreeVoiceData
//   0x2E4360 DetachSoundObject
//   0x2E43F8 ReleaseSoundTypeVoices
//   0x2E44D8 IsNotEqual2DF450
//   0x2E4508 ReturnA0_2E4508
//   0x2E4510 PlanSoundConversion
//   0x2E4898 ConvertSoundData
//   0x2E4AE8 ConvertSoundBuffer
//   0x2E4EC8 ConvertedSoundSize
//   0x2E50D0 ConvertPcmChannels
//   0x2E54E8 ResampleSoundData
//   0x2E5A18 ConvertSampleFormat
//   0x2E6068 ConvertImage
//   0x2E6360 ConvertSoundData2
//   0x2E6728 MakeAdpcmHeader
//   0x2E6990 EncodeAdpcm
//   0x2E6F28 DecodeAdpcm
//   0x2E7150 ConvertSoundData
//   0x2E74C0 EncodeAdpcmBlock
//   0x2E7820 ConvertSoundData3
//   0x2E7C18 DecodeDeltaPairs2E7C18
//   0x2E7DA0 Call2E4898WithOut
//   0x2E7DD0 Call2E4898Defaults
//   0x2E7DF0 ConvertSampleFormat
//   0x2E7F28 EncodeBlocks2E7F28
//   0x2E80F0 DecodeAdpcm
//   0x2E8200 RepackAdpcmFrame
//   0x2E82F0 RepackAdpcmBlocks
//   0x2E83A8 Decode2E83A8

// ===== 0x2E2D78 CreateSoundTypeF (was 002e2d78_CreateSoundTypeF.cpp) =====
// 0x2E2D78 CreateSoundTypeF (): t = 0x2E3C58(gp-0x6F98, 0xC, 0x708248, 0x7082A8, t0 = gp-0x6FA8, t1 = 0x3080B) (0 gives 0); 0x2E2688(t);
// 0x2E39A0(t, 0x685218, 8, 0x6852D8, t0 = 9) and h = 0x2E8958() must work (else 0x2E37C0(t) and 0); then 0x2E3DF0(t, h),
// gp-0x73C0 = 1 and returns t
#include "decomp_d.h"
namespace fn_002e2d78 {
PS2X_DECOMP(0x2E2D78, CreateSoundTypeF, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 8, 0x6BB070u - 0x6FA8u);
    setReg(ctx, 9, 0x3080Bu);
    jal(rdram, ctx, runtime, 0x2E3C58u, {g.ld32(0x6BB070u - 0x6F98u), 0xCu, 0x708248u, 0x7082A8u});
    const uint64_t t = reg64(ctx, 2);
    if (t == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, t);
    jal(rdram, ctx, runtime, 0x2E2688u);
    setReg64(ctx, 4, t);
    setReg(ctx, 5, 0x685218u);
    setReg(ctx, 6, 8);
    setReg(ctx, 7, 0x6852D8u);
    setReg(ctx, 8, 9);
    jal(rdram, ctx, runtime, 0x2E39A0u);
    bool ok = reg64(ctx, 2) != 0;
    if (ok)
    {
        jal(rdram, ctx, runtime, 0x2E8958u);
        const uint64_t h = reg64(ctx, 2);
        ok = h != 0;
        setReg64(ctx, 5, h);
        if (ok)
        {
            setReg64(ctx, 4, t);
            jal(rdram, ctx, runtime, 0x2E3DF0u);
            g.st32(0x6BB070u - 0x73C0u, 1);
            setReg64(ctx, 2, t);
            retVoid(ctx);
            return;
        }
    }
    setReg64(ctx, 4, t);
    jal(rdram, ctx, runtime, 0x2E37C0u);
    ret(ctx, 0);
}
} // namespace fn_002e2d78

// ===== 0x2E2E48 ResetViewVectors (was 002e2e48_ResetViewVectors.cpp) =====
// 0x2E2E48 ResetViewVectors(view): clears a vector on the frame (0x3124F4(&v, 0, 12)) and copies it to view+0x40
// and +0x4C (flags +0x88 = 0, then bits 0 and 1), sets +0x58 = (0, 1, 0) and +0x64 = (0, 0, 1) and their cross
// product (+0x5C * +0x6C - +0x60 * +0x68, +0x60 * +0x64 - +0x58 * +0x6C, +0x58 * +0x68 - +0x5C * +0x64) at +0x70,
// +0x7C = 10, +0x80 / +0x84 = 1, flags bits 3-6. Returns view (all of a0); f0 = 10.
// 0x30-byte frame: the vector +0, ra +0x10, s0 +0x20. Reached only through a pointer; its funcs2 entry 0x2E2E30
// starts with six dead instructions of the functions before.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002e2e48 {
PS2X_DECOMP(0x2E2E48, ResetViewVectors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t view64 = reg64(ctx, 4);
    const uint32_t view = static_cast<uint32_t>(view64);
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x20u, s0[0]);
    g.st64(sp + 0x28u, s0[1]);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    setReg64(ctx, 16, view64);
    setReg64(ctx, 4, reg64(ctx, 29));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0xC);
    call(rdram, ctx, runtime, 0x3124F4u);
    const auto copy = [&](uint32_t to) {
        for (uint32_t c = 0; c < 3; ++c)
            g.st32(to + c * 4u, g.ld32(sp + c * 4u));
    };
    g.st32(view + 0x88u, 0);
    copy(view + 0x40u);
    g.st32(view + 0x88u, g.ld32(view + 0x88u) | 1u);
    copy(view + 0x4Cu);
    g.st32(view + 0x88u, g.ld32(view + 0x88u) | 2u);
    g.st32(view + 0x64u, 0);
    g.st32(sp, 0);
    g.stf(sp + 4u, 1.0f);
    g.st32(sp + 8u, 0);
    g.st32(view + 0x68u, 0);
    g.stf(view + 0x6Cu, 1.0f);
    copy(view + 0x58u);
    const float ux = g.ldf(view + 0x58u), uy = g.ldf(view + 0x5Cu), uz = g.ldf(view + 0x60u);
    const float fx = g.ldf(view + 0x64u), fy = g.ldf(view + 0x68u), fz = g.ldf(view + 0x6Cu);
    g.stf(view + 0x70u, sub_s(mul_s(uy, fz), mul_s(uz, fy)));
    g.stf(view + 0x78u, sub_s(mul_s(ux, fy), mul_s(uy, fx)));
    g.stf(view + 0x74u, sub_s(mul_s(uz, fx), mul_s(ux, fz)));
    const uint32_t flags = g.ld32(view + 0x88u);
    g.stf(view + 0x80u, 1.0f);
    g.stf(view + 0x84u, 1.0f);
    g.stf(view + 0x7Cu, 10.0f);
    g.st32(view + 0x88u, flags | 0x78u);
    ctx->f[0] = 10.0f;
    setReg64(ctx, 2, view64);
    s0[0] = g.ld64(sp + 0x20u);
    s0[1] = g.ld64(sp + 0x28u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    retVoid(ctx);
}
} // namespace fn_002e2e48

// ===== 0x2E2F68 SetVectorProp40Flagged (was 002e2f68_SetVectorProp40Flagged.cpp) =====
// 0x2E2F68 SetVectorProp40Flagged (obj, unused, in): copies the 12-byte vector at in to obj + 0x40, then sets flag 1 in obj->+0x88;
// returns obj
#include "decomp_d.h"
namespace fn_002e2f68 {
PS2X_DECOMP(0x2E2F68, SetVectorProp40Flagged, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), in = arg(ctx, 2);
    const uint64_t head = g.ldu64(in);
    const uint32_t tail = g.ld32(in + 8);
    g.stu64(obj + 0x40, head);
    g.st32(obj + 0x48, tail);
    g.st32(obj + 0x88, g.ld32(obj + 0x88) | 1u);
    ret(ctx, obj);
}
} // namespace fn_002e2f68

// ===== 0x2E2F98 GetVectorProp40_2E2F98 (was 002e2f98_GetVectorProp40_2E2F98.cpp) =====
// 0x2E2F98 GetVectorProp40_2E2F98 (obj, unused, out): copies the 12-byte vector at obj + 0x40 to out (8 unaligned, then a word); returns obj
#include "decomp_d.h"
namespace fn_002e2f98 {
PS2X_DECOMP(0x2E2F98, GetVectorProp40_2E2F98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t head = g.ldu64(obj + 0x40);
    const uint32_t tail = g.ld32(obj + 0x48);
    g.stu64(out, head);
    g.st32(out + 8, tail);
    ret(ctx, obj);
}
} // namespace fn_002e2f98

// ===== 0x2E2FC0 SetVectorProp4CFlagged (was 002e2fc0_SetVectorProp4CFlagged.cpp) =====
// 0x2E2FC0 SetVectorProp4CFlagged (obj, unused, in): copies the 12-byte vector at in to obj + 0x4C, then sets flag 2 in obj->+0x88;
// returns obj
#include "decomp_d.h"
namespace fn_002e2fc0 {
PS2X_DECOMP(0x2E2FC0, SetVectorProp4CFlagged, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), in = arg(ctx, 2);
    const uint64_t head = g.ldu64(in);
    const uint32_t tail = g.ld32(in + 8);
    g.stu64(obj + 0x4C, head);
    g.st32(obj + 0x54, tail);
    g.st32(obj + 0x88, g.ld32(obj + 0x88) | 2u);
    ret(ctx, obj);
}
} // namespace fn_002e2fc0

// ===== 0x2E2FF0 GetVectorProp4C_2E2FF0 (was 002e2ff0_GetVectorProp4C_2E2FF0.cpp) =====
// 0x2E2FF0 GetVectorProp4C_2E2FF0 (obj, unused, out): copies the 12-byte vector at obj + 0x4C to out (8 unaligned, then a word); returns obj
#include "decomp_d.h"
namespace fn_002e2ff0 {
PS2X_DECOMP(0x2E2FF0, GetVectorProp4C_2E2FF0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t head = g.ldu64(obj + 0x4C);
    const uint32_t tail = g.ld32(obj + 0x54);
    g.stu64(out, head);
    g.st32(out + 8, tail);
    ret(ctx, obj);
}
} // namespace fn_002e2ff0

// ===== 0x2E3018 SetVectors58 (was 002e3018_SetVectors58.cpp) =====
// 0x2E3018 SetVectors58 (obj, unused, in): the reverse of GetVectors58: copies the 12-byte vectors at in + 0x10, + 0x20 and + 0 to
// obj + 0x58, + 0x64 and + 0x70, then sets bits 2-3 of obj->+0x88; returns obj
#include "decomp_d.h"
namespace fn_002e3018 {
PS2X_DECOMP(0x2E3018, SetVectors58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), in = arg(ctx, 2);
    for (const auto [from, to] : {std::pair{0x10u, 0x58u}, std::pair{0x20u, 0x64u}, std::pair{0x0u, 0x70u}})
    {
        const uint64_t xy = g.ldu64(in + from);
        const uint32_t z = g.ld32(in + from + 8);
        g.stu64(obj + to, xy);
        g.st32(obj + to + 8, z);
    }
    g.st32(obj + 0x88, g.ld32(obj + 0x88) | 0xCu);
    ret(ctx, obj);
}
} // namespace fn_002e3018

// ===== 0x2E3078 GetVectors58 (was 002e3078_GetVectors58.cpp) =====
// 0x2E3078 GetVectors58 (obj, unused, out): copies the three 12-byte vectors at obj + 0x58, + 0x64 and + 0x70 to out + 0x10,
// + 0x20 and + 0 (16 bytes apart); returns obj
#include "decomp_d.h"
namespace fn_002e3078 {
PS2X_DECOMP(0x2E3078, GetVectors58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    for (const auto [from, to] : {std::pair{0x58u, 0x10u}, std::pair{0x64u, 0x20u}, std::pair{0x70u, 0x0u}})
    {
        const uint64_t xy = g.ldu64(obj + from);
        const uint32_t z = g.ld32(obj + from + 8);
        g.stu64(out + to, xy);
        g.st32(out + to + 8, z);
    }
    ret(ctx, obj);
}
} // namespace fn_002e3078

// ===== 0x2E30D0 SetAxisAAndCross (was 002e30d0_SetAxisAAndCross.cpp) =====
// 0x2E30D0 SetAxisAAndCross (obj, unused, v): copies the 12-byte v to obj + 0x58, then obj + 0x70 = the cross product of the axes at
// +0x58 and +0x64 and sets bit 3 of obj->+0x88; returns obj, f0 = the cross product's z
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002e30d0 {
PS2X_DECOMP(0x2E30D0, SetAxisAAndCross, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 2);
    const uint64_t xy = g.ldu64(v);
    const uint32_t z = g.ld32(v + 8);
    g.stu64(obj + 0x58, xy);
    g.st32(obj + 0x60, z);
    const float ax = g.ldf(obj + 0x58), ay = g.ldf(obj + 0x5C), az = g.ldf(obj + 0x60);
    const float bx = g.ldf(obj + 0x64), by = g.ldf(obj + 0x68), bz = g.ldf(obj + 0x6C);
    const float cx = sub_s(mul_s(ay, bz), mul_s(az, by));
    const float cz = sub_s(mul_s(ax, by), mul_s(ay, bx));
    const float cy = sub_s(mul_s(az, bx), mul_s(ax, bz));
    g.stf(obj + 0x70, cx);
    g.stf(obj + 0x78, cz);
    g.stf(obj + 0x74, cy);
    ctx->f[0] = cz;
    g.st32(obj + 0x88, g.ld32(obj + 0x88) | 8u);
    ret(ctx, obj);
}
} // namespace fn_002e30d0

// ===== 0x2E3148 GetVectorProp58_2E3148 (was 002e3148_GetVectorProp58_2E3148.cpp) =====
// 0x2E3148 GetVectorProp58_2E3148 (obj, unused, out): copies the 12-byte vector at obj + 0x58 to out (8 unaligned, then a word); returns obj
#include "decomp_d.h"
namespace fn_002e3148 {
PS2X_DECOMP(0x2E3148, GetVectorProp58_2E3148, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t head = g.ldu64(obj + 0x58);
    const uint32_t tail = g.ld32(obj + 0x60);
    g.stu64(out, head);
    g.st32(out + 8, tail);
    ret(ctx, obj);
}
} // namespace fn_002e3148

// ===== 0x2E3170 SetAxisBAndCross (was 002e3170_SetAxisBAndCross.cpp) =====
// 0x2E3170 SetAxisBAndCross (obj, unused, v): copies the 12-byte v to obj + 0x64, then obj + 0x70 = the cross product of the axes at
// +0x58 and +0x64 and sets bit 2 of obj->+0x88; returns obj, f0 = the cross product's z
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002e3170 {
PS2X_DECOMP(0x2E3170, SetAxisBAndCross, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 2);
    const uint64_t xy = g.ldu64(v);
    const uint32_t z = g.ld32(v + 8);
    g.stu64(obj + 0x64, xy);
    g.st32(obj + 0x6C, z);
    const float ax = g.ldf(obj + 0x58), ay = g.ldf(obj + 0x5C), az = g.ldf(obj + 0x60);
    const float bx = g.ldf(obj + 0x64), by = g.ldf(obj + 0x68), bz = g.ldf(obj + 0x6C);
    const float cx = sub_s(mul_s(ay, bz), mul_s(az, by));
    const float cz = sub_s(mul_s(ax, by), mul_s(ay, bx));
    const float cy = sub_s(mul_s(az, bx), mul_s(ax, bz));
    g.stf(obj + 0x70, cx);
    g.stf(obj + 0x78, cz);
    g.stf(obj + 0x74, cy);
    ctx->f[0] = cz;
    g.st32(obj + 0x88, g.ld32(obj + 0x88) | 4u);
    ret(ctx, obj);
}
} // namespace fn_002e3170

// ===== 0x2E31E8 GetVectorProp64_2E31E8 (was 002e31e8_GetVectorProp64_2E31E8.cpp) =====
// 0x2E31E8 GetVectorProp64_2E31E8 (obj, unused, out): copies the 12-byte vector at obj + 0x64 to out (8 unaligned, then a word); returns obj
#include "decomp_d.h"
namespace fn_002e31e8 {
PS2X_DECOMP(0x2E31E8, GetVectorProp64_2E31E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t head = g.ldu64(obj + 0x64);
    const uint32_t tail = g.ld32(obj + 0x6C);
    g.stu64(out, head);
    g.st32(out + 8, tail);
    ret(ctx, obj);
}
} // namespace fn_002e31e8

// ===== 0x2E3210 GetVectorProp70_2E3210 (was 002e3210_GetVectorProp70_2E3210.cpp) =====
// 0x2E3210 GetVectorProp70_2E3210 (obj, unused, out): copies the 12-byte vector at obj + 0x70 to out (8 unaligned, then a word); returns obj
#include "decomp_d.h"
namespace fn_002e3210 {
PS2X_DECOMP(0x2E3210, GetVectorProp70_2E3210, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t head = g.ldu64(obj + 0x70);
    const uint32_t tail = g.ld32(obj + 0x78);
    g.stu64(out, head);
    g.st32(out + 8, tail);
    ret(ctx, obj);
}
} // namespace fn_002e3210

// ===== 0x2E3238 SetFloatProp80Flagged (was 002e3238_SetFloatProp80Flagged.cpp) =====
// 0x2E3238 SetFloatProp80Flagged (obj, unused, &in): obj->+0x80 = *in (float) and flag 0x20 set in obj->+0x88 (the flags read
// before the float store); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e3238 {
PS2X_DECOMP(0x2E3238, SetFloatProp80Flagged, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(arg(ctx, 2));
    const uint32_t flags = g.ld32(obj + 0x88);
    g.stf(obj + 0x80, ctx->f[0]);
    g.st32(obj + 0x88, flags | 0x20);
    ret(ctx, obj);
}
} // namespace fn_002e3238

// ===== 0x2E3258 GetFloatProp80_2E3258 (was 002e3258_GetFloatProp80_2E3258.cpp) =====
// 0x2E3258 GetFloatProp80_2E3258 (obj, unused, &out): *out = obj->+0x80 (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e3258 {
PS2X_DECOMP(0x2E3258, GetFloatProp80_2E3258, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x80);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002e3258

// ===== 0x2E3268 SetFloatProp84Flagged (was 002e3268_SetFloatProp84Flagged.cpp) =====
// 0x2E3268 SetFloatProp84Flagged (obj, unused, &in): obj->+0x84 = *in (float) and flag 0x40 set in obj->+0x88 (the flags read
// before the float store); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e3268 {
PS2X_DECOMP(0x2E3268, SetFloatProp84Flagged, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(arg(ctx, 2));
    const uint32_t flags = g.ld32(obj + 0x88);
    g.stf(obj + 0x84, ctx->f[0]);
    g.st32(obj + 0x88, flags | 0x40);
    ret(ctx, obj);
}
} // namespace fn_002e3268

// ===== 0x2E3288 GetFloatProp84_2E3288 (was 002e3288_GetFloatProp84_2E3288.cpp) =====
// 0x2E3288 GetFloatProp84_2E3288 (obj, unused, &out): *out = obj->+0x84 (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e3288 {
PS2X_DECOMP(0x2E3288, GetFloatProp84_2E3288, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x84);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002e3288

// ===== 0x2E3298 SetFloatProp7CFlagged (was 002e3298_SetFloatProp7CFlagged.cpp) =====
// 0x2E3298 SetFloatProp7CFlagged (obj, unused, &in): obj->+0x7C = *in (float) and flag 0x10 set in obj->+0x88 (the flags read
// before the float store); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e3298 {
PS2X_DECOMP(0x2E3298, SetFloatProp7CFlagged, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(arg(ctx, 2));
    const uint32_t flags = g.ld32(obj + 0x88);
    g.stf(obj + 0x7C, ctx->f[0]);
    g.st32(obj + 0x88, flags | 0x10);
    ret(ctx, obj);
}
} // namespace fn_002e3298

// ===== 0x2E32B8 GetFloatProp7C_2E32B8 (was 002e32b8_GetFloatProp7C_2E32B8.cpp) =====
// 0x2E32B8 GetFloatProp7C_2E32B8 (obj, unused, &out): *out = obj->+0x7C (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e32b8 {
PS2X_DECOMP(0x2E32B8, GetFloatProp7C_2E32B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x7C);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002e32b8

// ===== 0x2E32C8 CreateSoundType (was 002e32c8_CreateSoundType.cpp) =====
// 0x2E32C8 CreateSoundType (): t = 0x2DDEE8(0, 0x7082C0) (new); when it worked, 0x2DDE98(t, 0x6AF5C8, 0) and sets its four callbacks
// (+0xC 0x2E3378, +0x10 0x2E3408, +0x14 0x2E3430, +0x18 0x2E3468); returns t
#include "decomp_d.h"
namespace fn_002e32c8 {
PS2X_DECOMP(0x2E32C8, CreateSoundType, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = jal(rdram, ctx, runtime, 0x2DDEE8u, {0u, 0x7082C0u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DDE98u, {t, 0x6AF5C8u, 0u});
    g.st32(t + 0xC, 0x2E3378u);
    g.st32(t + 0x10, 0x2E3408u);
    g.st32(t + 0x14, 0x2E3430u);
    g.st32(t + 0x18, 0x2E3468u);
    ret(ctx, t);
}
} // namespace fn_002e32c8

// ===== 0x2E3350 Check7082C0With2DDFC8 (was 002e3350_Check7082C0With2DDFC8.cpp) =====
// 0x2E3350 Check7082C0With2DDFC8 (...): 1 if 0x2DDFC8(0x7082C0) (a static object, other arguments unchanged) returns non-zero, else 0
#include "decomp_d.h"
namespace fn_002e3350 {
PS2X_DECOMP(0x2E3350, Check7082C0With2DDFC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, jal(rdram, ctx, runtime, 0x2DDFC8u, {0x7082C0u}) != 0 ? 1u : 0u);
}
} // namespace fn_002e3350

// ===== 0x2E3378 InitSoundInstance (was 002e3378_InitSoundInstance.cpp) =====
// 0x2E3378 InitSoundInstance (s): s->+0x50 = 0; s->+0x4C = 0x2DC230(1, s->+0x34, 0x30806) (0 gives 0); when s->+0x30 is 0, copies the
// 28 bytes at +0x10 to +0x2C; returns s
#include "decomp_d.h"
namespace fn_002e3378 {
PS2X_DECOMP(0x2E3378, InitSoundInstance, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    g.st32(s + 0x50, 0);
    const uint32_t h = jal(rdram, ctx, runtime, 0x2DC230u, {1u, g.ld32(s + 0x34), 0x30806u});
    g.st32(s + 0x4C, h);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(s + 0x30) == 0)
    {
        const uint64_t d0 = g.ldu64(s + 0x10), d1 = g.ldu64(s + 0x18), d2 = g.ldu64(s + 0x20);
        const uint32_t w = g.ld32(s + 0x28);
        g.stu64(s + 0x2C, d0);
        g.stu64(s + 0x34, d1);
        g.stu64(s + 0x3C, d2);
        g.st32(s + 0x44, w);
    }
    setReg64(ctx, 2, s64);
    retVoid(ctx);
}
} // namespace fn_002e3378

// ===== 0x2E3408 FreeField4C (was 002e3408_FreeField4C.cpp) =====
// 0x2E3408 FreeField4C (obj): frees obj->+0x4C with 0x2DC200 if it is set (v0 left as it was otherwise)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e3408 {
PS2X_DECOMP(0x2E3408, FreeField4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x4C);
    setReg(ctx, 4, p);
    if (p == 0)
    {
        retVoid(ctx);
        return;
    }
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DC200u, {p})), retVoid(ctx));
}
} // namespace fn_002e3408

// ===== 0x2E3430 WriteBuffer4C (was 002e3430_WriteBuffer4C.cpp) =====
// 0x2E3430 WriteBuffer4C (obj, offset, src, n): copies n bytes from src to obj->+0x4C + offset (memcpy 0x1D7F70); returns obj
#include "decomp_d.h"
namespace fn_002e3430 {
PS2X_DECOMP(0x2E3430, WriteBuffer4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(obj + 0x4C) + arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    ret(ctx, obj);
}
} // namespace fn_002e3430

// ===== 0x2E3468 ReadBuffer4C (was 002e3468_ReadBuffer4C.cpp) =====
// 0x2E3468 ReadBuffer4C (obj, desc, offset, dst): copies desc->+8 bytes from obj->+0x4C + offset to dst (memcpy 0x1D7F70); returns obj
#include "decomp_d.h"
namespace fn_002e3468 {
PS2X_DECOMP(0x2E3468, ReadBuffer4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t size = g.ld32(arg(ctx, 1) + 8);
    jal(rdram, ctx, runtime, 0x1D7F70u, {arg(ctx, 3), g.ld32(obj + 0x4C) + arg(ctx, 2), size});
    ret(ctx, obj);
}
} // namespace fn_002e3468

// ===== 0x2E34B8 StartSoundStreams (was 002e34b8_StartSoundStreams.cpp) =====
// 0x2E34B8 StartSoundStreams(): runs 0x2E34F8 and returns 1. 0x10-byte frame: ra +0. Reached only through a pointer;
// its funcs2 entry 0x2E34A8 starts with four dead instructions of the functions before.
#include "ps2x_decomp.h"
namespace fn_002e34b8 {
PS2X_DECOMP(0x2E34B8, StartSoundStreams, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    call(rdram, ctx, runtime, 0x2E34F8u);
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002e34b8

// ===== 0x2E34D8 Forward2E34D8To2E3520 (was 002e34d8_Forward2E34D8To2E3520.cpp) =====
// 0x2E34D8 Forward2E34D8To2E3520 (...): calls 0x2E3520 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e34d8 {
PS2X_DECOMP(0x2E34D8, Forward2E34D8To2E3520, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2E3520u)), retVoid(ctx));
}
} // namespace fn_002e34d8

// ===== 0x2E34F8 SampleCounter (was 002e34f8_SampleCounter.cpp) =====
// 0x2E34F8 SampleCounter (): reads the cycle counter (0x2E3568) and stores it, zero-extended, in the doubleword at gp-0x6FA0; returns it (64-bit)
#include "decomp_d.h"
namespace fn_002e34f8 {
PS2X_DECOMP(0x2E34F8, SampleCounter, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t ticks = static_cast<uint32_t>(jal(rdram, ctx, runtime, 0x2E3568u));
    g.st64(reg(ctx, 28) - 0x6FA0, ticks);
    setReg64(ctx, 2, ticks);
    retVoid(ctx);
}
} // namespace fn_002e34f8

// ===== 0x2E3520 GetTicksSince6FA0 (was 002e3520_GetTicksSince6FA0.cpp) =====
// 0x2E3520 GetTicksSince6FA0 (): now = 0x2E3568 (the COP0 count); returns now - the start word at gp-0x6FA0, one less when now is
// below the start (as the game does it)
#include "decomp_d.h"
namespace fn_002e3520 {
PS2X_DECOMP(0x2E3520, GetTicksSince6FA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t now = jal(rdram, ctx, runtime, 0x2E3568u);
    const uint32_t begin = g.ld32(reg(ctx, 28) - 0x6FA0);
    if (now < begin)
        now -= 1;
    ret(ctx, now - begin);
}
} // namespace fn_002e3520

// ===== 0x2E3568 ReadCycleCount_2E3568 (was 002e3568_ReadCycleCount_2E3568.cpp) =====
// 0x2E3568 ReadCycleCount_2E3568(): returns the COP0 Count register (the CPU cycle counter), sign-extended.
#include "ps2x_decomp.h"
namespace fn_002e3568 {
PS2X_DECOMP(0x2E3568, ReadCycleCount_2E3568, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, sext(ctx->cop0_count)); // mfc0 v0, Count
    retVoid(ctx);
}
} // namespace fn_002e3568

// ===== 0x2E3578 ReturnTicksPerSecond (was 002e3578_ReturnTicksPerSecond.cpp) =====
// 0x2E3578 ReturnTicksPerSecond (): returns 0x11940000 (a fixed rate constant)
#include "decomp_d.h"
namespace fn_002e3578 {
PS2X_DECOMP(0x2E3578, ReturnTicksPerSecond, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0x11940000u);
}
} // namespace fn_002e3578

// ===== 0x2E3580 InitSoundPools (was 002e3580_InitSoundPools.cpp) =====
// 0x2E3580 InitSoundPools (): makes the three block pools at 0x708310 (0x5C-byte blocks), 0x708338 (0x18) and 0x708360 (8), each 8 per
// chunk, alignment 0x40, flags 0x40809, with 0x2E09C0, then the root group 0x2E3C58(0, 0, 0x708388, 0, 0, 0x40809) at
// gp-0x6F98, named with 0x2E3E48(root, 0x6840B8, 0) and marked (+0x46 = 1); gp-0x73B8 is set while it runs and
// gp-0x73BC once the pools exist; on a failure the pools made so far are freed (0x2E0B40) and 0 returned, else 1
#include "decomp_d.h"
namespace fn_002e3580 {
PS2X_DECOMP(0x2E3580, InitSoundPools, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = 0x6BB070u;
    const uint32_t pool1 = 0x708310u, pool2 = 0x708338u, pool3 = 0x708360u;
    g.st32(gp - 0x6F94u, 0);
    g.st32(gp - 0x73B8u, 1);
    int made = 0;
    jal(rdram, ctx, runtime, 0x2E09C0u, {0x5C, 8, 0x40, 0, pool1, 0x40809});
    if (reg64(ctx, 2) != 0)
    {
        made = 1;
        jal(rdram, ctx, runtime, 0x2E09C0u, {0x18, 8, 0x40, 0, pool2, 0x40809});
        if (reg64(ctx, 2) != 0)
        {
            made = 2;
            jal(rdram, ctx, runtime, 0x2E09C0u, {8, 8, 0x40, 0, pool3, 0x40809});
            if (reg64(ctx, 2) != 0)
            {
                made = 3;
                g.st32(gp - 0x73BCu, 1);
                jal(rdram, ctx, runtime, 0x2E3C58u, {0, 0, 0x708388u, 0, 0, 0x40809});
                const uint64_t root = reg64(ctx, 2);
                g.st32(gp - 0x6F98u, static_cast<uint32_t>(root));
                if (root != 0)
                {
                    setReg64(ctx, 4, root);
                    setReg(ctx, 5, 0x6840B8u);
                    setReg(ctx, 6, 0);
                    jal(rdram, ctx, runtime, 0x2E3E48u);
                    g.st16(g.ld32(gp - 0x6F98u) + 0x46, 1);
                    g.st32(gp - 0x73B8u, 0);
                    ret(ctx, 1);
                    return;
                }
            }
        }
    }
    if (made >= 3)
    {
        setReg(ctx, 4, pool3);
        jal(rdram, ctx, runtime, 0x2E0B40u);
    }
    if (made >= 2)
    {
        setReg(ctx, 4, pool2);
        jal(rdram, ctx, runtime, 0x2E0B40u);
    }
    if (made >= 1)
    {
        setReg(ctx, 4, pool1);
        jal(rdram, ctx, runtime, 0x2E0B40u);
    }
    g.st32(gp - 0x73B8u, 0);
    g.st32(gp - 0x73BCu, 0);
    ret(ctx, 0);
}
} // namespace fn_002e3580

// ===== 0x2E36C0 ResetChannel2E36C0 (was 002e36c0_ResetChannel2E36C0.cpp) =====
// 0x2E36C0 ResetChannel2E36C0 (obj): 0x2E3B40(obj, 1) and 0x2E3B40(obj, 2) when obj->+0xC has bit 4, then 0x2DF6C8(obj); bit 4: clears the
// queue at obj->+0x4C (+0 +0x10 +0x14 = 0, +4 = +8 = its own +4, 16-bit +0xC +0xE = 0); bit 8: the ring at obj->+0x50
// points at itself; then obj's own fields reset (+0x48 = 0, +0x40 = (signed byte at 0x5C0301 - 1) << 28, +0x46 = 8,
// +0x44 = 0, +0x54 = 0, two empty rings at +0x10 and +0x20, +0x18 +0x1C +0x28..+0x3C = 0). Returns obj + 0x10
#include "decomp_d.h"
namespace fn_002e36c0 {
PS2X_DECOMP(0x2E36C0, ResetChannel2E36C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if ((g.ld32(obj + 0xC) & 4u) != 0)
    {
        jal(rdram, ctx, runtime, 0x2E3B40u, {obj, 1u});
        jal(rdram, ctx, runtime, 0x2E3B40u, {obj, 2u});
    }
    jal(rdram, ctx, runtime, 0x2DF6C8u, {obj});
    if ((g.ld32(obj + 0xC) & 4u) != 0)
    {
        const uint32_t q = g.ld32(obj + 0x4C);
        g.st16(q + 0xE, 0);
        g.st32(q + 8, q + 4);
        g.st32(q + 4, q + 4);
        g.st32(q, 0);
        g.st32(q + 0x10, 0);
        g.st32(q + 0x14, 0);
        g.st16(q + 0xC, 0);
    }
    if ((g.ld32(obj + 0xC) & 8u) != 0)
    {
        const uint32_t r = g.ld32(obj + 0x50);
        g.st32(r + 4, r);
        g.st32(r, r);
    }
    g.st32(obj + 0x48, 0);
    g.st32(obj + 0x40, 0);
    g.st32(obj + 0x40, (static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(0x5C0301u)))) - 1u) << 28);
    g.st16(obj + 0x46, 8);
    g.st16(obj + 0x44, 0);
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0x14, obj + 0x10);
    g.st32(obj + 0x24, obj + 0x20);
    g.st32(obj + 0x10, obj + 0x10);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x20, obj + 0x20);
    for (uint32_t o = 0x28; o <= 0x3C; o += 4)
        g.st32(obj + o, 0);
    ret(ctx, obj + 0x10);
}
} // namespace fn_002e36c0

// ===== 0x2E37C0 DestroyNode2E37C0 (was 002e37c0_DestroyNode2E37C0.cpp) =====
// 0x2E37C0 DestroyNode2E37C0 (node): the counterpart of CreateNode2E3C58. Destroys the children on its ring +0x10 first (each link is child +0x18;
// a 0 answer returns 0), calls its +0x38 hook with it, empties the extension rings (+0x4C's ring at +4 through 0x2DB0E0(entry
// - 0x14) when bit 2 is set, +0x50's through 0x2E89F8(entry - 0x20) for bit 3), lets go of +0x48 (0x2E0B40 for bit 6, else
// 0x2E1268 for bit 7) and clears it, unlinks itself from its owner (+0x18 / +0x1C; not the root node 0x708388), then
// 0x2E43F8 and 0x2DF5D8. Extensions it allocated (bit 3 without 5, bit 2 without 4) and the node itself (bit 1) go back to
// their pools 0x708360 / 0x708338 / 0x708310 through 0x2E07A8. Returns 1
#include "decomp_d.h"
namespace fn_002e37c0 {
PS2X_DECOMP(0x2E37C0, DestroyNode2E37C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), children = node + 0x10;
    while (g.ld32(children) != children)
        if (jal(rdram, ctx, runtime, 0x2E37C0u, {g.ld32(children) - 0x18}) == 0)
        {
            ret(ctx, 0);
            return;
        }
    const uint32_t hook = g.ld32(node + 0x38);
    if (hook != 0)
        jal(rdram, ctx, runtime, hook, {node});
    if (g.ld32(node + 0xC) & 4)
    {
        const uint32_t ring = g.ld32(node + 0x4C) + 4;
        while (g.ld32(ring) != ring)
            jal(rdram, ctx, runtime, 0x2DB0E0u, {g.ld32(ring) - 0x14});
    }
    if (g.ld32(node + 0xC) & 8)
    {
        const uint32_t ring = g.ld32(node + 0x50);
        while (g.ld32(ring) != ring)
            jal(rdram, ctx, runtime, 0x2E89F8u, {g.ld32(ring) - 0x20});
    }
    const uint32_t held = g.ld32(node + 0x48);
    if (held != 0)
    {
        const uint32_t flags = g.ld32(node + 0xC);
        if (flags & 0x40)
            jal(rdram, ctx, runtime, 0x2E0B40u, {held});
        else if (flags & 0x80)
            jal(rdram, ctx, runtime, 0x2E1268u, {held});
        g.st32(node + 0x48, 0);
    }
    if (node != 0x708388u)
    {
        g.st32(g.ld32(node + 0x1C), g.ld32(node + 0x18));
        g.st32(g.ld32(node + 0x18) + 4, g.ld32(node + 0x1C));
    }
    jal(rdram, ctx, runtime, 0x2E43F8u, {node});
    jal(rdram, ctx, runtime, 0x2DF5D8u, {node});
    uint32_t flags = g.ld32(node + 0xC);
    if ((flags & 8) && !(flags & 0x20))
    {
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708360u, g.ld32(node + 0x50)});
        flags = g.ld32(node + 0xC);
    }
    if ((flags & 4) && !(flags & 0x10))
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708338u, g.ld32(node + 0x4C)});
    setReg(ctx, 5, node); // a1 = node in a delay slot, called or not (it is what a1 holds on return)
    if (g.ld32(node + 0xC) & 2)
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708310u, node});
    ret(ctx, 1);
}
} // namespace fn_002e37c0

// ===== 0x2E39A0 SetExtArrays2E39A0 (was 002e39a0_SetExtArrays2E39A0.cpp) =====
// 0x2E39A0 SetExtArrays2E39A0 (obj, a, countA, b, countB): the same for the 0x18-byte entries of obj's extension +0x4C (+0x10 a, +0x14 b, u16
// counts +0xC / +0xE). With neither given, one block of (countA + countB) * 0x18 bytes from 0x2DC1D8(.., 0x30809) is
// split at countA and obj +0xC bit 0 cleared (0 when the allocation fails; the counts are left alone). Otherwise each
// entry of both gets 0x2DBE10(entry + 0xC) (a 0 answer returns 0) and a +0x14 handler of 0x2E4508 when it has none, the
// arrays and counts are stored and bit 0 set. Returns obj
#include "decomp_d.h"
namespace fn_002e39a0 {
PS2X_DECOMP(0x2E39A0, SetExtArrays2E39A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 3);
    const uint32_t countA = arg(ctx, 2) & 0xFFFF, countB = arg(ctx, 4) & 0xFFFF;
    if (a == 0 && b == 0)
    {
        g.st32(obj + 0xC, g.ld32(obj + 0xC) & 0xFFFFFFFEu);
        const uint32_t block = jal(rdram, ctx, runtime, 0x2DC1D8u, {(countA + countB) * 0x18, 0x30809u});
        g.st32(g.ld32(obj + 0x4C) + 0x10, block);
        const uint32_t ext = g.ld32(obj + 0x4C), first = g.ld32(ext + 0x10);
        if (first == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(ext + 0x14, first + countA * 0x18);
        ret(ctx, obj);
        return;
    }
    auto prepare = [&](uint32_t array, uint32_t count) {
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t entry = array + 0x18 * i;
            if (jal(rdram, ctx, runtime, 0x2DBE10u, {entry + 0xC}) == 0)
                return false;
            if (g.ld32(entry + 0x14) == 0)
                g.st32(entry + 0x14, 0x2E4508u);
        }
        return true;
    };
    if (!prepare(a, countA))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(g.ld32(obj + 0x4C) + 0x10, a);
    g.st16(g.ld32(obj + 0x4C) + 0xC, static_cast<uint16_t>(countA));
    if (!prepare(b, countB))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0xC, g.ld32(obj + 0xC) | 1);
    g.st32(g.ld32(obj + 0x4C) + 0x14, b);
    g.st16(g.ld32(obj + 0x4C) + 0xE, static_cast<uint16_t>(countB));
    ret(ctx, obj);
}
} // namespace fn_002e39a0

// ===== 0x2E3B40 BindVoices2E3B40 (was 002e3b40_BindVoices2E3B40.cpp) =====
// 0x2E3B40 BindVoices2E3B40 (obj, which): first = 0x2DC108(0x707C98, 0); which 1: the list at obj->+0x4C {count +0xC (16-bit), array +0x10},
// else {count +0xE, array +0x14}: each 0x18-byte entry gets +0xC = first, +0x10 = 0, +0x14 = 0x2E4508 and goes through
// 0x2DF6C8. Returns what the game's v0 holds: count * 0x18, or obj->+0x4C when the count is 0
#include "decomp_d.h"
namespace fn_002e3b40 {
PS2X_DECOMP(0x2E3B40, BindVoices2E3B40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), which = arg(ctx, 1);
    const uint32_t first = jal(rdram, ctx, runtime, 0x2DC108u, {0x707C98u, 0u});
    const uint32_t q = g.ld32(obj + 0x4C);
    const uint32_t n = which == 1 ? g.ld16(q + 0xC) : g.ld16(q + 0xE);
    const uint32_t arr = which == 1 ? g.ld32(q + 0x10) : g.ld32(q + 0x14);
    if (n == 0)
    {
        ret(ctx, q);
        return;
    }
    uint32_t i = 0;
    do
    {
        const uint32_t e = i * 0x18 + arr;
        g.st32(e + 0xC, first);
        g.st32(e + 0x10, 0);
        g.st32(e + 0x14, 0x2E4508u);
        jal(rdram, ctx, runtime, 0x2DF6C8u, {e});
        i = (i + 1) & 0xFFFFu;
    } while (i < n);
    ret(ctx, i * 0x18);
}
} // namespace fn_002e3b40

// ===== 0x2E3C58 CreateNode2E3C58 (was 002e3c58_CreateNode2E3C58.cpp) =====
// 0x2E3C58 CreateNode2E3C58 (owner, flags, node, ext4, ext8, tag): sets up a node (type +0xC: 0 for a given one, else 2 for one from the pool
// 0x708310 through 0x2E0600(.., 0x30809); 0 when that fails), +0x58 = tag. Owner 0 means the default at gp-0x6F98 (none
// while gp-0x73B8 is set). flags bit 2: a 0x18-byte extension at +0x4C (ext4, marked +0xC bit 4, or one from pool 0x708338),
// cleared (0x3124F4 = memset) and marked bit 2; bit 3 the same with 8 bytes at +0x50 (ext8 / bit 5, pool 0x708360, bit 3).
// A failed extension frees the node (0x2E4360) and returns 0. Then 0x2E36C0(node), puts it on the owner's ring (+0x10
// head, node +0x18) and returns it
#include "decomp_d.h"
namespace fn_002e3c58 {
PS2X_DECOMP(0x2E3C58, CreateNode2E3C58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t owner = arg(ctx, 0), node = arg(ctx, 2);
    const uint32_t flags = arg(ctx, 1), ext4 = arg(ctx, 3), ext8 = arg(ctx, 4), tag = arg(ctx, 5);
    const uint32_t gp = reg(ctx, 28);
    if (owner == 0)
        owner = g.ld32(gp - 0x73B8) != 0 ? 0 : g.ld32(gp - 0x6F98);
    if (node != 0)
        g.st32(node + 0xC, 0);
    else
    {
        node = jal(rdram, ctx, runtime, 0x2E0600u, {0x708310u, 0x30809u});
        if (node == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(node + 0xC, 2);
    }
    g.st32(node + 0x58, tag);
    // the two optional extensions: (flag, given one, pool, slot, own-mark, bytes, done-mark)
    struct Ext { uint32_t flag, given, pool, slot, own, bytes, done; };
    const Ext exts[2] = {{4, ext4, 0x708338u, 0x4C, 0x10, 0x18, 4}, {8, ext8, 0x708360u, 0x50, 0x20, 8, 8}};
    for (const Ext &e : exts)
    {
        if ((flags & e.flag) == 0)
            continue;
        if (e.given != 0)
        {
            g.st32(node + e.slot, e.given);
            g.st32(node + 0xC, g.ld32(node + 0xC) | e.own);
        }
        else
        {
            const uint32_t ext = jal(rdram, ctx, runtime, 0x2E0600u, {e.pool, 0x30809u});
            g.st32(node + e.slot, ext);
            if (ext == 0)
            {
                jal(rdram, ctx, runtime, 0x2E4360u, {node});
                ret(ctx, 0);
                return;
            }
        }
        jal(rdram, ctx, runtime, 0x3124F4u, {g.ld32(node + e.slot), 0, e.bytes});
        g.st32(node + 0xC, g.ld32(node + 0xC) | e.done);
    }
    jal(rdram, ctx, runtime, 0x2E36C0u, {node});
    if (owner != 0)
    {
        const uint32_t ring = owner + 0x10, link = node + 0x18;
        const uint32_t first = g.ld32(ring);
        g.st32(node + 0x1C, ring);
        g.st32(node + 0x18, first);
        g.st32(g.ld32(ring) + 4, link);
        g.st32(ring, link);
    }
    ret(ctx, node);
}
} // namespace fn_002e3c58

// ===== 0x2E3DF0 Attach4C (was 002e3df0_Attach4C.cpp) =====
// 0x2E3DF0 Attach4C (obj, x): when 0x2DAE40(x, obj, 1) works, stores x where obj->+0x4C points and returns obj; else 0
#include "decomp_d.h"
namespace fn_002e3df0 {
PS2X_DECOMP(0x2E3DF0, Attach4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2DAE40u, {x, obj, 1u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(g.ld32(obj + 0x4C), x);
    ret(ctx, obj);
}
} // namespace fn_002e3df0

// ===== 0x2E3E48 InitWithTwo2E3E48 (was 002e3e48_InitWithTwo2E3E48.cpp) =====
// 0x2E3E48 InitWithTwo2E3E48 (obj, b, c): 0x2DF538(obj, c) with the other registers passed through, then 0x2DF588(obj, b); returns obj
#include "decomp_d.h"
namespace fn_002e3e48 {
PS2X_DECOMP(0x2E3E48, InitWithTwo2E3E48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x2DF538u, {obj, c});
    jal(rdram, ctx, runtime, 0x2DF588u, {obj, b});
    ret(ctx, obj);
}
} // namespace fn_002e3e48

// ===== 0x2E3E90 FindByKey (was 002e3e90_FindByKey.cpp) =====
// 0x2E3E90 FindByKey (a0, &key, &out): copies the 16-byte key to a 0x40-byte stack frame, then r = 0x2E4018(a0, &found, 0x2E44D8,
// &key copy, t0 = 1) with found at frame + 0x10; out = found when out != 0; returns r
#include "decomp_d.h"
namespace fn_002e3e90 {
PS2X_DECOMP(0x2E3E90, FindByKey, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t key = arg(ctx, 1), out = arg(ctx, 2);
    const uint64_t out64 = reg64(ctx, 6);
    const uint64_t lo = g.ldu64(key), hi = g.ldu64(key + 8);
    g.stu64(frame.at(0), lo);
    g.stu64(frame.at(8), hi);
    setReg(ctx, 8, 1);
    jal(rdram, ctx, runtime, 0x2E4018u, {arg(ctx, 0), frame.at(0x10), 0x2E44D8u, frame.at(0)});
    if (out64 != 0)
        g.st32(out, g.ld32(frame.at(0x10)));
    retVoid(ctx);
}
} // namespace fn_002e3e90

// ===== 0x2E3F00 ContainsItem (was 002e3f00_ContainsItem.cpp) =====
// 0x2E3F00 ContainsItem (list, item): 1-style lookup in the ring headed at list + 0x10 (links at +0x18 of each item): returns list
// when item is on it, else 0
#include "decomp_d.h"
namespace fn_002e3f00 {
PS2X_DECOMP(0x2E3F00, ContainsItem, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t head = list + 0x10;
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        if (link - 0x18 == item)
        {
            ret(ctx, list);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_002e3f00

// ===== 0x2E3F50 ShutDownSoundBanks (was 002e3f50_ShutDownSoundBanks.cpp) =====
// 0x2E3F50 ShutDownSoundBanks(): marks the shutdown (gp-0x6F94 = 1), empties the bank list 0x708388 (0x2E37C0) and
// frees the three pools 0x708360 / 0x708338 / 0x708310 (0x2E0B40), then clears gp-0x73BC. v0 is what the last
// call left. 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x2E3F30 starts with eight
// dead instructions of the functions before.
#include "ps2x_decomp.h"
namespace fn_002e3f50 {
PS2X_DECOMP(0x2E3F50, ShutDownSoundBanks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const uint32_t gp = reg(ctx, 28);
    setReg(ctx, 2, 1);
    g.st32(gp - 0x6F94u, 1);
    setReg(ctx, 4, 0x708388u);
    call(rdram, ctx, runtime, 0x2E37C0u);
    for (const uint32_t pool : {0x708360u, 0x708338u, 0x708310u})
    {
        setReg(ctx, 4, pool);
        call(rdram, ctx, runtime, 0x2E0B40u);
    }
    g.st32(gp - 0x73BCu, 0);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002e3f50

// ===== 0x2E3FA0 RunAllUntilFail2E3FA0 (was 002e3fa0_RunAllUntilFail2E3FA0.cpp) =====
// 0x2E3FA0 RunAllUntilFail2E3FA0 (fns, count): calls fns[0 .. count-1] in turn with no arguments set; returns 0 as soon as one returns
// 0, else 1 (the same code as 0x2DB068)
#include "decomp_d.h"
namespace fn_002e3fa0 {
PS2X_DECOMP(0x2E3FA0, RunAllUntilFail2E3FA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fns = arg(ctx, 0), count = arg(ctx, 1);
    for (uint32_t i = 0; i < count; ++i)
    {
        // each function gets the registers as they are (a0 = the list only for the first one)
        if (jal(rdram, ctx, runtime, g.ld32(fns + i * 4)) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    ret(ctx, 1);
}
} // namespace fn_002e3fa0

// ===== 0x2E4018 FindInTree (was 002e4018_FindInTree.cpp) =====
// 0x2E4018 FindInTree (node, &found, test, data, self): searches the tree under node (or the root at gp-0x6F98) for an entry that
// test(root, entry, data) accepts (returns 1): with self = 1 node itself is tried first; then each child (ring at +0x10,
// links 0x18 into the entry) and, depth first, its own children; returns the entry (0 when none) and sets found
// (when given) to node for a direct hit (the top node for a child hit; 0 when none)
#include "decomp_d.h"
namespace fn_002e4018 {
PS2X_DECOMP(0x2E4018, FindInTree, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint64_t found64 = reg64(ctx, 5), test64 = reg64(ctx, 6), data64 = reg64(ctx, 7), self = reg64(ctx, 8);
    const uint32_t found = static_cast<uint32_t>(found64);
    const uint64_t node64 = reg64(ctx, 4) != 0 ? reg64(ctx, 4) : static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x6BB070u - 0x6F98u))));
    const uint32_t node = static_cast<uint32_t>(node64);
    if (self == 1)
    {
        setReg64(ctx, 4, node64);
        setReg64(ctx, 5, node64);
        setReg64(ctx, 6, data64);
        jal(rdram, ctx, runtime, static_cast<uint32_t>(test64));
        if (reg64(ctx, 2) == 1)
        {
            if (found != 0)
                g.st32(found, node);
            setReg64(ctx, 2, node64);
            retVoid(ctx);
            return;
        }
    }
    const uint32_t head = node + 0x10;
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        const uint32_t entry = link - 0x18;
        setReg64(ctx, 4, node64);
        setReg(ctx, 5, entry);
        setReg64(ctx, 6, data64);
        jal(rdram, ctx, runtime, static_cast<uint32_t>(test64));
        if (reg64(ctx, 2) == 1)
        {
            if (found != 0)
                g.st32(found, node);
            ret(ctx, entry);
            return;
        }
        setReg(ctx, 4, entry);
        setReg64(ctx, 5, found64);
        setReg64(ctx, 6, test64);
        setReg64(ctx, 7, data64);
        setReg(ctx, 8, 0);
        jal(rdram, ctx, runtime, 0x2E4018u);
        if (reg64(ctx, 2) != 0)
        {
            retVoid(ctx);
            return;
        }
    }
    if (found != 0)
        g.st32(found, 0);
    ret(ctx, 0);
}
} // namespace fn_002e4018

// ===== 0x2E4130 AllocSoundVoices (was 002e4130_AllocSoundVoices.cpp) =====
// 0x2E4130 AllocSoundVoices (s, owner, fixed): unless s already has its voices (+0x48; then 0): with fewer than 2 (+0x46) it just marks
// +0x48 = 1; else +0x48 = a pool of +0x46 voices of 1 << (s->+0x40 >> 28) bytes, from 0x2E09C0(owner, n, size, 1, t0 = 0,
// t1 = 0x30809) (flag 0x40) when fixed, else 0x2E1160(owner, n, size, 1, t0 = 0, t1 = 0x30000) (flag 0x80); returns s
// when +0x48 is set, else 0
#include "decomp_d.h"
namespace fn_002e4130 {
PS2X_DECOMP(0x2E4130, AllocSoundVoices, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4), owner = reg64(ctx, 5);
    const uint32_t s = static_cast<uint32_t>(s64);
    if (g.ld32(s + 0x48) != 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld16(s + 0x46) < 2)
        g.st32(s + 0x48, 1);
    else
    {
        const bool fixed = reg64(ctx, 6) != 0;
        setReg64(ctx, 4, owner);
        setReg(ctx, 5, g.ld16(s + 0x46));
        setReg(ctx, 6, 1u << (g.ld32(s + 0x40) >> 28));
        setReg(ctx, 7, 1);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, fixed ? 0x30809u : 0x30000u);
        const uint32_t pool = jal(rdram, ctx, runtime, fixed ? 0x2E09C0u : 0x2E1160u);
        const uint32_t flags = g.ld32(s + 0xC);
        g.st32(s + 0x48, pool);
        g.st32(s + 0xC, flags | (fixed ? 0x40u : 0x80u));
    }
    setReg64(ctx, 2, g.ld32(s + 0x48) != 0 ? s64 : 0);
    retVoid(ctx);
}
} // namespace fn_002e4130

// ===== 0x2E41F8 AllocFromSource (was 002e41f8_AllocFromSource.cpp) =====
// 0x2E41F8 AllocFromSource (obj, size): by the flags at obj->+0xC: bit 6 = 0x2E0600(obj->+0x48, obj->+0x58, size), bit 7 =
// 0x2E12F0(obj->+0x48, size), else 0x2DC1D8(size, obj->+0x58); returns its v0
#include "decomp_d.h"
namespace fn_002e41f8 {
PS2X_DECOMP(0x2E41F8, AllocFromSource, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), size = arg(ctx, 1);
    const uint32_t flags = g.ld32(obj + 0xC);
    if (flags & 0x40u)
        jal(rdram, ctx, runtime, 0x2E0600u, {g.ld32(obj + 0x48), g.ld32(obj + 0x58), size});
    else if (flags & 0x80u)
        jal(rdram, ctx, runtime, 0x2E12F0u, {g.ld32(obj + 0x48), size, size});
    else
        jal(rdram, ctx, runtime, 0x2DC1D8u, {size, g.ld32(obj + 0x58), size});
    retVoid(ctx);
}
} // namespace fn_002e41f8

// ===== 0x2E4258 FreeVoiceData (was 002e4258_FreeVoiceData.cpp) =====
// 0x2E4258 FreeVoiceData (v, cb, arg): the data block of v is v->-4 (flag 8 of +0x1C), the word at v + 0x2DA800(type, flags & 7, &tmp)
// (flag 0x10) or v itself; when the type (v->+0) has a pool (+0x48) and there is no callback (or flag 0x20 is clear), the block
// goes back by the type's flags (+0xC): 0x40 0x2E07A8(pool, block), 0x80 0x2E13C0(pool, block), else 0x2DC200(block);
// otherwise cb(block, arg) when given
#include "decomp_d.h"
namespace fn_002e4258 {
PS2X_DECOMP(0x2E4258, FreeVoiceData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t v64 = reg64(ctx, 4), cb = reg64(ctx, 5), cbArg = reg64(ctx, 6);
    const uint32_t v = static_cast<uint32_t>(v64);
    Frame frame(ctx, 0x70);
    const uint32_t flags = g.ld32(v + 0x1C);
    const uint32_t type = g.ld32(v);
    uint64_t block = v64;
    uint64_t left = 0; // what v0 holds if nothing is called
    setReg(ctx, 5, (flags & 8) != 0 ? flags : flags & 7); // a1 holds the flags (masked unless flag 8)
    if ((flags & 8) != 0)
    {
        block = sext(g.ld32(v - 4));
        left = flags & 8;
    }
    else if ((flags & 0x10) != 0)
    {
        const uint32_t off = jal(rdram, ctx, runtime, 0x2DA800u, {type, flags & 7, frame.at(0)});
        left = sext(v + off);
        block = sext(g.ld32(v + off));
    }
    const uint32_t pool = g.ld32(type + 0x48);
    if (pool != 0 && (cb == 0 || (g.ld32(v + 0x1C) & 0x20) == 0))
    {
        const uint32_t kind = g.ld32(type + 0xC);
        if ((kind & 0x40) != 0)
        {
            setReg64(ctx, 5, block);
            jal(rdram, ctx, runtime, 0x2E07A8u, {pool});
        }
        else if ((kind & 0x80) != 0)
        {
            setReg64(ctx, 5, block);
            jal(rdram, ctx, runtime, 0x2E13C0u, {pool});
        }
        else
        {
            setReg64(ctx, 4, block);
            jal(rdram, ctx, runtime, 0x2DC200u);
        }
        retVoid(ctx);
        return;
    }
    if (cb != 0)
    {
        setReg64(ctx, 4, block);
        setReg64(ctx, 5, cbArg);
        jal(rdram, ctx, runtime, static_cast<uint32_t>(cb));
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 2, left);
    retVoid(ctx);
}
} // namespace fn_002e4258

// ===== 0x2E4360 DetachSoundObject (was 002e4360_DetachSoundObject.cpp) =====
// 0x2E4360 DetachSoundObject (s): 0x2E43F8(s) and 0x2DF5D8(s); then by the flags +0xC: 8 without 0x20 puts s->+0x50 back on the pool
// 0x708360 (0x2E07A8), 4 without 0x10 puts s->+0x4C back on 0x708338, and 2 puts s itself back on 0x708310
#include "decomp_d.h"
namespace fn_002e4360 {
PS2X_DECOMP(0x2E4360, DetachSoundObject, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    jal(rdram, ctx, runtime, 0x2E43F8u);
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x2DF5D8u);
    uint32_t flags = g.ld32(s + 0xC);
    if ((flags & 8) != 0 && (flags & 0x20) == 0)
    {
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708360u, g.ld32(s + 0x50)});
        flags = g.ld32(s + 0xC);
    }
    if ((flags & 4) != 0 && (flags & 0x10) == 0)
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708338u, g.ld32(s + 0x4C)});
    setReg64(ctx, 5, s64);
    if ((g.ld32(s + 0xC) & 2) != 0)
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708310u});
    else
        setReg(ctx, 2, 0); // v0 is left holding the clear bit (the function returns nothing)
    retVoid(ctx);
}
} // namespace fn_002e4360

// ===== 0x2E43F8 ReleaseSoundTypeVoices (was 002e43f8_ReleaseSoundTypeVoices.cpp) =====
// 0x2E43F8 ReleaseSoundTypeVoices (s): with flag 4 of +0xC: 0x2DF5D8 on each of the voices of b = s->+0x4C (b->+0xC of 0x18 bytes at +0x10,
// then b->+0xE at +0x14, last first); the +0x10 block is freed with 0x2DC200 unless flag 1; both pointers are cleared;
// returns s
#include "decomp_d.h"
namespace fn_002e43f8 {
PS2X_DECOMP(0x2E43F8, ReleaseSoundTypeVoices, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    if ((g.ld32(s + 0xC) & 4) == 0)
    {
        setReg64(ctx, 2, s64);
        retVoid(ctx);
        return;
    }
    for (uint32_t list = 0; list < 2; ++list)
    {
        const uint32_t b = g.ld32(s + 0x4C);
        uint32_t n = g.ld16(b + 0xC + list * 2);
        const uint32_t voices = g.ld32(b + 0x10 + list * 4);
        while (n != 0)
        {
            n = (n - 1) & 0xFFFF;
            jal(rdram, ctx, runtime, 0x2DF5D8u, {n * 0x18 + voices});
        }
    }
    if ((g.ld32(s + 0xC) & 1) == 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {g.ld32(g.ld32(s + 0x4C) + 0x10)});
    g.st32(g.ld32(s + 0x4C) + 0x10, 0);
    g.st32(g.ld32(s + 0x4C) + 0x14, 0);
    setReg64(ctx, 2, s64);
    retVoid(ctx);
}
} // namespace fn_002e43f8

// ===== 0x2E44D8 IsNotEqual2DF450 (was 002e44d8_IsNotEqual2DF450.cpp) =====
// 0x2E44D8 IsNotEqual2DF450 (unused, &a, b): 1 if 0x2DF450(*a, b) returns 0, else 0
#include "decomp_d.h"
namespace fn_002e44d8 {
PS2X_DECOMP(0x2E44D8, IsNotEqual2DF450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(arg(ctx, 1)), arg(ctx, 2)}) == 0 ? 1u : 0u);
}
} // namespace fn_002e44d8

// ===== 0x2E4508 ReturnA0_2E4508 (was 002e4508_ReturnA0_2E4508.cpp) =====
// 0x2E4508 ReturnA0_2E4508(a0): returns a0 (the whole register). The instructions before it are dead.
#include "ps2x_decomp.h"
namespace fn_002e4508 {
PS2X_DECOMP(0x2E4508, ReturnA0_2E4508, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002e4508

// ===== 0x2E4510 PlanSoundConversion (was 002e4510_PlanSoundConversion.cpp) =====
// 0x2E4510 PlanSoundConversion(fromFormat, fromKey, toFormat, toKey, chain, path, maxSteps, depth; stack: best):
// finds the shortest chain of converters (the 51-entry table at 0x685518, 8 bytes each; *entry = {from format +0,
// to format +4, flags +8 (bit 0: any key)}) from one sound format to another, depth first, never using an entry twice
// (path[0..depth) holds the entries tried so far) and going no deeper than maxSteps or the best depth found yet.
// At depth 0 it first looks in the five-entry cache at 0x7083E8 (0x4C each: from description +0, to description +0x1C,
// count +0x38, entries +0x3C; matched with SameRecord2DDAC0 0x2DDAC0 against descriptions made by 0x2DDC80 in the
// frame), then for a single entry that does it (returns 1). A found chain is copied to *chain (0x1D7F70); at depth
// 0 it is also put in the cache (round robin at gp-0x73B4). Returns the chain's length: at depth 0 the best depth + 1,
// deeper the depth that reached the target (or 1 at depth 0 itself), or 0 when there is none.
// The recursion runs this body directly (nested frames save the game's s0-s7 / fp, ra 0x2E478C).
// 0x100-byte frame: best for the nested call +0, from description +0x10, to description +0x30, fromFormat +0x50,
// fromKey +0x54, maxSteps +0x58, ra +0x60, fp +0x70, s7..s0 +0x80..+0xF0; best is the caller's +0 (+0x100).
#include "ps2x_decomp.h"
namespace fn_002e4510 {
static void planSoundConversion(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t toFormat = reg64(ctx, 6), toKey = reg64(ctx, 7), chain = reg64(ctx, 8), path = reg64(ctx, 9);
    uint64_t depth = reg64(ctx, 11); // s2
    const uint64_t maxSteps = reg64(ctx, 10);
    Frame f(ctx, 0x100);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x60u, ra);
    g.st32(sp + 0x58u, static_cast<uint32_t>(maxSteps));
    g.st32(sp + 0x50u, reg(ctx, 4));
    g.st32(sp + 0x54u, reg(ctx, 5));
    uint64_t best = sext(g.ld32(sp + 0x100u)); // s3
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto makeDesc = [&](uint64_t format, uint32_t desc) {
        setReg64(ctx, 4, format);
        setReg(ctx, 5, desc);
        setReg(ctx, 6, 1);
        fn(0x2DDC80u);
    };
    constexpr uint32_t kTable = 0x685518u, kCache = 0x7083E8u, kCacheSize = 0x4Cu;
    const uint32_t chainAt = static_cast<uint32_t>(chain), pathAt = static_cast<uint32_t>(path);

    if (depth == maxSteps)
        return finish(0);
    if (depth == 0)
    {
        // the cache
        makeDesc(sext(g.ld32(sp + 0x50u)), sp + 0x10u);
        g.st32(sp + 0x10u, g.ld32(sp + 0x54u));
        makeDesc(toFormat, sp + 0x30u);
        g.st32(sp + 0x30u, static_cast<uint32_t>(toKey));
        for (uint32_t i = 0; i < 5; ++i)
        {
            const uint32_t entry = kCache + i * kCacheSize;
            if (g.ld32(entry + 0x38u) == 0)
                continue;
            setReg(ctx, 4, sp + 0x10u);
            setReg(ctx, 5, entry);
            if (fn(0x2DDAC0u) == 0)
                continue;
            setReg(ctx, 4, sp + 0x30u);
            setReg(ctx, 5, entry + 0x1Cu);
            if (fn(0x2DDAC0u) == 0)
                continue;
            for (uint32_t k = 0; k < g.ld32(entry + 0x38u); ++k)
                g.st32(chainAt + k * 4u, g.ld32(entry + 0x3Cu + k * 4u));
            return finish(sext(g.ld32(entry + 0x38u)));
        }
        // a single converter
        for (uint32_t i = 0; i < 0x33u; ++i)
        {
            const uint32_t entry = kTable + i * 8u, conv = g.ld32(entry);
            if (g.ld32(sp + 0x50u) != g.ld32(conv) || toFormat != sext(g.ld32(conv + 4u)))
                continue;
            if (sext(g.ld32(sp + 0x54u)) == toKey || (g.ld32(conv + 8u) & 1u))
            {
                g.st32(chainAt, entry);
                return finish(1);
            }
        }
    }
    // depth first
    const uint32_t slot = static_cast<uint32_t>(depth) * 4u + pathAt; // s1
    for (uint32_t i = 0; i < 0x33u; ++i)
    {
        const uint32_t entry = kTable + i * 8u; // s0
        if (g.ld32(g.ld32(entry)) != g.ld32(sp + 0x50u))
            continue;
        bool unused = true;
        for (uint64_t k = 0; k < depth; ++k)
            if (g.ld32(pathAt + static_cast<uint32_t>(k) * 4u) == entry)
            {
                unused = false;
                break;
            }
        if (!unused)
            continue;
        const uint32_t conv = g.ld32(entry);
        const uint64_t fromKey = sext(g.ld32(sp + 0x54u));
        if (toFormat == sext(g.ld32(conv + 4u)) && (fromKey == toKey || (g.ld32(conv + 8u) & 1u)))
        {
            g.st32(slot, entry);
            setReg64(ctx, 4, chain);
            setReg64(ctx, 5, path);
            setReg(ctx, 6, (static_cast<uint32_t>(depth) + 1u) << 2);
            fn(0x1D7F70u);
            return finish(depth != 0 ? depth : 1u);
        }
        g.st32(slot, entry);
        if (depth == best)
            return finish(0);
        // one step further
        depth = sext(static_cast<uint32_t>(depth) + 1u);
        g.st32(sp, static_cast<uint32_t>(best));
        setReg(ctx, 4, g.ld32(conv + 4u));
        setReg64(ctx, 5, (g.ld32(conv + 8u) & 1u) ? toKey : fromKey);
        setReg64(ctx, 6, toFormat);
        setReg64(ctx, 7, toKey);
        setReg64(ctx, 8, chain);
        setReg64(ctx, 9, path);
        setReg(ctx, 10, g.ld32(sp + 0x58u));
        setReg64(ctx, 11, depth);
        // the game's s0-s7 / fp, as the nested frame saves them
        setReg(ctx, 16, entry);
        setReg(ctx, 17, slot + 4u);
        setReg64(ctx, 18, depth);
        setReg64(ctx, 19, best);
        setReg(ctx, 20, i);
        setReg64(ctx, 21, path);
        setReg64(ctx, 22, toKey);
        setReg64(ctx, 23, toFormat);
        setReg64(ctx, 30, chain);
        setReg(ctx, 31, 0x2E478Cu); // the jal's return address
        planSoundConversion(rdram, ctx, runtime);
        if (const uint64_t got = reg64(ctx, 2); got != 0)
            best = got;
        depth = sext(static_cast<uint32_t>(depth) - 1u);
    }
    if (best == ~0ull)
        return finish(0);
    if (depth != 0)
        return finish(best);
    // into the cache
    const uint32_t entry = kCache + g.ld32(reg(ctx, 28) - 0x73B4u) * kCacheSize;
    best = sext(static_cast<uint32_t>(best) + 1u);
    makeDesc(sext(g.ld32(sp + 0x50u)), entry);
    makeDesc(toFormat, entry + 0x1Cu);
    g.st32(entry + 0x1Cu, static_cast<uint32_t>(toKey));
    g.st32(entry, g.ld32(sp + 0x54u));
    g.st32(entry + 0x38u, static_cast<uint32_t>(best));
    for (uint64_t k = 0; k < best; ++k)
        g.st32(entry + 0x3Cu + static_cast<uint32_t>(k) * 4u, g.ld32(chainAt + static_cast<uint32_t>(k) * 4u));
    const uint32_t next = g.ld32(reg(ctx, 28) - 0x73B4u) + 1u;
    g.st32(reg(ctx, 28) - 0x73B4u, next == 5u ? 0u : next);
    finish(best);
}

PS2X_DECOMP(0x2E4510, PlanSoundConversion, ps2x_decomp::Calls)
{
    planSoundConversion(rdram, ctx, runtime);
}
} // namespace fn_002e4510

// ===== 0x2E4898 ConvertSoundData (was 002e4898_ConvertSoundData.cpp) =====
// 0x2E4898 ConvertSoundData(from, data, to, size, outSize): converts sound data from one description to another.
// When SameRecord2DDAC0 0x2DDAC0 says they match, nothing is done: *outSize = size and from's +8 is returned.
// Else the formats are looked up in the 51-entry converter table at 0x685518 (8 bytes each; *entry = {from key +0,
// to key +4}, matched by 0x2DDD08), a chain of up to four converters is planned (0x2E4510(from format, from +0,
// to format, to +0, chain, scratch, 4, 0) into the frame +0x10, -1 at +0) and run one after another: each step's
// description (a copy of the current one, its +0 the step's own when the step's format +8 bit 0 says so, else the
// current one's; 0x2DDC80(format +4, desc, 1)) is filled in by the step's +4 handler(current desc, data, size, step
// desc, 0, &outSize) and becomes the current one. Returns the last step's result (0 when one fails), and stores
// the last size into *outSize. With no chain the game returns, and stores, what its frame +0x58 / +0x70 happen to
// hold.
// 0x120-byte frame: -1 +0, the chain +0x10, scratch +0x20, current desc +0x30, step desc +0x50 (its result +0x58),
// outSize +0x70, data +0x74, ra +0x80, fp +0x90, s7..s0 +0xA0..+0x110.
#include "ps2x_decomp.h"
namespace fn_002e4898 {
PS2X_DECOMP(0x2E4898, ConvertSoundData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4), to = reg(ctx, 6);
    const uint64_t from64 = reg64(ctx, 4), to64 = reg64(ctx, 6);
    uint64_t size = reg64(ctx, 7);
    const uint32_t outSize = reg(ctx, 8);
    Frame f(ctx, 0x120);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0x110, 0x100, 0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x80u, ra);
    g.st32(sp + 0x74u, reg(ctx, 5));
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const uint32_t kTable = 0x685518u;

    setReg64(ctx, 4, from64);
    setReg64(ctx, 5, to64);
    if (fn(0x2DDAC0u) != 0)
    {
        if (outSize != 0)
            g.st32(outSize, static_cast<uint32_t>(size));
        return finish(sext(g.ld32(from + 8u)));
    }
    // the two formats
    const auto findFormat = [&](uint32_t keyOffset, uint64_t desc) -> uint32_t {
        for (uint32_t i = 0; i < 0x33u; ++i)
        {
            const uint32_t entry = kTable + i * 8u;
            setReg(ctx, 4, g.ld32(g.ld32(entry) + keyOffset));
            setReg64(ctx, 5, desc);
            if (fn(0x2DDD08u) != 0)
                return g.ld32(g.ld32(entry) + keyOffset);
        }
        return 0;
    };
    const uint32_t fromFormat = findFormat(0, from64); // s6
    const uint32_t toFormat = findFormat(4, to64);
    g.st32(sp, 0xFFFFFFFFu);
    setReg(ctx, 4, fromFormat);
    setReg(ctx, 5, g.ld32(from));
    setReg(ctx, 6, toFormat);
    setReg(ctx, 7, g.ld32(to));
    setReg(ctx, 8, sp + 0x10u);
    setReg(ctx, 9, sp + 0x20u);
    setReg(ctx, 10, 4);
    setReg(ctx, 11, 0);
    const uint64_t steps = fn(0x2E4510u); // s2
    // the current description: a copy of from's (loads first, as the game's ldl / ldr)
    uint8_t bytes[0x1C];
    for (uint32_t k = 0; k < 0x1Cu; ++k)
        bytes[k] = static_cast<uint8_t>(g.ld8(from + k));
    for (uint32_t k = 0; k < 0x1Cu; ++k)
        g.st8(sp + 0x30u + k, bytes[k]);
    for (uint32_t i = 0; i < steps; ++i)
    {
        const uint32_t step = g.ld32(sp + 0x10u + i * 4u);
        setReg(ctx, 4, g.ld32(g.ld32(step) + 4u));
        setReg(ctx, 5, sp + 0x50u);
        setReg(ctx, 6, 1);
        fn(0x2DDC80u);
        const uint32_t format = g.ld32(g.ld32(sp + 0x10u + i * 4u));
        g.st32(sp + 0x50u, (g.ld32(format + 8u) & 1u) ? g.ld32(to) : g.ld32(sp + 0x30u));
        setReg(ctx, 4, sp + 0x30u);
        setReg(ctx, 5, g.ld32(sp + 0x74u));
        setReg64(ctx, 6, size);
        setReg(ctx, 7, sp + 0x50u);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, sp + 0x70u);
        const uint64_t result = fn(g.ld32(g.ld32(sp + 0x10u + i * 4u) + 4u));
        g.st32(sp + 0x58u, static_cast<uint32_t>(result));
        if (result == 0)
            return finish(0);
        // the step's description becomes the current one
        const uint64_t lo = g.ld64(sp + 0x50u), hi = g.ld64(sp + 0x58u), next = g.ld64(sp + 0x60u);
        const uint32_t last = g.ld32(sp + 0x68u);
        g.st64(sp + 0x30u, lo);
        g.st64(sp + 0x38u, hi);
        g.st64(sp + 0x40u, next);
        g.st32(sp + 0x48u, last);
        size = sext(g.ld32(sp + 0x70u));
    }
    if (outSize != 0)
        g.st32(outSize, g.ld32(sp + 0x70u));
    finish(sext(g.ld32(sp + 0x58u)));
}
} // namespace fn_002e4898

// ===== 0x2E4AE8 ConvertSoundBuffer (was 002e4ae8_ConvertSoundBuffer.cpp) =====
// 0x2E4AE8 ConvertSoundBuffer(from, data, size, to, out): converts a whole buffer of sound data from one description
// to another into out. When SameRecord2DDAC0 0x2DDAC0 says they match, it is a plain copy (0x1D7F70) of from's +8
// bytes, which is returned. Else the formats are found in the converter table 0x685518 (as ConvertSoundData 0x2E4898
// does), a chain of up to four steps planned (PlanSoundConversion 0x2E4510) and the data copied into a work buffer
// (CallAllocHook2 0x2DC230(from +8, 1, 0x10806)). Each step is asked first for the size it needs (its +4
// handler(current desc, data, size, step desc, 0, &outSize)), a second buffer grown to that (freed 0x2DC200 and
// allocated again), and then run (handler(current desc, buffer, 0, step desc, second buffer, 0)), which must give
// that size. The step's description takes to's +0 when the step's format +8 bit 0 says so, its data range +0x10 /
// +0x14 from to (written back into to after the last step, else released 0x2DDDA0 when to had none), and becomes the
// current one, and the two buffers swap. The result is copied to out, both buffers freed, and its size returned (0
// on any failure).
// 0x130-byte frame: -1 +0, the chain +0x10, scratch +0x20, current desc +0x30, step desc +0x50 (its size +0x58,
// range +0x60), outSize +0x70, data +0x74, size +0x78, out +0x7C, steps +0x80, first buffer size +0x84, ra +0x90,
// fp +0xA0, s7..s0 +0xB0..+0x120.
#include "ps2x_decomp.h"
namespace fn_002e4ae8 {
PS2X_DECOMP(0x2E4AE8, ConvertSoundBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4), to = reg(ctx, 7);
    const uint64_t from64 = reg64(ctx, 4), to64 = reg64(ctx, 7);
    Frame f(ctx, 0x130);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0x120, 0x110, 0x100, 0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x90u, ra);
    g.st32(sp + 0x74u, reg(ctx, 5));
    g.st32(sp + 0x78u, reg(ctx, 6));
    g.st32(sp + 0x7Cu, reg(ctx, 8));
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto fn1 = [&](uint32_t target, uint64_t a0) { setReg64(ctx, 4, a0); return fn(target); };
    const auto copy = [&](uint32_t dst, uint64_t src, uint64_t n) {
        setReg(ctx, 4, dst);
        setReg64(ctx, 5, src);
        setReg64(ctx, 6, n);
        fn(0x1D7F70u);
    };
    const auto alloc = [&](uint32_t size) {
        setReg(ctx, 4, size);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, 0x10806u);
        return fn(0x2DC230u);
    };
    const uint32_t kTable = 0x685518u;

    setReg64(ctx, 4, from64);
    setReg64(ctx, 5, to64);
    if (fn(0x2DDAC0u) != 0)
    {
        copy(g.ld32(sp + 0x7Cu), sext(g.ld32(sp + 0x74u)), sext(g.ld32(from + 8u)));
        return finish(sext(g.ld32(from + 8u)));
    }
    const auto findFormat = [&](uint32_t keyOffset, uint64_t desc) -> uint32_t {
        for (uint32_t i = 0; i < 0x33u; ++i)
        {
            const uint32_t entry = kTable + i * 8u;
            setReg(ctx, 4, g.ld32(g.ld32(entry) + keyOffset));
            setReg64(ctx, 5, desc);
            if (fn(0x2DDD08u) != 0)
                return g.ld32(g.ld32(entry) + keyOffset);
        }
        return 0;
    };
    const uint32_t fromFormat = findFormat(0, from64);
    const uint32_t toFormat = findFormat(4, to64);
    g.st32(sp, 0xFFFFFFFFu);
    setReg(ctx, 4, fromFormat);
    setReg(ctx, 5, g.ld32(from));
    setReg(ctx, 6, toFormat);
    setReg(ctx, 7, g.ld32(to));
    setReg(ctx, 8, sp + 0x10u);
    setReg(ctx, 9, sp + 0x20u);
    setReg(ctx, 10, 4);
    setReg(ctx, 11, 0);
    g.st32(sp + 0x80u, static_cast<uint32_t>(fn(0x2E4510u)));
    // the current description (loads first, as the game's ldl / ldr) and an empty step description
    uint8_t bytes[0x1C];
    for (uint32_t k = 0; k < 0x1Cu; ++k)
        bytes[k] = static_cast<uint8_t>(g.ld8(from + k));
    for (uint32_t k = 0; k < 0x1Cu; ++k)
        g.st8(sp + 0x30u + k, bytes[k]);
    g.st32(sp + 0x50u, 0);
    g.st32(sp + 0x54u, 0);
    g.st32(sp + 0x58u, 0);
    g.st8(sp + 0x5Cu, 0);
    g.st8(sp + 0x5Du, 0);
    g.st8(sp + 0x68u, 0);
    g.st8(sp + 0x69u, 0);
    g.st32(sp + 0x60u, 0);
    g.st32(sp + 0x64u, 0);
    uint64_t work = alloc(g.ld32(from + 8u)); // s1
    if (work == 0)
        return finish(0);
    const uint64_t size = sext(g.ld32(from + 8u));
    g.st32(sp + 0x84u, static_cast<uint32_t>(size));
    copy(static_cast<uint32_t>(work), sext(g.ld32(sp + 0x74u)), size);
    uint64_t other = 0;         // s2
    uint64_t otherCapacity = 0; // fp
    for (uint32_t i = 0; i < g.ld32(sp + 0x80u); ++i)
    {
        const uint32_t chainAt = sp + 0x10u + i * 4u; // s3
        setReg(ctx, 4, g.ld32(g.ld32(g.ld32(chainAt)) + 4u));
        setReg(ctx, 5, sp + 0x50u);
        setReg(ctx, 6, 1);
        fn(0x2DDC80u);
        g.st32(sp + 0x50u, (g.ld32(g.ld32(g.ld32(chainAt)) + 8u) & 1u) ? g.ld32(to) : g.ld32(sp + 0x30u));
        // the size it needs
        setReg(ctx, 4, sp + 0x30u);
        setReg(ctx, 5, g.ld32(sp + 0x74u));
        setReg(ctx, 6, g.ld32(sp + 0x78u));
        setReg(ctx, 7, sp + 0x50u);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, sp + 0x70u);
        const uint64_t needed = fn(g.ld32(g.ld32(chainAt) + 4u));
        g.st32(sp + 0x58u, static_cast<uint32_t>(needed));
        if (otherCapacity < needed)
        {
            if (other != 0)
                fn1(0x2DC200u, other);
            other = alloc(g.ld32(sp + 0x58u));
            otherCapacity = sext(g.ld32(sp + 0x58u));
            if (other == 0)
            {
                if (work != 0)
                    fn1(0x2DC200u, work);
                return finish(0);
            }
        }
        // the step itself
        const uint32_t start = g.ld32(to + 0x10u), end = g.ld32(to + 0x14u);
        g.st32(sp + 0x60u, start);
        g.st32(sp + 0x64u, end);
        const bool noRange = start == 0; // s5
        const uint64_t expect = sext(g.ld32(sp + 0x58u));
        setReg(ctx, 4, sp + 0x30u);
        setReg64(ctx, 5, work);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, sp + 0x50u);
        setReg64(ctx, 8, other);
        setReg(ctx, 9, 0);
        if (fn(g.ld32(g.ld32(chainAt) + 4u)) != expect)
        {
            if (other != 0)
                fn1(0x2DC200u, other);
            if (work != 0)
                fn1(0x2DC200u, work);
            return finish(0);
        }
        if (i == g.ld32(sp + 0x80u) - 1u)
        {
            g.st32(to + 0x10u, g.ld32(sp + 0x60u));
            g.st32(to + 0x14u, g.ld32(sp + 0x64u));
        }
        else if (noRange)
        {
            setReg(ctx, 4, sp + 0x50u);
            setReg64(ctx, 5, work);
            fn(0x2DDDA0u);
        }
        // the step's description becomes the current one; the buffers swap
        const uint32_t last = g.ld32(sp + 0x68u);
        const uint64_t lo = g.ld64(sp + 0x50u), hi = g.ld64(sp + 0x58u), range = g.ld64(sp + 0x60u);
        const uint32_t capacity = g.ld32(sp + 0x84u), outSize = g.ld32(sp + 0x70u);
        std::swap(work, other);
        g.st32(sp + 0x48u, last);
        g.st32(sp + 0x84u, static_cast<uint32_t>(otherCapacity));
        g.st64(sp + 0x30u, lo);
        g.st64(sp + 0x38u, hi);
        otherCapacity = sext(capacity);
        g.st64(sp + 0x40u, range);
        g.st32(sp + 0x78u, outSize);
    }
    const uint64_t result = sext(g.ld32(sp + 0x58u));
    copy(g.ld32(sp + 0x7Cu), work, result);
    fn1(0x2DC200u, work);
    fn1(0x2DC200u, other);
    finish(result);
}
} // namespace fn_002e4ae8

// ===== 0x2E4EC8 ConvertedSoundSize (was 002e4ec8_ConvertedSoundSize.cpp) =====
// 0x2E4EC8 ConvertedSoundSize(from, size, to): how many bytes size bytes of from's sound data become in to's format.
// The whole of from (+8 bytes) scales by the sample size (+0xC bits) and channel (+0xD) ratios and the rate (+0)
// ratio, rounded up to whole samples of to (+0xC / 8 bytes); size gets its share of that. A share that is not whole
// samples is rounded: (share - half a sample) / sample size * sample size. Unsigned words go to floats as the
// compiler does it (halved with the low bit kept, then doubled when the top bit is set); a sample size of 0 with a
// part sample stops the game (break 7); here the share is kept. Leaves f0 = the share before rounding.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002e4ec8 {
PS2X_DECOMP(0x2E4EC8, ConvertedSoundSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4), size = reg(ctx, 5), to = reg(ctx, 6);
    const auto unsignedToFloat = [](uint32_t x) {
        if (static_cast<int32_t>(x) >= 0)
            return cvtsw(static_cast<int32_t>(x));
        const float half = cvtsw(static_cast<int32_t>((x >> 1) | (x & 1u)));
        return add_s(half, half);
    };
    const uint32_t sample = g.ld8(to + 0xCu) >> 3; // a3
    const float total = unsignedToFloat(g.ld32(from + 8u));
    const float bits = div_s(cvtsw(static_cast<int32_t>(g.ld8(to + 0xCu))), cvtsw(static_cast<int32_t>(g.ld8(from + 0xCu))));
    const float channels = div_s(cvtsw(static_cast<int32_t>(g.ld8(to + 0xDu))), cvtsw(static_cast<int32_t>(g.ld8(from + 0xDu))));
    const float format = mul_s(bits, channels);
    const float rate = div_s(unsignedToFloat(g.ld32(to)), unsignedToFloat(g.ld32(from)));
    const int32_t converted = cvtws(mul_s(total, mul_s(format, rate)));
    const uint32_t whole = (static_cast<uint32_t>(converted) - 1u + sample) & ~(sample - 1u);
    const uint32_t again = static_cast<uint32_t>(cvtws(unsignedToFloat(whole)));
    const float ratio = div_s(unsignedToFloat(again), unsignedToFloat(g.ld32(from + 8u)));
    ctx->f[0] = mul_s(unsignedToFloat(size), ratio);
    uint32_t share = static_cast<uint32_t>(cvtws(ctx->f[0]));
    if ((share & (sample - 1u)) != 0)
    {
        if (sample != 0) // (with none the game stops at a break 7; this keeps the share as it is)
            share = (share - (sample >> 1)) / sample * sample;
    }
    setReg(ctx, 2, share);
    retVoid(ctx);
}
} // namespace fn_002e4ec8

// ===== 0x2E50D0 ConvertPcmChannels (was 002e50d0_ConvertPcmChannels.cpp) =====
// 0x2E50D0 ConvertPcmChannels(from, data, start, to, out, startOut): converts PCM sound data from the format
// from (+0 rate, +8 size, +0xC bits, +0xD channels, +0x18 bit 0 unsigned) to the format to.
// startOut (or a word in the frame when it is 0) gets 0x2E4EC8(from, start, to), where the output starts.
// The result is the converted size: size * (to bits / from bits) * (to channels / from channels) *
// (to rate / from rate) as a float, truncated, rounded up to whole to samples ((n - 1 + b) & -b, b = to bits / 8)
// and passed through a float once more. With an out buffer (out + startOut not 0) the samples from data + start on
// are converted: mono to stereo copies each sample twice, stereo to mono averages each pair (8- or 16-bit,
// signed or unsigned as +0x18 says), and anything else is a plain copy of size - start bytes (0x1D7F70).
// The count of samples is (size - start) / (from bits / 8); the loops step as the game's do.
// 0x80-byte frame: the startOut word +0, ra +0x10, s5..s0 +0x20..+0x70.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ; and divu by 0 (from bits under 8) leaves lo all ones and
// the game's break 7 does not stop it, where the real EE traps (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002e50d0 {
PS2X_DECOMP(0x2E50D0, ConvertPcmChannels, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4);
    const uint32_t data = reg(ctx, 5);
    const uint32_t start = reg(ctx, 6);
    const uint32_t to = reg(ctx, 7);
    const uint32_t outArg = reg(ctx, 8);
    const uint32_t startOutArg = reg(ctx, 9);
    Frame f(ctx, 0x80);
    const uint32_t sp = f.at(0);
    uint64_t saved[12]; // s0-s5
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[6] = {0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0..s5
    for (int i = 0; i < 6; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t startOut = startOutArg != 0 ? startOutArg : sp;
    setReg(ctx, 19, from);
    setReg(ctx, 18, data);
    setReg(ctx, 16, start);
    setReg(ctx, 20, to);
    setReg(ctx, 21, startOut);
    setReg(ctx, 17, outArg);

    setReg(ctx, 5, start);
    setReg(ctx, 6, to);
    call(rdram, ctx, runtime, 0x2E4EC8u);
    const uint32_t samples = data + start;
    setReg(ctx, 18, samples);
    g.st32(startOut, reg(ctx, 2));

    const auto ufloat = [](uint32_t v) {
        if (static_cast<int32_t>(v) >= 0)
            return cvtsw(static_cast<int32_t>(v));
        const float h = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1u)));
        return add_s(h, h);
    };
    const uint32_t size = g.ld32(from + 8u);
    const uint32_t bytesLeft = size - start;
    const uint32_t toBytes = g.ld8(to + 0xCu) >> 3;
    const float sizeF = ufloat(size);
    const float fromBitsF = cvtsw(g.ld8(from + 0xCu));
    const float fromChF = cvtsw(g.ld8(from + 0xDu));
    const float bitsRatio = div_s(cvtsw(g.ld8(to + 0xCu)), fromBitsF);
    const float chRatio = div_s(cvtsw(g.ld8(to + 0xDu)), fromChF);
    const float formatRatio = mul_s(bitsRatio, chRatio);
    const float toRateF = ufloat(g.ld32(to));
    const float rateRatio = div_s(toRateF, ufloat(g.ld32(from)));
    const int32_t truncated = cvtws(mul_s(sizeF, mul_s(formatRatio, rateRatio)));
    const uint32_t rounded = (static_cast<uint32_t>(truncated) - 1u + toBytes) & (0u - toBytes);
    const float roundedF = ufloat(rounded);
    const int32_t result = cvtws(roundedF);
    setReg(ctx, 16, static_cast<uint32_t>(result));
    ctx->f[0] = roundedF;
    ctx->f[2] = toRateF;
    ctx->f[3] = fromBitsF;
    ctx->f[4] = sizeF;
    std::memcpy(&ctx->f[1], &result, 4);

    const uint32_t fromBitsByte = g.ld8(from + 0xCu);
    const uint32_t fromBytes = fromBitsByte >> 3;
    const uint32_t count = fromBytes != 0 ? bytesLeft / fromBytes : 0xFFFFFFFFu;
    if (outArg != 0)
    {
        const uint32_t out = outArg + g.ld32(startOut);
        setReg(ctx, 17, out);
        if (out != 0)
        {
            const uint32_t fromCh = g.ld8(from + 0xDu);
            bool copy = true;
            if (fromCh == 1u && g.ld8(to + 0xDu) == 2u)
            {
                // Mono to stereo: each sample twice.
                copy = false;
                if (fromBitsByte == 8u)
                {
                    for (uint32_t i = 0; i < count; ++i)
                    {
                        g.st8(out + i * 2u, g.ld8(samples + i));
                        g.st8(out + i * 2u + 1u, g.ld8(samples + i));
                    }
                }
                else
                {
                    for (uint32_t i = 0; i < count; ++i)
                    {
                        g.st16(out + i * 4u, g.ld16(samples + i * 2u));
                        g.st16(out + i * 4u + 2u, g.ld16(samples + i * 2u));
                    }
                }
            }
            else if (fromCh == 2u && g.ld8(to + 0xDu) == 1u)
            {
                // Stereo to mono: the average of each pair.
                copy = false;
                const bool isUnsigned = (g.ld8(from + 0x18u) & 1u) != 0;
                if (fromBitsByte == 8u)
                {
                    if (isUnsigned)
                    {
                        if (count != 0)
                        {
                            uint32_t i = 0, o = 0;
                            do
                            {
                                const uint32_t a = g.ld8(samples + i), b = g.ld8(samples + i + 1u);
                                g.st8(out + o, static_cast<uint8_t>((b + a) >> 1));
                                i += 2u;
                                ++o;
                            } while (i < count);
                        }
                    }
                    else if (count != 0)
                    {
                        uint32_t i = 0, o = 0;
                        do
                        {
                            const int32_t a = static_cast<int8_t>(g.ld8(samples + o * 2u));
                            const int32_t b = static_cast<int8_t>(g.ld8(samples + o * 2u + 1u));
                            const int32_t sum = static_cast<int16_t>(a + b);
                            g.st8(out + o, static_cast<uint8_t>((sum + (sum < 0 ? 1 : 0)) >> 1));
                            i += 2u;
                            ++o;
                        } while (i < count);
                    }
                }
                else
                {
                    if (isUnsigned)
                    {
                        if (count != 0)
                        {
                            uint32_t i = 0, o = 0;
                            do
                            {
                                const uint32_t a = g.ld16(samples + o * 4u), b = g.ld16(samples + o * 4u + 2u);
                                i += 2u;
                                g.st16(out + o * 2u, static_cast<uint16_t>((a + b) >> 1));
                                ++o;
                            } while (i < count);
                        }
                    }
                    else if (count != 0)
                    {
                        uint32_t i = 0, o = 0;
                        do
                        {
                            const int32_t a = static_cast<int16_t>(g.ld16(samples + o * 4u));
                            const int32_t b = static_cast<int16_t>(g.ld16(samples + o * 4u + 2u));
                            const int32_t sum = a + b;
                            i += 2u;
                            g.st16(out + o * 2u, static_cast<uint16_t>((sum + (sum < 0 ? 1 : 0)) >> 1));
                            ++o;
                        } while (i < count);
                    }
                }
            }
            if (copy)
            {
                setReg(ctx, 4, out);
                setReg(ctx, 5, samples);
                setReg(ctx, 6, bytesLeft);
                setReg(ctx, 7, fromBitsByte);
                setReg(ctx, 9, count);
                call(rdram, ctx, runtime, 0x1D7F70u);
            }
        }
    }
    setReg(ctx, 2, static_cast<uint32_t>(result));
    for (int i = 0; i < 6; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    retVoid(ctx);
}
} // namespace fn_002e50d0

// ===== 0x2E54E8 ResampleSoundData (was 002e54e8_ResampleSoundData.cpp) =====
// 0x2E54E8 ResampleSoundData(from, data, offset, to, out, outStart): converts sound data at data + offset from from's
// rate to to's. *outStart (or a word of the frame when none is given) gets where the piece starts in to's terms
// (ConvertedSoundSize 0x2E4EC8(from, offset, to)), and the whole converted size is worked out as that function does.
// Without out only the size is returned (that size - *outStart). With equal rates the data is copied (0x1D7F70) the
// whole converted size. Else (total - start) / sample bytes samples, whole frames of to's channels (+0xD) when there
// are two or more, are made by stepping through the input at from rate / to rate per frame: each output sample is
// the current input sample * the fraction + the previous output frame's input sample * (1 - fraction), stored as
// to's sample type (+0xC 8 or 16 bits, unsigned when bit 0 of +0x18 is set). When the position passes 1 it drops by
// 1 (while above 1) and the input moves on one frame each time. Returns the converted size, and leaves f0 as the
// game does.
// 0xD0-byte frame: the previous samples +0 (floats, one per channel), the current ones +0x18, the start +0x30,
// ra +0x40, s7..s0 +0x50..+0xC0. Many channels would run over the frame, in the game's order here too.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002e54e8 {
PS2X_DECOMP(0x2E54E8, ResampleSoundData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4), to = reg(ctx, 7);
    const uint32_t data = reg(ctx, 5) + reg(ctx, 6); // s4
    uint32_t out = reg(ctx, 8);                        // s3
    Frame f(ctx, 0xD0);
    const uint32_t sp = f.at(0);
    const uint32_t startAt = reg(ctx, 9) != 0 ? reg(ctx, 9) : sp + 0x30u; // s5
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    const int slotOf[8] = {0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x40u, ra);
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const auto unsignedToFloat = [](uint32_t x) {
        if (static_cast<int32_t>(x) >= 0)
            return cvtsw(static_cast<int32_t>(x));
        const float half = cvtsw(static_cast<int32_t>((x >> 1) | (x & 1u)));
        return add_s(half, half);
    };

    setReg64(ctx, 5, reg64(ctx, 6));
    setReg64(ctx, 6, reg64(ctx, 7));
    call(rdram, ctx, runtime, 0x2E4EC8u);
    g.st32(startAt, reg(ctx, 2));
    // the whole converted size, as 0x2E4EC8 works it out
    const uint32_t sampleBytes = g.ld8(to + 0xCu) >> 3;
    const float whole = unsignedToFloat(g.ld32(from + 8u));
    const uint32_t channels = g.ld8(to + 0xDu); // t8, s7
    const float bits = div_s(cvtsw(static_cast<int32_t>(g.ld8(to + 0xCu))), cvtsw(static_cast<int32_t>(g.ld8(from + 0xCu))));
    const float channelRatio = div_s(cvtsw(static_cast<int32_t>(channels)), cvtsw(static_cast<int32_t>(g.ld8(from + 0xDu))));
    const uint32_t toRate = g.ld32(to), fromRate = g.ld32(from);
    const float format = mul_s(bits, channelRatio);
    const float rate = div_s(unsignedToFloat(toRate), unsignedToFloat(fromRate));
    const int32_t converted = cvtws(mul_s(whole, mul_s(format, rate)));
    const uint32_t rounded = (static_cast<uint32_t>(converted) - 1u + sampleBytes) & (0u - sampleBytes);
    float f0 = unsignedToFloat(rounded);
    const uint32_t start = g.ld32(startAt);
    const uint32_t total = static_cast<uint32_t>(cvtws(f0)); // s6
    if (out != 0)
        out += start;
    // the sample type: 1 / 2 = unsigned / signed bytes, 3 / 4 = unsigned / signed halfwords
    const uint32_t toBits = g.ld8(to + 0xCu);
    const bool isUnsigned = (g.ld8(to + 0x18u) & 1u) != 0;
    const uint32_t kind = toBits == 8u ? (isUnsigned ? 1u : 2u) : (isUnsigned ? 3u : 4u); // t1
    const uint32_t bytes = toBits >> 3;
    const uint32_t samples = bytes != 0 ? (total - start) / bytes : 0u; // (the game stops at a break 7 with none)
    float f3 = 0.0f;
    const float step = div_s(unsignedToFloat(fromRate), unsignedToFloat(toRate)); // f7
    f0 = unsignedToFloat(toRate);
    const uint32_t count = channels >= 2u ? samples & (0u - channels) : samples; // t9
    ctx->f[0] = f0;
    if (out == 0)
        return finish(total - g.ld32(startAt));
    if (fromRate == toRate)
    {
        setReg(ctx, 4, out);
        setReg(ctx, 5, data);
        setReg(ctx, 6, total);
        setReg(ctx, 7, toBits);
        setReg(ctx, 9, kind);
        call(rdram, ctx, runtime, 0x1D7F70u);
        return finish(total - g.ld32(startAt));
    }
    const auto readSample = [&](uint32_t byteAt, uint32_t halfAt) {
        switch (kind)
        {
        case 2: return cvtsw(static_cast<int8_t>(g.ld8(byteAt)));
        case 1: return cvtsw(static_cast<int32_t>(g.ld8(byteAt)));
        case 3: return cvtsw(static_cast<int32_t>(g.ld16(halfAt)));
        default: return cvtsw(static_cast<int16_t>(g.ld16(halfAt)));
        }
    };
    // the first frame
    for (uint32_t c = 0; c < channels; ++c)
    {
        f3 = readSample(data + c, data + c * 2u);
        g.stf(sp + c * 4u, f3);
    }
    float position = 0.0f; // f1
    if (count == 0)
        return finish(total);
    uint32_t made = 0; // t5
    uint32_t input = 0; // s2
    do
    {
        const float fraction = sub_s(position, unsignedToFloat(static_cast<uint32_t>(cvtws(position)))); // f4
        f0 = unsignedToFloat(static_cast<uint32_t>(cvtws(position)));
        const float next = add_s(position, step); // f5
        for (uint32_t c = 0; c < channels; ++c)
        {
            f3 = readSample(data + input + c, data + input * 2u + c * 2u);
            const float rest = sub_s(1.0f, fraction);
            const float previous = g.ldf(sp + c * 4u);
            const float value = add_s(mul_s(f3, fraction), mul_s(previous, rest));
            g.stf(sp + 0x18u + c * 4u, f3);
            if (kind <= 2u)
                g.st8(out + made, static_cast<uint32_t>(cvtws(value)));
            else
                g.st16(out + made * 2u, static_cast<uint32_t>(cvtws(value)));
            f0 = g.ldf(sp + 0x18u + c * 4u);
            ++made;
            g.stf(sp + c * 4u, f0);
        }
        position = next;
        if (lt_s(1.0f, position))
        {
            f0 = 1.0f;
            do
            {
                position = sub_s(position, 1.0f);
                input += channels;
            } while (lt_s(1.0f, position));
        }
    } while (made < count);
    ctx->f[0] = f0;
    finish(total);
}
} // namespace fn_002e54e8

// ===== 0x2E5A18 ConvertSampleFormat (was 002e5a18_ConvertSampleFormat.cpp) =====
// 0x2E5A18 ConvertSampleFormat(from, data, offset, to, out, outStart): converts sound samples at data + offset between
// 8 and 16 bits and between signed and unsigned (bit 0 of +0x18 set = unsigned; sizes +0xC). *outStart (or a word of
// the frame) gets where the piece starts in to's terms (ConvertedSoundSize 0x2E4EC8(from, offset, to)), and out
// moves on by that. Each sample becomes (sample + bias) * scale, as a whole number (truncated):
//   8 -> 16 bits: from +8 - offset samples, the scale from gp-0x7D54 / -0x7D50 / -0x7D4C / -0x7D48 (unsigned to
//     unsigned / to signed, signed to unsigned / to signed; biases 0 / -128 / 128 / 0); returns twice from +8;
//   16 -> 8 bits: from +8 / 2 - *outStart samples, scales 1/257-ish (0x3B7F0000 unsigned to unsigned, else
//     0x3B7E0000; biases 0 / -32768 / 32768 / 0); returns from +8 / 2;
//   same size, the sign flipped: (from +8, or from +8 / 2 for 16 bits) - *outStart samples, bias +-128 / +-32768, no
//     scale; returns from +8;
//   same size and sign: copied (0x1D7F70, from +8 bytes) and from +8 returned.
// Other sizes return 0. Without out, nothing is converted (the size is still returned). Leaves f0 as the game does.
// 0x80-byte frame: the start +0, ra +0x10, s5..s0 +0x20..+0x70.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002e5a18 {
PS2X_DECOMP(0x2E5A18, ConvertSampleFormat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4), to = reg(ctx, 7), offset = reg(ctx, 6);
    const uint32_t data = reg(ctx, 5) + offset; // s2
    uint32_t out = reg(ctx, 8);                 // s0
    Frame f(ctx, 0x80);
    const uint32_t sp = f.at(0);
    const uint32_t startAt = reg(ctx, 9) != 0 ? reg(ctx, 9) : sp; // s5
    uint64_t saved[12]; // s0-s5
    std::memcpy(saved, &ctx->r[16], 12 * sizeof(uint64_t));
    const int slotOf[6] = {0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0..s5
    for (int i = 0; i < 6; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x10u, ra);
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 12 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const uint32_t gp = reg(ctx, 28);

    setReg64(ctx, 5, reg64(ctx, 6));
    setReg64(ctx, 6, reg64(ctx, 7));
    call(rdram, ctx, runtime, 0x2E4EC8u);
    const uint32_t start = reg(ctx, 2);
    g.st32(startAt, start);
    if (out != 0)
        out += start;
    const uint32_t size = g.ld32(from + 8u);
    const uint32_t fromBits = g.ld8(from + 0xCu), toBits = g.ld8(to + 0xCu);
    const bool fromUnsigned = (g.ld8(from + 0x18u) & 1u) != 0, toUnsigned = (g.ld8(to + 0x18u) & 1u) != 0;
    // count samples: load one, (+ bias) (* scale), store it
    enum Load { U8, S8, U16, S16 };
    const auto convert = [&](uint32_t count, Load load, float bias, bool scaled, float scale, bool toHalf) {
        if (out == 0 || count == 0)
            return;
        for (uint32_t i = 0; i < count; ++i)
        {
            int32_t sample;
            switch (load)
            {
            case U8: sample = static_cast<int32_t>(g.ld8(data + i)); break;
            case S8: sample = static_cast<int8_t>(g.ld8(data + i)); break;
            case U16: sample = static_cast<int32_t>(g.ld16(data + i * 2u)); break;
            default: sample = static_cast<int16_t>(g.ld16(data + i * 2u)); break;
            }
            float value = add_s(cvtsw(sample), bias);
            if (scaled)
                value = mul_s(value, scale);
            ctx->f[0] = value;
            const uint32_t whole = static_cast<uint32_t>(cvtws(value));
            if (toHalf)
                g.st16(out + i * 2u, whole);
            else
                g.st8(out + i, whole);
        }
    };
    if (fromBits == 8u && toBits == 16u)
    {
        const uint32_t count = size - offset;
        if (fromUnsigned)
        {
            if (toUnsigned)
                convert(count, U8, 0.0f, true, g.ldf(gp - 0x7D54u), true);
            else
                convert(count, U8, fbits(0xC3000000u), true, g.ldf(gp - 0x7D50u), true); // -128
        }
        else if (toUnsigned)
            convert(count, S8, fbits(0x43000000u), true, g.ldf(gp - 0x7D4Cu), true); // 128
        else
            convert(count, S8, 0.0f, true, g.ldf(gp - 0x7D48u), true);
        return finish(size << 1);
    }
    if (fromBits == 16u && toBits == 8u)
    {
        const uint32_t halves = size >> 1, count = halves - g.ld32(startAt);
        if (fromUnsigned)
        {
            if (toUnsigned)
                convert(count, U16, 0.0f, true, fbits(0x3B7F0000u), false);
            else
                convert(count, U16, fbits(0xC7000000u), true, fbits(0x3B7E0000u), false); // -32768
        }
        else if (toUnsigned)
            convert(count, S16, fbits(0x47000000u), true, fbits(0x3B7E0000u), false); // 32768
        else
            convert(count, S16, 0.0f, true, fbits(0x3B7E0000u), false);
        return finish(halves);
    }
    if (fromUnsigned != toUnsigned)
    {
        // the sign flipped, same size
        if (fromBits == 8u)
        {
            if (toBits != 8u)
                return finish(0);
            convert(size - g.ld32(startAt), fromUnsigned ? U8 : S8, fbits(fromUnsigned ? 0xC3000000u : 0x43000000u), false,
                    0.0f, false);
            return finish(size);
        }
        if (fromBits != 16u || toBits != 16u)
            return finish(0);
        convert((size >> 1) - g.ld32(startAt), fromUnsigned ? U16 : S16, fbits(fromUnsigned ? 0xC7000000u : 0x47000000u),
                false, 0.0f, true);
        return finish(size);
    }
    if (fromBits != toBits)
        return finish(0);
    if (out != 0)
    {
        setReg(ctx, 4, out);
        setReg(ctx, 5, data);
        setReg(ctx, 6, g.ld32(from + 8u));
        call(rdram, ctx, runtime, 0x1D7F70u);
    }
    finish(g.ld32(from + 8u));
}
} // namespace fn_002e5a18

// ===== 0x2E6068 ConvertImage (was 002e6068_ConvertImage.cpp) =====
// 0x2E6068 ConvertImage(header, data, size, format, buffer, sizeOut): converts image data from header's format (a
// 0x1C-byte record: +0 the layout, +8 the size, the bytes +0xC / +0xD depth and channels, bit 0 of +0x18) to format's.
// sizeOut (or a word on the frame) gets size first. With differing depth and layout and a buffer given, a block of the
// converted size (size * (depth / depth) * (channels / channels) * (layout / layout), as unsigned floats, rounded up
// to whole pixels) comes from 0x2DC230(bytes, 1, 0x10806); none returns 0. A depth or bit-0 change runs
// 0x2E5A18(header copy, data, size, format, buffer, sizeOut), whose result becomes the size; a layout change then
// runs 0x2E54E8 on that (from the block when there is one, into buffer). The block is freed (0x2DC200).
// Returns the last size (header +8 when nothing changed). 0xE0-byte frame: the header copy +0 and +0x20, the word
// +0x40, ra +0x50, s7..s0 +0x60..+0xD0. Reached only through a pointer.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002e6068 {
PS2X_DECOMP(0x2E6068, ConvertImage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t header = reg(ctx, 4);
    uint64_t data = reg64(ctx, 5), size = reg64(ctx, 6), buffer = reg64(ctx, 8), sizeOut = reg64(ctx, 9);
    const uint64_t formatReg = reg64(ctx, 7), bufferIn = buffer;
    const uint32_t format = static_cast<uint32_t>(formatReg);
    Frame f(ctx, 0xE0);
    const uint32_t sp = f.at(0);
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[8] = {0xD0u, 0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u, 0x60u}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x50u, reg64(ctx, 31));
    g.st32(sp + 0x40u, static_cast<uint32_t>(size));
    uint64_t result = sext(g.ld32(header + 8u));
    {
        uint8_t b[0x18];
        for (uint32_t i = 0; i < 0x18u; ++i)
            b[i] = g.ld8(header + i);
        const uint32_t w = g.ld32(header + 0x18u);
        for (uint32_t i = 0; i < 0x18u; ++i)
            g.st8(sp + i, b[i]);
        g.st32(sp + 0x18u, w);
    }
    if (static_cast<uint32_t>(sizeOut) == 0)
        sizeOut = sp + 0x40u;
    else
        g.st32(static_cast<uint32_t>(sizeOut), g.ld32(sp + 0x40u));
    const auto ufloat = [](uint32_t v) {
        if (static_cast<int32_t>(v) >= 0)
            return cvtsw(static_cast<int32_t>(v));
        const float h = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1u)));
        return add_s(h, h);
    };
    uint32_t block = 0;
    const uint32_t depth = g.ld8(format + 0xCu), layout = g.ld32(format);
    bool failed = false;
    if (g.ld8(sp + 0xCu) != depth && g.ld32(sp) != layout && static_cast<uint32_t>(buffer) != 0)
    {
        // the converted size, worked out on a second copy of the header
        const uint32_t pixel = depth >> 3;
        for (uint32_t i = 0; i < 16u; ++i)
            g.st8(sp + 0x20u + i, g.ld8(sp + i));
        g.st64(sp + 0x30u, g.ld64(sp + 0x10u));
        g.st32(sp + 0x38u, g.ld32(sp + 0x18u));
        const uint32_t bytes = g.ld32(sp + 0x28u);
        g.st32(sp + 0x20u, layout);
        const float total = ufloat(bytes);
        const float depthRatio = div_s(cvtsw(g.ld8(format + 0xCu)), cvtsw(g.ld8(sp + 0x2Cu)));
        const float channelRatio = div_s(cvtsw(g.ld8(format + 0xDu)), cvtsw(g.ld8(sp + 0x2Du)));
        const float scale = mul_s(depthRatio, channelRatio);
        const float layoutRatio = div_s(ufloat(g.ld32(format)), ufloat(g.ld32(sp + 0x20u)));
        const float converted = mul_s(total, mul_s(scale, layoutRatio));
        const uint32_t rounded = (static_cast<uint32_t>(cvtws(converted)) - 1u + pixel) & (0u - pixel);
        setReg(ctx, 4, static_cast<uint32_t>(cvtws(ufloat(rounded))));
        setReg(ctx, 5, 1);
        setReg(ctx, 6, 0x10806u);
        setReg(ctx, 7, layout);
        call(rdram, ctx, runtime, 0x2DC230u);
        block = reg(ctx, 2);
        if (block == 0)
        {
            result = 0;
            failed = true;
        }
        else
            buffer = reg64(ctx, 2);
    }
    if (!failed)
    {
        if (g.ld8(sp + 0xCu) != g.ld8(format + 0xCu) || (g.ld8(sp + 0x18u) & 1u) != (g.ld8(format + 0x18u) & 1u))
        {
            setReg64(ctx, 4, reg64(ctx, 29));
            setReg64(ctx, 5, data);
            setReg64(ctx, 6, size);
            setReg64(ctx, 7, formatReg);
            setReg64(ctx, 8, buffer);
            setReg64(ctx, 9, sizeOut);
            call(rdram, ctx, runtime, 0x2E5A18u);
            result = reg64(ctx, 2);
            g.st32(sp + 8u, static_cast<uint32_t>(result));
            g.st8(sp + 0xCu, g.ld8(format + 0xCu));
            size = sext(g.ld32(static_cast<uint32_t>(sizeOut)));
        }
        if (block != 0)
        {
            buffer = bufferIn;
            data = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(block)));
        }
        setReg64(ctx, 5, data); // a1 is set on the way past the layout check
        if (g.ld32(sp) != g.ld32(format))
        {
            setReg64(ctx, 4, reg64(ctx, 29));
            setReg64(ctx, 5, data);
            setReg64(ctx, 6, size);
            setReg64(ctx, 7, formatReg);
            setReg64(ctx, 8, buffer);
            setReg64(ctx, 9, sizeOut);
            call(rdram, ctx, runtime, 0x2E54E8u);
            result = reg64(ctx, 2);
        }
        if (block != 0)
        {
            setReg(ctx, 4, block);
            call(rdram, ctx, runtime, 0x2DC200u);
        }
    }
    setReg64(ctx, 2, result);
    for (int i = 0; i < 8; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x50u));
    retVoid(ctx);
}
} // namespace fn_002e6068

// ===== 0x2E6360 ConvertSoundData2 (was 002e6360_ConvertSoundData2.cpp) =====
// 0x2E6360 ConvertSoundData2(from, data, start, to, out, sizeOut): the second sound converter, like 0x2E7150
// but for the format pair named at 0x6AF100 / 0x6AF120 (14-byte groups of samples to 8-byte blocks).
// The formats: +4 the name, +8 the data size, +0xD the channel count, +0x10 a header (+0x14 its kind).
// sizeOut (or a word in the frame when it is 0) gets where the converted part starts.
// - both names match (0x2DF450 = 0): start = ((start / 2 + 13) / 14) * 8, perChannel = ((size / channels / 2
//   + 13) / 14) * 8 and the result is perChannel * channels. With an out buffer each channel's run (split out of
//   the interleaved samples into a 0x2DC230(1, size, 0x10806) buffer first when to has 2+ channels) is cleared
//   (0x3124F4), set up by 0x2E6728(samples, length, from, to) (0 there returns 0) and encoded by
//   0x2E6990(samples, length, block, 1, 0, perChannel - start); with 2+ channels the 8-byte blocks are
//   interleaved back, copied to out (0x1D7F70) and the buffer freed (0x2DC200).
// - otherwise: start = start / 8 * 28 and the result is twice the header's big-endian first word when the
//   header is of kind 0x60, else size / 8 * 28 halved and doubled again (the low bit cleared). With an out buffer and a kind-0x60 header, out + start is
//   cleared for the result's length and 0x2E6F28(from, data + start, out + start) decodes it; without such a
//   header 0 is returned.
// 0xC0-byte frame: +0 the size word, +4 start, +8 out, +0xC sizeOut, +0x10 the result, ra +0x20, fp +0x30,
// s7..s0 +0x40..+0xB0.
// PS2RECOMP-QUIRK: divu by 0 (a from with 0 channels) leaves lo all ones and the game's break 7 does not stop
// it, so perChannel is worked out from 0xFFFFFFFF; on the real EE the break traps (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
namespace fn_002e6360 {
PS2X_DECOMP(0x2E6360, ConvertSoundData2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4);
    uint32_t data = reg(ctx, 5);
    const uint32_t start = reg(ctx, 6);
    const uint32_t to = reg(ctx, 7);
    const uint32_t out = reg(ctx, 8);
    const uint32_t sizeOutArg = reg(ctx, 9);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    const uint32_t sizeOut = sizeOutArg != 0 ? sizeOutArg : sp;
    setReg(ctx, 9, sizeOut);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const uint32_t slotOf[9] = {0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x20u, reg64(ctx, 31));
    setReg(ctx, 19, from);
    setReg(ctx, 22, data);
    setReg(ctx, 30, to);
    g.st32(sp + 4u, start);
    g.st32(sp + 8u, out);
    g.st32(sp + 0xCu, sizeOut);

    uint32_t result;
    setReg(ctx, 4, g.ld32(from + 4u));
    setReg(ctx, 5, 0x6AF100u);
    call(rdram, ctx, runtime, 0x2DF450u);
    bool encode = reg64(ctx, 2) == 0;
    if (encode)
    {
        setReg(ctx, 4, g.ld32(to + 4u));
        setReg(ctx, 5, 0x6AF120u);
        call(rdram, ctx, runtime, 0x2DF450u);
        encode = reg64(ctx, 2) == 0;
    }
    if (!encode)
    {
        const uint32_t startOut = (g.ld32(sp + 4u) >> 3) * 28u;
        g.st32(g.ld32(sp + 0xCu), startOut);
        const uint32_t header = g.ld32(from + 0x10u);
        if (header != 0 && g.ld32(from + 0x14u) == 0x60u)
        {
            const uint32_t w = g.ld32(header);
            result = ((w >> 24) | ((w >> 8) & 0xFF00u) | ((w & 0xFF00u) << 8) | (w << 24)) << 1;
        }
        else
        {
            result = (((g.ld32(from + 8u) >> 3) * 28u) >> 1) << 1; // halved, then doubled as the other one
        }
        g.st32(sp + 0x10u, result);
        if (g.ld32(sp + 8u) != 0)
        {
            if (g.ld32(from + 0x10u) == 0 || g.ld32(from + 0x14u) != 0x60u)
            {
                result = 0;
            }
            else
            {
                const uint32_t at = g.ld32(sp + 8u) + g.ld32(g.ld32(sp + 0xCu));
                const uint32_t startNow = g.ld32(sp + 4u);
                data += startNow;
                setReg(ctx, 22, data);
                g.st32(sp + 8u, at);
                setReg(ctx, 4, at);
                setReg(ctx, 5, 0);
                setReg(ctx, 6, g.ld32(sp + 0x10u));
                setReg(ctx, 7, startNow);
                call(rdram, ctx, runtime, 0x3124F4u);
                setReg(ctx, 4, from);
                setReg(ctx, 5, data);
                setReg(ctx, 6, g.ld32(sp + 8u));
                call(rdram, ctx, runtime, 0x2E6F28u);
                result = g.ld32(sp + 0x10u);
            }
        }
    }
    else
    {
        const uint32_t start2 = g.ld32(sp + 4u);
        const uint32_t channels = g.ld8(from + 0xDu);
        const uint32_t size = g.ld32(from + 8u);
        uint32_t perChannelIn = channels != 0 ? size / channels : 0xFFFFFFFFu;
        setReg(ctx, 20, perChannelIn);
        g.st32(g.ld32(sp + 0xCu), ((start2 >> 1) + 13u) / 14u << 3);
        const uint32_t channels2 = g.ld8(from + 0xDu);
        const uint32_t perChannel = ((perChannelIn >> 1) + 13u) / 14u << 3;
        setReg(ctx, 21, perChannel);
        result = perChannel * channels2;
        g.st32(sp + 0x10u, result);
        if (g.ld32(sp + 8u) != 0)
        {
            bool ok = true;
            uint32_t samples = data;
            uint32_t ch = channels2;
            setReg(ctx, 23, samples);
            if (g.ld8(to + 0xDu) >= 2u)
            {
                setReg(ctx, 4, 1);
                setReg(ctx, 5, g.ld32(from + 8u));
                setReg(ctx, 6, 0x10806u);
                call(rdram, ctx, runtime, 0x2DC230u);
                samples = reg(ctx, 2);
                setReg(ctx, 23, samples);
                if (samples == 0)
                {
                    ok = false;
                    result = 0;
                }
                else
                {
                    // Split the interleaved samples into one run per channel.
                    ch = g.ld8(from + 0xDu);
                    perChannelIn &= 0xFFFFFFFEu;
                    setReg(ctx, 20, perChannelIn);
                    if (ch != 0)
                    {
                        uint32_t c = 0;
                        do
                        {
                            uint32_t src = data + c * 2u;
                            uint32_t dst = perChannelIn * c + samples;
                            for (uint32_t left = perChannelIn; left != 0; left -= 2u)
                            {
                                g.st16(dst, g.ld16(src));
                                dst += 2u;
                                src += g.ld8(from + 0xDu) * 2u;
                            }
                            ++c;
                            setReg(ctx, 18, c);
                            ch = g.ld8(from + 0xDu);
                        } while (c < ch);
                    }
                }
            }
            if (ok && ch != 0)
            {
                // Encode each channel.
                const uint32_t startNow = g.ld32(sp + 4u);
                uint32_t at = samples + startNow;
                const uint32_t length = perChannelIn - startNow;
                setReg(ctx, 22, length);
                uint32_t block = g.ld32(sp + 8u);
                uint32_t c = 0;
                do
                {
                    setReg(ctx, 17, block);
                    setReg(ctx, 16, at);
                    setReg(ctx, 4, block);
                    setReg(ctx, 5, 0);
                    setReg(ctx, 6, perChannel);
                    call(rdram, ctx, runtime, 0x3124F4u);
                    setReg(ctx, 4, at);
                    setReg(ctx, 5, length);
                    setReg(ctx, 6, from);
                    setReg(ctx, 7, to);
                    call(rdram, ctx, runtime, 0x2E6728u);
                    if (reg64(ctx, 2) == 0)
                    {
                        ok = false;
                        result = 0;
                        break;
                    }
                    ++c;
                    setReg(ctx, 18, c);
                    setReg(ctx, 4, at);
                    setReg(ctx, 5, length);
                    setReg(ctx, 6, block);
                    setReg(ctx, 7, 1);
                    setReg(ctx, 8, 0);
                    setReg(ctx, 9, perChannel - g.ld32(g.ld32(sp + 0xCu)));
                    call(rdram, ctx, runtime, 0x2E6990u);
                    at += perChannelIn;
                    block += perChannel;
                } while (c < g.ld8(from + 0xDu));
            }
            if (ok)
            {
                if (g.ld8(to + 0xDu) >= 2u)
                {
                    // Interleave the 8-byte blocks of each channel again.
                    uint32_t toChannels = g.ld8(to + 0xDu);
                    if (toChannels != 0)
                    {
                        uint32_t c = 0;
                        do
                        {
                            uint32_t dst = samples + c * 8u;
                            uint32_t src = g.ld32(sp + 8u) + perChannel * c;
                            for (uint32_t left = perChannel; left != 0; left -= 8u)
                            {
                                uint8_t bytes[8];
                                for (uint32_t k = 0; k < 8u; ++k)
                                    bytes[k] = g.ld8(src + k);
                                for (uint32_t k = 0; k < 8u; ++k)
                                    g.st8(dst + k, bytes[k]);
                                src += 8u;
                                dst += g.ld8(to + 0xDu) * 8u;
                            }
                            ++c;
                            setReg(ctx, 18, c);
                            toChannels = g.ld8(to + 0xDu);
                        } while (c < toChannels);
                    }
                    setReg(ctx, 4, g.ld32(sp + 8u));
                    setReg(ctx, 5, samples);
                    setReg(ctx, 6, perChannel * toChannels);
                    call(rdram, ctx, runtime, 0x1D7F70u);
                    setReg(ctx, 4, samples);
                    call(rdram, ctx, runtime, 0x2DC200u);
                }
                result = g.ld32(sp + 0x10u);
            }
        }
    }
    setReg(ctx, 2, result);
    for (int i = 0; i < 9; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, g.ld64(sp + 0x20u));
    retVoid(ctx);
}
} // namespace fn_002e6360

// ===== 0x2E6728 MakeAdpcmHeader (was 002e6728_MakeAdpcmHeader.cpp) =====
// 0x2E6728 MakeAdpcmHeader(state, size, desc, block): fills a 0x60-byte big-endian ADPCM header in the block record
// (+0x10 buffer, +0x14 capacity; released 0x2DDDA0 when under 0x60, made with CallAllocHook 0x2DC1D8(0x60, 0x30806)
// when there is none), cleared first (0x3124F4). The sample count is size * 7 / 4 when the format key (+4) is
// 0x6AF0F0 (keys compared with 0x2DF450, 0 = equal), 0 when it is 0x6AF100, else size / 2 for 16-bit samples, size
// for 8-bit ones and 0 otherwise. +0 gets the count, +4 the nibble count (count / 14 * 16 + count % 14 + 1, made
// even), +0x1C the eight coefficient pairs of the table at 0x685400 times 2048 (as halfwords), +0x40 / +0x42 the
// state's two halfwords; all byte-swapped. Returns 0x60 (0 when the block cannot be made); f0 = the last
// coefficient * 2048.
// 0x60-byte frame: ra +0, s4..s0 +0x10..+0x50.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002e6728 {
PS2X_DECOMP(0x2E6728, MakeAdpcmHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = reg(ctx, 4), size = reg(ctx, 5), desc = reg(ctx, 6), block = reg(ctx, 7);
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    uint64_t saved[10]; // s0-s4
    std::memcpy(saved, &ctx->r[16], 10 * sizeof(uint64_t));
    const int slotOf[5] = {0x50, 0x40, 0x30, 0x20, 0x10}; // s0..s4
    for (int i = 0; i < 5; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 10 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto swap32 = [](uint32_t x) { return (x >> 24) | ((x & 0xFF0000u) >> 8) | ((x & 0xFF00u) << 8) | (x << 24); };
    const auto swap16 = [](uint32_t x) { return ((x & 0xFFu) << 8) | ((x & 0xFF00u) >> 8); };

    if (g.ld32(block + 0x14u) < 0x60u)
    {
        setReg(ctx, 4, block);
        fn(0x2DDDA0u);
    }
    if (g.ld32(block + 0x10u) == 0)
    {
        setReg(ctx, 4, 0x60);
        setReg(ctx, 5, 0x30806u);
        const uint32_t made = static_cast<uint32_t>(fn(0x2DC1D8u));
        g.st32(block + 0x10u, made);
        if (made == 0)
            return finish(0);
        g.st32(block + 0x14u, 0x60);
    }
    const uint32_t header = g.ld32(block + 0x10u);
    setReg(ctx, 4, header);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x60);
    fn(0x3124F4u);
    // the sample count
    uint32_t count = 0;
    setReg(ctx, 4, g.ld32(desc + 4u));
    setReg(ctx, 5, 0x6AF0F0u);
    if (fn(0x2DF450u) == 0)
        count = (size * 7u) >> 2;
    else
    {
        setReg(ctx, 4, g.ld32(desc + 4u));
        setReg(ctx, 5, 0x6AF100u);
        if (fn(0x2DF450u) == 0)
        {
            const uint32_t bits = g.ld8(desc + 0xCu);
            count = bits == 16u ? size >> 1 : (bits == 8u ? size : 0u);
        }
    }
    g.st32(header, swap32(count));
    const uint32_t nibbles = (count / 14u) * 16u + count % 14u + 1u;
    g.st32(header + 4u, swap32(nibbles & ~1u));
    float f0 = 0.0f;
    for (uint32_t i = 0; i < 8; ++i)
        for (uint32_t k = 0; k < 2; ++k)
        {
            f0 = mul_s(g.ldf(0x685400u + i * 8u + k * 4u), fbits(0x45000000u)); // * 2048
            g.st16(header + 0x1Cu + i * 4u + k * 2u, swap16(static_cast<uint32_t>(cvtws(f0))));
        }
    ctx->f[0] = f0;
    g.st16(header + 0x40u, swap16(g.ld16(state)));
    g.st16(header + 0x42u, swap16(g.ld16(state + 2u)));
    finish(0x60);
}
} // namespace fn_002e6728

// ===== 0x2E6990 EncodeAdpcm (was 002e6990_EncodeAdpcm.cpp) =====
// 0x2E6990 EncodeAdpcm(samples, size, out, channels, channel): encodes one channel of interleaved 16-bit samples
// (size bytes; channels and channel as signed bytes) into 8-byte ADPCM frames of 14 samples, the counterpart of
// DecodeAdpcm 0x2E6F28 (filter pairs at 0x685400). The first two samples are the history and are not encoded.
// Pass 1 picks each frame's filter: the one with the smallest peak |x - c1 * prev1 - c2 * prev2| over the frame's
// 14 samples (zero padded; ties go to the later filter; 0xFF when none is under the float maximum at 0x6B3CC0), in a
// buffer from CallAllocHook 0x2DC1D8(frames, 0x10806). Pass 2 encodes: residues scaled by gp-0x7D44, the peak made
// a whole number, clamped and then (as the game's clamp works out) always 0x8000 unless it was over 0x7FFF, the
// shift found from it (0 for 0x8000), header = filter << 4 | shift; each sample with the error feedback, scaled by
// 2^(12 - shift) (0x1F6B40) and rounded to the top four bits, and stored as 0x7FFF or 0x8000 only (the same
// clamp), high nibble first. The filter buffer is freed (0x2DC200). Samples are taken as x / 32768. Returns the
// frames' size (frames * 8); a channel count of 0 stops the game (break 7). f0 as the free call leaves it.
// 0x1A0-byte frame: samples +0, residues +0x40, the frame +0x80, locals +0x90..+0xB4, t2 / t3 kept +0xC0 / +0xD0,
// ra +0xE0, fp +0xF0, s7..s0 +0x100..+0x170, f20-f23 +0x180..+0x198.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002e6990 {
PS2X_DECOMP(0x2E6990, EncodeAdpcm, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t samples = reg(ctx, 4), out = reg(ctx, 6);
    const int32_t channels = static_cast<int8_t>(reg(ctx, 7) & 0xFFu), channel = static_cast<int8_t>(reg(ctx, 8) & 0xFFu);
    setReg(ctx, 7, reg(ctx, 7) << 24); // (a3 / t0 as the game leaves them: a3 still shifted up)
    setReg(ctx, 8, static_cast<uint32_t>(channel));
    const uint32_t total = (reg(ctx, 5) >> 1) / static_cast<uint32_t>(channels); // s7
    Frame f(ctx, 0x1A0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    g.st32(sp + 0x90u, samples);
    const int slotOf[9] = {0x170, 0x160, 0x150, 0x140, 0x130, 0x120, 0x110, 0x100, 0xF0}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0xE0u, ra);
    for (int i = 0; i < 4; ++i)
        g.stf(sp + 0x180u + static_cast<uint32_t>(i) * 8u, ctx->f[20 + i]);
    g.st32(sp + 0x94u, static_cast<uint32_t>(channel));
    g.st32(sp + 0x9Cu, out);
    constexpr uint32_t kFilters = 0x685400u;
    const float kSample = fbits(0x38000000u); // 1 / 32768
    const auto keep = [&](int r, uint32_t at) { // sq
        uint64_t v[2];
        std::memcpy(v, &ctx->r[r], sizeof v);
        g.st64(at, v[0]);
        g.st64(at + 8u, v[1]);
    };
    const auto restore = [&](int r, uint32_t at) { // lq
        const uint64_t v[2] = {g.ld64(at), g.ld64(at + 8u)};
        std::memcpy(&ctx->r[r], v, sizeof v);
    };
    const auto memset0 = [&]() {
        setReg(ctx, 4, sp);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0x38);
        call(rdram, ctx, runtime, 0x3124F4u);
    };

    const uint32_t frames = (total + 13u) / 14u;
    g.st32(sp + 0xA0u, frames);
    setReg(ctx, 4, frames);
    setReg(ctx, 5, 0x10806u);
    call(rdram, ctx, runtime, 0x2DC1D8u);
    const uint32_t choices = reg(ctx, 2);
    g.st32(sp + 0x98u, choices);
    const uint32_t stride = static_cast<uint32_t>(channels) * 2u;
    const auto sampleAt = [&](uint32_t at) { return mul_s(cvtsw(static_cast<int16_t>(g.ld16(at))), kSample); };

    // pass 1: a filter for each frame
    uint32_t at = samples + static_cast<uint32_t>(channel) * 2u; // s3
    float older = sampleAt(at);                                  // f23
    at += stride;
    float last = sampleAt(at); // f22
    at += stride;
    uint32_t left = total - 2u; // s5
    if (frames != 0)
    {
        g.st32(sp + 0xB4u, stride);
        for (uint32_t frame = 0; frame < frames; ++frame)
        {
            const uint32_t count = 13u < left ? 14u : left; // s4
            memset0();
            left -= count;
            const uint32_t choice = g.ld32(sp + 0x98u) + frame; // s6
            for (uint32_t i = 0; i < count; ++i)
            {
                setReg(ctx, 5, g.ld32(sp + 0xB4u));
                const float x = sampleAt(at);
                at += reg(ctx, 5);
                g.stf(sp + i * 4u, x);
                setReg(ctx, 4, sp + (i + 1u) * 4u);
            }
            float best = g.ldf(0x6B3CC0u); // f6
            uint32_t pick = 0xFFFFFFFFu;    // a2
            float p2 = older, p1 = last;    // f21, f20
            for (uint32_t k = 0; k < 8; ++k)
            {
                const float c1 = g.ldf(kFilters + k * 8u), c2 = g.ldf(kFilters + k * 8u + 4u);
                float peak = 0.0f; // f3
                p2 = older;
                p1 = last;
                for (uint32_t i = 0; i < 14; ++i)
                {
                    const float x = g.ldf(sp + i * 4u);
                    const float r = abs_s(sub_s(x, add_s(mul_s(c1, p1), mul_s(c2, p2))));
                    p2 = p1;
                    p1 = x;
                    if (le_s(peak, r))
                        peak = r;
                }
                if (le_s(peak, best))
                {
                    best = peak;
                    pick = k;
                }
            }
            setReg(ctx, 3, sp + 14u * 4u);
            setReg(ctx, 4, 8);
            setReg(ctx, 5, 8);
            setReg(ctx, 6, pick);
            setReg(ctx, 7, kFilters);
            setReg(ctx, 8, kFilters + 4u);
            g.st8(choice, pick & 0xFFu);
            older = p2;
            last = p1;
        }
    }

    // pass 2: encode
    const uint32_t channelAt = g.ld32(sp + 0x94u);
    setReg(ctx, 5, channelAt);
    setReg(ctx, 6, g.ld32(sp + 0x90u));
    at = g.ld32(sp + 0x90u) + channelAt * 2u;
    left = total - 2u;
    float error1 = 0.0f, error2 = 0.0f; // f22, f23
    setReg(ctx, 4, static_cast<uint32_t>(static_cast<int16_t>(g.ld16(at))));
    float p2 = sampleAt(at); // f21
    at += stride;
    g.st32(sp + 0xB4u, stride);
    float p1 = sampleAt(at); // f20
    at += stride;
    g.st32(sp + 0xA8u, g.ld32(sp + 0xA0u) * 8u);
    if (g.ld32(sp + 0xA0u) != 0)
    {
        g.st32(sp + 0xACu, sp + 0x40u);
        setReg(ctx, 11, 0x7FFF); // t3
        g.st32(sp + 0xB0u, sp + 0x81u);
        for (uint32_t frame = 0; frame < g.ld32(sp + 0xA0u);)
        {
            const uint32_t count = 13u < left ? 14u : left; // s4
            keep(11, sp + 0xD0u);
            memset0();
            const uint32_t next = frame + 1u; // fp
            left -= count;
            const uint32_t choice = g.ld32(sp + 0x98u) + frame; // s6
            g.st32(sp + 0xA4u, g.ld32(sp + 0x9Cu) + 8u);
            restore(11, sp + 0xD0u);
            for (uint32_t i = 0; i < count; ++i)
            {
                setReg(ctx, 5, g.ld32(sp + 0xB4u));
                const float x = sampleAt(at);
                at += reg(ctx, 5);
                g.stf(sp + i * 4u, x);
                setReg(ctx, 4, sp + (i + 1u) * 4u);
            }
            // the residues and their peak
            const float scale = g.ldf(reg(ctx, 28) - 0x7D44u);
            float peak = 0.0f; // f6
            const uint32_t residues = g.ld32(sp + 0xACu);
            for (uint32_t i = 0; i < 14; ++i)
            {
                const uint32_t k = g.ld8(choice);
                const float x = g.ldf(sp + i * 4u);
                const float c2 = g.ldf(kFilters + 4u + k * 8u), c1 = g.ldf(kFilters + k * 8u);
                const float r = mul_s(sub_s(x, add_s(mul_s(c1, p1), mul_s(c2, p2))), scale);
                p2 = p1;
                p1 = x;
                g.stf(residues + i * 4u, r);
                if (lt_s(peak, abs_s(r)))
                    peak = abs_s(r);
            }
            setReg(ctx, 6, choice);
            setReg(ctx, 7, kFilters);
            setReg(ctx, 8, kFilters + 4u);
            int32_t top = cvtws(peak);
            const int32_t limit = static_cast<int32_t>(reg64(ctx, 11));
            if (limit < top)
                top = limit;
            if (!(limit < top))
                top = 0x8000; // (always, as the game's clamp works out)
            setReg(ctx, 5, static_cast<uint32_t>(top));
            // the shift
            int32_t shift = 12; // s2
            uint32_t bit = 0x4000;
            if (((top + 0x800) & 0x4000) == 0)
            {
                --shift;
                for (;;)
                {
                    bit >>= 1;
                    if (shift < 0)
                        break;
                    if (((static_cast<uint32_t>(top) + (bit >> 3)) & bit) != 0)
                        break;
                    --shift;
                }
            }
            shift = shift < 0 ? 0 : shift < 13 ? shift : 12;
            g.st64(sp + 0x80u, 0);
            setReg(ctx, 4, 12);
            uint32_t packed = g.ld32(sp + 0xB0u); // s1
            g.st8(sp + 0x80u, ((g.ld8(choice) << 4) | static_cast<uint32_t>(shift)) & 0xFFu);
            const uint32_t down = 12u - static_cast<uint32_t>(shift); // s2
            if (count != 0)
            {
                setReg(ctx, 5, 0x680000u);
                setReg(ctx, 10, kFilters + 4u); // t2
                keep(11, sp + 0xD0u);
                setReg64(ctx, 4, 1ull << (down & 63u));
                keep(10, sp + 0xC0u);
                call(rdram, ctx, runtime, 0x1F6B40u);
                const float step = ctx->f[0]; // f3
                uint32_t residue = g.ld32(sp + 0xACu); // a3
                restore(11, sp + 0xD0u);
                setReg(ctx, 9, 0xFFFFF000u); // t1
                restore(10, sp + 0xC0u);
                setReg(ctx, 8, 0xFFFFFFF0u); // t0
                for (uint32_t i = 0; i < count; ++i)
                {
                    const uint32_t k = g.ld8(choice);
                    const float fed = sub_s(g.ldf(residue), add_s(mul_s(g.ldf(kFilters + k * 8u), error1),
                                                                  mul_s(g.ldf(kFilters + 4u + k * 8u), error2)));
                    const int32_t q = static_cast<int32_t>(static_cast<uint32_t>(cvtws(mul_s(fed, step)) + 0x800) &
                                                           0xFFFFF000u);
                    const uint32_t stored = static_cast<int32_t>(reg64(ctx, 11)) < q ? 0x7FFFu : 0x8000u; // a2
                    setReg(ctx, 5, 0x7FFF);
                    setReg(ctx, 4, i & 1u);
                    setReg(ctx, 6, stored);
                    if ((i & 1u) != 0)
                    {
                        g.st8(packed, (g.ld8(packed) | (stored >> 12)) & 0xFFu);
                        ++packed;
                    }
                    else
                        g.st8(packed, (static_cast<uint32_t>(static_cast<int32_t>(stored) >> 8) & 0xFFFFFFF0u) & 0xFFu);
                    error2 = error1;
                    error1 = sub_s(cvtsw(static_cast<int32_t>(stored) >> (down & 31u)), fed);
                    residue += 4u;
                    setReg(ctx, 7, residue);
                }
            }
            // the frame out
            uint8_t bytes[8];
            for (uint32_t b = 0; b < 8; ++b)
                bytes[b] = static_cast<uint8_t>(g.ld8(sp + 0x80u + b));
            const uint32_t to = g.ld32(sp + 0x9Cu);
            for (uint32_t b = 0; b < 8; ++b)
                g.st8(to + b, bytes[b]);
            g.st32(sp + 0x9Cu, g.ld32(sp + 0xA4u));
            frame = next;
        }
    }
    setReg(ctx, 4, g.ld32(sp + 0x98u));
    call(rdram, ctx, runtime, 0x2DC200u);
    for (int i = 0; i < 4; ++i)
        ctx->f[20 + i] = g.ldf(sp + 0x180u + static_cast<uint32_t>(i) * 8u);
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, g.ld32(sp + 0xA8u));
    retVoid(ctx);
}
} // namespace fn_002e6990

// ===== 0x2E6F28 DecodeAdpcm (was 002e6f28_DecodeAdpcm.cpp) =====
// 0x2E6F28 DecodeAdpcm(block, data, out): decodes 4-bit ADPCM data with the big-endian header made by
// MakeAdpcmHeader 0x2E6728 (block +0x10): count +0 (minus 2), coefficient pairs +0x1C (copied into the frame,
// byte-swapped), the two starting samples +0x40 / +0x42 (written first). Each frame of up to 14 samples starts with
// a byte (high nibble: coefficient pair, low nibble: shift) followed by the nibbles, high one first. A sample is
// (nibble << shift) + (coef1 * s1 >> 11) + (coef2 * s2 >> 11), but the game's clamp only ever stores 0x7FFF (when
// that is above 0x7FFF) or 0x8000 (otherwise), and that stored value becomes the previous sample; copied as is.
// 0x90-byte frame: the coefficients +0, s6..s0 +0x20..+0x80 (no calls, no ra).
#include "ps2x_decomp.h"
namespace fn_002e6f28 {
PS2X_DECOMP(0x2E6F28, DecodeAdpcm, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t data = reg(ctx, 5); // t5
    uint32_t out = reg(ctx, 6);  // t4
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t saved[14]; // s0-s6
    std::memcpy(saved, &ctx->r[16], 14 * sizeof(uint64_t));
    const int slotOf[7] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0..s6
    for (int i = 0; i < 7; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const auto swap16 = [](uint32_t x) { return ((x & 0xFFu) << 8) | ((x & 0xFF00u) >> 8); };
    const auto sext16 = [](uint32_t x) { return static_cast<int32_t>(static_cast<int16_t>(x)); };
    const uint32_t header = g.ld32(reg(ctx, 4) + 0x10u);
    const uint32_t word = g.ld32(header);
    uint32_t left = ((word >> 24) | ((word >> 8) & 0xFF00u) | ((word & 0xFF00u) << 8) | (word << 24)) - 2u; // s2
    for (uint32_t i = 0; i < 16; ++i)
        g.st16(sp + i * 2u, swap16(g.ld16(header + 0x1Cu + i * 2u)));
    const uint32_t frames = (left + 13u) / 14u; // s5
    int32_t older = sext16(swap16(g.ld16(header + 0x40u))); // t7
    int32_t last = sext16(swap16(g.ld16(header + 0x42u)));  // t3
    g.st16(out, static_cast<uint32_t>(older));
    g.st16(out + 2u, static_cast<uint32_t>(last));
    out += 4u;
    for (uint32_t frame = 0; frame < frames; ++frame)
    {
        const uint32_t head = g.ld8(data);
        const uint32_t shift = head & 0xFu;
        const uint32_t samples = 13u < left ? 14u : left; // s1
        const uint32_t pair = head >> 4;
        ++data;
        left -= samples;
        const int32_t coef1 = sext16(g.ld16(sp + pair * 4u)), coef2 = sext16(g.ld16(sp + (pair * 4u | 2u)));
        for (uint32_t n = 0; n < samples; ++n)
        {
            const uint32_t byte = g.ld8(data);
            int32_t nibble;
            if ((n & 1u) == 0)
                nibble = static_cast<int32_t>(byte << 24) >> 28;
            else
            {
                nibble = static_cast<int32_t>(byte << 28) >> 28;
                ++data;
            }
            const int32_t a = static_cast<int32_t>(static_cast<uint32_t>(coef1) * static_cast<uint32_t>(last)) >> 11;
            const int32_t b = static_cast<int32_t>(static_cast<uint32_t>(coef2) * static_cast<uint32_t>(older)) >> 11;
            const int32_t value = static_cast<int32_t>(static_cast<uint32_t>(nibble) << shift) + a + b;
            const uint32_t stored = value > 0x7FFF ? 0x7FFFu : 0x8000u; // (as the game's clamp works out)
            older = last;
            g.st16(out, stored);
            last = static_cast<int32_t>(stored);
            out += 2u;
        }
    }
    std::memcpy(&ctx->r[16], saved, 14 * sizeof(uint64_t));
    retVoid(ctx);
}
} // namespace fn_002e6f28

// ===== 0x2E7150 ConvertSoundData (was 002e7150_ConvertSoundData.cpp) =====
// 0x2E7150 ConvertSoundData(from, data, start, to, out, sizeOut): converts the sound data between the formats
// described by from and to (each: +4 its format name, +8 the data size, +0xD the channel count).
// sizeOut (or a word in the frame when it is 0) gets where the converted part starts.
// - from is "0x6AF100" and to is "0x6AF0F0" (both names match, through 0x2DF450 = 0): PCM to ADPCM.
//   start = (start * 2 / 7 + 15) & ~15, perChannel = (size / channels * 2 / 7 + 15) & ~15, and the result is
//   perChannel * channels. With no out buffer only the result is worked out. With 2+ channels in to, the
//   samples are first split per channel into a 0x2DC230(1, size, 0x10806) buffer (0 when that fails).
//   Each channel is cleared (0x3124F4) and encoded by 0x2E7F28(samples + start, length - start, block, 1, 0,
//   perChannel - start); then with 2+ channels the 16-byte blocks are interleaved again into the
//   buffer, copied back to out (0x1D7F70) and the buffer is freed (0x2DC200).
// - otherwise ADPCM to PCM: start = start * 7 / 2, the result is size * 7 / 2, and with an out buffer the
//   rest of out is cleared and 0x2E80F0(data + start, out + start, size / 16) decodes it.
// 0xC0-byte frame: +0 the size word, +4 start, +8 to, +0xC sizeOut, +0x10 the result, ra +0x20,
// fp +0x30, s7..s0 +0x40..+0xB0.
// PS2RECOMP-QUIRK: divu by 0 (a from with 0 channels) leaves lo all ones and the game's break 7 does not stop
// it, so perChannel is worked out from 0xFFFFFFFF; on the real EE the break traps (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
namespace fn_002e7150 {
PS2X_DECOMP(0x2E7150, ConvertSoundData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4);
    uint32_t data = reg(ctx, 5);
    const uint32_t start = reg(ctx, 6);
    const uint32_t to = reg(ctx, 7);
    uint32_t out = reg(ctx, 8);
    const uint32_t sizeOutArg = reg(ctx, 9);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    const uint32_t sizeOut = sizeOutArg != 0 ? sizeOutArg : sp;
    setReg(ctx, 9, sizeOut);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const uint32_t slotOf[9] = {0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x20u, reg64(ctx, 31));
    setReg(ctx, 20, from);
    setReg(ctx, 23, data);
    setReg(ctx, 30, out);
    g.st32(sp + 4u, start);
    g.st32(sp + 8u, to);
    g.st32(sp + 0xCu, sizeOut);

    uint32_t result;
    setReg(ctx, 4, g.ld32(from + 4u));
    setReg(ctx, 5, 0x6AF100u);
    call(rdram, ctx, runtime, 0x2DF450u);
    bool encode = reg64(ctx, 2) == 0;
    if (encode)
    {
        setReg(ctx, 4, g.ld32(g.ld32(sp + 8u) + 4u));
        setReg(ctx, 5, 0x6AF0F0u);
        call(rdram, ctx, runtime, 0x2DF450u);
        encode = reg64(ctx, 2) == 0;
    }
    if (!encode)
    {
        // ADPCM to PCM.
        const uint32_t startOut = g.ld32(sp + 4u) * 7u >> 1;
        g.st32(sizeOut, startOut);
        result = g.ld32(from + 8u) * 7u >> 1;
        g.st32(sp + 0x10u, result);
        if (out != 0)
        {
            out += startOut;
            setReg(ctx, 30, out);
            setReg(ctx, 4, out);
            setReg(ctx, 5, 0);
            setReg(ctx, 6, result - startOut);
            call(rdram, ctx, runtime, 0x3124F4u);
            data += g.ld32(sp + 4u);
            setReg(ctx, 23, data);
            setReg(ctx, 4, data);
            setReg(ctx, 5, out);
            setReg(ctx, 6, g.ld32(from + 8u) >> 4);
            call(rdram, ctx, runtime, 0x2E80F0u);
            result = g.ld32(sp + 0x10u);
        }
    }
    else
    {
        // PCM to ADPCM.
        const uint32_t start2 = g.ld32(sp + 4u);
        const uint32_t channels = g.ld8(from + 0xDu);
        const uint32_t size = g.ld32(from + 8u);
        const uint32_t startOut = (start2 * 2u / 7u + 0xFu) & 0xFFFFFFF0u;
        uint32_t perChannelIn = channels != 0 ? size / channels : 0xFFFFFFFFu;
        g.st32(sizeOut, startOut);
        const uint32_t channels2 = g.ld8(from + 0xDu);
        const uint32_t perChannel = (perChannelIn * 2u / 7u + 0xFu) & 0xFFFFFFF0u;
        result = perChannel * channels2;
        setReg(ctx, 19, perChannelIn);
        setReg(ctx, 21, perChannel);
        g.st32(sp + 0x10u, result);
        if (out != 0)
        {
            bool ok = true;
            uint32_t samples = data;
            uint32_t ch = channels2;
            if (g.ld8(g.ld32(sp + 8u) + 0xDu) >= 2u)
            {
                setReg(ctx, 22, data);
                setReg(ctx, 4, 1);
                setReg(ctx, 5, g.ld32(from + 8u));
                setReg(ctx, 6, 0x10806u);
                call(rdram, ctx, runtime, 0x2DC230u);
                samples = reg(ctx, 2);
                setReg(ctx, 22, samples);
                if (samples == 0)
                {
                    ok = false;
                    result = 0;
                }
                else
                {
                    // Split the interleaved samples into one run per channel.
                    ch = g.ld8(from + 0xDu);
                    perChannelIn &= 0xFFFFFFFEu;
                    setReg(ctx, 19, perChannelIn);
                    if (ch != 0)
                    {
                        uint32_t c = 0;
                        do
                        {
                            uint32_t src = data + c * 2u;
                            uint32_t dst = perChannelIn * c + samples;
                            for (uint32_t left = perChannelIn; left != 0; left -= 2u)
                            {
                                g.st16(dst, g.ld16(src));
                                dst += 2u;
                                src += g.ld8(from + 0xDu) * 2u;
                            }
                            ++c;
                            setReg(ctx, 18, c);
                            ch = g.ld8(from + 0xDu);
                        } while (c < ch);
                    }
                }
            }
            if (ok)
            {
                // Encode each channel.
                if (ch != 0)
                {
                    uint32_t offset = 0;
                    uint32_t at = samples + g.ld32(sp + 4u);
                    uint32_t c = 0;
                    do
                    {
                        ++c;
                        setReg(ctx, 18, c);
                        setReg(ctx, 17, at);
                        const uint32_t block = out + g.ld32(sizeOut) + offset;
                        setReg(ctx, 16, block);
                        offset += perChannel;
                        setReg(ctx, 23, offset);
                        setReg(ctx, 4, block);
                        setReg(ctx, 5, 0);
                        setReg(ctx, 6, perChannel);
                        call(rdram, ctx, runtime, 0x3124F4u);
                        setReg(ctx, 4, at);
                        setReg(ctx, 5, perChannelIn - g.ld32(sp + 4u));
                        setReg(ctx, 6, block);
                        setReg(ctx, 7, 1);
                        setReg(ctx, 8, 0);
                        setReg(ctx, 9, perChannel - g.ld32(sizeOut));
                        call(rdram, ctx, runtime, 0x2E7F28u);
                        at += perChannelIn;
                    } while (c < g.ld8(from + 0xDu));
                }
                const uint32_t toNow = g.ld32(sp + 8u);
                if (g.ld8(toNow + 0xDu) >= 2u)
                {
                    // Interleave the 16-byte blocks of each channel again.
                    uint32_t toChannels = g.ld8(toNow + 0xDu);
                    if (toChannels != 0)
                    {
                        uint32_t c = 0;
                        do
                        {
                            uint32_t dst = samples + c * 16u;
                            uint32_t src = perChannel * c + out;
                            for (uint32_t left = perChannel; left != 0; left -= 16u)
                            {
                                uint8_t bytes[16];
                                for (int k = 0; k < 16; ++k)
                                    bytes[k] = g.ld8(src + k);
                                for (int k = 0; k < 16; ++k)
                                    g.st8(dst + k, bytes[k]);
                                src += 16u;
                                dst += g.ld8(g.ld32(sp + 8u) + 0xDu) * 16u;
                            }
                            ++c;
                            setReg(ctx, 18, c);
                            toChannels = g.ld8(g.ld32(sp + 8u) + 0xDu);
                        } while (c < toChannels);
                    }
                    setReg(ctx, 4, out);
                    setReg(ctx, 5, samples);
                    setReg(ctx, 6, perChannel * toChannels);
                    call(rdram, ctx, runtime, 0x1D7F70u);
                    setReg(ctx, 4, samples);
                    call(rdram, ctx, runtime, 0x2DC200u);
                }
                result = g.ld32(sp + 0x10u);
            }
        }
    }
    setReg(ctx, 2, result);
    for (int i = 0; i < 9; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, g.ld64(sp + 0x20u));
    retVoid(ctx);
}
} // namespace fn_002e7150

// ===== 0x2E74C0 EncodeAdpcmBlock (was 002e74c0_EncodeAdpcmBlock.cpp) =====
// 0x2E74C0 EncodeAdpcmBlock(samples, out, prev1, prev2, error1, error2): encodes 28 16-bit samples into one 16-byte
// PS2 ADPCM block. The samples are clamped to -0x7800..0x77FF (a copy on the stack). Each of the five predictors
// (coefficient pairs at 0x6853B0, stored negated) gives the residues sample + c1 * prev1 + c2 * prev2 from the
// integers *prev1 / *prev2; the one with the smallest peak wins (ties keep the first; the peak starts at
// gp-0x7D40), and predictor 0 wins at once when its peak is at most 7. *prev1 / *prev2 become the last two samples.
// The shift is the number of leading bits the peak (clamped to 16 bits) can lose, up to 12: the first one where
// (peak + (bit >> 3)) & bit is set, with bit = 0x2000 >> step (0 when (peak + 0x800) & 0x4000). Header: predictor
// << 4 | shift, then 0. Each residue then gets the error feedback of the floats *error1 / *error2 with the
// predictor's pair, is scaled by 2^shift (as 0x1F6B40 makes the float of 1 << shift), rounded to the top four bits
// ((x + 0x800) & ~0xFFF, clamped to 16 bits) and packed low nibble first; *error2 = *error1 and *error1 = the
// quantized value >> shift minus the residue with feedback. Returns 0; f0 = the last error.
// 0x340-byte frame: the peaks +0, the residues +0x20 (0x70 per predictor), the clamped samples +0x250, the
// residues' address +0x290, ra +0x2A0, fp +0x2B0, s7..s0 +0x2C0..+0x330.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002e74c0 {
PS2X_DECOMP(0x2E74C0, EncodeAdpcmBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t samples = reg(ctx, 4), out = reg(ctx, 5), prev1 = reg(ctx, 6), prev2 = reg(ctx, 7);
    const uint32_t error1 = reg(ctx, 8), error2 = reg(ctx, 9); // s6, s7
    Frame f(ctx, 0x340);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0x330, 0x320, 0x310, 0x300, 0x2F0, 0x2E0, 0x2D0, 0x2C0, 0x2B0}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x2A0u, ra);
    const uint32_t peaks = sp, residues = sp + 0x20u, clamped = sp + 0x250u;
    constexpr uint32_t kCoefficients = 0x6853B0u;
    g.st32(sp + 0x290u, residues);
    float bestPeak = g.ldf(reg(ctx, 28) - 0x7D40u); // f5
    for (uint32_t i = 0; i < 28; ++i)
    {
        const int32_t s = static_cast<int16_t>(g.ld16(samples + i * 2u));
        g.st16(clamped + i * 2u, s >= 0x7800 ? 0x77FFu : s < -0x7800 ? 0x8800u : static_cast<uint32_t>(s));
    }

    // the predictors
    uint32_t best = 0; // s5
    uint32_t p = 0;    // t2
    int32_t last = 0, beforeLast = 0; // t0, t1
    for (;;)
    {
        last = static_cast<int32_t>(g.ld32(prev1));
        beforeLast = static_cast<int32_t>(g.ld32(prev2));
        const uint32_t peak = peaks + p * 4u, row = residues + p * 0x70u;
        g.st32(peak, 0);
        const float c1 = g.ldf(kCoefficients + p * 8u), c2 = g.ldf(kCoefficients + p * 8u + 4u);
        for (uint32_t i = 0; i < 28; ++i)
        {
            const int32_t s = static_cast<int16_t>(g.ld16(clamped + i * 2u));
            const float residue = add_s(cvtsw(s), add_s(mul_s(c1, cvtsw(last)), mul_s(c2, cvtsw(beforeLast))));
            g.stf(row + i * 4u, residue);
            const float size = abs_s(residue);
            if (lt_s(g.ldf(peak), size))
                g.stf(peak, size);
            beforeLast = last;
            last = static_cast<int16_t>(g.ld16(clamped + i * 2u));
        }
        if (lt_s(g.ldf(peak), bestPeak))
        {
            bestPeak = g.ldf(peak);
            best = p;
        }
        if (p++ == 0 && le_s(g.ldf(peaks), fbits(0x40E00000u))) // 7
        {
            best = 0;
            break;
        }
        if (p >= 5)
            break;
    }
    g.st32(prev1, static_cast<uint32_t>(last));
    int32_t peak = cvtws(g.ldf(peaks + best * 4u));
    g.st32(prev2, static_cast<uint32_t>(beforeLast));
    peak = peak > 0x7FFF ? 0x7FFF : peak < -0x8000 ? -0x8000 : peak;
    // the shift
    uint32_t shift = 0;          // s3
    int32_t bit = 0x4000;        // s1
    if (((peak + 0x800) & 0x4000) == 0)
    {
        shift = 1;
        for (;;)
        {
            bit >>= 1;
            if (shift >= 12 || ((peak + (bit >> 3)) & bit) != 0)
                break;
            ++shift;
        }
    }
    g.st8(out, (best << 4) | (shift & 0xFu));
    g.st8(out + 1u, 0);
    // 2^shift as a float (the loop's registers as the game leaves them)
    setReg64(ctx, 4, 1ull << (shift & 63u));
    const bool early = p < 5; // (predictor 0 won at once: the loop's pointers were not moved on)
    setReg(ctx, 5, peaks + (early ? 0u : 5u * 4u));
    setReg(ctx, 8, static_cast<uint32_t>(last));
    setReg(ctx, 9, static_cast<uint32_t>(beforeLast));
    setReg(ctx, 10, p);
    setReg(ctx, 11, early ? 0u : 5u * 0x70u);
    call(rdram, ctx, runtime, 0x1F6B40u);
    const float scale = ctx->f[0]; // f4
    const float c1 = g.ldf(kCoefficients + best * 8u), c2 = g.ldf(kCoefficients + best * 8u + 4u);
    uint32_t at = out + 2u; // s2
    const uint32_t row = residues + best * 0x70u;
    for (uint32_t i = 0; i < 28; ++i)
    {
        const float fed = add_s(add_s(g.ldf(row + i * 4u), mul_s(c1, g.ldf(error1))), mul_s(c2, g.ldf(error2)));
        int32_t q = static_cast<int32_t>(static_cast<uint32_t>(cvtws(mul_s(fed, scale)) + 0x800) & 0xFFFFF000u);
        q = q > 0x7FFF ? 0x7FFF : q < -0x8000 ? -0x8000 : q;
        if ((i & 1u) != 0)
        {
            g.st8(at, g.ld8(at) | (static_cast<uint32_t>(q >> 8) & 0xFFFFFFF0u));
            ++at;
        }
        else
            g.st8(at, static_cast<uint32_t>(q >> 12) & 0xFu);
        const float before = g.ldf(error1);
        const float quantized = cvtsw(q >> (shift & 31u));
        g.stf(error2, before);
        ctx->f[0] = sub_s(quantized, fed);
        g.stf(error1, ctx->f[0]);
    }
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
} // namespace fn_002e74c0

// ===== 0x2E7820 ConvertSoundData3 (was 002e7820_ConvertSoundData3.cpp) =====
// 0x2E7820 ConvertSoundData3(from, data, start, to, out, sizeOut): the third sound converter, like 0x2E7150 but
// for blocks of 64 samples in 36 bytes. The formats: +4 the name, +8 the data size, +0xD the channel count.
// sizeOut (or a word in the frame when it is 0) gets where the converted part starts.
// - from is named 0x6AF100 and to 0x6AF130 or 0x6AF190 (0x2DF450 = 0): start = ((start / 2 + 63) / 64) * 36,
//   perChannel = ((size / channels / 2 + 63) / 64) * 36, and the result is perChannel * channels - start.
//   With an out buffer each channel (split out of the interleaved samples into a 0x2DC230(1, size, 0x10806)
//   buffer first when to has 2+ channels; 0 when that fails) is cleared (0x3124F4) and encoded by
//   0x2E83A8(samples + start, length - start, block, 1, 0, perChannel - start); with 2+ channels the
//   blocks are interleaved back in pieces of 0x2DD478(to) bytes (0x1D7F70 each), copied to out and the buffer
//   freed (0x2DC200).
// - otherwise, for 1 channel: start = start / 36 * 128 and the size size / 36 * 128; for 2: / 72 * 256;
//   for any other count both stay as they were (the size 0). The result is size - start, and with an out
//   buffer out + start is cleared for that length and 0x2E8418(from, data + start, out + start) decodes it.
// 0xC0-byte frame: +4 data, +8 start, +0xC out, +0x10 sizeOut, +0x14 the result, ra +0x20, fp +0x30,
// s7..s0 +0x40..+0xB0 (the size word at +0 when sizeOut is 0).
// PS2RECOMP-QUIRK: divu by 0 (a from with 0 channels) leaves lo all ones and the game's break 7 does not stop
// it, so perChannel is worked out from 0xFFFFFFFF; on the real EE the break traps (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
namespace fn_002e7820 {
PS2X_DECOMP(0x2E7820, ConvertSoundData3, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4);
    const uint32_t to = reg(ctx, 7);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    const uint32_t sizeOutArg = reg(ctx, 9);
    const uint32_t sizeOut = sizeOutArg != 0 ? sizeOutArg : sp;
    setReg(ctx, 9, sizeOut);
    g.st32(sp + 4u, reg(ctx, 5));
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const uint32_t slotOf[9] = {0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x20u, reg64(ctx, 31));
    setReg(ctx, 20, from);
    setReg(ctx, 30, to);
    g.st32(sp + 8u, reg(ctx, 6));
    g.st32(sp + 0xCu, reg(ctx, 8));
    g.st32(sp + 0x10u, sizeOut);
    g.st32(sp + 0x14u, 0);

    setReg(ctx, 4, g.ld32(from + 4u));
    setReg(ctx, 5, 0x6AF100u);
    call(rdram, ctx, runtime, 0x2DF450u);
    bool encode = reg64(ctx, 2) == 0;
    if (encode)
    {
        setReg(ctx, 4, g.ld32(to + 4u));
        setReg(ctx, 5, 0x6AF130u);
        call(rdram, ctx, runtime, 0x2DF450u);
        if (reg64(ctx, 2) != 0)
        {
            setReg(ctx, 4, g.ld32(to + 4u));
            setReg(ctx, 5, 0x6AF190u);
            call(rdram, ctx, runtime, 0x2DF450u);
            encode = reg64(ctx, 2) == 0;
        }
    }

    uint32_t result;
    if (!encode)
    {
        const uint32_t channels = g.ld8(from + 0xDu);
        if (channels == 1u || channels == 2u)
        {
            const uint32_t group = channels == 1u ? 36u : 72u, shift = channels == 1u ? 7u : 8u;
            g.st32(g.ld32(sp + 0x10u), g.ld32(sp + 8u) / group << shift);
            g.st32(sp + 0x14u, g.ld32(from + 8u) / group << shift);
        }
        const uint32_t startOut = g.ld32(g.ld32(sp + 0x10u));
        result = g.ld32(sp + 0x14u) - startOut;
        g.st32(sp + 0x14u, result);
        const uint32_t out = g.ld32(sp + 0xCu);
        if (out != 0)
        {
            g.st32(sp + 0xCu, out + startOut);
            setReg(ctx, 4, g.ld32(sp + 0xCu));
            setReg(ctx, 5, 0);
            setReg(ctx, 6, g.ld32(sp + 0x14u));
            call(rdram, ctx, runtime, 0x3124F4u);
            const uint32_t at = g.ld32(sp + 4u) + g.ld32(sp + 8u);
            g.st32(sp + 4u, at);
            setReg(ctx, 4, from);
            setReg(ctx, 5, at);
            setReg(ctx, 6, g.ld32(sp + 0xCu));
            call(rdram, ctx, runtime, 0x2E8418u);
            result = g.ld32(sp + 0x14u);
        }
    }
    else
    {
        const uint32_t start = g.ld32(sp + 8u);
        const uint32_t channels = g.ld8(from + 0xDu);
        const uint32_t size = g.ld32(from + 8u);
        uint32_t perChannelIn = channels != 0 ? size / channels : 0xFFFFFFFFu;
        setReg(ctx, 18, perChannelIn);
        const uint32_t startOut = (((start >> 1) + 0x3Fu) >> 6) * 36u;
        g.st32(g.ld32(sp + 0x10u), startOut);
        const uint32_t channels2 = g.ld8(from + 0xDu);
        setReg(ctx, 8, channels2); // t0 keeps the channel count into the calls
        const uint32_t perChannel = (((perChannelIn >> 1) + 0x3Fu) >> 6) * 36u;
        setReg(ctx, 22, perChannel);
        result = perChannel * channels2 - startOut;
        g.st32(sp + 0x14u, result);
        if (g.ld32(sp + 0xCu) != 0)
        {
            bool ok = true;
            const uint32_t data = g.ld32(sp + 4u);
            uint32_t samples = data;
            uint32_t ch = channels2;
            setReg(ctx, 23, samples);
            if (g.ld8(to + 0xDu) >= 2u)
            {
                setReg(ctx, 4, 1);
                setReg(ctx, 5, g.ld32(from + 8u));
                setReg(ctx, 6, 0x10806u);
                call(rdram, ctx, runtime, 0x2DC230u);
                samples = reg(ctx, 2);
                setReg(ctx, 23, samples);
                if (samples == 0)
                {
                    ok = false;
                    result = 0;
                }
                else
                {
                    // Split the interleaved samples into one run per channel.
                    ch = g.ld8(from + 0xDu);
                    setReg(ctx, 8, ch);
                    perChannelIn &= 0xFFFFFFFEu;
                    setReg(ctx, 18, perChannelIn);
                    if (ch != 0)
                    {
                        uint32_t c = 0;
                        do
                        {
                            uint32_t src = g.ld32(sp + 4u) + c * 2u;
                            uint32_t dst = perChannelIn * c + samples;
                            for (uint32_t left = perChannelIn; left != 0; left -= 2u)
                            {
                                g.st16(dst, g.ld16(src));
                                dst += 2u;
                                src += g.ld8(from + 0xDu) * 2u;
                            }
                            ++c;
                            setReg(ctx, 19, c);
                            ch = g.ld8(from + 0xDu);
                            setReg(ctx, 8, ch);
                        } while (c < ch);
                    }
                }
            }
            if (ok)
            {
                // Encode each channel.
                if (ch != 0)
                {
                    uint32_t offset = 0;
                    uint32_t at = samples + g.ld32(sp + 8u);
                    uint32_t c = 0;
                    do
                    {
                        ++c;
                        setReg(ctx, 19, c);
                        setReg(ctx, 17, at);
                        const uint32_t block = g.ld32(sp + 0xCu) + g.ld32(g.ld32(sp + 0x10u)) + offset;
                        setReg(ctx, 16, block);
                        offset += perChannel;
                        setReg(ctx, 21, offset);
                        setReg(ctx, 4, block);
                        setReg(ctx, 5, 0);
                        setReg(ctx, 6, perChannel);
                        call(rdram, ctx, runtime, 0x3124F4u);
                        setReg(ctx, 4, at);
                        setReg(ctx, 5, perChannelIn - g.ld32(sp + 8u));
                        setReg(ctx, 6, block);
                        setReg(ctx, 7, 1);
                        setReg(ctx, 8, 0);
                        setReg(ctx, 9, perChannel - g.ld32(g.ld32(sp + 0x10u)));
                        call(rdram, ctx, runtime, 0x2E83A8u);
                        at += perChannelIn;
                    } while (c < g.ld8(from + 0xDu));
                }
                if (g.ld8(to + 0xDu) >= 2u)
                {
                    // Interleave the channels again, a piece of 0x2DD478(to) bytes at a time.
                    setReg(ctx, 4, to);
                    call(rdram, ctx, runtime, 0x2DD478u);
                    const uint32_t piece = reg(ctx, 2);
                    setReg(ctx, 20, piece);
                    for (uint32_t c = 0; c < g.ld8(to + 0xDu);)
                    {
                        uint32_t src = g.ld32(sp + 0xCu) + perChannel * c;
                        uint32_t dst = piece * c + samples;
                        uint32_t left = perChannel;
                        if (left != 0)
                        {
                            do
                            {
                                setReg(ctx, 4, dst);
                                setReg(ctx, 5, src);
                                setReg(ctx, 6, piece);
                                src += piece;
                                setReg(ctx, 17, src);
                                call(rdram, ctx, runtime, 0x1D7F70u);
                                left -= piece;
                                setReg(ctx, 18, left);
                                dst += piece * g.ld8(to + 0xDu);
                                setReg(ctx, 16, dst);
                            } while (left != 0);
                        }
                        ++c;
                        setReg(ctx, 19, c);
                    }
                    setReg(ctx, 4, g.ld32(sp + 0xCu));
                    setReg(ctx, 5, samples);
                    setReg(ctx, 6, perChannel * g.ld8(to + 0xDu));
                    call(rdram, ctx, runtime, 0x1D7F70u);
                    setReg(ctx, 4, samples);
                    call(rdram, ctx, runtime, 0x2DC200u);
                }
                result = g.ld32(sp + 0x14u);
            }
        }
    }
    setReg(ctx, 2, result);
    for (int i = 0; i < 9; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, g.ld64(sp + 0x20u));
    retVoid(ctx);
}
} // namespace fn_002e7820

// ===== 0x2E7C18 DecodeDeltaPairs2E7C18 (was 002e7c18_DecodeDeltaPairs2E7C18.cpp) =====
// 0x2E7C18 DecodeDeltaPairs2E7C18 (src, dst, groups): unpacks `groups` groups of 64 (x, y) u16 pairs. Each group starts with two words: the low
// halves are the first x / y, bits 16-22 the starting step indices (both must be below 0x59, else it returns 0). Then 8
// rows of two words (x nibbles, y nibbles), each nibble stepped through 0x2E8490(nibble, &value, &step); the last row
// gives only 7, so a group is 1 + 63 pairs. Returns 1
#include "decomp_d.h"
namespace fn_002e7c18 {
PS2X_DECOMP(0x2E7C18, DecodeDeltaPairs2E7C18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    const uint32_t groups = arg(ctx, 2);
    const Frame frame(ctx, 0xB0);
    const uint32_t x = frame.at(0), xStep = frame.at(4), y = frame.at(8), yStep = frame.at(0xC);
    auto emit = [&]() {
        g.st16(dst, g.ld16(x));
        dst += 2;
        g.st16(dst, g.ld16(y));
        dst += 2;
    };
    for (uint32_t left = groups; left != 0; --left)
    {
        uint32_t xs = g.ld32(src);
        src += 4;
        uint32_t ys = g.ld32(src);
        src += 4;
        const uint32_t xi = (xs >> 16) & 0x7F, yi = (ys >> 16) & 0x7F;
        g.st32(x, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(xs))));
        g.st32(y, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(ys))));
        g.st32(xStep, xi);
        g.st32(yStep, yi);
        if (xi >= 0x59 || yi >= 0x59)
        {
            ret(ctx, 0);
            return;
        }
        emit();
        for (int row = 0; row < 8; ++row)
        {
            xs = g.ld32(src);
            src += 4;
            ys = g.ld32(src);
            src += 4;
            for (int k = 0; k < (row == 7 ? 7 : 8); ++k)
            {
                jal(rdram, ctx, runtime, 0x2E8490u, {xs & 0xF, x, xStep});
                xs >>= 4;
                jal(rdram, ctx, runtime, 0x2E8490u, {ys & 0xF, y, yStep});
                ys >>= 4;
                emit();
            }
        }
    }
    ret(ctx, 1);
}
} // namespace fn_002e7c18

// ===== 0x2E7DA0 Call2E4898WithOut (was 002e7da0_Call2E4898WithOut.cpp) =====
// 0x2E7DA0 Call2E4898WithOut (a, b, c, d): calls 0x2E4898(a, b, d, c, &out) (t0 = &out in a 0x20-byte stack frame); returns out
#include "decomp_d.h"
namespace fn_002e7da0 {
PS2X_DECOMP(0x2E7DA0, Call2E4898WithOut, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    setReg(ctx, 8, frame.at(0));
    jal(rdram, ctx, runtime, 0x2E4898u, {arg(ctx, 0), arg(ctx, 1), arg(ctx, 3), arg(ctx, 2)});
    ret(ctx, g.ld32(frame.at(0)));
}
} // namespace fn_002e7da0

// ===== 0x2E7DD0 Call2E4898Defaults (was 002e7dd0_Call2E4898Defaults.cpp) =====
// 0x2E7DD0 Call2E4898Defaults (a, b, c): returns 0x2E4898(a, b, c, 0, 0) (a3 and t0 zero)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e7dd0 {
PS2X_DECOMP(0x2E7DD0, Call2E4898Defaults, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 8, 0);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2E4898u, {arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), 0u})), retVoid(ctx));
}
} // namespace fn_002e7dd0

// ===== 0x2E7DF0 ConvertSampleFormat (was 002e7df0_ConvertSampleFormat.cpp) =====
// 0x2E7DF0 ConvertSampleFormat (stream, data, offset, -, dst, &start): when the stream's format name (+4) is the one at 0x6AF100
// (0x2DF450 gives 0) the 16-bit samples from data + offset become floats (times 1/32768) at dst + 2 * offset; otherwise
// floats become 16-bit samples (times 32768) at dst + offset / 2; start (or a local) gets the output offset; returns the
// output size (stream->+8 doubled or halved)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002e7df0 {
PS2X_DECOMP(0x2E7DF0, ConvertSampleFormat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t stream = arg(ctx, 0), data = arg(ctx, 1), offset = arg(ctx, 2), dst = arg(ctx, 4);
    uint32_t start = frame.at(0);
    if (reg64(ctx, 9) != 0)
        start = arg(ctx, 5);
    g.st32(frame.at(0), 0);
    setReg(ctx, 4, g.ld32(stream + 4));
    setReg(ctx, 5, 0x6AF100u);
    jal(rdram, ctx, runtime, 0x2DF450u);
    const uint32_t size = g.ld32(stream + 8);
    uint32_t total;
    if (reg64(ctx, 2) == 0)
    {
        const uint32_t at = offset * 2;
        g.st32(start, at);
        total = size * 2;
        const uint32_t n = (total - at) >> 2;
        if (dst != 0)
        {
            uint32_t from = data + offset, to = dst + at;
            for (uint32_t i = 0; i < n; i++, from += 2, to += 4)
            {
                ctx->f[0] = mul_s(cvtsw(static_cast<int16_t>(g.ld16(from))), fbits(0x38000000u));
                g.stf(to, ctx->f[0]);
            }
        }
    }
    else
    {
        const uint32_t at = offset >> 1;
        g.st32(start, at);
        total = size >> 1;
        const uint32_t n = (total - at) >> 1;
        if (dst != 0)
        {
            uint32_t from = data + offset, to = dst + at;
            for (uint32_t i = 0; i < n; i++, from += 4, to += 2)
            {
                ctx->f[0] = mul_s(g.ldf(from), fbits(0x47000000u));
                g.st16(to, static_cast<uint16_t>(cvtws(ctx->f[0])));
            }
        }
    }
    ret(ctx, total);
}
} // namespace fn_002e7df0

// ===== 0x2E7F28 EncodeBlocks2E7F28 (was 002e7f28_EncodeBlocks2E7F28.cpp) =====
// 0x2E7F28 EncodeBlocks2E7F28 (src, bytes, dst, stride, start, room): encodes 16-bit samples into 16-byte blocks of 28 samples each (an
// ADPCM-style encoder; 0x2E74C0(samples, out, &a, &b, &c, &d) does one block, its four state words living on the stack,
// the first two words and two floats starting at 0). Samples are taken from src at (start + pos) with the (signed byte)
// stride between them, bytes / 2 in all, a short last block padded with zeros. Each block gets byte 1 = 2 and is copied
// to dst; it goes on while another 16 bytes fit in room. Returns the bytes written (0 when room is below 16)
#include "decomp_d.h"
namespace fn_002e7f28 {
PS2X_DECOMP(0x2E7F28, EncodeBlocks2E7F28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), count = arg(ctx, 1) >> 1, room = arg(ctx, 5);
    uint32_t dst = arg(ctx, 2);
    const int32_t stride = static_cast<int8_t>(arg(ctx, 3)), start = static_cast<int8_t>(arg(ctx, 4));
    const Frame frame(ctx, 0x120);
    ctx->f[0] = 0.0f; // mtc1 zero (the start value of the two float state words)
    const uint32_t out = frame.at(0), samples = frame.at(0x10);
    const uint32_t st0 = frame.at(0x50), st1 = frame.at(0x54), st2 = frame.at(0x58), st3 = frame.at(0x5C);
    g.st32(frame.at(0x64), static_cast<uint32_t>(start));
    g.st32(frame.at(0x60), src);
    g.st32(frame.at(0x68), count);
    g.st32(st3, 0);
    g.st32(st0, 0);
    g.st32(st1, 0);
    g.st32(st2, 0);
    uint32_t written = 0;
    if (static_cast<int32_t>(room) < 0x10)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(frame.at(0x70), st0);
    g.st32(frame.at(0x74), st1);
    g.st32(frame.at(0x78), st2);
    g.st32(frame.at(0x6C), static_cast<uint32_t>(stride * 28));
    int32_t pos = 0;
    do
    {
        int32_t take = static_cast<int32_t>(count) - pos;
        if (take >= 29)
            take = 28;
        int32_t i = 0;
        if (take > 0)
        {
            uint32_t from = (static_cast<uint32_t>(pos + start) << 1) + src;
            for (; i < take; ++i, from += static_cast<uint32_t>(stride) << 1)
                g.st16(samples + 2 * i, g.ld16(from));
        }
        for (; i < 28; ++i)
            g.st16(samples + 2 * i, 0);
        jal(rdram, ctx, runtime, 0x2E74C0u, {samples, out, st0, st1, st2, st3});
        g.st8(out + 1, 2);
        pos += stride * 28;
        written += 16;
        for (uint32_t k = 0; k < 16; ++k)
            g.st8(dst + k, g.ld8(out + k));
        dst += 16;
    } while (static_cast<int32_t>(written + 16) <= static_cast<int32_t>(room));
    ret(ctx, written);
}
} // namespace fn_002e7f28

// ===== 0x2E80F0 DecodeAdpcm (was 002e80f0_DecodeAdpcm.cpp) =====
// 0x2E80F0 DecodeAdpcm (src, dst, blocks): decodes 16-byte sound ADPCM blocks into 28 16-bit samples each: byte 0 holds the filter
// (high nibble, coefficient pairs at 0x6853D8) and shift (low nibble), the 14 data bytes give two 4-bit samples each (low
// nibble first); each sample = (prev1 * k0 + prev2 * k1 + (nibble << (28 - shift))) >> 16, history kept across blocks;
// returns the last sample
#include "decomp_d.h"
namespace fn_002e80f0 {
PS2X_DECOMP(0x2E80F0, DecodeAdpcm, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    if (reg64(ctx, 6) == 0)
    {
        retVoid(ctx); // v0 is left as it came in
        return;
    }
    uint32_t blocks = arg(ctx, 2);
    int32_t prev1 = 0, prev2 = 0;
    do
    {
        const uint8_t head = g.ld8(src);
        const uint32_t k0 = g.ld32(0x6853D8u + (head >> 4) * 8), k1 = g.ld32(0x6853DCu + (head >> 4) * 8);
        const uint32_t shift = (28u - (head & 0xFu)) & 31u;
        src += 2;
        for (int i = 0; i < 14; i++)
        {
            const uint8_t data = g.ld8(src);
            const int32_t lo = static_cast<int32_t>(static_cast<uint32_t>(data) << 28) >> 28;
            int32_t s = static_cast<int32_t>(static_cast<uint32_t>(prev1) * k0 + static_cast<uint32_t>(prev2) * k1 +
                                             (static_cast<uint32_t>(lo) << shift)) >> 16;
            g.st16(dst, static_cast<uint16_t>(s));
            dst += 2;
            prev2 = prev1;
            prev1 = s;
            const int32_t hi = static_cast<int32_t>(static_cast<uint32_t>(data >> 4) << 28) >> 28;
            s = static_cast<int32_t>(static_cast<uint32_t>(prev1) * k0 + static_cast<uint32_t>(prev2) * k1 +
                                     (static_cast<uint32_t>(hi) << shift)) >> 16;
            src++;
            g.st16(dst, static_cast<uint16_t>(s));
            dst += 2;
            prev2 = prev1;
            prev1 = s;
        }
        blocks--;
    } while (blocks != 0);
    ret(ctx, static_cast<uint32_t>(prev1));
}
} // namespace fn_002e80f0

// ===== 0x2E8200 RepackAdpcmFrame (was 002e8200_RepackAdpcmFrame.cpp) =====
// 0x2E8200 RepackAdpcmFrame(codec, src, offset, header, out, outOffset): with an output buffer, clears a word and
// the output (the block size codec+8 bytes at out + *outOffset; *outOffset is first set to offset, outOffset being
// a word on the frame when 0), makes the header (MakeAdpcmHeader 0x2E6728(&word, size - offset, codec, header)) and,
// when that succeeds, repacks the blocks (RepackAdpcmBlocks 0x2E82F0(src + offset, size - offset, the output)).
// Returns size * the channel count (codec+0xD; 0 when the header fails). 0x3124F4 clears.
// 0xC0-byte frame: the word +0, the offset word +0x10, ra +0x20, fp +0x30, s7..s0 +0x40..+0xB0. Reached only
// through a pointer.
#include "ps2x_decomp.h"
namespace fn_002e8200 {
PS2X_DECOMP(0x2E8200, RepackAdpcmFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t codec = reg64(ctx, 4), src = reg64(ctx, 5), offset = reg64(ctx, 6), header = reg64(ctx, 7);
    const uint64_t out = reg64(ctx, 8), outOffset = reg64(ctx, 9);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x20u, reg64(ctx, 31));
    const uint64_t offsetWord = outOffset != 0 ? outOffset : sext(sp + 0x10u);
    const uint32_t c = static_cast<uint32_t>(codec);
    const uint32_t size = g.ld32(c + 8u);
    g.st32(static_cast<uint32_t>(offsetWord), static_cast<uint32_t>(offset));
    const uint32_t result = size * g.ld8(c + 0xDu); // (mult: the low word)
    const uint64_t s5 = sext(size - static_cast<uint32_t>(offset)), s1 = sext(static_cast<uint32_t>(src + offset));
    // the registers as the game keeps them
    setReg64(ctx, 16, offsetWord);
    setReg64(ctx, 17, offset);
    setReg(ctx, 18, size);
    setReg64(ctx, 19, codec);
    setReg64(ctx, 20, out);
    setReg64(ctx, 22, src);
    setReg64(ctx, 23, header);
    setReg(ctx, 30, result);
    uint32_t v0 = result;
    if (out != 0)
    {
        setReg64(ctx, 4, reg64(ctx, 29));
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 4);
        setReg64(ctx, 21, s5);
        call(rdram, ctx, runtime, 0x3124F4u);
        setReg64(ctx, 17, s1);
        const uint64_t at = sext(static_cast<uint32_t>(out) + g.ld32(static_cast<uint32_t>(offsetWord)));
        setReg64(ctx, 16, at);
        setReg64(ctx, 4, at);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, size);
        call(rdram, ctx, runtime, 0x3124F4u);
        setReg64(ctx, 4, reg64(ctx, 29));
        setReg64(ctx, 5, s5);
        setReg64(ctx, 6, codec);
        setReg64(ctx, 7, header);
        call(rdram, ctx, runtime, 0x2E6728u);
        const bool made = reg(ctx, 2) != 0;
        setReg64(ctx, 4, s1);
        if (!made)
            v0 = 0;
        else
        {
            setReg64(ctx, 5, s5);
            setReg64(ctx, 6, at);
            call(rdram, ctx, runtime, 0x2E82F0u);
        }
    }
    setReg(ctx, 2, v0);
    for (int i = 0; i < 9; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, g.ld64(sp + 0x20u));
    retVoid(ctx);
}
} // namespace fn_002e8200

// ===== 0x2E82F0 RepackAdpcmBlocks (was 002e82f0_RepackAdpcmBlocks.cpp) =====
// 0x2E82F0 RepackAdpcmBlocks(src, size, dst): converts size bytes (rounded up to 16-byte blocks) of PS2 ADPCM: each
// block {shift/filter byte, flags byte, 14 data bytes} becomes two halves {header, 7 data bytes} with the header's
// shift turned into 12 - shift and each data byte's nibbles swapped (flags dropped). Returns the blocks * 16.
#include "ps2x_decomp.h"
namespace fn_002e82f0 {
PS2X_DECOMP(0x2E82F0, RepackAdpcmBlocks, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t src = arg(ctx, 0), dst = arg(ctx, 2);
    const int32_t blocks = static_cast<int32_t>(arg(ctx, 1) + 15u) / 16; // (32-bit wrap, as the original)
    for (int32_t b = 0; b < blocks; ++b)
    {
        const uint32_t h = g.ld8(src);
        src += 2;
        const uint8_t hdr = static_cast<uint8_t>((h & 0xF0u) | (0xCu - (h & 0xFu)));
        for (int half = 0; half < 2; ++half)
        {
            g.st8(dst++, hdr);
            for (int i = 0; i < 7; ++i)
            {
                const uint32_t v = g.ld8(src++);
                g.st8(dst++, static_cast<uint8_t>((v >> 4) | (v << 4)));
            }
        }
    }
    ret(ctx, static_cast<uint32_t>(blocks) * 16);
}
} // namespace fn_002e82f0

// ===== 0x2E83A8 Decode2E83A8 (was 002e83a8_Decode2E83A8.cpp) =====
// 0x2E83A8 Decode2E83A8 (a, n, c, k): k as a signed byte; q = (n >> 1) / k (signed; by 0: the game's break 7); k == 1:
// returns 0x2E8790(a, c, q); k == 2: 0x2E88C0(a, c, q); else 0
#include "decomp_d.h"
namespace fn_002e83a8 {
PS2X_DECOMP(0x2E83A8, Decode2E83A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), n = arg(ctx, 1), c = arg(ctx, 2);
    const uint32_t k = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(arg(ctx, 3))));
    const uint32_t q = divLo(ctx, static_cast<uint32_t>(static_cast<int32_t>(n) >> 1), k);
    if (k == 0)
        divZeroBreak(rdram, ctx, runtime);
    uint32_t r = 0;
    if (k == 1)
        r = jal(rdram, ctx, runtime, 0x2E8790u, {a, c, q});
    else if (k == 2)
        r = jal(rdram, ctx, runtime, 0x2E88C0u, {a, c, q});
    ret(ctx, r);
}
} // namespace fn_002e83a8
