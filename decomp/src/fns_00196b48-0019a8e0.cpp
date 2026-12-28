// Hand-written game functions 0x196B48 to 0x19A8E0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x196B48 FreeWithBuffer_196B48
//   0x196B88 CallWithZero_196B88
//   0x196BA8 FindNthByName_196BA8
//   0x196C70 FormatNth_196C70
//   0x196D70 FindNthMatch_196D70
//   0x196E60 ReadHeader_196E60
//   0x196F00 FreeMina_196F00
//   0x196F48 MovingSpheresMeet
//   0x197100 IdHash
//   0x197160 StrEqual
//   0x1971A0 StrEqualNoCase
//   0x1971F0 StrEqualNoCaseN
//   0x197250 SpheresTouch
//   0x1972E8 ParseTagStep
//   0x197430 ReadTagName
//   0x1975D0 IsWellFormedAttr
//   0x1977A8 Call197808Ex_1977A8
//   0x1977E0 Delete_1977E0
//   0x197808 CallMemsetThen1972E8_197808
//   0x197858 CountMatchesInside
//   0x1979A8 NameMatchesC
//   0x197A10 PathMatchesC
//   0x197A90 ReadQuotedFlag
//   0x197BA0 ReadQuotedFloat_197BA0
//   0x197CB0 ReadQuotedText
//   0x197DC8 ReadQuotedNumber
//   0x197F00 ReadQuotedValue
//   0x198008 ResetCounters9D4
//   0x198020 ScanPathFlags
//   0x1980B0 NamesMatch
//   0x198198 CreatePuzzleBoxes_198198
//   0x198A58 Destruct_198A58
//   0x198B00 CallSetFloat4CThenSetTreeFloat50_198B00
//   0x198B60 Init_198B60
//   0x198C60 TakeFreeNode
//   0x198DB8 FeedListeners_198DB8
//   0x199028 Remove_199028
//   0x199188 DoNothing_199188
//   0x199190 SendPacket_199190
//   0x199288 CreateSingleton_199288
//   0x1992D0 Update_1992D0
//   0x199338 StepWorldFrame_199338
//   0x1993F0 SetValue_1993F0
//   0x199440 DoNothing_199440
//   0x199448 FreeNodeFor
//   0x199510 CountAndForward_199510
//   0x199548 Add_199548
//   0x1995B0 CountAndForward_1995B0
//   0x1995E8 Add_1995E8
//   0x199668 Call199028_199668
//   0x199690 NewChild_199690
//   0x199710 ReleaseAndClearC_199710
//   0x199760 DestroyStatics_199760
//   0x199780 Construct_199780
//   0x1998D0 ReadSound_1998D0
//   0x199AB8 StepFadeOut_199AB8
//   0x199B88 FileStatics_199B88
//   0x199C00 New199780_199C00
//   0x199C48 Destruct_199C48
//   0x199D88 HandleMessage_199D88
//   0x199E08 CopyPoseToGlobal6F8A60
//   0x199EE8 CallGlobal6F8A64Ex_199EE8
//   0x199F28 StaticConstructors_199F28
//   0x199F48 StaticDestructors_199F48
//   0x199F68 Construct_199F68
//   0x19A090 Destruct_19A090
//   0x19A1F0 StopSoundFor_19A1F0
//   0x19A2C0 ReadRecords_19A2C0
//   0x19A488 FileStatics_19A488
//   0x19A570 New199F68_19A570
//   0x19A5B8 StaticConstructors_19A5B8
//   0x19A5D8 StaticDestructors_19A5D8
//   0x19A5F8 Construct_19A5F8
//   0x19A778 Destruct_19A778
//   0x19A8E0 ReadRecords_19A8E0

// ===== 0x196B48 FreeWithBuffer_196B48 (was 00196b48_FreeWithBuffer_196B48.cpp) =====
// 0x196B48 FreeWithBuffer_196B48(obj): func_202350 (0x202350)(obj->+0x4) when that is set, then func_2022E0
// (0x2022E0)(obj) (frees it); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00196b48 {
PS2X_DECOMP(0x196B48, FreeWithBuffer_196B48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t buffer = g.ld32(static_cast<uint32_t>(obj) + 4);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
        call(rdram, ctx, runtime, 0x202350u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_00196b48

// ===== 0x196B88 CallWithZero_196B88 (was 00196b88_CallWithZero_196B88.cpp) =====
// 0x196B88 CallWithZero_196B88(a0, a1): func_196BA8 (0x196BA8)(a0, a1, 0); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00196b88 {
PS2X_DECOMP(0x196B88, CallWithZero_196B88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x196BA8u);
    retVoid(ctx);
}
} // namespace fn_00196b88

// ===== 0x196BA8 FindNthByName_196BA8 (was 00196ba8_FindNthByName_196BA8.cpp) =====
// 0x196BA8 FindNthByName_196BA8(table, name, n): table {count, entries}: returns the n-th entry (from 0) whose name
// (+0x14) equals name by the string compare hook at the word 0x7310B0 (0 = equal), or 0
#include "ps2x_decomp.h"
namespace fn_00196ba8 {
PS2X_DECOMP(0x196BA8, FindNthByName_196BA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5), n = reg64(ctx, 6);
    if (g.ld32(table) == 0)
        return ret(ctx, 0);
    uint64_t matches = 0;
    for (uint32_t i = 0; i < g.ld32(table); ++i)
    {
        const uint32_t entry = g.ld32(g.ld32(table + 4) + (i << 2));
        const uint32_t compare = g.ld32(0x7310B0u);
        setReg(ctx, 2, compare);
        setReg64(ctx, 4, name);
        setReg(ctx, 5, g.ld32(entry + 0x14));
        call(rdram, ctx, runtime, compare);
        if (reg64(ctx, 2) == 0)
        {
            if (matches == n)
                return ret(ctx, entry);
            ++matches;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_00196ba8

// ===== 0x196C70 FormatNth_196C70 (was 00196c70_FormatNth_196C70.cpp) =====
// 0x196C70 FormatNth_196C70(list, name, n): finds the n-th entry (from 0) of list {count, entries} whose +0x14 the
// engine's compare function (the pointer at 0x7310B0, called with the pattern 0x699B58) accepts (returns 0), and
// returns func_200E38 (0x200E38)(that entry or 0, 0x699B58, name). Returns 0 without a name.
#include "ps2x_decomp.h"
namespace fn_00196c70 {
PS2X_DECOMP(0x196C70, FormatNth_196C70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), name = arg(ctx, 1);
    const uint64_t n = reg64(ctx, 6); // compared as the whole register
    const Frame frame(ctx, 0xA0);
    if (name == 0)
        return ret(ctx, 0u);
    uint32_t found = 0;
    uint64_t matches = 0;
    for (uint32_t i = 0; i < g.ld32(list); ++i)
    {
        const uint32_t entry = g.ld32(g.ld32(list + 4) + i * 4);
        setReg(ctx, 4, 0x699B58u);
        setReg(ctx, 5, g.ld32(entry + 0x14));
        if (call(rdram, ctx, runtime, g.ld32(0x7310B0u)) != 0)
            continue;
        if (matches++ == n)
        {
            found = entry;
            break;
        }
    }
    call(rdram, ctx, runtime, 0x200E38u, {found, 0x699B58u, name});
    retVoid(ctx);
}
} // namespace fn_00196c70

// ===== 0x196D70 FindNthMatch_196D70 (was 00196d70_FindNthMatch_196D70.cpp) =====
// 0x196D70 FindNthMatch_196D70(table, n): goes through the table {count, entries +4} and asks the RenderWare hook at
// 0x7310B0 (engine +0x24) about each entry's name +0x14 as hook(0x699B68, name); the n-th entry (from 0) it answers
// 0 for gives the result: that entry's +0x18 (0 for a null entry). 0 when there are not that many.
#include "ps2x_decomp.h"
namespace fn_00196d70 {
PS2X_DECOMP(0x196D70, FindNthMatch_196D70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    const uint64_t n = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    if (g.ld32(table) == 0)
        return ret(ctx, 0u);
    uint64_t seen = 0;
    for (uint64_t i = 0; i < sext(g.ld32(table)); ++i)
    {
        const uint32_t entry = g.ld32(g.ld32(table + 4) + static_cast<uint32_t>(i) * 4);
        setReg(ctx, 4, 0x699B68u);
        setReg(ctx, 5, g.ld32(entry + 0x14));
        call(rdram, ctx, runtime, g.ld32(0x7310B0u));
        if (reg64(ctx, 2) != 0)
            continue;
        if (seen++ == n)
            return ret(ctx, entry != 0 ? g.ld32(entry + 0x18) : 0u);
    }
    ret(ctx, 0u);
}
} // namespace fn_00196d70

// ===== 0x196E60 ReadHeader_196E60 (was 00196e60_ReadHeader_196E60.cpp) =====
// 0x196E60 ReadHeader_196E60(stream, x): reads three header words into the stack (func_24D518 (0x24D518)(stream,
// dst, 4) each), the word 0x338BC0 = x, makes the 8-byte record {tag, data} (func_2023C0 (0x2023C0)(8, 2)) with tag
// = the third word; data = func_1A0DD8 (0x1A0DD8)(stream) when the tag is 'ANIM' (0x4D494E41), else 0; returns it
#include "ps2x_decomp.h"
namespace fn_00196e60 {
PS2X_DECOMP(0x196E60, ReadHeader_196E60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), x = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    for (uint32_t i = 0; i < 3; ++i)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, frame.at(4 * i));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x24D518u);
    }
    call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
    const uint64_t recordWhole = reg64(ctx, 2);
    const uint32_t record = static_cast<uint32_t>(recordWhole);
    const uint32_t tag = g.ld32(frame.at(8));
    g.st32(0x338BC0u, static_cast<uint32_t>(x));
    g.st32(record, tag);
    g.st32(record + 4, 0);
    setReg(ctx, 4, tag);
    if (tag == 0x4D494E41u)
    {
        setReg64(ctx, 4, stream);
        call(rdram, ctx, runtime, 0x1A0DD8u);
        g.st32(record + 4, reg(ctx, 2));
    }
    setReg64(ctx, 2, recordWhole);
    retVoid(ctx);
}
} // namespace fn_00196e60

// ===== 0x196F00 FreeMina_196F00 (was 00196f00_FreeMina_196F00.cpp) =====
// 0x196F00 FreeMina_196F00(obj): when obj->+0 is the tag 'MINA' (0x4D494E41), func_1A1198 (0x1A1198)(obj->+0x4);
// then func_2022E0 (0x2022E0)(obj) (frees it); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00196f00 {
PS2X_DECOMP(0x196F00, FreeMina_196F00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t tag = g.ld32(static_cast<uint32_t>(obj));
    setReg(ctx, 2, 0x4D494E41u);
    setReg(ctx, 3, tag);
    if (tag == 0x4D494E41u)
        call(rdram, ctx, runtime, 0x1A1198u, {g.ld32(static_cast<uint32_t>(obj) + 4)});
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_00196f00

// ===== 0x196F48 MovingSpheresMeet (was 00196f48_MovingSpheresMeet.cpp) =====
// 0x196F48 MovingSpheresMeet(a, b): spheres {centre +0, a second point +0x10, radius +0x20}: with v =
// b.centre - a.centre, u = b.+0x10 - a.+0x10 and R = a.radius + b.radius: 1 if |v|^2 < R^2; else, if u is 0, 0;
// else 0 when the closest approach along u (at t = -2(u.v) / 2|u|^2) is still beyond R, else 1 unless the quadratic
// has no root ((2u.v)^2 - 4|u|^2(|v|^2 - R^2) < 0); f0 = what the last step left there

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00196f48 {
PS2X_DECOMP(0x196F48, MovingSpheresMeet, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const float rs = FPU_ADD_S(g.ldf(a + 0x20), g.ldf(b + 0x20));
    const float r2 = FPU_MUL_S(rs, rs);
    const float ux = FPU_SUB_S(g.ldf(b + 0x10), g.ldf(a + 0x10));
    const float uy = FPU_SUB_S(g.ldf(b + 0x14), g.ldf(a + 0x14));
    const float uz = FPU_SUB_S(g.ldf(b + 0x18), g.ldf(a + 0x18));
    const float vz = FPU_SUB_S(g.ldf(b + 8), g.ldf(a + 8));
    const float vx = FPU_SUB_S(g.ldf(b + 0), g.ldf(a + 0));
    const float vy = FPU_SUB_S(g.ldf(b + 4), g.ldf(a + 4));
    const float c = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(vx, vx), FPU_MUL_S(vy, vy)), FPU_MUL_S(vz, vz));
    const float uv = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(vx, ux), FPU_MUL_S(vy, uy)), FPU_MUL_S(vz, uz));
    const float uu = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(ux, ux), FPU_MUL_S(uy, uy)), FPU_MUL_S(uz, uz));
    const float b2 = FPU_ADD_S(uv, uv);
    ctx->f[0] = uv;
    if (setCC(ctx, FPU_C_LT_S(c, r2)))
    {
        ret(ctx, 1);
        return;
    }
    if (setCC(ctx, FPU_C_EQ_S(uu, 0.0f)))
    {
        ret(ctx, setCC(ctx, FPU_C_LT_S(c, r2)) ? 1u : 0u);
        return;
    }
    const float half = FPU_DIV_S(0.5f, uu);
    const float t = FPU_MUL_S(FPU_NEG_S(b2), half);
    const float at = FPU_ADD_S(FPU_MUL_S(FPU_ADD_S(FPU_MUL_S(uu, t), b2), t), c);
    ctx->f[0] = half;
    if (setCC(ctx, FPU_C_LT_S(r2, at)))
    {
        ret(ctx, 0);
        return;
    }
    const float k = FPU_MUL_S(FPU_MUL_S(uu, 4.0f), FPU_SUB_S(c, r2));
    ctx->f[0] = k;
    ret(ctx, setCC(ctx, FPU_C_LT_S(FPU_SUB_S(FPU_MUL_S(b2, b2), k), 0.0f)) ? 0u : 1u);
}
} // namespace fn_00196f48

// ===== 0x197100 IdHash (was 00197100_IdHash.cpp) =====
// 0x197100 IdHash(name, maxLength): the game's hash of a name (menu elements, ids), case-blind (bit 0x20 of each
// character dropped), of at most maxLength characters. Same as ps2xIdHash in the PC menus (0220), which has no limit.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version
namespace fn_00197100 {
PS2X_DECOMP(0x197100, IdHash, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoIdHash9903(&sg, arg(ctx, 0), arg(ctx, 1)));
    }
    const Guest g{rdram, ctx, runtime};
    uint32_t name = arg(ctx, 0), left = arg(ctx, 1);
    uint32_t h = 0;
    for (; left != 0; --left, ++name)
    {
        const uint8_t c = g.ld8(name);
        if (c == 0)
            break;
        const int32_t folded = static_cast<int8_t>(c & 0xDFu); // a signed char, as the game's compiler had it
        h = (h * 7u) ^ static_cast<uint32_t>(folded) ^ (h >> 29);
    }
    ret(ctx, h);
}
} // namespace fn_00197100

// ===== 0x197160 StrEqual (was 00197160_StrEqual.cpp) =====
// 0x197160 StrEqual(a, b): 1 when the two strings are the same, else 0.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version
namespace fn_00197160 {
PS2X_DECOMP(0x197160, StrEqual, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoStrEqual9903(&sg, arg(ctx, 0), arg(ctx, 1)));
    }
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    while (g.ld8(a) != 0 || g.ld8(b) != 0)
    {
        if (g.ld8(a) != g.ld8(b))
            return ret(ctx, 0);
        ++a;
        ++b;
    }
    ret(ctx, 1);
}
} // namespace fn_00197160

// ===== 0x1971A0 StrEqualNoCase (was 001971a0_StrEqualNoCase.cpp) =====
// 0x1971A0 StrEqualNoCase(a, b): 1 when the two strings are the same with bit 0x20 of each character dropped
// (upper and lower case alike), else 0. As in the game: a space also matches a string's end (both are 0 without
// that bit), and the compare then goes on past it.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version
namespace fn_001971a0 {
PS2X_DECOMP(0x1971A0, StrEqualNoCase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoStrEqualNoCase9903(&sg, arg(ctx, 0), arg(ctx, 1)));
    }
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    while (g.ld8(a) != 0 || g.ld8(b) != 0)
    {
        if ((g.ld8(a) & 0xDFu) != (g.ld8(b) & 0xDFu))
            return ret(ctx, 0);
        ++a;
        ++b;
    }
    ret(ctx, 1);
}
} // namespace fn_001971a0

// ===== 0x1971F0 StrEqualNoCaseN (was 001971f0_StrEqualNoCaseN.cpp) =====
// 0x1971F0 StrEqualNoCaseN(a, b, n): StrEqualNoCase for at most the first n characters (n = 0: 1).
#include "ps2x_decomp.h"
namespace fn_001971f0 {
PS2X_DECOMP(0x1971F0, StrEqualNoCaseN, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1), n = arg(ctx, 2);
    for (; n != 0; --n, ++a, ++b)
    {
        if (g.ld8(a) == 0 && g.ld8(b) == 0)
            break;
        if ((g.ld8(a) & 0xDFu) != (g.ld8(b) & 0xDFu))
            return ret(ctx, 0);
    }
    ret(ctx, 1);
}
} // namespace fn_001971f0

// ===== 0x197250 SpheresTouch (was 00197250_SpheresTouch.cpp) =====
// 0x197250 SpheresTouch(a, b): spheres {centre x y z at +0 +4 +8, radius +0x20}: returns 1 if the
// squared distance between the centres (x*x + y*y, then + z*z) <= (a.radius + b.radius) squared, else 0; leaves the
// squared distance in f0

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00197250 {
PS2X_DECOMP(0x197250, SpheresTouch, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    float r = FPU_ADD_S(g.ldf(a + 0x20), g.ldf(b + 0x20));
    r = FPU_MUL_S(r, r);
    const float dz = FPU_SUB_S(g.ldf(a + 8), g.ldf(b + 8));
    const float dx = FPU_SUB_S(g.ldf(a + 0), g.ldf(b + 0));
    const float dy = FPU_SUB_S(g.ldf(a + 4), g.ldf(b + 4));
    const float d2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
    ctx->f[0] = d2;
    ret(ctx, setCC(ctx, FPU_C_LE_S(d2, r)) ? 1u : 0u);
}
} // namespace fn_00197250

// ===== 0x1972E8 ParseTagStep (was 001972e8_ParseTagStep.cpp) =====
// 0x1972E8 ParseTagStep(s): one tag of a markup text: ResetCounters9D4 (0x198008)(s); s->+0x9D0 =
// 0x197430(s) (its name; none: error 1); with s->+0x9E0 set IsWellFormedAttr (0x1975D0)(s) must pass (error 2);
// ScanPathFlags (0x198020)(s); an opening tag (no '/' at the start) without a '/' at the end goes on the stack of
// names at s + 0x9EC (depth s->+0x9E8; error 3 past 256); a closing one must have one open (error 4) and, with
// s->+0x9E0 set, match its name (NamesMatch (0x1980B0), error 5), and takes it off; s->+0xDEC = the error (0 for
// none), which is returned
#include "ps2x_decomp.h"
namespace fn_001972e8 {
PS2X_DECOMP(0x1972E8, ParseTagStep, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const uint64_t sWhole = reg64(ctx, 4);
    auto fail = [&](uint32_t code) {
        g.st32(s + 0xDEC, code);
        ret(ctx, code);
    };
    call(rdram, ctx, runtime, 0x198008u);
    setReg64(ctx, 4, sWhole);
    const uint32_t name = call(rdram, ctx, runtime, 0x197430u);
    const uint64_t nameWhole = reg64(ctx, 2);
    g.st32(s + 0x9D0, name);
    if (nameWhole == 0)
    {
        fail(1);
        return;
    }
    if (g.ld32(s + 0x9E0) != 0)
    {
        setReg64(ctx, 4, sWhole);
        call(rdram, ctx, runtime, 0x1975D0u);
        if (reg64(ctx, 2) == 0)
        {
            fail(2);
            return;
        }
    }
    setReg64(ctx, 4, sWhole);
    call(rdram, ctx, runtime, 0x198020u);
    const uint32_t endsSlash = g.ld32(s + 0x9DC);
    if (g.ld32(s + 0x9D8) != 0)
    {
        if (endsSlash != 0)
        {
            fail(0);
            return;
        }
        const uint32_t depth = g.ld32(s + 0x9E8);
        g.st32(s + 0x9EC + depth * 4, g.ld32(s + 0x9D0));
        g.st32(s + 0x9E8, depth + 1);
        fail(depth < 0x100 ? 0u : 3u);
        return;
    }
    if (endsSlash == 0)
    {
        fail(0);
        return;
    }
    const uint32_t depth = g.ld32(s + 0x9E8);
    if (depth == 0)
    {
        fail(4);
        return;
    }
    if (g.ld32(s + 0x9E0) != 0)
    {
        setReg64(ctx, 4, sWhole);
        setReg(ctx, 5, g.ld32(s + 0x9D0));
        setReg(ctx, 6, g.ld32(s + 0x9EC + (depth - 1) * 4));
        call(rdram, ctx, runtime, 0x1980B0u);
        if (reg64(ctx, 2) == 0)
        {
            fail(5);
            return;
        }
    }
    const uint32_t top = g.ld32(s + 0x9E8) - 1;
    g.st32(s + 0x9E8, top);
    g.st32(s + 0x9EC + top * 4, 0);
    fail(0);
}
} // namespace fn_001972e8

// ===== 0x197430 ReadTagName (was 00197430_ReadTagName.cpp) =====
// 0x197430 ReadTagName(s): finds the next tag in the text at s->+4: from its '<' to the '>' (or the
// end), and moves s->+4 past it; returns 0 when there is no '<' or nothing after it, or when only spaces (bit 8 of
// the ctype table at 0x6B11D1) are inside; else the name with the spaces trimmed goes to s + 0xC (strncpy
// (0x312FA8), at most 0x9C3 bytes, length in s->+8, made lower case by strlwr (0x3172D8) unless s->+0x9E4 is set,
// ended with a 0) and the trimmed start is returned
#include "ps2x_decomp.h"
namespace fn_00197430 {
PS2X_DECOMP(0x197430, ReadTagName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const uint32_t ctype = 0x6B11D1u;
    auto ch = [&](uint32_t at) { return static_cast<int8_t>(g.ld8(at)); };
    auto isSpace = [&](uint32_t at) { return (g.ld8(ctype + static_cast<uint32_t>(static_cast<int32_t>(ch(at)))) & 8) != 0; };
    auto below = [](uint32_t a, uint32_t b) { return static_cast<uint64_t>(sext(a)) < static_cast<uint64_t>(sext(b)); };
    uint32_t start = g.ld32(s + 4);
    while (ch(start) != 0 && ch(start) != '<')
        ++start;
    uint32_t stop = start;
    if (ch(stop) != 0 && ch(stop) != '>')
    {
        ++stop;
        while (ch(stop) != 0 && ch(stop) != '>')
            ++stop;
    }
    g.st32(s + 4, stop + (ch(stop) != 0 ? 1u : 0u));
    if (ch(start) == 0 || ch(stop) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st8(s + 0xC, 0);
    uint32_t p = start + 1;
    while (below(p, stop) && ch(p) != 0 && isSpace(p))
        ++p;
    uint32_t q = stop - 1;
    while (below(p, q) && ch(q) != 0 && isSpace(q))
        --q;
    if (below(q, p))
    {
        ret(ctx, 0);
        return;
    }
    const int32_t n = static_cast<int32_t>(q - p + 1);
    const uint32_t len = n < 0x9C4 ? static_cast<uint32_t>(n) : 0x9C3u;
    g.st32(s + 8, len);
    call(rdram, ctx, runtime, 0x312FA8u, {s + 0xC, p, len});
    if (g.ld32(s + 0x9E4) == 0)
        call(rdram, ctx, runtime, 0x3172D8u, {s + 0xC});
    g.st8(s + 0xC + g.ld32(s + 8), 0);
    ret(ctx, p);
}
} // namespace fn_00197430

// ===== 0x1975D0 IsWellFormedAttr (was 001975d0_IsWellFormedAttr.cpp) =====
// 0x1975D0 IsWellFormedAttr(s): s = {+8 length, +0xC the text}: checks it reads like name, name=value,
// name="value" or a '/' at the start or end (character kinds from the table at 0x6B11D1: 8 space, 4 digit, 7 word
// characters; '_' counts as a word character), with a small state machine; returns 1 if it ends in a finished state,
// 0 for anything out of place (and for an empty text)
#include "ps2x_decomp.h"
namespace fn_001975d0 {
PS2X_DECOMP(0x1975D0, IsWellFormedAttr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const int32_t len = static_cast<int32_t>(g.ld32(s + 8));
    if (len == 0)
    {
        ret(ctx, 0);
        return;
    }
    // states: 0 start, 1 after a name and space, 2 in a name, 3 in a name (after the start), 4 space after a name,
    // 5 after '=', 6 in quotes, 7 after the closing quote
    uint32_t state = 0;
    bool slash = false;
    for (int32_t i = 0; i < len; ++i)
    {
        const int8_t c = static_cast<int8_t>(g.ld8(s + 0xC + i));
        const uint8_t kind = g.ld8(0x6B11D1u + static_cast<uint32_t>(static_cast<int32_t>(c)));
        if (kind & 8)
        {
            if (state == 0)
            {
                ret(ctx, 0);
                return;
            }
            if (state == 7 || state == 2)
                state = 1;
            else if (state == 3)
                state = 4;
            continue;
        }
        if (c == '"')
        {
            if ((state != 5 && state != 6) || slash)
            {
                ret(ctx, 0);
                return;
            }
            state = state == 5 ? 6 : 7;
            continue;
        }
        if (c == '/')
        {
            if (state == 6)
                continue;
            if ((i != 0 && i != static_cast<int32_t>(g.ld32(s + 8)) - 1) || slash)
            {
                ret(ctx, 0);
                return;
            }
            slash = true;
            continue;
        }
        if (c == '=')
        {
            if ((state != 6 && state != 4 && state != 3) || slash)
            {
                ret(ctx, 0);
                return;
            }
            state = 5;
            continue;
        }
        if (state == 6)
            continue;
        if (((kind & 7) == 0 && c != '_') || state == 7 || (slash && state == 1))
        {
            ret(ctx, 0);
            return;
        }
        if (state >= 2)
            continue;
        if (kind & 4)
        {
            ret(ctx, 0);
            return;
        }
        state = state == 0 ? 2 : 3;
    }
    ret(ctx, state == 2 || state == 7 || state == 1 ? 1u : 0u);
}
} // namespace fn_001975d0

// ===== 0x1977A8 Call197808Ex_1977A8 (was 001977a8_Call197808Ex_1977A8.cpp) =====
// 0x1977A8 Call197808Ex_1977A8(obj, value, value2, value3): obj->+0x9E0 = value3, then obj->+0x9E4 = value2, then
// *obj = value, then 0x197808(a0 as it came), then returns obj (64-bit)
#include "ps2x_decomp.h"
namespace fn_001977a8 {
PS2X_DECOMP(0x1977A8, Call197808Ex_1977A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), value2 = arg(ctx, 2), value3 = arg(ctx, 3);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    g.st32(obj + 0x9E0, value3);
    g.st32(obj + 0x9E4, value2);
    g.st32(obj, value);
    call(rdram, ctx, runtime, 0x197808u);
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001977a8

// ===== 0x1977E0 Delete_1977E0 (was 001977e0_Delete_1977E0.cpp) =====
// 0x1977E0 Delete_1977E0(obj, flags): a destructor with nothing to undo: when flags bit 0 is set, frees obj
// (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_001977e0 {
PS2X_DECOMP(0x1977E0, Delete_1977E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t flags = reg64(ctx, 5);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001977e0

// ===== 0x197808 CallMemsetThen1972E8_197808 (was 00197808_CallMemsetThen1972E8_197808.cpp) =====
// 0x197808 CallMemsetThen1972E8_197808(obj): obj->+4 = *obj, then obj->+0x9D0 = *obj, then memset (0x3124F4)(obj +
// 0x9EC, 0, 0x400), then obj->+0x9E8 = 0, then obj->+0xDEC = 0, then 0x1972E8(obj); returns what the last call
// returns
#include "ps2x_decomp.h"
namespace fn_00197808 {
PS2X_DECOMP(0x197808, CallMemsetThen1972E8_197808, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    const uint32_t t1 = g.ld32(obj);
    g.st32(obj + 4, t1);
    g.st32(obj + 0x9D0, t1);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x9EC, 0, 0x400u});
    g.st32(obj + 0x9E8, 0);
    g.st32(obj + 0xDEC, 0);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x1972E8u);
    retVoid(ctx);
}
} // namespace fn_00197808

// ===== 0x197858 CountMatchesInside (was 00197858_CountMatchesInside.cpp) =====
// 0x197858 CountMatchesInside(s, pat): with the parser state saved (s->+4, +8, +0xDEC, the name s->+0x9D0
// and the open name on top of the stack at s + 0x9EC; nothing when the depth s->+0x9E8 is 0 or above 255): parses
// tags (ParseTagStep (0x1972E8)) until one fails or the depth drops below where it started, counting the ones at the
// right depth (the start, or one deeper when PathMatchesC (0x197A10) fails) that NameMatchesC (0x1979A8)(s, pat)
// accepts; then puts the state back (the text through strncpy (0x312FA8)(s + 0xC, name, s->+8), ScanPathFlags
// (0x198020)(s)); returns the count
#include "ps2x_decomp.h"
namespace fn_00197858 {
PS2X_DECOMP(0x197858, CountMatchesInside, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const uint64_t sWhole = reg64(ctx, 4), patWhole = reg64(ctx, 5);
    const uint32_t depth = g.ld32(s + 0x9E8);
    const uint32_t top = depth - 1;
    if (top >= 0xFF)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t saved4 = g.ld32(s + 4);
    const uint32_t open = g.ld32(s + 0x9EC + top * 4);
    const uint32_t saved8 = g.ld32(s + 8);
    const uint32_t name = g.ld32(s + 0x9D0);
    const uint32_t savedErr = g.ld32(s + 0xDEC);
    g.st32(s + 4, open);
    uint32_t count = 0;
    while (true)
    {
        setReg64(ctx, 4, sWhole);
        call(rdram, ctx, runtime, 0x1972E8u);
        if (reg64(ctx, 2) != 0 || static_cast<int32_t>(g.ld32(s + 0x9E8)) < static_cast<int32_t>(depth))
            break;
        setReg64(ctx, 4, sWhole);
        setReg64(ctx, 5, patWhole);
        call(rdram, ctx, runtime, 0x1979A8u);
        if (reg64(ctx, 2) == 0)
            continue;
        setReg64(ctx, 4, sWhole);
        setReg64(ctx, 5, patWhole);
        call(rdram, ctx, runtime, 0x197A10u);
        const uint32_t want = reg64(ctx, 2) != 0 ? depth : depth + 1;
        if (g.ld32(s + 0x9E8) == want)
            ++count;
    }
    g.st32(s + 8, saved8);
    g.st32(s + 0x9E8, depth);
    g.st32(s + 0xDEC, savedErr);
    g.st32(s + 0x9EC + top * 4, open);
    const uint32_t len = g.ld32(s + 8);
    g.st32(s + 4, saved4);
    g.st32(s + 0x9D0, name);
    call(rdram, ctx, runtime, 0x312FA8u, {s + 0xC, name, len});
    setReg64(ctx, 4, sWhole);
    call(rdram, ctx, runtime, 0x198020u);
    ret(ctx, count);
}
} // namespace fn_00197858

// ===== 0x1979A8 NameMatchesC (was 001979a8_NameMatchesC.cpp) =====
// 0x1979A8 NameMatchesC(obj, s): 0 when obj->+0x9D8 is 0; 1 when s is 0 (all 64 bits); else 1 when
// 0x312DE0(obj + 0xC, s, strlen (0x312AE0)(s)) returns 0 (all 64 bits), else 0
#include "ps2x_decomp.h"
namespace fn_001979a8 {
PS2X_DECOMP(0x1979A8, NameMatchesC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    if (g.ld32(obj + 0x9D8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t n = call(rdram, ctx, runtime, 0x312AE0u, {s});
    call(rdram, ctx, runtime, 0x312DE0u, {obj + 0xC, s, n});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 1u);
}
} // namespace fn_001979a8

// ===== 0x197A10 PathMatchesC (was 00197a10_PathMatchesC.cpp) =====
// 0x197A10 PathMatchesC(obj, s): 0 when obj->+0x9DC is 0; 1 when s is 0 (all 64 bits); else 1 when
// 0x312DE0(name, s, strlen (0x312AE0)(s)) returns 0 (all 64 bits), else 0; name = obj + 0xC, past a leading
// '/'
#include "ps2x_decomp.h"
namespace fn_00197a10 {
PS2X_DECOMP(0x197A10, PathMatchesC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    if (g.ld32(obj + 0x9DC) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t name = g.ld8(obj + 0xC) == 0x2F ? obj + 0xD : obj + 0xC;
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t n = call(rdram, ctx, runtime, 0x312AE0u, {s});
    call(rdram, ctx, runtime, 0x312DE0u, {name, s, n});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 1u);
}
} // namespace fn_00197a10

// ===== 0x197A90 ReadQuotedFlag (was 00197a90_ReadQuotedFlag.cpp) =====
// 0x197A90 ReadQuotedFlag(s, key, out): no key (all 64 bits): 0; else looks for key in the text at
// s + 0xC with 0x317470 (again after each find that a word character or '_' follows, table at 0x6B11D1), then for
// the next two '"' (strchr (0x3126DC)): *out = (strcmp (0x31287C)(the text between them, the word at
// 0x699CF0) == 0) (the closing '"' briefly made 0) and
// returns 1; 0 when something is not found
#include "ps2x_decomp.h"
namespace fn_00197a90 {
PS2X_DECOMP(0x197A90, ReadQuotedFlag, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t keyWhole = reg64(ctx, 5);
    if (keyWhole == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, s + 0xC);
    call(rdram, ctx, runtime, 0x317470u);
    uint64_t p = reg64(ctx, 2);
    while (true)
    {
        if (p == 0)
        {
            ret(ctx, 0);
            return;
        }
        setReg64(ctx, 4, keyWhole);
        call(rdram, ctx, runtime, 0x312AE0u);
        const uint32_t after = static_cast<uint32_t>(p) + reg(ctx, 2);
        if (after == 0)
            break;
        const int8_t c = static_cast<int8_t>(g.ld8(after));
        if ((g.ld8(0x6B11D1u + static_cast<uint32_t>(static_cast<int32_t>(c))) & 7) == 0 && c != '_')
            break;
        setReg(ctx, 4, after);
        setReg64(ctx, 5, keyWhole);
        call(rdram, ctx, runtime, 0x317470u);
        p = reg64(ctx, 2);
    }
    setReg64(ctx, 4, p);
    setReg(ctx, 5, '"');
    const uint32_t open = call(rdram, ctx, runtime, 0x3126DCu) + 1;
    if (open == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x3126DCu, {open, '"'});
    const uint64_t closeWhole = reg64(ctx, 2);
    if (closeWhole == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t close = static_cast<uint32_t>(closeWhole);
    g.st8(close, 0);
    call(rdram, ctx, runtime, 0x31287Cu, {open, 0x699CF0u});
    g.st32(out, reg64(ctx, 2) == 0 ? 1u : 0u);
    g.st8(close, '"');
    ret(ctx, 1);
}
} // namespace fn_00197a90

// ===== 0x197BA0 ReadQuotedFloat_197BA0 (was 00197ba0_ReadQuotedFloat_197BA0.cpp) =====
// 0x197BA0 ReadQuotedFloat_197BA0(obj, key, out): finds key in the text at obj+0xC as a whole word (strstr 0x317470;
// a match followed by a letter, digit or '_' in the ctype table 0x6B11D1 is skipped), then reads the number between
// the next two '"' (strchr 0x3126DC, Call316FB8WithZero 0x314F58, SoftDoubleRepack_1F7E60 0x1F7E60) into *out as a
// float. Returns 1, or 0 when there is no key, no match or no closing quote.
#include "ps2x_decomp.h"
namespace fn_00197ba0 {
PS2X_DECOMP(0x197BA0, ReadQuotedFloat_197BA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1), out = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    if (key == 0)
        return ret(ctx, 0u);
    uint32_t match = call(rdram, ctx, runtime, 0x317470u, {obj + 0xC});
    for (;;)
    {
        if (match == 0)
            return ret(ctx, 0u);
        const uint32_t after = match + call(rdram, ctx, runtime, 0x312AE0u, {key});
        setReg(ctx, 4, after);
        if (after == 0)
            break;
        const int32_t c = static_cast<int8_t>(g.ld8(after));
        setReg(ctx, 5, static_cast<uint32_t>(c));
        if ((g.ld8(static_cast<uint32_t>(c) + 0x6B11D1u) & 7) == 0 && c != '_')
            break;
        match = call(rdram, ctx, runtime, 0x317470u, {after, key});
    }
    if (match == 0)
        return ret(ctx, 0u);
    const uint32_t start = call(rdram, ctx, runtime, 0x3126DCu, {match, '"'}) + 1;
    if (start == 0)
        return ret(ctx, 0u);
    const uint32_t end = call(rdram, ctx, runtime, 0x3126DCu, {start, '"'});
    if (end == 0)
        return ret(ctx, 0u);
    g.st8(end, 0);
    call(rdram, ctx, runtime, 0x314F58u, {start});
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F7E60u);
    g.stf(out, ctx->f[0]);
    g.st8(end, '"');
    ret(ctx, 1u);
}
} // namespace fn_00197ba0

// ===== 0x197CB0 ReadQuotedText (was 00197cb0_ReadQuotedText.cpp) =====
// 0x197CB0 ReadQuotedText(s, key, dst, n): no key (all 64 bits) or no dst: 0; else looks for key in the text at
// s + 0xC with 0x317470 (again after each find that a word character or '_' follows, table at 0x6B11D1), then for
// the next two '"' (strchr (0x3126DC)): strncpy (0x312FA8)(dst, the text between them, n) (the closing '"' briefly
// made 0) and
// returns 1; 0 when something is not found
#include "ps2x_decomp.h"
namespace fn_00197cb0 {
PS2X_DECOMP(0x197CB0, ReadQuotedText, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const uint64_t keyWhole = reg64(ctx, 5), dstWhole = reg64(ctx, 6), nWhole = reg64(ctx, 7);
    if (keyWhole == 0 || dstWhole == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, s + 0xC);
    call(rdram, ctx, runtime, 0x317470u);
    uint64_t p = reg64(ctx, 2);
    while (true)
    {
        if (p == 0)
        {
            ret(ctx, 0);
            return;
        }
        setReg64(ctx, 4, keyWhole);
        call(rdram, ctx, runtime, 0x312AE0u);
        const uint32_t after = static_cast<uint32_t>(p) + reg(ctx, 2);
        if (after == 0)
            break;
        const int8_t c = static_cast<int8_t>(g.ld8(after));
        if ((g.ld8(0x6B11D1u + static_cast<uint32_t>(static_cast<int32_t>(c))) & 7) == 0 && c != '_')
            break;
        setReg(ctx, 4, after);
        setReg64(ctx, 5, keyWhole);
        call(rdram, ctx, runtime, 0x317470u);
        p = reg64(ctx, 2);
    }
    setReg64(ctx, 4, p);
    setReg(ctx, 5, '"');
    const uint32_t open = call(rdram, ctx, runtime, 0x3126DCu) + 1;
    if (open == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x3126DCu, {open, '"'});
    const uint64_t closeWhole = reg64(ctx, 2);
    if (closeWhole == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t close = static_cast<uint32_t>(closeWhole);
    g.st8(close, 0);
    setReg64(ctx, 4, dstWhole);
    setReg(ctx, 5, open);
    setReg64(ctx, 6, nWhole);
    call(rdram, ctx, runtime, 0x312FA8u);
    g.st8(close, '"');
    ret(ctx, 1);
}
} // namespace fn_00197cb0

// ===== 0x197DC8 ReadQuotedNumber (was 00197dc8_ReadQuotedNumber.cpp) =====
// 0x197DC8 ReadQuotedNumber(s, key, out): no key (all 64 bits): 0; else looks for key in the text at
// s + 0xC with 0x317470 (again after each find that a word character or '_' follows, table at 0x6B11D1), then for
// the next two '"' (strchr (0x3126DC)): with the closing '"' briefly made 0, *out = 0x317200(text, &end on its stack,
// 16) (sign-extended from 32 bits) when the text has the word at 0x699CF8 in it (0x317470), else 0x314F78(text);
// returns 1; 0 when something is not found
#include "ps2x_decomp.h"
namespace fn_00197dc8 {
PS2X_DECOMP(0x197DC8, ReadQuotedNumber, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t keyWhole = reg64(ctx, 5);
    if (keyWhole == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x70);
    setReg(ctx, 4, s + 0xC);
    call(rdram, ctx, runtime, 0x317470u);
    uint64_t p = reg64(ctx, 2);
    while (true)
    {
        if (p == 0)
        {
            ret(ctx, 0);
            return;
        }
        setReg64(ctx, 4, keyWhole);
        call(rdram, ctx, runtime, 0x312AE0u);
        const uint32_t after = static_cast<uint32_t>(p) + reg(ctx, 2);
        if (after == 0)
            break;
        const int8_t c = static_cast<int8_t>(g.ld8(after));
        if ((g.ld8(0x6B11D1u + static_cast<uint32_t>(static_cast<int32_t>(c))) & 7) == 0 && c != '_')
            break;
        setReg(ctx, 4, after);
        setReg64(ctx, 5, keyWhole);
        call(rdram, ctx, runtime, 0x317470u);
        p = reg64(ctx, 2);
    }
    setReg64(ctx, 4, p);
    setReg(ctx, 5, '"');
    const uint32_t open = call(rdram, ctx, runtime, 0x3126DCu) + 1;
    if (open == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x3126DCu, {open, '"'});
    const uint64_t closeWhole = reg64(ctx, 2);
    if (closeWhole == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t close = static_cast<uint32_t>(closeWhole);
    g.st8(close, 0);
    call(rdram, ctx, runtime, 0x317470u, {open, 0x699CF8u});
    if (reg64(ctx, 2) != 0)
        g.st32(out, call(rdram, ctx, runtime, 0x317200u, {open, frame.at(0), 0x10}));
    else
        g.st32(out, call(rdram, ctx, runtime, 0x314F78u, {open}));
    g.st8(close, '"');
    ret(ctx, 1);
}
} // namespace fn_00197dc8

// ===== 0x197F00 ReadQuotedValue (was 00197f00_ReadQuotedValue.cpp) =====
// 0x197F00 ReadQuotedValue(s, key, out): no key (all 64 bits): 0; else looks for key in the text at
// s + 0xC with 0x317470 (again after each find that a word character or '_' follows, table at 0x6B11D1), then for
// the next two '"' (strchr (0x3126DC)): *out = 0x314F78(the text between them) (the closing '"' briefly made 0) and
// returns 1; 0 when something is not found
#include "ps2x_decomp.h"
namespace fn_00197f00 {
PS2X_DECOMP(0x197F00, ReadQuotedValue, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t keyWhole = reg64(ctx, 5);
    if (keyWhole == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, s + 0xC);
    call(rdram, ctx, runtime, 0x317470u);
    uint64_t p = reg64(ctx, 2);
    while (true)
    {
        if (p == 0)
        {
            ret(ctx, 0);
            return;
        }
        setReg64(ctx, 4, keyWhole);
        call(rdram, ctx, runtime, 0x312AE0u);
        const uint32_t after = static_cast<uint32_t>(p) + reg(ctx, 2);
        if (after == 0)
            break;
        const int8_t c = static_cast<int8_t>(g.ld8(after));
        if ((g.ld8(0x6B11D1u + static_cast<uint32_t>(static_cast<int32_t>(c))) & 7) == 0 && c != '_')
            break;
        setReg(ctx, 4, after);
        setReg64(ctx, 5, keyWhole);
        call(rdram, ctx, runtime, 0x317470u);
        p = reg64(ctx, 2);
    }
    setReg64(ctx, 4, p);
    setReg(ctx, 5, '"');
    const uint32_t open = call(rdram, ctx, runtime, 0x3126DCu) + 1;
    if (open == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x3126DCu, {open, '"'});
    const uint64_t closeWhole = reg64(ctx, 2);
    if (closeWhole == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t close = static_cast<uint32_t>(closeWhole);
    g.st8(close, 0);
    g.st32(out, call(rdram, ctx, runtime, 0x314F78u, {open}));
    g.st8(close, '"');
    ret(ctx, 1);
}
} // namespace fn_00197f00

// ===== 0x198008 ResetCounters9D4 (was 00198008_ResetCounters9D4.cpp) =====
// 0x198008 ResetCounters9D4(obj): zeroes obj+0x9DC, +0xC (byte), +8, +0x9D4, +0x9D8.
#include "ps2x_decomp.h"
namespace fn_00198008 {
PS2X_DECOMP(0x198008, ResetCounters9D4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x9DC, 0);
    g.st8(obj + 0xC, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0x9D4, 0);
    g.st32(obj + 0x9D8, 0);
    retVoid(ctx);
}
} // namespace fn_00198008

// ===== 0x198020 ScanPathFlags (was 00198020_ScanPathFlags.cpp) =====
// 0x198020 ScanPathFlags(s): s = {+8 length, +0xC the text}: s->+0x9D8 = 1 unless the text starts with
// '/', s->+0x9DC = 1 if it starts or ends with '/', and s->+0x9D4 goes up by one for each '=' in it; returns the end
// of the text (s + 0xC + length), or the length when it is 0 or less
#include "ps2x_decomp.h"
namespace fn_00198020 {
PS2X_DECOMP(0x198020, ScanPathFlags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const bool startsSlash = static_cast<int8_t>(g.ld8(s + 0xC)) == '/';
    const bool endsSlash = static_cast<int8_t>(g.ld8(g.ld32(s + 8) + s + 0xB)) == '/';
    g.st32(s + 0x9D8, startsSlash ? 0u : 1u);
    const int32_t len = static_cast<int32_t>(g.ld32(s + 8));
    g.st32(s + 0x9DC, startsSlash || endsSlash ? 1u : 0u);
    if (len <= 0)
    {
        ret(ctx, static_cast<uint32_t>(len));
        return;
    }
    int32_t i = 0;
    while (i < len)
    {
        const bool eq = static_cast<int8_t>(g.ld8(s + 0xC + i)) == '=';
        ++i;
        if (eq)
            g.st32(s + 0x9D4, g.ld32(s + 0x9D4) + 1);
    }
    ret(ctx, s + 0xC + static_cast<uint32_t>(i));
}
} // namespace fn_00198020

// ===== 0x1980B0 NamesMatch (was 001980b0_NamesMatch.cpp) =====
// 0x1980B0 NamesMatch(unused, a, b): each may start with a '/', which is skipped; returns 1 if
// strncmp (0x312DE0)(a, b, n) == 0 (all 64 bits) for n the length of the name at the start of a (word characters
// from the table at 0x6B11D1 (bits 7) and '_'), else 0; the name at b is walked the same way but not used
#include "ps2x_decomp.h"
namespace fn_001980b0 {
PS2X_DECOMP(0x1980B0, NamesMatch, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ct = 0x6B11D1u;
    auto kind = [&](int8_t c) { return g.ld8(ct + static_cast<uint32_t>(static_cast<int32_t>(c))); };
    auto isName = [&](int8_t c) { return (kind(c) & 7) != 0 || c == '_'; };
    uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    a += static_cast<int8_t>(g.ld8(a)) == '/' ? 1u : 0u;
    b += static_cast<int8_t>(g.ld8(b)) == '/' ? 1u : 0u;
    uint32_t end = a;
    if (isName(static_cast<int8_t>(g.ld8(a))))
    {
        do
            ++end;
        while (isName(static_cast<int8_t>(g.ld8(end))));
    }
    const uint32_t n = end - a;
    for (uint32_t q = b; isName(static_cast<int8_t>(g.ld8(q))); ++q)
    {
    }
    call(rdram, ctx, runtime, 0x312DE0u, {a, b, n});
    ret(ctx, reg64(ctx, 2) == 0 ? 1u : 0u);
}
} // namespace fn_001980b0

// ===== 0x198198 CreatePuzzleBoxes_198198 (was 00198198_CreatePuzzleBoxes_198198.cpp) =====
// 0x198198 CreatePuzzleBoxes(self, owner, layout, a, b, c, pos): builds the two collision boxes of a puzzle piece
// around owner's bounds (+0x50 / +0x5C, grown by 0.5): the outer one at self+0x10 (InitTimer2B2F18, SetPair28 40,
// AddCounts2D9000 10 10, AddCounts2D6F48 40 40, SetSizeC 0, SetField1C / SetField20 20, CreateObject20 with 1.0 into
// self+0) with an 8 x 8 bit grid (CreateBitGrid, self+8), and the inner one at self+0x8C (the same without the
// 2D9000 / field 20 steps, into self+4) with a 6 x 6 grid (self+0xC). The grids get the piece's fixed outline
// (bits row * width + column) and are attached (GetField0, Call2B7D08Self). Then self keeps the 0x78-byte layout
// (+0x110), a and b (+0x188 / +0x18C), owner (+0x108), a new value pair (CreateWithTwoValues (owner, 0), +0x10C,
// SetHalf5A 1) set up with c (0x198B00), added to the outer box's table (TableAdd2AD8B0), and the position pos
// (SetPosition4C on the box, and a copy at +0x190). Answers self; leaves the registers and lo / hi as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00198198 {
PS2X_DECOMP(0x198198, CreatePuzzleBoxes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t self64 = reg64(ctx, 4), owner64 = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0), owner = arg(ctx, 1), layout = arg(ctx, 2), pos = arg(ctx, 6);
    const uint64_t valueA = reg64(ctx, 7), valueB = reg64(ctx, 8), valueC = reg64(ctx, 9), pos64 = reg64(ctx, 10);
    const Frame frame(ctx, 0xD0);
    const uint32_t sp = frame.at(0);
    const auto saveArea = [&](int r) { return frame.at(r == 31 ? 0x20u : r == 30 ? 0x30u : 0xB0u - static_cast<uint32_t>(r - 16) * 0x10u); };
    for (int r : {19, 16, 17, 18, 20, 21, 22, 23, 30})
        std::memcpy(mem(rdram, saveArea(r)), &ctx->r[r], 16);
    g.stf(frame.at(0xC0), ctx->f[20]);
    std::memcpy(mem(rdram, saveArea(31)), &ctx->r[31], 8);

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5], &t2 = r[6], &t3 = r[7];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return reg64(ctx, 2);
    };
    reload();

    // PS2RECOMP-QUIRK: add.s / sub.s with host float rules
    const uint32_t outer = self + 0x10u, inner = self + 0x8Cu, low = sp, high = sp + 0x10u;
    g.stu64(high, g.ldu64(owner + 0x5Cu));
    g.st32(high + 8u, g.ld32(owner + 0x64u));
    g.stu64(low, g.ldu64(owner + 0x50u));
    g.st32(low + 8u, g.ld32(owner + 0x58u));
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(high + c * 4u, sub_s(g.ldf(high + c * 4u), 0.5f));
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(low + c * 4u, add_s(g.ldf(low + c * 4u), 0.5f));
    const auto step = [&](uint32_t fn, uint32_t box, int args, uint64_t x = 0, uint64_t y = 0) {
        a0 = sext(box);
        if (args > 1)
            a1 = x;
        if (args > 2)
            a2 = y;
        callAt(fn);
    };
    const auto makeBox = [&](uint32_t box, bool full, uint32_t objectAt, uint32_t gridAt, uint32_t size) {
        step(0x2B2F18u, box, 1); // InitTimer2B2F18
        step(0x2B3000u, box, 2, 0x28u); // SetPair28
        if (full)
            step(0x2D9000u, box, 3, 0xAu, 0xAu); // AddCounts2D9000
        step(0x2D6F48u, box, 3, 0x28u, 0x28u); // AddCounts2D6F48
        step(0x2B2FB8u, box, 2, 0u); // SetSizeC
        step(0x2B2F98u, box, 2, 0x14u); // SetField1C_RetObj
        if (full)
            step(0x2B2FA8u, box, 2, 0x14u); // SetField20_RetObj
        ctx->f[12] = 1.0f;
        a1 = sext(sp);
        a0 = sext(box);
        const uint64_t object = callAt(0x2AD628u); // CreateObject20
        a0 = size;
        a1 = size;
        g.st32(self + objectAt, static_cast<uint32_t>(object));
        const uint64_t grid = callAt(0x2B49A8u); // CreateBitGrid
        g.st32(self + gridAt, static_cast<uint32_t>(grid));
    };
    makeBox(outer, true, 0u, 8u, 8u);
    makeBox(inner, false, 4u, 0xCu, 6u);

    // one bit of a grid: bit row * width + column; the word's address and byte offset land where the game has them
    const auto setBit = [&](uint32_t gridAt, uint32_t row, uint32_t col, uint64_t *addrReg, uint64_t *offReg) {
        const uint32_t grid = g.ld32(self + gridAt);
        const uint32_t index = g.ld32(grid + 4u) * row + col;
        const uint32_t off = (index >> 5) << 2, word = grid + 0xCu + off;
        if (offReg)
            *offReg = off;
        if (addrReg)
            *addrReg = sext(word);
        g.st32(word, g.ld32(word) | 1u << (index & 31u));
        return 1u << (index & 31u);
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
    };
    const auto width = [&](uint32_t gridAt) { return g.ld32(g.ld32(self + gridAt) + 4u); };
    t2 = 6;
    t1 = 1;
    t0 = 2;
    setBit(8u, 4, 4, &a1, &a0);
    setBit(8u, 4, 5, &a0, &a1);
    setBit(8u, 5, 4, &a1, &a0);
    setBit(8u, 3, 5, &a2, &a0);
    a3 = setBit(8u, 5, 3, &a0, nullptr);
    for (uint32_t k = 2; k < 8; ++k) // the outline's left and bottom sides
    {
        mult(width(8u), 6u);
        setBit(8u, 6, k, &a1, &a0);
        mult(k, width(8u));
        t0 = k + 1u;
        a1 = k + 1u < 8u ? 1 : 0;
        setBit(8u, k, 6, &a2, &a0);
    }
    t0 = 1;
    for (uint32_t k = 1; k < 8; ++k)
    {
        setBit(8u, 7, k, &a1, &a0);
        mult(k, width(8u));
        a3 = k + 1u;
        a1 = k + 1u < 8u ? 1 : 0;
        setBit(8u, k, 7, &a2, &a0);
    }
    a0 = sext(g.ld32(self));
    a0 = callAt(0x2AD8A8u); // GetField0
    a1 = sext(g.ld32(self + 8u));
    callAt(0x2AD5E8u); // Call2B7D08Self

    a3 = 1;
    const struct { uint32_t row, col; int addr, off; } bits[14] = {
        {2, 2, 1, 0}, {2, 3, 0, 1}, {3, 2, 1, 0}, {3, 3, 2, 0}, {4, 4, 0, 1}, {4, 5, 1, 0}, {5, 4, 2, 0},
        {5, 5, 1, 0}, {3, 5, 2, 0}, {5, 3, 1, 0}, {1, 4, 0, 1}, {1, 5, 1, 0}, {4, 1, 0, 1}, {5, 1, 1, 0}};
    for (const auto &b : bits)
        setBit(0xCu, b.row, b.col, &r[b.addr], &r[b.off]);
    a3 = setBit(0xCu, 1, 1, nullptr, &a0);
    a0 = sext(g.ld32(self + 4u));
    a0 = callAt(0x2AD8A8u); // GetField0
    a1 = sext(g.ld32(self + 0xCu));
    callAt(0x2AD5E8u);

    // the layout, copied in 8-byte groups as the game loads and stores them
    const auto copyGroup = [&](uint32_t from, uint32_t n) {
        uint64_t v[4];
        for (uint32_t k = 0; k < n; ++k)
            v[k] = g.ldu64(layout + from + k * 8u);
        for (uint32_t k = 0; k < n; ++k)
            g.stu64(self + 0x110u + from + k * 8u, v[k]);
        return v[n - 1];
    };
    copyGroup(0x00u, 4);
    copyGroup(0x20u, 1);
    copyGroup(0x28u, 4);
    copyGroup(0x48u, 1);
    a3 = g.ldu64(layout + 0x58u);
    t3 = g.ldu64(layout + 0x60u);
    copyGroup(0x50u, 4);
    a2 = copyGroup(0x70u, 1);
    a0 = owner64;
    a1 = 0;
    g.st32(self + 0x188u, static_cast<uint32_t>(valueA));
    g.st32(self + 0x18Cu, static_cast<uint32_t>(valueB));
    g.st32(self + 0x108u, owner);
    const uint64_t pair = callAt(0x2AB570u); // CreateWithTwoValues
    a0 = pair;
    g.st32(self + 0x10Cu, static_cast<uint32_t>(pair));
    a1 = 1;
    callAt(0x2A9C70u); // SetHalf5A
    a1 = sext(g.ld32(self + 0x10Cu));
    a2 = valueC;
    a0 = self64;
    callAt(0x198B00u); // CallSetFloat4CThenSetTreeFloat50_198B00
    a1 = sext(g.ld32(self + 0x10Cu));
    a2 = 0;
    a0 = sext(g.ld32(self));
    callAt(0x2AD8B0u); // TableAdd2AD8B0
    a0 = sext(g.ld32(self));
    a0 = callAt(0x2AD8A0u); // GetField4_2AD8A0
    a1 = pos64;
    callAt(0x2B2C20u); // SetPosition4C
    g.stu64(self + 0x190u, g.ldu64(pos));
    g.st32(self + 0x198u, g.ld32(pos + 8u));

    for (int r : {19, 16, 17, 18, 20, 21, 22, 23, 30})
        std::memcpy(&ctx->r[r], mem(rdram, saveArea(r)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, saveArea(31)), 8);
    ctx->f[20] = g.ldf(frame.at(0xC0));
    setReg64(ctx, 2, self64);
    retVoid(ctx);
}
} // namespace fn_00198198

// ===== 0x198A58 Destruct_198A58 (was 00198a58_Destruct_198A58.cpp) =====
// 0x198A58 Destruct_198A58(obj, flags): takes obj->+0x10C out of the table obj->+0 (TableRemove2AD940 (0x2AD940)) and
// destroys it (DestroyViaMethod04 (0x2A9C08)), +0x10C = 0; for the two slots i = 0, 1: destroys obj->+4i
// (DestroyObject2AD828 (0x2AD828)) and frees obj->+8+4i (CallFreeHookReturn1 (0x2B4A18)) where set, clearing them;
// deletes obj itself (OperatorDelete (0x2022E0)) when flags & 1
#include "ps2x_decomp.h"
namespace fn_00198a58 {
PS2X_DECOMP(0x198A58, Destruct_198A58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x2AD940u, {g.ld32(obj), g.ld32(obj + 0x10C)});
    call(rdram, ctx, runtime, 0x2A9C08u, {g.ld32(obj + 0x10C)});
    g.st32(obj + 0x10C, 0);
    for (uint32_t slot = obj; slot != obj + 8; slot += 4)
    {
        if (const uint32_t object = g.ld32(slot); object != 0)
        {
            call(rdram, ctx, runtime, 0x2AD828u, {object});
            g.st32(slot, 0);
        }
        if (const uint32_t memory = g.ld32(slot + 8); memory != 0)
        {
            call(rdram, ctx, runtime, 0x2B4A18u, {memory});
            g.st32(slot + 8, 0);
        }
    }
    setReg64(ctx, 2, flags & 1);
    if (flags & 1)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x2022E0u);
    }
    retVoid(ctx);
}
} // namespace fn_00198a58

// ===== 0x198B00 CallSetFloat4CThenSetTreeFloat50_198B00 (was 00198b00_CallSetFloat4CThenSetTreeFloat50_198B00.cpp) =====
// 0x198B00 CallSetFloat4CThenSetTreeFloat50_198B00(obj): f12 = 0.01f, then SetFloat4C_2A9C68 (0x2A9C68)(value), then
// f12 = obj->+4 (float), then SetTreeFloat54 (0x2A9D58)(value), then f12 = *obj (float), then SetTreeFloat50
// (0x2A9DE8)(value); returns what the last call returns
#include "ps2x_decomp.h"
namespace fn_00198b00 {
PS2X_DECOMP(0x198B00, CallSetFloat4CThenSetTreeFloat50_198B00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 2);
    const uint64_t valueWhole = reg64(ctx, 5); // a1, all 64 bits
    setReg64(ctx, 4, valueWhole);
    ctx->f[12] = 0.01f;
    call(rdram, ctx, runtime, 0x2A9C68u);
    const float t1 = g.ldf(obj + 4);
    setReg64(ctx, 4, valueWhole);
    ctx->f[12] = t1;
    call(rdram, ctx, runtime, 0x2A9D58u);
    const float t2 = g.ldf(obj);
    setReg64(ctx, 4, valueWhole);
    ctx->f[12] = t2;
    call(rdram, ctx, runtime, 0x2A9DE8u);
    retVoid(ctx);
}
} // namespace fn_00198b00

// ===== 0x198B60 Init_198B60 (was 00198b60_Init_198B60.cpp) =====
// 0x198B60 Init_198B60(obj): sets the defaults (+4 = -10.0, +0x10 = +0x14 = 0.2, the rest 0), builds a list of +0x28
// (0x30) nodes of 0x10 bytes (func_2023C0 (0x2023C0)(0x10, 2) each, pushed at the front of the head +0x18: next +8,
// prev +0xC, count +0x1C; capacity +0x2C = 0x30 too), clears the two 0x2C0-byte blocks at +0x30 and +0x2F0 (memset
// 0x3124F4) and sets +0x5B0 = 1, +0x5B4 = 0. Returns obj.
#include "ps2x_decomp.h"
namespace fn_00198b60 {
PS2X_DECOMP(0x198B60, Init_198B60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t list = obj + 0x18;
    ctx->f[0] = 0.2f; // 0x3E4CCCCD
    ctx->f[1] = -10.0f;
    g.st32(obj + 0x18, 0);
    g.st32(list + 4, 0);
    g.stf(obj + 4, -10.0f);
    g.stf(obj + 0x14, 0.2f);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0, 0);
    g.st32(obj + 8, 0);
    g.stf(obj + 0x10, 0.2f);
    g.st32(list + 0x14, 0x30);
    g.st32(list + 0x10, 0x30);
    for (uint32_t made = 0; made < g.ld32(list + 0x10);)
    {
        const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {0x10, 2});
        const uint32_t head = g.ld32(list);
        g.st32(node + 8, 0);
        g.st32(node + 0xC, 0);
        if (head != 0)
            g.st32(head + 0xC, node);
        ++made;
        g.st32(node + 0xC, 0);
        g.st32(node + 8, g.ld32(list));
        g.st32(list, node);
        g.st32(list + 4, g.ld32(list + 4) + 1);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x30, 0, 0x2C0});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2F0, 0, 0x2C0});
    g.st32(obj + 0x5B0, 1);
    g.st32(obj + 0x5B4, 0);
    ret(ctx, obj);
}
} // namespace fn_00198b60

// ===== 0x198C60 TakeFreeNode (was 00198c60_TakeFreeNode.cpp) =====
// 0x198C60 TakeFreeNode(pool, owner, kind): takes the first node of the pool's free list (+0x18 head, +0x1C count;
// nodes doubly linked: next +8, prev +0xC) and puts it on the used list (+0x20 head, +0x24 count): at the front when
// *kind == 1, else second (after the current head). pool->+0x2C goes down by 1. The node gets {owner, kind} at +0 /
// +4 and owner->+8 gets flag 0x40 (returned: owner's new flags). An empty free list: {owner, kind} go to address 0.
#include "ps2x_decomp.h"
namespace fn_00198c60 {
PS2X_DECOMP(0x198C60, TakeFreeNode, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), owner = arg(ctx, 1), kind = arg(ctx, 2);
    const bool front = g.ld32(kind) == 1;
    const uint32_t n = g.ld32(pool + 0x18);
    if (n != 0)
    {
        // unlink n from the free list
        uint32_t prev = g.ld32(n + 0xC);
        if (prev != 0)
            g.st32(prev + 8, g.ld32(n + 8));
        const uint32_t next = g.ld32(n + 8);
        if (next != 0)
            g.st32(next + 0xC, g.ld32(n + 0xC));
        if (g.ld32(pool + 0x18) == n)
            g.st32(pool + 0x18, g.ld32(n + 8));
        g.st32(pool + 0x1C, g.ld32(pool + 0x1C) - 1);
        // link it into the used list
        const uint32_t head = g.ld32(pool + 0x20);
        if (front)
        {
            if (head != 0)
                g.st32(head + 0xC, n);
            const uint32_t h = g.ld32(pool + 0x20);
            g.st32(n + 0xC, 0);
            g.st32(n + 8, h);
            g.st32(pool + 0x20, n);
        }
        else if (head == 0)
        {
            g.st32(n + 8, 0);
            g.st32(n + 0xC, 0);
            g.st32(pool + 0x20, n);
        }
        else
        {
            g.st32(n + 8, g.ld32(head + 8));
            g.st32(n + 0xC, g.ld32(pool + 0x20));
            const uint32_t after = g.ld32(g.ld32(pool + 0x20) + 8);
            if (after != 0)
                g.st32(after + 0xC, n);
            g.st32(g.ld32(pool + 0x20) + 8, n);
        }
        g.st32(pool + 0x24, g.ld32(pool + 0x24) + 1);
        g.st32(pool + 0x2C, g.ld32(pool + 0x2C) - 1);
    }
    g.st32(n + 4, kind);
    g.st32(n, owner);
    const uint32_t flags = g.ld32(owner + 8) | 0x40u;
    g.st32(owner + 8, flags);
    ret(ctx, flags);
}
} // namespace fn_00198c60

// ===== 0x198DB8 FeedListeners_198DB8 (was 00198db8_FeedListeners_198DB8.cpp) =====
// 0x198DB8 FeedListeners_198DB8(mgr, f12 = dt): for each listener in the list at mgr+0x20 (node {object, handler,
// next}) whose object has flag 0x40 in +8, walks the object's record chain at +0x2C (record {+4 key, +8 index, +0xC
// source, +0x10 next}) until a record without a source. Each record fills a 0x2C-byte entry {position from source+0,
// direction from source+0xC, size source+0xD0, +0x1C, +0x20, +0x24, +0x28 next}: index 0xFFFF goes to the 16 entries at
// mgr+0x30 (+0x20 = the key word), other indices to the 16 at mgr+0x2F0 (+0x24 = the key word, +0x1C = the handler of
// the listener whose object it is); each set is linked through +0x28 and stops at 16. Then the handler's vtable (+4)
// gets both sets: entry +0x18 / +0x1C (handler, object, the 0x2F0 set or 0, handler) and entry +0x10 / +0x14 with the
// 0x30 set, f12 = dt.
#include "ps2x_decomp.h"
namespace fn_00198db8 {
PS2X_DECOMP(0x198DB8, FeedListeners_198DB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mgr = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x80);
    // EE mult: the low 32 bits of the product (sign-extended) in lo and the result register, the high ones in hi
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    // an entry's position, size and direction from the record's source
    const auto fill = [&](uint32_t entry, uint32_t src) {
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8);
        g.stu64(entry, xy);
        g.st32(entry + 8, z);
        ctx->f[0] = g.ldf(src + 0xD0);
        g.stf(entry + 0x18, ctx->f[0]);
        const uint64_t dxy = g.ldu64(src + 0xC);
        const uint32_t dz = g.ld32(src + 0x14);
        g.stu64(entry + 0xC, dxy);
        g.st32(entry + 0x14, dz);
    };
    const uint32_t setA = mgr + 0x30, setB = mgr + 0x2F0;
    uint32_t node = g.ld32(mgr + 0x20);
    while (node != 0)
    {
        const uint32_t object = g.ld32(node);
        uint32_t record = (g.ld32(object + 8) & 0x40) != 0 ? g.ld32(object + 0x2C) : 0;
        uint32_t nextA = setA, nextB = setB, lastA = setA, lastB = setB, countA = 0, countB = 0;
        while (record != 0)
        {
            const uint32_t src = g.ld32(record + 0xC);
            const uint32_t key = record + 4;
            if (src == 0 || key == 0)
                break;
            if (g.ld16(key + 4) == 0xFFFF)
            {
                if (countA >= 16)
                    break;
                const uint32_t entry = nextA;
                g.st32(lastA + 0x28, entry);
                g.st32(entry + 0x28, 0);
                fill(entry, src);
                const uint32_t index = g.ld16(key + 4);
                const uint32_t value =
                    index == 0xFFFF ? g.ld32(key) : g.ld32(g.ld32(g.ld32(key) + 0x10) + mult(index, 0xC));
                g.st32(entry + 0x20, value);
                lastA = entry;
                g.st32(entry + 0x1C, 0);
                countA++;
                g.st32(entry + 0x24, 0);
                nextA = entry + 0x2C;
            }
            else
            {
                if (countB >= 16)
                    break;
                const uint32_t entry = nextB;
                g.st32(lastB + 0x28, entry);
                countB++;
                g.st32(entry + 0x28, 0);
                fill(entry, src);
                g.st32(entry + 0x1C, 0);
                g.st32(entry + 0x20, 0);
                const uint32_t target = g.ld32(key);
                g.st32(entry + 0x24, target);
                for (uint32_t l = g.ld32(mgr + 0x20); l != 0; l = g.ld32(l + 8))
                    if (g.ld32(l) == target)
                    {
                        g.st32(entry + 0x1C, g.ld32(l + 4));
                        break;
                    }
                lastB = entry;
                nextB = entry + 0x2C;
            }
            record = g.ld32(record + 0x10);
        }

        // t0-t3 as the first handler call sees them
        setReg(ctx, 8, record);
        setReg(ctx, 9, lastB);
        setReg(ctx, 10, countB);
        setReg(ctx, 11, lastA);
        const uint32_t next = g.ld32(node + 8);
        const auto send = [&](uint32_t adjustAt, uint32_t set) {
            const uint32_t handler = g.ld32(node + 4);
            const uint32_t vtable = g.ld32(handler + 4);
            ctx->f[12] = dt;
            const int16_t adjust = int16_t(g.ld16(vtable + adjustAt));
            call(rdram, ctx, runtime, g.ld32(vtable + adjustAt + 4),
                 {handler + uint32_t(int32_t(adjust)), g.ld32(node), set, handler});
        };
        send(0x18, countB != 0 ? setB : 0);
        send(0x10, countA != 0 ? setA : 0);
        node = next;
    }
    retVoid(ctx);
}
} // namespace fn_00198db8

// ===== 0x199028 Remove_199028 (was 00199028_Remove_199028.cpp) =====
// 0x199028 Remove_199028(obj, entry): for both slot sets of obj+0xC (+0 then +4, read through GetField0 (0x2AD8A8)),
// when the set is entry+0x24's, entry's index (the half entry+0x20) is below its count (+0x44) and its table (+0x50)
// holds entry there, calls RemoveFromSlotSet (0x2AC838)(set, entry) and counts down 0x338BCC. v0 = 1 when anything
// was removed (0 for no entry).
#include "ps2x_decomp.h"
namespace fn_00199028 {
PS2X_DECOMP(0x199028, Remove_199028, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), entry = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    uint32_t removed = 0;
    if (entry == 0)
        return ret(ctx, 0u);
    auto set = [&](uint32_t side) { return call(rdram, ctx, runtime, 0x2AD8A8u, {g.ld32(g.ld32(obj + 0xC) + side)}); };
    for (uint32_t side : {0u, 4u})
    {
        if (set(side) != g.ld32(entry + 0x24))
            continue;
        const uint32_t index = g.ld16(entry + 0x20);
        if (!(index < g.ld32(set(side) + 0x44)))
            continue;
        const uint32_t table = set(side);
        if (g.ld32(g.ld32(table + 0x50) + g.ld16(entry + 0x20) * 4) != entry)
            continue;
        removed = 1;
        call(rdram, ctx, runtime, 0x2AC838u, {set(side), entry});
        g.st32(0x338BCCu, g.ld32(0x338BCCu) - 1);
    }
    ret(ctx, removed);
}
} // namespace fn_00199028

// ===== 0x199188 DoNothing_199188 (was 00199188_DoNothing_199188.cpp) =====
// 0x199188 DoNothing_199188(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00199188 {
PS2X_DECOMP(0x199188, DoNothing_199188, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00199188

// ===== 0x199190 SendPacket_199190 (was 00199190_SendPacket_199190.cpp) =====
// 0x199190 SendPacket_199190(a, b, src): copies the 0x10C-byte block at src into its own frame (32 bytes at a
// time, unaligned-safe when src is not 8-byte aligned), waits for the GS path (GsSyncPath294DC0(0, 0)) and hands
// the copy on: 0x2A59A8(a, b, copy).
#include "ps2x_decomp.h"
namespace fn_00199190 {
PS2X_DECOMP(0x199190, SendPacket_199190, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x140);
    std::memcpy(mem(rdram, frame.at(0x130u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x120u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x110u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t aReg = reg64(ctx, 4), bReg = reg64(ctx, 5);
    const uint32_t src = arg(ctx, 2);
    setReg64(ctx, 16, aReg);
    setReg64(ctx, 17, bReg);
    // the 32-byte chunks go through four registers: a0, a1, a2, t0 (unaligned) or t1, a0, a1, a2 (aligned)
    static const int kUnaligned[4] = {4, 5, 6, 8}, kAligned[4] = {9, 4, 5, 6};
    const int *regs = (src & 7u) != 0 ? kUnaligned : kAligned;
    setReg(ctx, 2, src + 0x100u);
    for (uint32_t o = 0; o < 0x100u; o += 0x20u)
    {
        uint64_t w[4];
        for (int i = 0; i < 4; ++i)
            setReg64(ctx, regs[i], w[i] = g.ldu64(src + o + 8u * i));
        for (int i = 0; i < 4; ++i)
            g.stu64(sp + o + 8u * i, w[i]);
    }
    setReg(ctx, 2, src + 0x100u);
    setReg(ctx, 3, src + 0x100u);
    setReg(ctx, 7, sp + 0x100u);
    setReg64(ctx, 8, g.ldu64(src + 0x100u));
    setReg(ctx, 9, g.ld32(src + 0x108u));
    g.stu64(sp + 0x100u, g.ldu64(src + 0x100u));
    g.st32(sp + 0x108u, g.ld32(src + 0x108u));
    setReg(ctx, 4, 0u);
    setReg(ctx, 5, 0u);
    call(rdram, ctx, runtime, 0x294DC0u, {}); // GsSyncPath294DC0(0, 0)
    setReg64(ctx, 4, aReg);
    setReg64(ctx, 5, bReg);
    setReg(ctx, 6, sp);
    call(rdram, ctx, runtime, 0x2A59A8u, {}); // 0x2A59A8(a, b, copy)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x130u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x120u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x110u)), 8);
    retVoid(ctx);
}
} // namespace fn_00199190

// ===== 0x199288 CreateSingleton_199288 (was 00199288_CreateSingleton_199288.cpp) =====
// 0x199288 CreateSingleton_199288(): allocates 0x5B8 bytes (func_2023C0 (0x2023C0)(0x5B8, 2)),
// constructs it (func_198B60 (0x198B60)) and keeps it in the word at 0x338BC4; returns it
#include "ps2x_decomp.h"
namespace fn_00199288 {
PS2X_DECOMP(0x199288, CreateSingleton_199288, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x5B8, 2});
    const uint32_t made = call(rdram, ctx, runtime, 0x198B60u, {memory});
    g.st32(0x338BC4u, made);
    retVoid(ctx);
}
} // namespace fn_00199288

// ===== 0x1992D0 Update_1992D0 (was 001992d0_Update_1992D0.cpp) =====
// 0x1992D0 Update_1992D0(obj, x): when obj->+0x5B0 is set: func_22F4F8 (0x22F4F8)(obj), and when obj->+0xC
// is set, func_199338, SetValue_1993F0 and func_198DB8 each (obj, x)
#include "ps2x_decomp.h"
namespace fn_001992d0 {
PS2X_DECOMP(0x1992D0, Update_1992D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float x = farg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x5B0));
    if (g.ld32(obj + 0x5B0) != 0)
    {
        call(rdram, ctx, runtime, 0x22F4F8u);
        setReg(ctx, 2, g.ld32(obj + 0xC));
        if (g.ld32(obj + 0xC) != 0)
        {
            for (uint32_t fn : {0x199338u, 0x1993F0u, 0x198DB8u})
            {
                ctx->f[12] = x;
                call(rdram, ctx, runtime, fn, {obj});
            }
        }
    }
    retVoid(ctx);
}
} // namespace fn_001992d0

// ===== 0x199338 StepWorldFrame_199338 (was 00199338_StepWorldFrame_199338.cpp) =====
// 0x199338 StepWorldFrame(owner, dt f12): takes the world of owner->+0xC's first word (GetField4_2AD8A0), sets its
// +0xF8 callback to 0x199190 and its time (SetFloat 0x2B2AF8), runs its three update passes (0x2AEEA8, 0x2AFCD0,
// 0x2AFA18) and Call2D2BB0IfActive, then steps it (UpdateWorldStep 0x2B2B68) with dt and a word picked by the index
// at 0x338BC8 from a 4 KB stack buffer that was just cleared (so 0 for any index below 0x400; the game reads past
// it otherwise), which is also stored back at 0x338BC8.
#include "ps2x_decomp.h"
namespace fn_00199338 {
PS2X_DECOMP(0x199338, StepWorldFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const Frame frame(ctx, 0x1030);
    const uint32_t sp = frame.at(0);
    std::memcpy(mem(rdram, frame.at(0x1010)), &ctx->r[16], 16);
    g.stf(frame.at(0x1020), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x1000)), &ctx->r[31], 8);
    const float dt = ctx->f[12];
    constexpr uint32_t kIndex = 0x338BC8u;
    const auto callWith = [&](uint32_t fn, uint32_t a0) {
        setReg(ctx, 4, a0);
        call(rdram, ctx, runtime, fn, {});
    };

    callWith(0x2AD8A0u, g.ld32(g.ld32(owner + 0xCu))); // GetField4_2AD8A0
    const uint32_t world = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(world + 0xF8u, 0x199190u);
    ctx->f[12] = dt;
    callWith(0x2B2AF8u, world); // SetFloat
    callWith(0x2AEEA8u, world);
    callWith(0x2AFCD0u, world);
    callWith(0x2AFA18u, world);
    callWith(0x2B2B20u, world); // Call2D2BB0IfActive
    for (uint32_t at = sp + 0xFFCu;; at -= 4u) // the buffer, cleared from the top
    {
        g.st32(at, 0u);
        if (at == sp)
            break;
    }
    const uint32_t picked = g.ld32(sp + (g.ld32(kIndex) << 2));
    g.st32(kIndex, picked);
    setReg(ctx, 5, picked);
    setReg(ctx, 6, 0x340000u);
    ctx->f[12] = dt;
    callWith(0x2B2B68u, world); // UpdateWorldStep

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x1010)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x1000)), 8);
    ctx->f[20] = g.ldf(frame.at(0x1020));
    retVoid(ctx);
}
} // namespace fn_00199338

// ===== 0x1993F0 SetValue_1993F0 (was 001993f0_SetValue_1993F0.cpp) =====
// 0x1993F0 SetValue_1993F0(obj, x): r = func_2AD8A0 (0x2AD8A0)(obj->+0xC->+4), func_2B2AF8 (0x2B2AF8)(r, x),
// func_2AEEA8 (0x2AEEA8)(r)
#include "ps2x_decomp.h"
namespace fn_001993f0 {
PS2X_DECOMP(0x1993F0, SetValue_1993F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float x = farg(ctx, 0);
    const uint32_t r = call(rdram, ctx, runtime, 0x2AD8A0u, {g.ld32(g.ld32(arg(ctx, 0) + 0xC) + 4)});
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x2B2AF8u, {r});
    call(rdram, ctx, runtime, 0x2AEEA8u, {r});
    retVoid(ctx);
}
} // namespace fn_001993f0

// ===== 0x199440 DoNothing_199440 (was 00199440_DoNothing_199440.cpp) =====
// 0x199440 DoNothing_199440(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00199440 {
PS2X_DECOMP(0x199440, DoNothing_199440, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00199440

// ===== 0x199448 FreeNodeFor (was 00199448_FreeNodeFor.cpp) =====
// 0x199448 FreeNodeFor(pool, item): clears bit 0x40 of item->+8; finds the first node for item in the
// used list pool->+0x20 (nodes {item +0, next +8, prev +0xC}, item compared as a whole 64-bit register), takes it out
// (pool->+0x24 count down) and puts it at the front of the free list pool->+0x18 (pool->+0x1C and +0x2C counts up);
// returns the new +0x1C count, or what the walk left in v0
#include "ps2x_decomp.h"
namespace fn_00199448 {
PS2X_DECOMP(0x199448, FreeNodeFor, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), item = arg(ctx, 1);
    const uint64_t item64 = reg64(ctx, 5);
    g.st32(item + 8, g.ld32(item + 8) & 0xFFFFFFBFu);
    uint32_t v0 = 0xFFFFFFBFu;
    for (uint32_t n = g.ld32(pool + 0x20); n != 0;)
    {
        v0 = g.ld32(n);
        if (sext(v0) != item64)
        {
            n = g.ld32(n + 8);
            continue;
        }
        const uint32_t prev = g.ld32(n + 0xC);
        if (prev != 0)
            g.st32(prev + 8, g.ld32(n + 8));
        const uint32_t next = g.ld32(n + 8);
        if (next != 0)
            g.st32(next + 0xC, g.ld32(n + 0xC));
        if (g.ld32(pool + 0x20) == n)
            g.st32(pool + 0x20, g.ld32(n + 8));
        g.st32(pool + 0x24, g.ld32(pool + 0x24) - 1);
        const uint32_t head = g.ld32(pool + 0x18);
        if (head != 0)
            g.st32(head + 0xC, n);
        const uint32_t free = g.ld32(pool + 0x18);
        g.st32(n + 0xC, 0);
        g.st32(n + 8, free);
        g.st32(pool + 0x18, n);
        const uint32_t c1 = g.ld32(pool + 0x1C) + 1, c2 = g.ld32(pool + 0x2C) + 1;
        g.st32(pool + 0x1C, c1);
        g.st32(pool + 0x2C, c2);
        v0 = c1;
        break;
    }
    ret(ctx, v0);
}
} // namespace fn_00199448

// ===== 0x199510 CountAndForward_199510 (was 00199510_CountAndForward_199510.cpp) =====
// 0x199510 CountAndForward_199510(unused, a, b, c, d): the counter at 0x338BCC += 1, then func_2AC5E0
// (0x2AC5E0)(a, b, c, d); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00199510 {
PS2X_DECOMP(0x199510, CountAndForward_199510, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg64(ctx, 5, reg64(ctx, 6));
    setReg64(ctx, 6, reg64(ctx, 7));
    setReg64(ctx, 7, reg64(ctx, 8));
    const uint32_t count = g.ld32(0x338BCCu) + 1;
    setReg(ctx, 3, 0x340000u);
    setReg(ctx, 2, count);
    g.st32(0x338BCCu, count);
    call(rdram, ctx, runtime, 0x2AC5E0u);
    retVoid(ctx);
}
} // namespace fn_00199510

// ===== 0x199548 Add_199548 (was 00199548_Add_199548.cpp) =====
// 0x199548 Add_199548(unused, a, b, c, d): counts a call in the word at 0x338BCC and returns func_2AC5E0
// (0x2AC5E0)(func_2AD8A8 (0x2AD8A8)(a), b, c, d)
#include "ps2x_decomp.h"
namespace fn_00199548 {
PS2X_DECOMP(0x199548, Add_199548, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t b = reg64(ctx, 6), c = reg64(ctx, 7), d = reg64(ctx, 8);
    setReg64(ctx, 4, reg64(ctx, 5));
    const uint32_t r = call(rdram, ctx, runtime, 0x2AD8A8u);
    g.st32(0x338BCCu, g.ld32(0x338BCCu) + 1);
    setReg(ctx, 4, r);
    setReg64(ctx, 5, b);
    setReg64(ctx, 6, c);
    setReg64(ctx, 7, d);
    call(rdram, ctx, runtime, 0x2AC5E0u);
    retVoid(ctx);
}
} // namespace fn_00199548

// ===== 0x1995B0 CountAndForward_1995B0 (was 001995b0_CountAndForward_1995B0.cpp) =====
// 0x1995B0 CountAndForward_1995B0(unused, a, b, c, d): the counter at 0x338BCC += 1, then func_2AC5E0
// (0x2AC5E0)(a, b, c, d); returns what that returns
#include "ps2x_decomp.h"
namespace fn_001995b0 {
PS2X_DECOMP(0x1995B0, CountAndForward_1995B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg64(ctx, 5, reg64(ctx, 6));
    setReg64(ctx, 6, reg64(ctx, 7));
    setReg64(ctx, 7, reg64(ctx, 8));
    const uint32_t count = g.ld32(0x338BCCu) + 1;
    setReg(ctx, 3, 0x340000u);
    setReg(ctx, 2, count);
    g.st32(0x338BCCu, count);
    call(rdram, ctx, runtime, 0x2AC5E0u);
    retVoid(ctx);
}
} // namespace fn_001995b0

// ===== 0x1995E8 Add_1995E8 (was 001995e8_Add_1995E8.cpp) =====
// 0x1995E8 Add_1995E8(unused, a, b, c, d): counts a call in the word at 0x338BCC and returns func_2AC5E0
// (0x2AC5E0)(func_2AD8A8 (0x2AD8A8)(a), b, c, d)
#include "ps2x_decomp.h"
namespace fn_001995e8 {
PS2X_DECOMP(0x1995E8, Add_1995E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t b = reg64(ctx, 6), c = reg64(ctx, 7), d = reg64(ctx, 8);
    setReg64(ctx, 4, reg64(ctx, 5));
    const uint32_t r = call(rdram, ctx, runtime, 0x2AD8A8u);
    g.st32(0x338BCCu, g.ld32(0x338BCCu) + 1);
    setReg(ctx, 4, r);
    setReg64(ctx, 5, b);
    setReg64(ctx, 6, c);
    setReg64(ctx, 7, d);
    call(rdram, ctx, runtime, 0x2AC5E0u);
    retVoid(ctx);
}
} // namespace fn_001995e8

// ===== 0x199668 Call199028_199668 (was 00199668_Call199028_199668.cpp) =====
// 0x199668 Call199028_199668(a0, a1, a2, a3): func_199028 (0x199028) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00199668 {
PS2X_DECOMP(0x199668, Call199028_199668, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x199028u);
    retVoid(ctx);
}
} // namespace fn_00199668

// ===== 0x199690 NewChild_199690 (was 00199690_NewChild_199690.cpp) =====
// 0x199690 NewChild_199690(parent, a, b, c, d): allocates 0x19C bytes (func_2023C0 (0x2023C0)(0x19C, 2)) and
// constructs it with func_198198 (0x198198)(it, a, b, c, d, parent + 0x10, parent); parent->+0xC = the result,
// which is returned
#include "ps2x_decomp.h"
namespace fn_00199690 {
PS2X_DECOMP(0x199690, NewChild_199690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t parent = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6), c = reg64(ctx, 7), d = reg64(ctx, 8);
    call(rdram, ctx, runtime, 0x2023C0u, {0x19C, 2});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    setReg64(ctx, 8, d);
    setReg(ctx, 9, static_cast<uint32_t>(parent) + 0x10);
    setReg64(ctx, 10, parent);
    const uint32_t child = call(rdram, ctx, runtime, 0x198198u);
    g.st32(static_cast<uint32_t>(parent) + 0xC, child);
    retVoid(ctx);
}
} // namespace fn_00199690

// ===== 0x199710 ReleaseAndClearC_199710 (was 00199710_ReleaseAndClearC_199710.cpp) =====
// 0x199710 ReleaseAndClearC_199710(obj, item): func_198A58 (0x198A58)(item, 3) when item is set; then
// obj->+0xC = 0; returns what the call returned (v0 is left as it was when item is 0)
#include "ps2x_decomp.h"
namespace fn_00199710 {
PS2X_DECOMP(0x199710, ReleaseAndClearC_199710, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t item = reg64(ctx, 5);
    setReg64(ctx, 4, item);
    if (item != 0)
    {
        setReg(ctx, 5, 3);
        call(rdram, ctx, runtime, 0x198A58u);
    }
    g.st32(obj + 0xC, 0);
    retVoid(ctx);
}
} // namespace fn_00199710

// ===== 0x199760 DestroyStatics_199760 (was 00199760_DestroyStatics_199760.cpp) =====
// 0x199760 DestroyStatics_199760(): the file's static destructor (called from the .dtors list): DoNothing_199188(1, 0xFFFF), the
// "destroy, all priorities" call of the file's statics function.
#include "ps2x_decomp.h"
namespace fn_00199760 {
PS2X_DECOMP(0x199760, DestroyStatics_199760, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0xFFFFu);
    call(rdram, ctx, runtime, 0x199188u, {}); // DoNothing_199188(1, 0xFFFF)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_00199760

// ===== 0x199780 Construct_199780 (was 00199780_Construct_199780.cpp) =====
// 0x199780 Construct_199780(obj): clears the words +0x4..+0x30 (+0x20 = 0x68F7A8), +0x3C = 0x6A35D0 then the vtables
// 0x699DE0 (+0x34, over 0x6A32D0) / 0x699DC0 (+0x3C), +0x38 = 1, +0x40 = 30.0, +0x44 / +0x48 / +0x4C = 1.0, +0x58 = 0,
// +0x5C = 0.03, +0x70 = 0, clears the refs +0x50 / +0x60 / +0x68 / +0x74 (ClearRef 0x1FEF98) and registers 0x6F8880,
// 0x6F8898 and 0x6F8910 on the list +0x38 (Call1FECD8IfNot701A70 0x1FF260 with 0, 0x8000). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00199780 {
PS2X_DECOMP(0x199780, Construct_199780, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 0x34, 0x6A32D0u);
    g.st32(obj + 0x4, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x20, 0x68F7A8u);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x3C, 0x6A35D0u);
    g.st32(obj + 0x34, 0x699DE0u);
    g.stf(obj + 0x40, 30.0f);
    g.st32(obj + 0x3C, 0x699DC0u);
    g.stf(obj + 0x4C, 1.0f);
    g.stf(obj + 0x44, 1.0f);
    g.stf(obj + 0x48, 1.0f);
    g.st32(obj + 0x38, 1);
    setReg(ctx, 2, 1);
    setReg(ctx, 3, 0x699DE0u);
    setReg(ctx, 5, 0x699DC0u);
    setReg(ctx, 6, obj + 0x24);
    setReg(ctx, 7, 0x6A35D0u);
    ctx->f[1] = 30.0f;
    ctx->f[0] = 1.0f;
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x50});
    ctx->f[0] = std::bit_cast<float>(0x3CF5C28Fu); // 0.03
    g.st32(obj + 0x58, 0);
    g.stf(obj + 0x5C, ctx->f[0]);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x60});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x68});
    g.st32(obj + 0x70, 0);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x74});
    for (uint32_t name : {0x6F8880u, 0x6F8898u, 0x6F8910u})
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, name, 0, 0x8000u});
    ret(ctx, obj);
}
} // namespace fn_00199780

// ===== 0x1998D0 ReadSound_1998D0 (was 001998d0_ReadSound_1998D0.cpp) =====
// 0x1998D0 ReadSound_1998D0(obj, src): opens the chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader, src,
// the word 0x6F8100)) and walks its records {size, type, data...} until a size of 0 (jump table 0x699D90):
// 1 calls Call2E1E70OnSlots6F8A68 (0x1D9810); 2 / 3 assign the refs obj+0x68 / +0x60 (AssignRef1FECD8 (0x1FF3D0)
// (obj+0x38, ref, data, 0)); 4 sets the name obj+0x74 (Call1FEB08Then1FE690 (0x1FF380)(obj+0x74, data, 0)); 5 the
// float obj+0x5C; 6 the volume obj+0x40, also as (int)(v * 65535) into Global6F8A64 (0x1D9908)+0x6A0; 7 / 8 / 9 the
// floats obj+0x44 / +0x48 / +0x4C, copied to Global6F8A60 (0x1D9918)+0x80 / +0x84 / +0x7C and flagged 0x20 / 0x40 /
// 0x10 in its +0x88; 10 CallGlobal6F8A64Ex_199EE8 (0x199EE8)(obj, data word); 11 the word obj+0x58. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without
// records).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001998d0 {
PS2X_DECOMP(0x1998D0, ReadSound_1998D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    // the jump-table targets: some callees see them in a0
    static const uint32_t kTarget[12] = {0x199A7Cu, 0x199A18u, 0x199A28u, 0x199A38u, 0x199A68u, 0x199A58u,
                                         0x19992Cu, 0x199964u, 0x199990u, 0x1999C0u, 0x1999F0u, 0x199A08u};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t reader = frame.at(0);
    setReg(ctx, 4, reader);
    setReg(ctx, 6, g.ld32(0x6F8100u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x6A0000u);
        if (type < 12)
            setReg(ctx, 4, kTarget[type]);
        // 7 / 8 / 9: the float field, where it goes in the global block, and its flag
        static const uint32_t kCopy[3][3] = {{0x44, 0x80, 0x20}, {0x48, 0x84, 0x40}, {0x4C, 0x7C, 0x10}};
        switch (type)
        {
        case 1:
            call(rdram, ctx, runtime, 0x1D9810u);
            break;
        case 2:
        case 3:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + (type == 2 ? 0x68u : 0x60u), record + 8, 0});
            break;
        case 4:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x74, record + 8, 0});
            break;
        case 5:
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x5C, ctx->f[0]);
            break;
        case 6:
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x40, ctx->f[0]);
            const uint32_t global = call(rdram, ctx, runtime, 0x1D9908u);
            ctx->f[0] = mul_s(g.ldf(obj + 0x40), fbits(0x477FFF00u)); // 65535.0
            const uint32_t level = static_cast<uint32_t>(cvtws(ctx->f[0]));
            ctx->f[1] = fbits(level);
            g.st32(global + 0x6A0, level);
            break;
        }
        case 7:
        case 8:
        case 9:
        {
            const uint32_t *copy = kCopy[type - 7];
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + copy[0], ctx->f[0]);
            const uint32_t global = call(rdram, ctx, runtime, 0x1D9918u);
            ctx->f[0] = g.ldf(obj + copy[0]);
            g.stf(global + copy[1], ctx->f[0]);
            const uint32_t again = call(rdram, ctx, runtime, 0x1D9918u);
            g.st32(again + 0x88, g.ld32(again + 0x88) | copy[2]);
            break;
        }
        case 10:
            call(rdram, ctx, runtime, 0x199EE8u, {obj, g.ld32(record + 8)});
            break;
        case 11:
            g.st32(obj + 0x58, g.ld32(record + 8));
            break;
        default:
            break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_001998d0

// ===== 0x199AB8 StepFadeOut_199AB8 (was 00199ab8_StepFadeOut_199AB8.cpp) =====
// 0x199AB8 StepFadeOut_199AB8(obj): in state +0x70 = 1 the volume steps toward 0, in state 2 toward obj->+0x40 (f),
// at the speed +0x5C (StepVolume6A0 (0x1D9598)(target f12, speed f13)). When it gets there the state goes to 0 and the
// sound handle +0x74 is stopped ({handle, 0} on the stack to NotifyAndRelease (0x1FF460), unless it is the null handle
// at 0x701A70 or empty). Other states return 2.
#include "ps2x_decomp.h"
namespace fn_00199ab8 {
PS2X_DECOMP(0x199AB8, StepFadeOut_199AB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t state = g.ld32(obj + 0x70);
    if (state == 1)
        ctx->f[12] = 0.0f;
    else if (state == 2)
        ctx->f[12] = g.ldf(obj + 0x40);
    else
        return ret(ctx, 2u);
    ctx->f[13] = g.ldf(obj + 0x5C);
    call(rdram, ctx, runtime, 0x1D9598u);
    if (reg64(ctx, 2) == 0)
        return retVoid(ctx);
    g.st32(obj + 0x70, 0);
    const uint32_t handle = g.ld32(obj + 0x74), none = g.ld32(0x701A70u);
    if (handle == none)
        return ret(ctx, none);
    if (g.ld32(handle) == 0)
        return ret(ctx, 0u);
    const uint32_t pair = frame.at(0);
    g.st32(pair, handle);
    g.st32(pair + 4, 0);
    call(rdram, ctx, runtime, 0x1FF460u, {pair});
    retVoid(ctx);
}
} // namespace fn_00199ab8

// ===== 0x199B88 FileStatics_199B88 (was 00199b88_FileStatics_199B88.cpp) =====
// 0x199B88 FileStatics_199B88(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6F8100 = func_1FC9A8 (0x1FC9A8)(0x699E38) and the
// pool
// at 0x6F8108 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x699E38, New199780_199C00 (0x199C00), 0x7C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00199b88 {
PS2X_DECOMP(0x199B88, FileStatics_199B88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6F8100u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x699E38u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6F8108u, 0x699E38u, 0x199C00u, 0x7C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6F8108u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00199b88

// ===== 0x199C00 New199780_199C00 (was 00199c00_New199780_199C00.cpp) =====
// 0x199C00 New199780_199C00(owner): allocates 0x7C bytes (func_2023C0 (0x2023C0)(0x7C, 2)),
// constructs it with func_199780 (0x199780)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00199c00 {
PS2X_DECOMP(0x199C00, New199780_199C00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x7C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x199780u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00199c00

// ===== 0x199C48 Destruct_199C48 (was 00199c48_Destruct_199C48.cpp) =====
// 0x199C48 Destruct_199C48(obj, flags): vtables 0x699DC0 (+0x3C) / 0x699DE0 (+0x34); unregisters 0x6F8880, 0x6F8898,
// 0x6F8910, +0x68, +0x60 and +0x74 from the list +0x38 (ReleaseRef 0x1FEC30; the refs cleared with func_1FEB08
// 0x1FEB08), deletes the refs +0x74 / +0x68 / +0x60 / +0x50 (DeletingDtor_1FEFB0 0x1FEFB0 with 2), destroys the list
// (Dtor_6A35D0 0x1FF188 with 0) and +4 (func_1FC470 0x1FC470 with 0), and frees obj (OperatorDelete 0x2022E0) when
// flags bit 0 is set.
#include "ps2x_decomp.h"
namespace fn_00199c48 {
PS2X_DECOMP(0x199C48, Destruct_199C48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t list = obj + 0x38;
    g.st32(obj + 0x3C, 0x699DC0u);
    g.st32(obj + 0x34, 0x699DE0u);
    setReg(ctx, 2, 0x699DC0u);
    setReg(ctx, 3, 0x699DE0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8898u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8910u});
    for (uint32_t off : {0x68u, 0x60u, 0x74u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + off});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    }
    for (uint32_t off : {0x74u, 0x68u, 0x60u, 0x50u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    call(rdram, ctx, runtime, 0x1FF188u, {list, 0});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 4, 0});
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00199c48

// ===== 0x199D88 HandleMessage_199D88 (was 00199d88_HandleMessage_199D88.cpp) =====
// 0x199D88 HandleMessage_199D88(obj, msg): by the id msg->+0: the ids in the words 0x6F8880 or 0x6F8898 ->
// func_199AB8 (0x199AB8)(obj, msg, id); 0x6F8910 -> CopyPoseToGlobal6F8A60 (0x199E08)(obj, msg, id); obj->+0x60 ->
// obj->+0x70 = 1; obj->+0x68 -> obj->+0x70 = 2
#include "ps2x_decomp.h"
namespace fn_00199d88 {
PS2X_DECOMP(0x199D88, HandleMessage_199D88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id);
    if (id == g.ld32(0x6F8880u) || id == g.ld32(0x6F8898u))
    {
        call(rdram, ctx, runtime, 0x199AB8u); // a0 a1 as they came
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6F8910u))
    {
        call(rdram, ctx, runtime, 0x199E08u);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x60));
    if (id == g.ld32(obj + 0x60))
    {
        setReg(ctx, 2, 1);
        g.st32(obj + 0x70, 1);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x68));
    if (id == g.ld32(obj + 0x68))
    {
        setReg(ctx, 2, 2);
        g.st32(obj + 0x70, 2);
    }
    retVoid(ctx);
}
} // namespace fn_00199d88

// ===== 0x199E08 CopyPoseToGlobal6F8A60 (was 00199e08_CopyPoseToGlobal6F8A60.cpp) =====
// 0x199E08 CopyPoseToGlobal6F8A60(unused, p): nothing when p->+4 is 0 (returns 0); else s =
// 0x226528((((p->+4)->+0xC)->+4);
// then, each time through Global6F8A60 (0x1D9918) (a0 left as the game leaves it): its +0x40 = s->+0x30 (12 bytes),
// its +0x88 |= 1, +0x58 = s->+0x10, +0x64 = s->+0x20, +0x70 = s->+0, and +0x88 |= 0xC; returns the last
// Global6F8A60
#include "ps2x_decomp.h"
namespace fn_00199e08 {
PS2X_DECOMP(0x199E08, CopyPoseToGlobal6F8A60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    const uint32_t owner = g.ld32(p + 4);
    if (owner == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t s = call(rdram, ctx, runtime, 0x226528u, {g.ld32(g.ld32(owner + 0xC) + 4)});
    auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t xy = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        setReg(ctx, 4, z); // a0 holds the last word copied, as the game leaves it
        g.stu64(to, xy);
        g.st32(to + 8, z);
    };
    uint32_t gl = call(rdram, ctx, runtime, 0x1D9918u);
    copy12(gl + 0x40, s + 0x30);
    gl = call(rdram, ctx, runtime, 0x1D9918u);
    g.st32(gl + 0x88, g.ld32(gl + 0x88) | 1u);
    gl = call(rdram, ctx, runtime, 0x1D9918u);
    copy12(gl + 0x58, s + 0x10);
    gl = call(rdram, ctx, runtime, 0x1D9918u);
    copy12(gl + 0x64, s + 0x20);
    gl = call(rdram, ctx, runtime, 0x1D9918u);
    copy12(gl + 0x70, s + 0);
    gl = call(rdram, ctx, runtime, 0x1D9918u);
    g.st32(gl + 0x88, g.ld32(gl + 0x88) | 0xCu);
    retVoid(ctx);
}
} // namespace fn_00199e08

// ===== 0x199EE8 CallGlobal6F8A64Ex_199EE8 (was 00199ee8_CallGlobal6F8A64Ex_199EE8.cpp) =====
// 0x199EE8 CallGlobal6F8A64Ex_199EE8(value): res = Global6F8A64 (0x1D9908)(), then res->+0x6A4 = g.ld32(0x338BD0 +
// (value << 2)); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00199ee8 {
PS2X_DECOMP(0x199EE8, CallGlobal6F8A64Ex_199EE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 1);
    const uint32_t res = call(rdram, ctx, runtime, 0x1D9908u);
    g.st32(res + 0x6A4, g.ld32(0x338BD0u + (value << 2)));
    retVoid(ctx);
}
} // namespace fn_00199ee8

// ===== 0x199F28 StaticConstructors_199F28 (was 00199f28_StaticConstructors_199F28.cpp) =====
// 0x199F28 StaticConstructors_199F28(): runs the static constructors of one source file: func_199B88 (0x199B88)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00199f28 {
PS2X_DECOMP(0x199F28, StaticConstructors_199F28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x199B88u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00199f28

// ===== 0x199F48 StaticDestructors_199F48 (was 00199f48_StaticDestructors_199F48.cpp) =====
// 0x199F48 StaticDestructors_199F48(): runs the static destructors of one source file: func_199B88 (0x199B88)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00199f48 {
PS2X_DECOMP(0x199F48, StaticDestructors_199F48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x199B88u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00199f48

// ===== 0x199F68 Construct_199F68 (was 00199f68_Construct_199F68.cpp) =====
// 0x199F68 Construct_199F68(obj): clears the words +0x4..+0x30 and +0x40 (+0x20 = 0x68F7A8), vtable 0x699F10 (+0x34,
// over the 0x6A32D0 written first), +0x3C = 0x699EF0, +0x38 = 1, clears the refs +0x48..+0x60 (ClearRef 0x1FEF98)
// and registers the four static names 0x6F8110 / 0x6F8118 / 0x6F8128 / 0x6F8120 (func_1FE690 0x1FE690 with the
// strings 0x699E50 / 0x699E80 / 0x699EA0 / 0x699EC0 and the owner 0x699E70). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00199f68 {
PS2X_DECOMP(0x199F68, Construct_199F68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 0x34, 0x6A32D0u);
    g.st32(obj + 0x4, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x20, 0x68F7A8u);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x40, 0);
    g.st32(obj + 0x34, 0x699F10u);
    g.st32(obj + 0x3C, 0x699EF0u);
    g.st32(obj + 0x38, 1);
    setReg(ctx, 2, 1);
    setReg(ctx, 3, 0x699F10u);
    setReg(ctx, 5, 0x699EF0u);
    setReg(ctx, 7, obj + 0x24);
    for (uint32_t off = 0x48; off <= 0x60; off += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + off});
    constexpr uint32_t kOwner = 0x699E70u;
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8110u, 0x699E50u, kOwner});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8118u, 0x699E80u, kOwner});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8128u, 0x699EA0u, kOwner});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8120u, 0x699EC0u, kOwner});
    ret(ctx, obj);
}
} // namespace fn_00199f68

// ===== 0x19A090 Destruct_19A090 (was 0019a090_Destruct_19A090.cpp) =====
// 0x19A090 Destruct_19A090(obj, flags): sets the vtables obj+0x3C = 0x699EF0 and obj+0x34 = 0x699F10, clears the
// static refs 0x6F8110 / 0x6F8118 / 0x6F8120 / 0x6F8128 (func_1FEB08 (0x1FEB08)), releases each of the refs
// obj+0x48 / +0x50 / +0x58 / +0x60 from the holder obj+0x38 (ReleaseRef (0x1FEC30)) and clears it, destroys them from
// the last (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)), then Dtor_6A35D0 (0x1FF188)(obj+0x38, 0), func_1FC470
// (0x1FC470)(obj+4, 0) and, for flags bit 0, OperatorDelete (0x2022E0)(obj).
#include "ps2x_decomp.h"
namespace fn_0019a090 {
PS2X_DECOMP(0x19A090, Destruct_19A090, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t holder = obj + 0x38;
    g.st32(obj + 0x3C, 0x699EF0u);
    g.st32(obj + 0x34, 0x699F10u);
    for (uint32_t ref : {0x6F8110u, 0x6F8118u, 0x6F8120u, 0x6F8128u})
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    for (uint32_t off : {0x48u, 0x50u, 0x58u, 0x60u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, obj + off});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    }
    for (uint32_t off : {0x60u, 0x58u, 0x50u, 0x48u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    call(rdram, ctx, runtime, 0x1FF188u, {holder, 0});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 4, 0});
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_0019a090

// ===== 0x19A1F0 StopSoundFor_19A1F0 (was 0019a1f0_StopSoundFor_19A1F0.cpp) =====
// 0x19A1F0 StopSoundFor_19A1F0(obj, msg): a message whose first word is obj's +0x48, +0x50, +0x60 or +0x58 sends a
// message to the matching sound handle at 0x6F8110, 0x6F8118, 0x6F8128 or 0x6F8120: {handle, obj + 0x40} on the
// stack goes to NotifyAndRelease (0x1FF460), unless the handle is the null one at 0x701A70 or empty. v0 on the
// other returns is what the game leaves there.
#include "ps2x_decomp.h"
namespace fn_0019a1f0 {
PS2X_DECOMP(0x19A1F0, StopSoundFor_19A1F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), what = g.ld32(arg(ctx, 1));
    const Frame frame(ctx, 0x20);
    uint32_t slot;
    if (what == g.ld32(obj + 0x48))
        slot = 0x6F8110u;
    else if (what == g.ld32(obj + 0x50))
        slot = 0x6F8118u;
    else if (what == g.ld32(obj + 0x60))
        slot = 0x6F8128u;
    else if (const uint32_t last = g.ld32(obj + 0x58); what == last)
        slot = 0x6F8120u;
    else
        return ret(ctx, last);
    const uint32_t handle = g.ld32(slot), none = g.ld32(0x701A70u), pair = frame.at(0);
    g.st32(pair + 4, obj + 0x40);
    g.st32(pair, handle);
    if (handle == none)
        return ret(ctx, none);
    if (g.ld32(handle) == 0)
        return ret(ctx, 0u);
    call(rdram, ctx, runtime, 0x1FF460u, {pair});
    retVoid(ctx);
}
} // namespace fn_0019a1f0

// ===== 0x19A2C0 ReadRecords_19A2C0 (was 0019a2c0_ReadRecords_19A2C0.cpp) =====
// 0x19A2C0 ReadRecords_19A2C0(obj, src): reads src twice with the chunk reader (InitPair_1FC320 (0x1FC700)(&reader,
// src, key); records {size, type, data...} until a size of 0, each step moving the cursor by the size and calling
// SkipToNextChunk (0x1FC320)(&reader, 1)):
// - with the key 0x6F8130, types 0 / 1 / 2 / 3 assign the refs obj+0x50 / +0x48 / +0x60 / +0x58 from the holder
//   obj+0x38 (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref, data, 0)).
// - with the key 0x701A68, type 0 looks the data name up (FindByKey16 (0x2018F0)(data, &found, 0, 0)) and, when it
//   gave a key that the hook 0x7310B0 does not take (hook(0x699EE0, key) == 0), keeps FindIn6F89E0 (0x1D9728)(the
//   result) in obj+0x40.
// v0 = the last cursor of the second pass (0x730000 without records there).
#include "ps2x_decomp.h"
namespace fn_0019a2c0 {
PS2X_DECOMP(0x19A2C0, ReadRecords_19A2C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0xA0);
    const uint32_t reader = frame.at(0), second = frame.at(0x10), found = frame.at(0x20);
    const auto next = [&](uint32_t r) {
        const uint32_t at = g.ld32(r);
        g.st32(r, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {r, 1});
    };
    setReg(ctx, 4, reader);
    setReg(ctx, 6, g.ld32(0x6F8130u));
    call(rdram, ctx, runtime, 0x1FC700u);
    while (g.ld32(g.ld32(reader)) != 0)
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        static const uint32_t kRef[4] = {0x50, 0x48, 0x60, 0x58};
        if (type < 4)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + kRef[type], record + 8, 0});
        next(reader);
    }
    setReg(ctx, 4, second);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x701A68u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(second)) == 0)
        return ret(ctx, 0x730000u);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(second);
        if (g.ld32(record + 4) == 0)
        {
            const uint32_t result = call(rdram, ctx, runtime, 0x2018F0u, {record + 8, found, 0, 0});
            const uint32_t key = g.ld32(found);
            if (key != 0)
            {
                const uint32_t hook = g.ld32(0x7310B0u);
                setReg(ctx, 2, hook);
                if (call(rdram, ctx, runtime, hook, {0x699EE0u, key}) == 0)
                    g.st32(obj + 0x40, call(rdram, ctx, runtime, 0x1D9728u, {result}));
            }
        }
        next(second);
        cursor = g.ld32(second);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0019a2c0

// ===== 0x19A488 FileStatics_19A488 (was 0019a488_FileStatics_19A488.cpp) =====
// 0x19A488 FileStatics_19A488(initialize, priority): the file's static setup and teardown, only for priority 0xFFFF.
// Setup: the refs 0x6F8110, 0x6F8118, 0x6F8120 and 0x6F8128 cleared (ClearRef (0x1FEF98)), the word 0x6F8130 =
// InternString (0x1FC9A8)(0x699F68), and NewNodeAndInsert (0x1FE1A8)(0x6F8138, 0x699F68, 0x19A570, 0x68). Teardown:
// func_1FD730 (0x1FD730)(0x6F8138, 2), then DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2) for the refs in the other order.
#include "ps2x_decomp.h"
namespace fn_0019a488 {
PS2X_DECOMP(0x19A488, FileStatics_19A488, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t initialize = reg64(ctx, 4), priority = reg64(ctx, 5);
    const Frame frame(ctx, 0x20);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
        return retVoid(ctx);
    if (initialize != 0)
    {
        for (const uint32_t ref : {0x6F8110u, 0x6F8118u, 0x6F8120u, 0x6F8128u})
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
        g.st32(0x6F8130u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x699F68u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6F8138u, 0x699F68u, 0x19A570u, 0x68});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6F8138u, 2});
        for (const uint32_t ref : {0x6F8128u, 0x6F8120u, 0x6F8118u, 0x6F8110u})
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
} // namespace fn_0019a488

// ===== 0x19A570 New199F68_19A570 (was 0019a570_New199F68_19A570.cpp) =====
// 0x19A570 New199F68_19A570(owner): allocates 0x68 bytes (func_2023C0 (0x2023C0)(0x68, 2)),
// constructs it with func_199F68 (0x199F68)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0019a570 {
PS2X_DECOMP(0x19A570, New199F68_19A570, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x68, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x199F68u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0019a570

// ===== 0x19A5B8 StaticConstructors_19A5B8 (was 0019a5b8_StaticConstructors_19A5B8.cpp) =====
// 0x19A5B8 StaticConstructors_19A5B8(): runs the static constructors of one source file: func_19A488 (0x19A488)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0019a5b8 {
PS2X_DECOMP(0x19A5B8, StaticConstructors_19A5B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x19A488u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0019a5b8

// ===== 0x19A5D8 StaticDestructors_19A5D8 (was 0019a5d8_StaticDestructors_19A5D8.cpp) =====
// 0x19A5D8 StaticDestructors_19A5D8(): runs the static destructors of one source file: func_19A488 (0x19A488)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0019a5d8 {
PS2X_DECOMP(0x19A5D8, StaticDestructors_19A5D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x19A488u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0019a5d8

// ===== 0x19A5F8 Construct_19A5F8 (was 0019a5f8_Construct_19A5F8.cpp) =====
// 0x19A5F8 Construct_19A5F8(obj): builds the object in place: the base fields (vtables obj+0x34 = 0x6A32D0,
// obj+0x20 = 0x68F7A8, obj+0x3C = 0x6A35D0, all three lists cleared), then the final vtables obj+0x3C / +0x34 =
// 0x699FD8 / 0x699FF8 and obj+0x38 = 1, ClearRef (0x1FEF98) on the refs obj+0x7C / +0x84 / +0x94 / +0x9C / +0xA8
// (+0x90 = 10), the tuning values +0x44..+0x70, and Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, 0x6F8880, 0,
// 0x8000). v0 = obj.
#include "ps2x_decomp.h"
namespace fn_0019a5f8 {
PS2X_DECOMP(0x19A5F8, Construct_19A5F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    // the base part, in the game's store order
    g.st32(obj + 0x34, 0x6A32D0u);
    g.st32(obj + 4, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x20, 0x68F7A8u);
    for (uint32_t off : {0x14u, 0x1Cu, 0x18u, 0x24u, 0x30u, 0x28u, 0x2Cu})
        g.st32(obj + off, 0);
    g.st32(obj + 0x3C, 0x6A35D0u);
    for (uint32_t off : {0x40u, 0x74u, 0x78u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x3C, 0x699FD8u);
    g.st32(obj + 0x34, 0x699FF8u);
    g.st32(obj + 0x38, 1);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x7C});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x84});
    g.st32(obj + 0x8C, 0);
    g.st32(obj + 0x90, 10);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x94});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x9C});
    g.st32(obj + 0xA4, 0);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xA8});
    // the float registers the game loads the constants into (they are still there at the call)
    constexpr uint32_t kFloats[6] = {0x3D23D70Au, 0x3F800000u, 0x459C4000u, 0x3CA3D70Au, 0x3F000000u, 0x42C80000u};
    std::memcpy(ctx->f, kFloats, sizeof kFloats);
    for (uint32_t off : {0xB0u, 0x48u, 0x4Cu})
        g.st32(obj + off, 0);
    g.st32(obj + 0x54, kFloats[4]);
    g.st32(obj + 0x50, kFloats[1]);
    g.st32(obj + 0x68, kFloats[5]);
    g.st32(obj + 0x70, kFloats[2]);
    g.st32(obj + 0x58, 1000);
    g.st32(obj + 0x5C, kFloats[3]);
    g.st32(obj + 0x64, kFloats[0]);
    g.st32(obj + 0x44, static_cast<uint32_t>(-10000));
    g.st32(obj + 0x6C, kFloats[5]);
    g.st32(obj + 0x60, static_cast<uint32_t>(-10000));
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    ret(ctx, obj);
}
} // namespace fn_0019a5f8

// ===== 0x19A778 Destruct_19A778 (was 0019a778_Destruct_19A778.cpp) =====
// 0x19A778 Destruct_19A778(obj, flags): sets the vtables obj+0x3C = 0x699FD8 and obj+0x34 = 0x699FF8, releases each
// of the refs obj+0x7C / +0x84 / +0x9C / +0x94 / +0xA8 from the holder obj+0x38 (ReleaseRef (0x1FEC30)) and clears
// it (func_1FEB08 (0x1FEB08)), releases 0x6F8880 too, destroys the refs from +0xA8 down (DeletingDtor_1FEFB0
// (0x1FEFB0)(ref, 2)), then Dtor_6A35D0 (0x1FF188)(obj+0x38, 0), func_1FC470 (0x1FC470)(obj+4, 0) and, for flags
// bit 0, OperatorDelete (0x2022E0)(obj).
#include "ps2x_decomp.h"
namespace fn_0019a778 {
PS2X_DECOMP(0x19A778, Destruct_19A778, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const uint32_t holder = obj + 0x38;
    g.st32(obj + 0x3C, 0x699FD8u);
    g.st32(obj + 0x34, 0x699FF8u);
    for (uint32_t off : {0x7Cu, 0x84u, 0x9Cu, 0x94u, 0xA8u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, obj + off});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6F8880u});
    for (uint32_t off : {0xA8u, 0x9Cu, 0x94u, 0x84u, 0x7Cu})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    call(rdram, ctx, runtime, 0x1FF188u, {holder, 0});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 4, 0});
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_0019a778

// ===== 0x19A8E0 ReadRecords_19A8E0 (was 0019a8e0_ReadRecords_19A8E0.cpp) =====
// 0x19A8E0 ReadRecords_19A8E0(obj, src): opens the chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader, src,
// the word 0x6F8140)) and walks its records {size, type, data...} until a size of 0 (jump table 0x699F80): types 0 / 1
// / 4 / 5 assign the refs obj+0x7C / +0x84 / +0x9C / +0x94 (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref, data, 0)), type
// 6 names the ref obj+0xA8 (Call1FEB08Then1FE690 (0x1FF380)), type 2 sets the preset obj+0x40 (ApplyPreset_19AFA0
// (0x19AFA0)(obj, preset, obj+0x44) when +0x74 is 0 and +0x8C set), type 3 sets obj+0xB0 (Apply_19AF40 (0x19AF40)),
// type 8 sets obj+0x74 (RestorePreset_19AE70 (0x19AE70)), type 7 / 20 copy the data word to obj+0x90 / +0x78, and
// types 9-19 the sound settings obj+0x54 / +0x50 / +0x6C / +0x68 / +0x70 / +0x58 / +0x5C / +0x60 / +0x64 / +0x48 /
// +0x4C, after which, with +0x8C and +0x74 set, func_2EAD20 (0x2EAD20)(Global6F8A64 (0x1D9908)(), obj+0x44) applies
// them. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor
// (0 without records).
#include "ps2x_decomp.h"
namespace fn_0019a8e0 {
PS2X_DECOMP(0x19A8E0, ReadRecords_19A8E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x6F8140u)});
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    // the sound settings (types 9-19): the field and whether it is a float
    struct Setting
    {
        uint32_t field;
        bool isFloat;
    };
    static const Setting kSettings[11] = {{0x54, true},  {0x50, true}, {0x6C, true},  {0x68, true},
                                          {0x70, true},  {0x58, false}, {0x5C, true}, {0x60, false},
                                          {0x64, true},  {0x48, false}, {0x4C, true}};
    const auto assign = [&](uint32_t field, uint32_t data) {
        call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + field, data, 0});
    };
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        const uint32_t data = record + 8;
        setReg(ctx, 2, 0x6A0000u);
        switch (type)
        {
        case 0: assign(0x7C, data); break;
        case 1: assign(0x84, data); break;
        case 4: assign(0x9C, data); break;
        case 5: assign(0x94, data); break;
        case 6: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xA8, data, 0}); break;
        case 2:
        {
            const uint32_t preset = g.ld32(data);
            g.st32(obj + 0x40, preset);
            if (g.ld32(obj + 0x74) == 0 && g.ld32(obj + 0x8C) != 0)
                call(rdram, ctx, runtime, 0x19AFA0u, {obj, preset, g.ld32(obj + 0x44)});
            break;
        }
        case 3:
            g.st32(obj + 0xB0, g.ld32(data));
            call(rdram, ctx, runtime, 0x19AF40u, {obj});
            break;
        case 8:
            g.st32(obj + 0x74, g.ld32(data));
            call(rdram, ctx, runtime, 0x19AE70u, {obj});
            break;
        case 7: g.st32(obj + 0x90, g.ld32(data)); break;
        case 20: g.st32(obj + 0x78, g.ld32(data)); break;
        default:
            if (type >= 9 && type <= 19)
            {
                const Setting &s = kSettings[type - 9];
                if (s.isFloat)
                {
                    ctx->f[0] = g.ldf(data);
                    g.stf(obj + s.field, ctx->f[0]);
                }
                else
                    g.st32(obj + s.field, g.ld32(data));
                if (g.ld32(obj + 0x8C) != 0 && g.ld32(obj + 0x74) != 0)
                    call(rdram, ctx, runtime, 0x2EAD20u, {call(rdram, ctx, runtime, 0x1D9908u), obj + 0x44});
            }
            break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0019a8e0
