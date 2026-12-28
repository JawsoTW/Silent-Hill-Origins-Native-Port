// Hand-written game functions 0x30ADA8 to 0x311570 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x30ADA8 WriteRecordListChunk
//   0x30AFB8 ReadRecordListChunk
//   0x30B1F0 WriteIndexRecordChunk
//   0x30B488 ReadIndexRecordChunk
//   0x30B820 ReadObjectChunk
//   0x30B950 WriteRecord60
//   0x30BCC0 ReadRecord60
//   0x30C0A8 ReadPlacedRecordChunk
//   0x30C480 ReadType19FourReals
//   0x30C6C0 ReadType1AThreeReals
//   0x30C888 ReadShapeChunk
//   0x30CD58 ReadType1CWordList
//   0x30D060 Init3Words30D060
//   0x30D090 ReadType3Word
//   0x30D130 ReadType1Half
//   0x30D1D0 ReadType4WordArray
//   0x30D398 WriteTag0C
//   0x30D3F8 WriteTag0D
//   0x30D458 WriteTag0E
//   0x30D4B8 WriteFloatChunk
//   0x30D598 WriteVectorChunk
//   0x30D690 WriteType12
//   0x30D718 WriteType13
//   0x30D7A0 WriteType1E
//   0x30D888 WriteObjectChunk
//   0x30D998 ReadTypeCThen2D6B18
//   0x30DA20 ReadTypeDThen311298
//   0x30DAA8 ReadEmptyChunkTag
//   0x30DB38 ReadFloatChunk
//   0x30DC38 ReadType12Value
//   0x30DCD0 ReadType13Object
//   0x30DD70 ReadType1EThen2D6B18
//   0x30DE68 HullSupport
//   0x30E3E0 SweepSphereVsPolytope
//   0x30F7C8 CallField403101E8Return1
//   0x30F7E8 ConstructWithVtable6B0F88
//   0x30F838 GetField40_30F838
//   0x30F840 SetRef40
//   0x30F898 GetBoundsWithRadius
//   0x30F8D8 GetNodePose
//   0x30F978 GetInsetBounds
//   0x30FA28 GetNearestVertex
//   0x30FAA0 ReturnFalse30FAA0
//   0x30FAA8 Forward30FAA8To2AA240
//   0x30FAC8 GetUpdatedValue64
//   0x30FB08 ForwardWithScale4C
//   0x30FB28 AllocGeometryBlock
//   0x30FC68 PrepareMeshBounds
//   0x30FE90 UpdateBodyMass
//   0x310030 FindSupportVertex
//   0x3101E8 ReleaseRefCounted
//   0x310228 GetCapsuleBounds
//   0x3103D8 CylinderSupport
//   0x310750 SweepPointVsCapsule
//   0x310F88 ReturnTrue310F88
//   0x310F90 Init6B1028WithXY
//   0x310FE0 GetFloat44_310FE0
//   0x310FE8 GetFloatField40
//   0x310FF0 GetRadialBounds
//   0x311030 BuildCurveTerms
//   0x3110D0 CylinderSupportPoint
//   0x311208 ReturnFalse311208
//   0x311210 GetConeExtent
//   0x311278 TwiceMin40_44
//   0x311290 ReturnTrue311290
//   0x311298 Call2AA1C8WithTable
//   0x3112C8 GetDefaultVector
//   0x3112F0 ResetScaleAndRotation
//   0x311330 SetBoxSideFromDirection
//   0x311428 ScaleXYClampZ
//   0x311478 InitSpan
//   0x3114A8 GetPlaneFrom
//   0x311508 GetHeightWeights
//   0x311560 GetGlobalFloat7C94
//   0x311570 SweepAgainstObject

// ===== 0x30ADA8 WriteRecordListChunk (was 0030ada8_WriteRecordListChunk.cpp) =====
// 0x30ADA8 WriteRecordListChunk (obj, out): writes tag 0x10015, then size 3 and the record count (0x2D69A0(obj)) and each record
// (0x30B950(Record60At(obj, i), out)); then tag 5 and the float at obj+0x40, tag 6 and the three floats at obj+0x44, and the sphere at
// obj+0x50 (WriteSphereChunk); every write is skipped while out->+0 has no stream; out->+4 grows 8 / 8 / 16 / 4; returns 1, or 0 when
// the first writes or a record fail (the game goes on when the tag 5 / 6 writes fail)
#include "decomp_d.h"
namespace fn_0030ada8 {
PS2X_DECOMP(0x30ADA8, WriteRecordListChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t tag = sp + 0x10, count = sp + 0x14, size = sp + 0x18, tag5 = sp + 0x1C, tag6 = sp + 0x20;

    // the list head: tag, then size and count
    g.st32(tag, 0x10015u);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tag, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x2D69A0u, {obj});
    g.st32(count, reg(ctx, 2));
    g.st32(size, 3);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), size, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        if (g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), count, 4});
            if (reg64(ctx, 2) == 0 && g.ld32(out) != 0)
            {
                ret(ctx, 0);
                return;
            }
        }
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 8);

    // the records
    for (uint32_t i = 0; i < g.ld32(count); i++)
    {
        jal(rdram, ctx, runtime, 0x2D69A8u, {obj, i});
        jal(rdram, ctx, runtime, 0x30B950u, {reg(ctx, 2), out});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }

    // tag 5: one float (a failed write only skips the rest of this part)
    g.st32(tag5, 5);
    bool ok = true;
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tag5, 4});
        ok = reg64(ctx, 2) != 0;
        if (ok && g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, 0x249D70u, {g.ld32(out), obj + 0x40, 4});
            ok = reg64(ctx, 2) != 0;
        }
    }
    if (ok && out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 8);

    // tag 6: three floats, copied to the stack first
    g.st32(tag6, 6);
    ok = true;
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tag6, 4});
        ok = reg64(ctx, 2) != 0;
    }
    if (ok)
    {
        g.st32(sp, g.ld32(obj + 0x44));
        g.st32(sp + 4, g.ld32(obj + 0x48));
        g.st32(sp + 8, g.ld32(obj + 0x4C));
        if (g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, 0x249D70u, {g.ld32(out), sp, 0xC});
            ok = reg64(ctx, 2) != 0;
        }
        if (ok && out != 0)
            g.st32(out + 4, g.ld32(out + 4) + 0x10);
    }

    // the sphere (its result is not checked)
    jal(rdram, ctx, runtime, 0x309AA8u, {obj + 0x50, out});
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030ada8

// ===== 0x30AFB8 ReadRecordListChunk (was 0030afb8_ReadRecordListChunk.cpp) =====
// 0x30AFB8 ReadRecordListChunk (&result, in): reads tag 0x15 (version 0 or 1 in the top half), size 3 and a record count from the stream
// in->+0 (in->+4 += 8), makes the list (0x2D6758(count)) and reads each record (0x30BCC0(Record60At(list, i), in)); version 1 then reads
// tag 5 + the float at list+0x40 (in->+4 += 8), tag 6 + three floats for list+0x44 (in->+4 += 16) and the sphere at list+0x50
// (0x309C18; each part skipped when its tag is wrong or a read fails); then 0x2D6500(list), *result = list, in->+4 += 4 and 1; 0 when the
// head is wrong or a record fails (the list is left made)
#include "decomp_d.h"
namespace fn_0030afb8 {
PS2X_DECOMP(0x30AFB8, ReadRecordListChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t sp = reg(ctx, 29), result = arg(ctx, 0), in = arg(ctx, 1);
    const uint32_t tag = sp + 0x10, count = sp + 0x14, size = sp + 0x18, tag5 = sp + 0x1C, tag6 = sp + 0x20;

    // the head: tag 0x15 with version 0 / 1, size 3, the count
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), tag, 4});
    if (reg64(ctx, 2) == 0 || (g.ld32(tag) & 0xFFFF) != 0x15)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t version = g.ld32(tag) >> 16;
    if (version >= 2)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), size, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(size) != 3)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), count, 4});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 8);

    // the list and its records
    jal(rdram, ctx, runtime, 0x2D6758u, {g.ld32(count)});
    const uint32_t list = reg(ctx, 2);
    for (uint32_t i = 0; i < g.ld32(count); i++)
    {
        jal(rdram, ctx, runtime, 0x2D69A8u, {list, i});
        jal(rdram, ctx, runtime, 0x30BCC0u, {reg(ctx, 2), in});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }

    if (version != 0)
    {
        // tag 5: one float
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), tag5, 4});
        if (reg64(ctx, 2) != 0 && g.ld32(tag5) == 5)
        {
            jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), list + 0x40, 4});
            if (reg64(ctx, 2) != 0 && in != 0)
                g.st32(in + 4, g.ld32(in + 4) + 8);
        }
        // tag 6: three floats, read to the stack first
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), tag6, 4});
        if (reg64(ctx, 2) != 0 && g.ld32(tag6) == 6)
        {
            jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), sp, 0xC});
            if (reg64(ctx, 2) != 0)
            {
                g.st32(list + 0x44, g.ld32(sp));
                g.st32(list + 0x48, g.ld32(sp + 4));
                g.st32(list + 0x4C, g.ld32(sp + 8));
                if (in != 0)
                    g.st32(in + 4, g.ld32(in + 4) + 0x10);
            }
        }
        // the sphere (its result is not checked)
        jal(rdram, ctx, runtime, 0x309C18u, {list + 0x50, in});
    }

    jal(rdram, ctx, runtime, 0x2D6500u, {list});
    g.st32(result, list);
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030afb8

// ===== 0x30B1F0 WriteIndexRecordChunk (was 0030b1f0_WriteIndexRecordChunk.cpp) =====
// 0x30B1F0 WriteIndexRecordChunk (obj, out): writes tag 0x1D; gets a word list (n = 0x2D1870(obj, &words)) and a record list
// (m = 0x2D2698(obj, &records)); writes size 3 + n, size 3 + m, then tag 4, n and the n words (out->+4 grows 8, 8, 4n + 8); frees the
// word list (hook 0x7310D4) and writes each 0x60-byte record (0x30B950); out->+4 += 4; returns 1, or 0 when a write fails (each write
// skipped while out->+0 has no stream)
#include "decomp_d.h"
namespace fn_0030b1f0 {
PS2X_DECOMP(0x30B1F0, WriteIndexRecordChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t tag = sp, words = sp + 4, records = sp + 8, wordCount = sp + 0xC, size1 = sp + 0x10, recordCount = sp + 0x14;
    const uint32_t size2 = sp + 0x18, tag4 = sp + 0x1C, n = sp + 0x20;

    // write the word at p; false when the write failed (with a stream); a1 = p is left even without a stream
    const auto put = [&](uint32_t p) {
        setReg(ctx, 5, p);
        if (g.ld32(out) == 0)
            return true;
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), p, 4});
        return reg64(ctx, 2) != 0 || g.ld32(out) == 0;
    };
    const auto fail = [&] { ret(ctx, 0); };

    g.st32(tag, 0x1D);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tag, 4});
        if (reg64(ctx, 2) == 0)
            return fail();
    }
    g.st32(wordCount, jal(rdram, ctx, runtime, 0x2D1870u, {obj, words}));
    g.st32(recordCount, jal(rdram, ctx, runtime, 0x2D2698u, {obj, records}));

    // size 3 and the word count, size 3 and the record count
    g.st32(size1, 3);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), size1, 4});
        if (reg64(ctx, 2) == 0 || !put(wordCount))
            return fail();
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 8);
    g.st32(size2, 3);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), size2, 4});
        if (reg64(ctx, 2) == 0 || !put(recordCount))
            return fail();
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 8);

    // tag 4, the count again and the words
    const uint32_t list = g.ld32(words);
    g.st32(n, g.ld32(wordCount));
    g.st32(tag4, 4);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tag4, 4});
        if (reg64(ctx, 2) == 0 || !put(n))
            return fail();
    }
    for (uint32_t i = 0; i < g.ld32(n); i++)
        if (!put(list + i * 4))
            return fail();
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4 + (g.ld32(n) + 1) * 4);

    // free the words, write the records
    jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {g.ld32(words)});
    for (uint32_t i = 0; i < g.ld32(recordCount); i++)
    {
        jal(rdram, ctx, runtime, 0x30B950u, {g.ld32(records) + i * 0x60, out});
        if (reg64(ctx, 2) == 0)
            return fail();
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030b1f0

// ===== 0x30B488 ReadIndexRecordChunk (was 0030b488_ReadIndexRecordChunk.cpp) =====
// 0x30B488 ReadIndexRecordChunk (obj, in): reads tag 0x1D, size 3 + a word count n, size 3 + a record count m (in->+4 += 8 each),
// then tag 4, n again and the n words (into alloc hook 0x7310D0(4n, 0x30900); in->+4 += 4n + 8) and the m 0x60-byte records (into
// 0x2B4AD0(m * 0x60, 16, 0x30900), each with 0x30BCC0); gives them to 0x2D1D10(obj, records, words): when that returns n it frees the
// words (hook 0x7310D4), in->+4 += 4 and returns 1; else 0 (also 0 when a tag, size or read is wrong; nothing is freed then)
#include "decomp_d.h"
namespace fn_0030b488 {
PS2X_DECOMP(0x30B488, ReadIndexRecordChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    const uint32_t tag = sp, wordCount = sp + 4, size1 = sp + 8, recordCount = sp + 0xC, size2 = sp + 0x10, tag4 = sp + 0x14;
    const uint32_t n2 = sp + 0x18;

    // read a word to p; false when the read failed
    const auto get = [&](uint32_t p) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), p, 4});
        return reg64(ctx, 2) != 0;
    };
    const auto fail = [&] { ret(ctx, 0); };

    // the head: tag 0x1D, size 3 + word count, size 3 + record count
    if (!get(tag) || g.ld32(tag) != 0x1D)
        return fail();
    if (!get(size1) || g.ld32(size1) != 3)
        return fail();
    setReg(ctx, 5, wordCount);
    if (!get(wordCount))
        return fail();
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 8);
    if (!get(size2) || g.ld32(size2) != 3)
        return fail();
    setReg(ctx, 5, recordCount);
    if (!get(recordCount))
        return fail();
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 8);

    // tag 4, the count again (must be the same) and the words
    const uint32_t words = jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {g.ld32(wordCount) << 2, 0x30900u});
    const uint32_t n = g.ld32(wordCount);
    if (!get(tag4) || g.ld32(tag4) != 4)
        return fail();
    setReg(ctx, 5, n2);
    if (!get(n2) || g.ld32(n2) != n)
        return fail();
    if (n != 0)
    {
        // the game reads n & 3 words first (1 when n is "negative"), then four at a time
        const uint32_t lead = static_cast<int32_t>(n) <= 0 ? 1 : n & 3;
        uint32_t i = 0;
        for (; i < lead; i++)
            if (!get(words + i * 4))
                return fail();
        if (lead == 0 || i < n)
            do
            {
                for (uint32_t k = 0; k < 4; k++)
                    if (!get(words + (i + k) * 4))
                        return fail();
                i += 4;
            } while (i < n);
    }
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4 + (n + 1) * 4);

    // the records
    const uint32_t records = jal(rdram, ctx, runtime, 0x2B4AD0u, {g.ld32(recordCount) * 0x60, 0x10, 0x30900u});
    for (uint32_t i = 0; i < g.ld32(recordCount); i++)
    {
        jal(rdram, ctx, runtime, 0x30BCC0u, {records + i * 0x60, in});
        if (reg64(ctx, 2) == 0)
            return fail();
    }

    // hand them over; the words are freed only when all were taken
    if (jal(rdram, ctx, runtime, 0x2D1D10u, {obj, records, words}) != g.ld32(wordCount))
        return fail();
    jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {words});
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030b488

// ===== 0x30B820 ReadObjectChunk (was 0030b820_ReadObjectChunk.cpp) =====
// 0x30B820 ReadObjectChunk (obj, in): reads tag 0x1F, size 3 (each a whole word, else 0) and a type number from the stream in->+0, moves in->+4
// on by 8, looks the type up in in->+8 (0x2AD9A0; none gives 0), attaches it to obj (0x2AA1C8) and lets the type's reader
// (+0x30) read the rest (obj, stream); moves in->+4 on by 4 plus what it returns; returns 1, or 0 on failure
#include "decomp_d.h"
namespace fn_0030b820 {
PS2X_DECOMP(0x30B820, ReadObjectChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp) != 0x1F)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp | 8, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 8) != 3)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 4, 4});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 8);
    const uint32_t types = g.ld32(in + 8);
    if (types == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t type = jal(rdram, ctx, runtime, 0x2AD9A0u, {types, g.ld32(sp + 4)});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint64_t type64 = reg64(ctx, 2);
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, type64);
    jal(rdram, ctx, runtime, 0x2AA1C8u);
    const uint32_t size = jal(rdram, ctx, runtime, g.ld32(type + 0x30), {obj, g.ld32(in)});
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4 + size);
    ret(ctx, 1);
}
} // namespace fn_0030b820

// ===== 0x30B950 WriteRecord60 (was 0030b950_WriteRecord60.cpp) =====
// 0x30B950 WriteRecord60 (rec, out): writes one 0x60-byte record to the stream out->+0: tag 0x10017, the record's own part
// (0x309DA8(rec, out)), tag 8 + its 3x4 matrix (rows at +0, +0x10, +0x20, +0x30, three floats each; skipped (address 0) when bit 2 of
// the word at rec->+0x5C ->+0x40 is set), tag 5 + the floats at +0x4C, +0x54, +0x50, tag 1 + the halves at +0x58 and +0x5A; out->+4 grows
// 0x34, 8, 8, 8, 6, 6 and 4; returns 1, or 0 when anything fails (each write skipped while out->+0 has no stream)
#include "decomp_d.h"
namespace fn_0030b950 {
PS2X_DECOMP(0x30B950, WriteRecord60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = reg(ctx, 29), rec = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t matrix = sp, half1 = sp + 0x30, half2 = sp + 0x32, tag = sp + 0x34, tag8 = sp + 0x38;
    const uint32_t floatA = sp + 0x3C, tagA = sp + 0x40, floatB = sp + 0x44, tagB = sp + 0x48, floatC = sp + 0x4C, tagC = sp + 0x50;
    const uint32_t tagH1 = sp + 0x54, tagH2 = sp + 0x58;
    const auto fail = [&] { ret(ctx, 0); };

    // the tag word, then the data with writer fn; false when one fails; out->+4 += grow
    const auto part = [&](uint32_t tagAt, uint32_t tagValue, uint32_t data, uint32_t fn, uint32_t size, uint32_t grow) {
        g.st32(tagAt, tagValue);
        if (g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tagAt, 4});
            if (reg64(ctx, 2) == 0)
                return false;
        }
        setReg(ctx, 5, data);
        if (g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, fn, {g.ld32(out), data, size});
            if (reg64(ctx, 2) == 0)
                return false;
        }
        if (out != 0)
            g.st32(out + 4, g.ld32(out + 4) + grow);
        return true;
    };

    g.st32(tag, 0x10017u);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tag, 4});
        if (reg64(ctx, 2) == 0)
            return fail();
    }
    const uint32_t m = (g.ld32(g.ld32(rec + 0x5C) + 0x40) & 2) == 0 ? rec : 0;
    g.st32(floatA, g.ld32(rec + 0x4C));
    g.st32(floatB, g.ld32(rec + 0x54));
    g.st32(floatC, g.ld32(rec + 0x50));
    g.st16(half1, g.ld16(rec + 0x58));
    g.st16(half2, g.ld16(rec + 0x5A));
    setReg(ctx, 6, g.ld16(rec + 0x58)); // left in a2
    jal(rdram, ctx, runtime, 0x309DA8u, {rec, out});
    if (reg64(ctx, 2) == 0)
        return fail();

    // tag 8 and the matrix rows (copied to the stack even without a stream; f0 / f1 keep the last two)
    g.st32(tag8, 8);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tag8, 4});
        if (reg64(ctx, 2) == 0)
            return fail();
    }
    for (uint32_t row = 0; row < 4; row++)
        for (uint32_t k = 0; k < 3; k++)
            g.st32(matrix + row * 0xC + k * 4, g.ld32(m + row * 0x10 + k * 4));
    ctx->f[1] = g.ldf(m + 0x34);
    ctx->f[0] = g.ldf(m + 0x38);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249D70u, {g.ld32(out), matrix, 0x30});
        if (reg64(ctx, 2) == 0)
            return fail();
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 0x34);

    if (!part(tagA, 5, floatA, 0x249D70u, 4, 8) || !part(tagB, 5, floatB, 0x249D70u, 4, 8) || !part(tagC, 5, floatC, 0x249D70u, 4, 8))
        return fail();
    if (!part(tagH1, 1, half1, 0x249E30u, 2, 6) || !part(tagH2, 1, half2, 0x249E30u, 2, 6))
        return fail();
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030b950

// ===== 0x30BCC0 ReadRecord60 (was 0030bcc0_ReadRecord60.cpp) =====
// 0x30BCC0 ReadRecord60 (rec, in): reads one record written by WriteRecord60: tag 0x17 (version 0 or 1 on top), the record's
// typed part (ReadTypedChunk), tag 8 + a 3x4 matrix (spread to 16-byte rows on the stack and given to 0x24B650; in->+4 += 0x34), tag 5
// + three floats (in->+4 += 8 each) and, for version 1, tag 1 + two halves (in->+4 += 6 each; version 0 uses 0 / 0); then sets them with
// 0x2A9C80(rec, matrix), 0x2A9C68 / 0x2A9D58 / 0x2A9DE8(rec, float), rec->+0x58 = first half, 0x2A9C70(rec, second half); in->+4 += 4;
// returns 1, or 0 when a tag or read is wrong
#include "decomp_d.h"
namespace fn_0030bcc0 {
PS2X_DECOMP(0x30BCC0, ReadRecord60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xF0);
    const uint32_t sp = reg(ctx, 29), rec = arg(ctx, 0), in = arg(ctx, 1);
    const uint32_t matrix = sp, raw = sp + 0x40, half1 = sp + 0x70, half2 = sp + 0x72, tag = sp + 0x74, tag8 = sp + 0x78;
    const uint32_t floatA = sp + 0x7C, tagA = sp + 0x80, floatB = sp + 0x84, tagB = sp + 0x88, floatC = sp + 0x8C, tagC = sp + 0x90;
    const uint32_t tagH1 = sp + 0x94, tagH2 = sp + 0x98;
    const auto fail = [&] { ret(ctx, 0); };

    // read a tag word to tagAt; true when it reads and is exactly want
    const auto tagIs = [&](uint32_t tagAt, uint32_t want) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), tagAt, 4});
        return reg64(ctx, 2) != 0 && g.ld32(tagAt) == want;
    };
    // the tag, then size bytes to data with reader fn; in->+4 += grow
    const auto part = [&](uint32_t tagAt, uint32_t want, uint32_t data, uint32_t fn, uint32_t size, uint32_t grow) {
        setReg(ctx, 5, tagAt);
        if (!tagIs(tagAt, want))
            return false;
        jal(rdram, ctx, runtime, fn, {g.ld32(in), data, size});
        if (reg64(ctx, 2) == 0)
            return false;
        if (in != 0)
            g.st32(in + 4, g.ld32(in + 4) + grow);
        return true;
    };

    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), tag, 4});
    if (reg64(ctx, 2) == 0 || (g.ld32(tag) & 0xFFFF) != 0x17)
        return fail();
    const uint32_t version = g.ld32(tag) >> 16;
    if (version >= 2)
        return fail();
    jal(rdram, ctx, runtime, 0x30A428u, {rec, in});
    if (reg64(ctx, 2) == 0)
        return fail();

    // the matrix: 12 floats read in a row, spread to rows of 16 bytes
    if (!tagIs(tag8, 8))
        return fail();
    jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), raw, 0x30});
    if (reg64(ctx, 2) == 0)
        return fail();
    for (uint32_t row = 0; row < 4; row++)
        for (uint32_t k = 0; k < 3; k++)
            g.st32(matrix + row * 0x10 + k * 4, g.ld32(raw + row * 0xC + k * 4));
    jal(rdram, ctx, runtime, 0x24B650u, {matrix});
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 0x34);

    if (!part(tagA, 5, floatA, 0x249EA8u, 4, 8) || !part(tagB, 5, floatB, 0x249EA8u, 4, 8) || !part(tagC, 5, floatC, 0x249EA8u, 4, 8))
        return fail();
    if (version == 0)
    {
        g.st16(half1, 0);
        g.st16(half2, 0);
    }
    else if (!part(tagH1, 1, half1, 0x249E58u, 2, 6) || !part(tagH2, 1, half2, 0x249E58u, 2, 6))
        return fail();

    // hand the values to the record
    jal(rdram, ctx, runtime, 0x2A9C80u, {rec, matrix});
    ctx->f[12] = g.ldf(floatA);
    jal(rdram, ctx, runtime, 0x2A9C68u, {rec});
    ctx->f[12] = g.ldf(floatB);
    jal(rdram, ctx, runtime, 0x2A9D58u, {rec});
    ctx->f[12] = g.ldf(floatC);
    jal(rdram, ctx, runtime, 0x2A9DE8u, {rec});
    g.st16(rec + 0x58, g.ld16(half1));
    jal(rdram, ctx, runtime, 0x2A9C70u, {rec, g.ld16(half2)});
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030bcc0

// ===== 0x30C0A8 ReadPlacedRecordChunk (was 0030c0a8_ReadPlacedRecordChunk.cpp) =====
// 0x30C0A8 ReadPlacedRecordChunk (obj, in): reads tag 0x18 (version 0), the record at obj->+0 (ReadRecord60), tag 5 + the float at +0x10,
// the sphere at +0x14 (0x309C18), tag 5 + the floats at +0x30, +0x34, +0x38, tag 6 + three floats for +0x3C, tag 3 + the word at +0x48 and
// tag 6 + three floats for +0x4; in->+4 grows 8 per float / word part and 16 per three-float part, then 4; returns 1, or 0 at the first
// wrong tag or failed read
#include "decomp_d.h"
namespace fn_0030c0a8 {
PS2X_DECOMP(0x30C0A8, ReadPlacedRecordChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    const auto fail = [&] { ret(ctx, 0); };
    const auto grow = [&](uint32_t by) {
        if (in != 0)
            g.st32(in + 4, g.ld32(in + 4) + by);
    };
    // read a tag word to tagAt; true when it reads and is exactly want
    const auto tagIs = [&](uint32_t tagAt, uint32_t want) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), tagAt, 4});
        return reg64(ctx, 2) != 0 && g.ld32(tagAt) == want;
    };
    // the tag, then size bytes to data with reader fn
    const auto part = [&](uint32_t tagAt, uint32_t want, uint32_t data, uint32_t fn, uint32_t size) {
        if (!tagIs(tagAt, want))
            return false;
        jal(rdram, ctx, runtime, fn, {g.ld32(in), data, size});
        return reg64(ctx, 2) != 0;
    };
    // tag 6 and three floats through the stack buffer buf into to (f0 / f1 keep what was loaded last)
    const auto vector = [&](uint32_t tagAt, uint32_t buf, uint32_t to) {
        if (!tagIs(tagAt, 6))
            return false;
        jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), buf, 0xC});
        ctx->f[0] = g.ldf(buf);
        if (reg64(ctx, 2) == 0)
            return false;
        ctx->f[1] = g.ldf(buf + 4);
        g.st32(to, g.ld32(buf));
        g.st32(to + 4, g.ld32(buf + 4));
        ctx->f[0] = g.ldf(buf + 8);
        g.st32(to + 8, g.ld32(buf + 8));
        grow(0x10);
        return true;
    };

    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 0x20, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 0x20) != 0x18)
        return fail();
    jal(rdram, ctx, runtime, 0x30BCC0u, {g.ld32(obj), in});
    if (reg64(ctx, 2) == 0)
        return fail();
    if (!part(sp + 0x24, 5, obj + 0x10, 0x249EA8u, 4))
        return fail();
    grow(8);
    jal(rdram, ctx, runtime, 0x309C18u, {obj + 0x14, in});
    if (reg64(ctx, 2) == 0)
        return fail();
    for (uint32_t k = 0; k < 3; k++)
    {
        if (!part(sp + 0x28 + k * 4, 5, obj + 0x30 + k * 4, 0x249EA8u, 4))
            return fail();
        grow(8);
    }
    if (!vector(sp + 0x34, sp, obj + 0x3C))
        return fail();
    if (!part(sp + 0x38, 3, obj + 0x48, 0x249EF8u, 4))
        return fail();
    grow(8);
    if (!vector(sp + 0x3C, sp + 0x10, obj + 4))
        return fail();
    grow(4);
    ret(ctx, 1);
}
} // namespace fn_0030c0a8

// ===== 0x30C480 ReadType19FourReals (was 0030c480_ReadType19FourReals.cpp) =====
// 0x30C480 ReadType19FourReals (out, stream): a type 0x19 header word (0x249EF8(stream->file, buf, 4)), then four times a type 5 header and one
// real (0x249EA8(file, to, 4)) into out +0, +8, +0xC and +4 (stream +4 grows by 8 each); 0 when a read fails or a header
// does not match; else stream +4 grows by 4 more and 1 is returned
#include "decomp_d.h"
namespace fn_0030c480 {
PS2X_DECOMP(0x30C480, ReadType19FourReals, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t out = arg(ctx, 0), streamAt = arg(ctx, 1);
    const uint64_t stream = reg64(ctx, 5);
    auto readTag = [&](uint32_t into, uint32_t type) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(streamAt), into, 4});
        if (reg64(ctx, 2) == 0)
            return false;
        const uint32_t tag = g.ld32(into);
        return (tag & 0xFFFF) == type && (tag >> 16) == 0;
    };
    auto readReal = [&](uint32_t tagAt, uint32_t to) {
        if (!readTag(tagAt, 5))
            return false;
        jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(streamAt), to, 4});
        if (reg64(ctx, 2) == 0)
            return false;
        if (stream != 0)
            g.st32(streamAt + 4, g.ld32(streamAt + 4) + 8);
        return true;
    };
    if (!readTag(frame.at(0), 0x19) || !readReal(frame.at(4), out) || !readReal(frame.at(8), out + 8) ||
        !readReal(frame.at(0xC), out + 0xC) || !readReal(frame.at(0x10), out + 4))
    {
        ret(ctx, 0);
        return;
    }
    if (stream != 0)
        g.st32(streamAt + 4, g.ld32(streamAt + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030c480

// ===== 0x30C6C0 ReadType1AThreeReals (was 0030c6c0_ReadType1AThreeReals.cpp) =====
// 0x30C6C0 ReadType1AThreeReals (out, stream): a type 0x1A header word (0x249EF8(stream->file, buf, 4)), then three times a type 5 header and one real
// (0x249EA8(file, to, 4)) into out +4, +8 and +0 (stream +4 grows by 8 each); 0 when a read fails or a header does not
// match; else stream +4 grows by 4 more and 1 is returned
#include "decomp_d.h"
namespace fn_0030c6c0 {
PS2X_DECOMP(0x30C6C0, ReadType1AThreeReals, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t out = arg(ctx, 0), streamAt = arg(ctx, 1);
    const uint64_t stream = reg64(ctx, 5);
    auto readTag = [&](uint32_t into, uint32_t type) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(streamAt), into, 4});
        if (reg64(ctx, 2) == 0)
            return false;
        const uint32_t tag = g.ld32(into);
        return (tag & 0xFFFF) == type && (tag >> 16) == 0;
    };
    auto readReal = [&](uint32_t tagAt, uint32_t to) {
        if (!readTag(tagAt, 5))
            return false;
        jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(streamAt), to, 4});
        if (reg64(ctx, 2) == 0)
            return false;
        if (stream != 0)
            g.st32(streamAt + 4, g.ld32(streamAt + 4) + 8);
        return true;
    };
    if (!readTag(frame.at(0), 0x1A) || !readReal(frame.at(4), out + 4) || !readReal(frame.at(8), out + 8) ||
        !readReal(frame.at(0xC), out))
    {
        ret(ctx, 0);
        return;
    }
    if (stream != 0)
        g.st32(streamAt + 4, g.ld32(streamAt + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030c6c0

// ===== 0x30C888 ReadShapeChunk (was 0030c888_ReadShapeChunk.cpp) =====
// 0x30C888 ReadShapeChunk (obj, in): reads tag 0x1B, then in order: tag 3 + the word at +0x3C, tag 6 + three floats for +0x14, tag 7 +
// four floats for +0x4, tag 6 + three for +0x30, tag 7 + four for +0x20, tag 3 + word +0x40, the part at +0x44 (0x30C480), tag 3 + word
// +0x54, 0x30C480(+0x58), the parts at +0x68 / +0x80 / +0x74 (0x30C6C0), tag 3 + word +0x8C and 0x30C6C0 parts at +0x90 / +0xA8 / +0x9C;
// in->+4 grows 8 per word, 16 / 20 per three / four floats and 4 at the end; returns 1, or 0 at the first wrong tag or failed read
#include "decomp_d.h"
namespace fn_0030c888 {
PS2X_DECOMP(0x30C888, ReadShapeChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    const auto fail = [&] { ret(ctx, 0); };
    const auto grow = [&](uint32_t by) {
        if (in != 0)
            g.st32(in + 4, g.ld32(in + 4) + by);
    };
    const auto tagIs = [&](uint32_t tagAt, uint32_t want) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), tagAt, 4});
        return reg64(ctx, 2) != 0 && g.ld32(tagAt) == want;
    };
    // tag 3 and one word read into to
    const auto word = [&](uint32_t tagAt, uint32_t to) {
        if (!tagIs(tagAt, 3))
            return false;
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), to, 4});
        if (reg64(ctx, 2) == 0)
            return false;
        grow(8);
        return true;
    };
    // tag 6 / 7 and three / four floats through the stack buffer buf into to (f0 / f1 keep what was loaded last)
    const auto floats = [&](uint32_t tagAt, uint32_t count, uint32_t buf, uint32_t to) {
        if (!tagIs(tagAt, count + 3))
            return false;
        jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), buf, count * 4});
        ctx->f[0] = g.ldf(buf);
        if (reg64(ctx, 2) == 0)
            return false;
        for (uint32_t k = 0; k < count; k++)
        {
            ctx->f[k & 1] = g.ldf(buf + k * 4);
            g.st32(to + k * 4, g.ld32(buf + k * 4));
        }
        grow(count * 4 + 4);
        return true;
    };
    // a sub-part read by fn(at, in)
    const auto sub = [&](uint32_t fn, uint32_t at) {
        jal(rdram, ctx, runtime, fn, {at, in});
        return reg64(ctx, 2) != 0;
    };

    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 0x40, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 0x40) != 0x1B)
        return fail();
    if (!word(sp + 0x44, obj + 0x3C) || !floats(sp + 0x48, 3, sp, obj + 0x14) || !floats(sp + 0x4C, 4, sp + 0x10, obj + 4) ||
        !floats(sp + 0x50, 3, sp + 0x20, obj + 0x30) || !floats(sp + 0x54, 4, sp + 0x30, obj + 0x20) || !word(sp + 0x58, obj + 0x40))
        return fail();
    if (!sub(0x30C480u, obj + 0x44) || !word(sp + 0x5C, obj + 0x54) || !sub(0x30C480u, obj + 0x58))
        return fail();
    if (!sub(0x30C6C0u, obj + 0x68) || !sub(0x30C6C0u, obj + 0x80) || !sub(0x30C6C0u, obj + 0x74) || !word(sp + 0x60, obj + 0x8C))
        return fail();
    if (!sub(0x30C6C0u, obj + 0x90) || !sub(0x30C6C0u, obj + 0xA8) || !sub(0x30C6C0u, obj + 0x9C))
        return fail();
    grow(4);
    ret(ctx, 1);
}
} // namespace fn_0030c888

// ===== 0x30CD58 ReadType1CWordList (was 0030cd58_ReadType1CWordList.cpp) =====
// 0x30CD58 ReadType1CWordList (out, stream): a type 0x1C header word (0x249EF8(stream->file, buf, 4)), two type 3 headers each with a word a, b
// (stream +4 grows by 8 each); the list object 0x2B49A8(a, b) (0 when that fails); a type 4 header and a count that
// must equal the list's (+8); then that many words into the list's +0xC; 0 when a read fails or a header does not match;
// else *out = list, stream +4 grows by 4 + (count + 1) * 4 and 4 more, and 1 is returned
#include "decomp_d.h"
namespace fn_0030cd58 {
PS2X_DECOMP(0x30CD58, ReadType1CWordList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t outAt = arg(ctx, 0), streamAt = arg(ctx, 1);
    const uint64_t stream = reg64(ctx, 5);
    auto read = [&](uint32_t to) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(streamAt), to, 4});
        return reg64(ctx, 2) != 0;
    };
    auto readTag = [&](uint32_t into, uint32_t type) {
        if (!read(into))
            return false;
        const uint32_t tag = g.ld32(into);
        return (tag & 0xFFFF) == type && (tag >> 16) == 0;
    };
    auto readWord = [&](uint32_t tagAt, uint32_t to) {
        if (!readTag(tagAt, 3) || !read(to))
            return false;
        if (stream != 0)
            g.st32(streamAt + 4, g.ld32(streamAt + 4) + 8);
        return true;
    };
    if (!readTag(frame.at(0), 0x1C) || !readWord(frame.at(8), frame.at(4)) || !readWord(frame.at(0x10), frame.at(0xC)))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t list = jal(rdram, ctx, runtime, 0x2B49A8u, {g.ld32(frame.at(4)), g.ld32(frame.at(0xC))});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t count = g.ld32(list + 8);
    if (!readTag(frame.at(0x14), 4) || !read(frame.at(0x18)) || g.ld32(frame.at(0x18)) != count)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t i = 0; i < count; ++i) // the game reads them four at a time
        if (!read(list + 0xC + i * 4))
        {
            ret(ctx, 0);
            return;
        }
    if (stream != 0)
        g.st32(streamAt + 4, g.ld32(streamAt + 4) + 4 + (count + 1) * 4);
    g.st32(outAt, list);
    if (stream != 0)
        g.st32(streamAt + 4, g.ld32(streamAt + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030cd58

// ===== 0x30D060 Init3Words30D060 (was 0030d060_Init3Words30D060.cpp) =====
// 0x30D060 Init3Words30D060 (obj, a, b): obj->+0 = a, +8 = b, +4 = 0; returns obj
#include "decomp_d.h"
namespace fn_0030d060 {
PS2X_DECOMP(0x30D060, Init3Words30D060, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, arg(ctx, 1));
    g.st32(obj + 8, arg(ctx, 2));
    g.st32(obj + 4, 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_0030d060

// ===== 0x30D090 ReadType3Word (was 0030d090_ReadType3Word.cpp) =====
// 0x30D090 ReadType3Word (obj, s): tag type 3 version 0 (as ReadTypeCThen2D6B18), then reads 4 bytes into obj (0x249EF8(s->+0, obj, 4));
// s->+4 += 8 and 1 when that worked, else 0
#include "decomp_d.h"
namespace fn_0030d090 {
PS2X_DECOMP(0x30D090, ReadType3Word, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    const uint32_t word = frame.at(0);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(s), word, 4u});
    if (reg64(ctx, 2) == 0 || (g.ld32(word) & 0xFFFFu) != 0x3u || (g.ld32(word) >> 16) != 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(s), obj, 4u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (s != 0)
        g.st32(s + 4, g.ld32(s + 4) + 8);
    ret(ctx, 1);
}
} // namespace fn_0030d090

// ===== 0x30D130 ReadType1Half (was 0030d130_ReadType1Half.cpp) =====
// 0x30D130 ReadType1Half (obj, s): tag type 1 version 0, then reads 2 bytes into obj (0x249E58(s->+0, obj, 2)); s->+4 += 6 and 1 when that
// worked, else 0
#include "decomp_d.h"
namespace fn_0030d130 {
PS2X_DECOMP(0x30D130, ReadType1Half, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    const uint32_t word = frame.at(0);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(s), word, 4u});
    if (reg64(ctx, 2) == 0 || (g.ld32(word) & 0xFFFFu) != 0x1u || (g.ld32(word) >> 16) != 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249E58u, {g.ld32(s), obj, 2u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (s != 0)
        g.st32(s + 4, g.ld32(s + 4) + 6);
    ret(ctx, 1);
}
} // namespace fn_0030d130

// ===== 0x30D1D0 ReadType4WordArray (was 0030d1d0_ReadType4WordArray.cpp) =====
// 0x30D1D0 ReadType4WordArray (out, count, stream): reads a type 4 header word (0x249EF8(stream->file, buf, 4)) and a count word that must equal
// count, then count words into out (the game reads them four at a time after the count & 3 odd ones; a count that is
// negative reads one and then on until a read fails); 0 when any read fails or does not match; else stream +4 grows by
// 4 * (count + 2) and 1 is returned
#include "decomp_d.h"
namespace fn_0030d1d0 {
PS2X_DECOMP(0x30D1D0, ReadType4WordArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    uint32_t to = arg(ctx, 0);
    const uint64_t count = reg64(ctx, 5), stream = reg64(ctx, 6);
    const uint32_t streamAt = arg(ctx, 2);
    auto readWord = [&](uint32_t into) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(streamAt), into, 4});
        return reg64(ctx, 2) != 0;
    };
    if (!readWord(frame.at(0)))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t tag = g.ld32(frame.at(0));
    if ((tag & 0xFFFF) != 4 || (tag >> 16) != 0 || !readWord(frame.at(4)) || sext(g.ld32(frame.at(4))) != count)
    {
        ret(ctx, 0);
        return;
    }
    if (count != 0)
    {
        const uint64_t first = static_cast<int64_t>(count) > 0 ? (count & 3) : 1;
        for (uint64_t i = 0; i < first; ++i, to += 4)
            if (!readWord(to))
            {
                ret(ctx, 0);
                return;
            }
        for (uint64_t done = first; done < count; done += 4)
            for (int i = 0; i < 4; ++i, to += 4)
                if (!readWord(to))
                {
                    ret(ctx, 0);
                    return;
                }
    }
    if (stream != 0)
        g.st32(streamAt + 4, g.ld32(streamAt + 4) + 4 + (static_cast<uint32_t>(count) + 1) * 4);
    ret(ctx, 1);
}
} // namespace fn_0030d1d0

// ===== 0x30D398 WriteTag0C (was 0030d398_WriteTag0C.cpp) =====
// 0x30D398 WriteTag0C (unused, out): writes the 4-byte tag 0xC (from the bottom of a 0x30-byte stack frame) with
// 0x249E08(out->file, &tag, 4) when out->file (+0) is set (0 when that fails), then out->size (+4) += 4 when out != 0;
// returns 1
#include "decomp_d.h"
namespace fn_0030d398 {
PS2X_DECOMP(0x30D398, WriteTag0C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t out = arg(ctx, 1);
    const uint64_t out64 = reg64(ctx, 5);
    const uint32_t file = g.ld32(out);
    g.st32(frame.at(0), 0xC);
    if (file != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {file, frame.at(0), 4u});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (out64 != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030d398

// ===== 0x30D3F8 WriteTag0D (was 0030d3f8_WriteTag0D.cpp) =====
// 0x30D3F8 WriteTag0D (unused, out): writes the 4-byte tag 0xD (from the bottom of a 0x30-byte stack frame) with
// 0x249E08(out->file, &tag, 4) when out->file (+0) is set (0 when that fails), then out->size (+4) += 4 when out != 0;
// returns 1
#include "decomp_d.h"
namespace fn_0030d3f8 {
PS2X_DECOMP(0x30D3F8, WriteTag0D, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t out = arg(ctx, 1);
    const uint64_t out64 = reg64(ctx, 5);
    const uint32_t file = g.ld32(out);
    g.st32(frame.at(0), 0xD);
    if (file != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {file, frame.at(0), 4u});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (out64 != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030d3f8

// ===== 0x30D458 WriteTag0E (was 0030d458_WriteTag0E.cpp) =====
// 0x30D458 WriteTag0E (unused, out): writes the 4-byte tag 0xE (from the bottom of a 0x30-byte stack frame) with
// 0x249E08(out->file, &tag, 4) when out->file (+0) is set (0 when that fails), then out->size (+4) += 4 when out != 0;
// returns 1
#include "decomp_d.h"
namespace fn_0030d458 {
PS2X_DECOMP(0x30D458, WriteTag0E, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t out = arg(ctx, 1);
    const uint64_t out64 = reg64(ctx, 5);
    const uint32_t file = g.ld32(out);
    g.st32(frame.at(0), 0xE);
    if (file != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {file, frame.at(0), 4u});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (out64 != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030d458

// ===== 0x30D4B8 WriteFloatChunk (was 0030d4b8_WriteFloatChunk.cpp) =====
// 0x30D4B8 WriteFloatChunk (obj, out): writes tag 0xF, then size 5 and the float 0x2A8B98(obj) (with 0x249D70) to the stream out->+0 (each
// part skipped while there is no stream) and moves out->+4 on by 12; returns 1, or 0 when a write fails
#include "decomp_d.h"
namespace fn_0030d4b8 {
PS2X_DECOMP(0x30D4B8, WriteFloatChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), out = arg(ctx, 1);
    g.st32(sp, 0xF);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x2A8B98u, {obj});
    g.stf(sp + 4, ctx->f[0]);
    g.st32(sp + 8, 5);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp | 8, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        if (g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, 0x249D70u, {g.ld32(out), sp + 4, 4});
            if (reg64(ctx, 2) == 0)
            {
                ret(ctx, 0);
                return;
            }
        }
    }
    if (out != 0)
    {
        g.st32(out + 4, g.ld32(out + 4) + 8);
        g.st32(out + 4, g.ld32(out + 4) + 4);
    }
    ret(ctx, 1);
}
} // namespace fn_0030d4b8

// ===== 0x30D598 WriteVectorChunk (was 0030d598_WriteVectorChunk.cpp) =====
// 0x30D598 WriteVectorChunk (obj, out): writes tag 0x10, then size 6 and the three floats 0x2A8240(obj, &v) gives (with 0x249D70) to the
// stream out->+0 (each part skipped while there is no stream) and moves out->+4 on by 0x14; returns 1, or 0 when a write
// fails
#include "decomp_d.h"
namespace fn_0030d598 {
PS2X_DECOMP(0x30D598, WriteVectorChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), out = arg(ctx, 1);
    g.st32(sp + 0x20, 0x10);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp + 0x20, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x2A8240u, {obj, sp});
    g.st32(sp + 0x24, 6);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp + 0x24, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t stream = g.ld32(out);
    g.stf(sp + 0x10, g.ldf(sp));
    g.stf(sp + 0x14, g.ldf(sp + 4));
    ctx->f[0] = g.ldf(sp + 8);
    g.stf(sp + 0x18, ctx->f[0]);
    if (stream != 0)
    {
        jal(rdram, ctx, runtime, 0x249D70u, {stream, sp + 0x10, 0xC});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (out != 0)
    {
        g.st32(out + 4, g.ld32(out + 4) + 0x10);
        g.st32(out + 4, g.ld32(out + 4) + 4);
    }
    ret(ctx, 1);
}
} // namespace fn_0030d598

// ===== 0x30D690 WriteType12 (was 0030d690_WriteType12.cpp) =====
// 0x30D690 WriteType12 (obj, s): writes the tag 0x12 (version 0) with 0x249E08(s->+0, &tag, 4) when the stream s->+0 is set (0 when that
// fails), then 0x30A9E8(0x30F838(obj), s) must work; s->+4 += 4 when s is set; 1
#include "decomp_d.h"
namespace fn_0030d690 {
PS2X_DECOMP(0x30D690, WriteType12, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    const uint32_t tag = frame.at(0);
    const uint32_t stream = g.ld32(s);
    g.st32(tag, 0x12);
    if (stream != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {stream, tag, 4u});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t value = jal(rdram, ctx, runtime, 0x30F838u, {obj});
    jal(rdram, ctx, runtime, 0x30A9E8u, {value, s});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (s != 0)
        g.st32(s + 4, g.ld32(s + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030d690

// ===== 0x30D718 WriteType13 (was 0030d718_WriteType13.cpp) =====
// 0x30D718 WriteType13 (obj, s): writes the tag 0x13 (version 0) with 0x249E08(s->+0, &tag, 4) when the stream s->+0 is set (0 when that
// fails), then 0x30ADA8(0x2D6120(obj), s) must work; s->+4 += 4 when s is set; 1
#include "decomp_d.h"
namespace fn_0030d718 {
PS2X_DECOMP(0x30D718, WriteType13, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    const uint32_t tag = frame.at(0);
    const uint32_t stream = g.ld32(s);
    g.st32(tag, 0x13);
    if (stream != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {stream, tag, 4u});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t value = jal(rdram, ctx, runtime, 0x2D6120u, {obj});
    jal(rdram, ctx, runtime, 0x30ADA8u, {value, s});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (s != 0)
        g.st32(s + 4, g.ld32(s + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030d718

// ===== 0x30D7A0 WriteType1E (was 0030d7a0_WriteType1E.cpp) =====
// 0x30D7A0 WriteType1E (obj, s): when the stream s->+0 is set, writes the tag 0x1E, then 3 and obj->+0x44 (0x249E08(stream, &word, 4) each, in a
// 0x40-byte stack frame; 0 when one fails while the stream is still set); s->+4 += 8 and += 4 when s is set; 1
#include "decomp_d.h"
namespace fn_0030d7a0 {
PS2X_DECOMP(0x30D7A0, WriteType1E, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    auto write = [&](uint32_t stream, uint32_t at) {
        jal(rdram, ctx, runtime, 0x249E08u, {stream, at, 4u});
        return reg64(ctx, 2) != 0;
    };
    g.st32(frame.at(0), 0x1E);
    uint32_t stream = g.ld32(s);
    if (stream != 0 && !write(stream, frame.at(0)))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(frame.at(4), g.ld32(obj + 0x44));
    g.st32(frame.at(8), 3);
    stream = g.ld32(s);
    if (stream != 0)
    {
        if (!write(stream, frame.at(8)))
        {
            ret(ctx, 0);
            return;
        }
        stream = g.ld32(s);
        if (stream != 0 && !write(stream, frame.at(4)) && g.ld32(s) != 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (s != 0)
    {
        g.st32(s + 4, g.ld32(s + 4) + 8);
        g.st32(s + 4, g.ld32(s + 4) + 4);
    }
    ret(ctx, 1);
}
} // namespace fn_0030d7a0

// ===== 0x30D888 WriteObjectChunk (was 0030d888_WriteObjectChunk.cpp) =====
// 0x30D888 WriteObjectChunk (obj, out): writes tag 0x1F, then size 3 and obj's type (the half at obj->+0x5C->+0, as a word) to the stream
// out->+0 (each part skipped while there is no stream; a failed type write only counts while the stream is still set),
// moves out->+4 on by 8, then lets the type's writer (+0x2C of obj->+0x5C) write the rest (obj, stream) and moves out->+4
// on by 4 plus what it returns; returns 1, or 0 when a write fails
#include "decomp_d.h"
namespace fn_0030d888 {
PS2X_DECOMP(0x30D888, WriteObjectChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), out = arg(ctx, 1);
    g.st32(sp, 0x1F);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    g.st32(sp + 4, g.ld16(g.ld32(obj + 0x5C)));
    g.st32(sp + 8, 3);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp | 8, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        if (g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp + 4, 4});
            if (reg64(ctx, 2) == 0 && g.ld32(out) != 0)
            {
                ret(ctx, 0);
                return;
            }
        }
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 8);
    const uint32_t writer = g.ld32(g.ld32(obj + 0x5C) + 0x2C);
    const uint32_t size = jal(rdram, ctx, runtime, writer, {obj, g.ld32(out)});
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4 + size);
    ret(ctx, 1);
}
} // namespace fn_0030d888

// ===== 0x30D998 ReadTypeCThen2D6B18 (was 0030d998_ReadTypeCThen2D6B18.cpp) =====
// 0x30D998 ReadTypeCThen2D6B18 (obj, s): reads the stream's 4-byte tag (0x249EF8(s->+0, &tag, 4), a 0x40-byte stack frame); 0 unless it worked and the tag
// is type 0xC, version 0; then 0x2D6B18(obj), s->+4 += 4 (when s is set) and 1
#include "decomp_d.h"
namespace fn_0030d998 {
PS2X_DECOMP(0x30D998, ReadTypeCThen2D6B18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    const uint32_t word = frame.at(0);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(s), word, 4u});
    if (reg64(ctx, 2) == 0 || (g.ld32(word) & 0xFFFFu) != 0xCu || (g.ld32(word) >> 16) != 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2D6B18u, {obj});
    if (s != 0)
        g.st32(s + 4, g.ld32(s + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030d998

// ===== 0x30DA20 ReadTypeDThen311298 (was 0030da20_ReadTypeDThen311298.cpp) =====
// 0x30DA20 ReadTypeDThen311298 (obj, s): reads the stream's 4-byte tag (0x249EF8(s->+0, &tag, 4), a 0x40-byte stack frame); 0 unless it worked and the tag
// is type 0xD, version 0; then 0x311298(obj), s->+4 += 4 (when s is set) and 1
#include "decomp_d.h"
namespace fn_0030da20 {
PS2X_DECOMP(0x30DA20, ReadTypeDThen311298, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    const uint32_t word = frame.at(0);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(s), word, 4u});
    if (reg64(ctx, 2) == 0 || (g.ld32(word) & 0xFFFFu) != 0xDu || (g.ld32(word) >> 16) != 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x311298u, {obj});
    if (s != 0)
        g.st32(s + 4, g.ld32(s + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030da20

// ===== 0x30DAA8 ReadEmptyChunkTag (was 0030daa8_ReadEmptyChunkTag.cpp) =====
// 0x30DAA8 ReadEmptyChunkTag (obj, stream): reads a 4-byte tag from the stream (0x249EF8(stream->+0, &tag, 4)); when it is type 0xE with an
// empty high half it calls 0x2A9038(obj; f12 = 1.0), moves the stream's position (+4) on by 4 and returns 1, else 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_0030daa8 {
PS2X_DECOMP(0x30DAA8, ReadEmptyChunkTag, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t stream = arg(ctx, 1), tag = frame.at(0);
    setReg(ctx, 4, g.ld32(stream));
    setReg(ctx, 5, tag);
    setReg(ctx, 6, 4);
    jal(rdram, ctx, runtime, 0x249EF8u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t word = g.ld32(tag);
    if ((word & 0xFFFF) != 0xE || (word >> 16) != 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[12] = fbits(0x3F800000u);
    setReg64(ctx, 4, obj64);
    jal(rdram, ctx, runtime, 0x2A9038u);
    if (stream != 0)
        g.st32(stream + 4, g.ld32(stream + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030daa8

// ===== 0x30DB38 ReadFloatChunk (was 0030db38_ReadFloatChunk.cpp) =====
// 0x30DB38 ReadFloatChunk (obj, in): reads tag 0xF, size 5 (each a whole word, else 0) and one float from the stream in->+0, moves in->+4
// on by 8, hands the float to 0x2A8B38(obj; f12 = 1, f13 = the float) and moves in->+4 on by 4 more; returns 1, or 0
// when a read fails or a word is wrong
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_0030db38 {
PS2X_DECOMP(0x30DB38, ReadFloatChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp) != 0xF)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp | 8, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 8) != 5)
    {
        ctx->f[13] = g.ldf(sp + 4);
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), sp + 4, 4});
    const bool ok = reg64(ctx, 2) != 0;
    if (ok && in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 8);
    ctx->f[13] = g.ldf(sp + 4);
    if (!ok)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[12] = fbits(0x3F800000u);
    jal(rdram, ctx, runtime, 0x2A8B38u, {obj});
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030db38

// ===== 0x30DC38 ReadType12Value (was 0030dc38_ReadType12Value.cpp) =====
// 0x30DC38 ReadType12Value (obj, s): tag type 0x12 version 0, then v = 0x30ABD8(&value, s) must work; 0x30F7E8(obj, value), s->+4 += 4, 1
#include "decomp_d.h"
namespace fn_0030dc38 {
PS2X_DECOMP(0x30DC38, ReadType12Value, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    const uint32_t word = frame.at(0);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(s), word, 4u});
    if (reg64(ctx, 2) == 0 || (g.ld32(word) & 0xFFFFu) != 0x12u || (g.ld32(word) >> 16) != 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x30ABD8u, {frame.at(4), s});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x30F7E8u, {obj, g.ld32(frame.at(4))});
    if (s != 0)
        g.st32(s + 4, g.ld32(s + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030dc38

// ===== 0x30DCD0 ReadType13Object (was 0030dcd0_ReadType13Object.cpp) =====
// 0x30DCD0 ReadType13Object (obj, s): tag type 0x13 version 0, then 0x30AFB8(&value, s) must work; 0x2D6080(obj, value), 0x2D68E8(value)
// (drops the reference), s->+4 += 4, 1
#include "decomp_d.h"
namespace fn_0030dcd0 {
PS2X_DECOMP(0x30DCD0, ReadType13Object, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    const uint32_t word = frame.at(0);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(s), word, 4u});
    if (reg64(ctx, 2) == 0 || (g.ld32(word) & 0xFFFFu) != 0x13u || (g.ld32(word) >> 16) != 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x30AFB8u, {frame.at(4), s});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2D6080u, {obj, g.ld32(frame.at(4))});
    jal(rdram, ctx, runtime, 0x2D68E8u, {g.ld32(frame.at(4))});
    if (s != 0)
        g.st32(s + 4, g.ld32(s + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030dcd0

// ===== 0x30DD70 ReadType1EThen2D6B18 (was 0030dd70_ReadType1EThen2D6B18.cpp) =====
// 0x30DD70 ReadType1EThen2D6B18 (obj, stream): reads a tag word (0x249EF8(stream->+0, &w, 4)) that must be type 0x1E version 0; then a type 3 version 0
// tag and its word (into sp+4; stream->+4 += 8 when stream is set); then 0x2D6B18(obj) and stream->+4 += 4; 0 when any read
// or check fails, else 1
#include "decomp_d.h"
namespace fn_0030dd70 {
PS2X_DECOMP(0x30DD70, ReadType1EThen2D6B18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t tag = frame.at(0), word = frame.at(4), tag2 = frame.at(8);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(stream), tag, 4u});
    if (reg64(ctx, 2) == 0 || (g.ld32(tag) & 0xFFFF) != 0x1E || (g.ld32(tag) >> 16) != 0)
    {
        ret(ctx, 0);
        return;
    }
    bool ok = false;
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(stream), tag2, 4u});
    if (reg64(ctx, 2) != 0 && (g.ld32(tag2) & 0xFFFF) == 3 && (g.ld32(tag2) >> 16) == 0)
    {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(stream), word, 4u});
        if (reg64(ctx, 2) != 0)
        {
            if (stream != 0)
                g.st32(stream + 4, g.ld32(stream + 4) + 8);
            ok = true;
        }
    }
    if (!ok)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2D6B18u, {obj});
    if (stream != 0)
        g.st32(stream + 4, g.ld32(stream + 4) + 4);
    ret(ctx, 1);
}
} // namespace fn_0030dd70

// ===== 0x30DE68 HullSupport (was 0030de68_HullSupport.cpp) =====
// 0x30DE68 HullSupport (shape, flip, dir, out): the support feature of a convex hull ([shape +0x40]: +4 points, +8 per-point edge
// starts, +0xC face normals, +0x10 per-face edge starts, +0x14 edges of 12 bytes (+0 scale, +4 point, +6 other end, +0xA face), +0x18 edge
// lists) in direction dir: the support point from 0x310030 (with [0x6B3DDC]); over its edges the best edge (dot of the edge with dir,
// times the edge scale) and best face (normal dot dir); a face at least [gp-0x7CC0]: out = its normal and up to 8 of its points (every
// k with k*8 >= n*count, forward or, without flip, backward) into out->+0x50 (made out->+0x10 for under 5), count in +0x54; else an edge
// at least -0.5: out = (edge x dir) x edge made unit (0x2B4830) and both ends; else out = dir and the point; out->+0xC = dot(point, out)
// (left in f0); returns out
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_0030de68 {
PS2X_DECOMP(0x30DE68, HullSupport, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = reg(ctx, 29), shape = arg(ctx, 0), dir = arg(ctx, 2), out = arg(ctx, 3), gp = reg(ctx, 28);
    const bool flip = reg64(ctx, 5) != 0;
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t w = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        g.stu64(to, w);
        g.st32(to + 8, z);
    };
    const auto hull = [&] { return g.ld32(shape + 0x40); };
    const uint32_t kEdge = 12;

    // the support point (its index lands at sp+0x30)
    ctx->f[12] = g.ldf(0x6B3DDCu);
    jal(rdram, ctx, runtime, 0x310030u, {hull(), dir, 0, sp + 0x30});
    const uint32_t point = g.ld16(sp + 0x30);
    copy12(sp + 0x20, g.ld32(hull() + 4) + point * 12);

    // its best edge (bestEdge / edgeDot) and best face (bestFace / faceDot)
    float edgeDot = fbits(0xBF800000u), faceDot = fbits(0xBF800000u);
    uint32_t bestEdge = 0xFFFF, bestFace = 0xFFFF;
    {
        const uint32_t h = hull();
        const uint32_t first = g.ld16(g.ld32(h + 8) + point * 2);
        const uint32_t count = (g.ld16(g.ld32(h + 8) + point * 2 + 2) - first) & 0xFFFF;
        const uint32_t points = g.ld32(h + 4), edges = g.ld32(h + 0x14), lists = g.ld32(h + 0x18);
        const uint32_t p = points + point * 12;
        const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
        for (uint32_t k = 0; k < count; k = (k + 1) & 0xFFFF)
        {
            const uint32_t edge = edges + g.ld16(lists + (first + k) * 2) * kEdge;
            const uint32_t q = points + g.ld16(edge + 6) * 12;
            const float dx = sub_s(g.ldf(q), g.ldf(p)), dy = sub_s(g.ldf(q + 4), g.ldf(p + 4)), dz = sub_s(g.ldf(q + 8), g.ldf(p + 8));
            const float along = mul_s(add_s(add_s(mul_s(dx, x), mul_s(dy, y)), mul_s(dz, z)), g.ldf(edge));
            if (lt_s(edgeDot, along))
            {
                edgeDot = along;
                bestEdge = k;
            }
            const uint32_t n = g.ld32(hull() + 0xC) + g.ld16(edge + 0xA) * 12;
            const float facing = add_s(add_s(mul_s(g.ldf(n), x), mul_s(g.ldf(n + 4), y)), mul_s(g.ldf(n + 8), z));
            if (lt_s(faceDot, facing))
            {
                faceDot = facing;
                bestFace = k;
            }
        }
    }

    if (le_s(g.ldf(gp - 0x7CC0), faceDot))
    {
        // a face: its normal and (up to 8 of) its points
        uint32_t h = hull();
        const uint32_t edge = g.ld32(h + 0x14) +
                              g.ld16(g.ld32(h + 0x18) + (g.ld16(g.ld32(h + 8) + g.ld16(sp + 0x30) * 2) + bestFace) * 2) * kEdge;
        copy12(out, g.ld32(h + 0xC) + g.ld16(edge + 0xA) * 12);
        const uint32_t starts = g.ld32(hull() + 0x10) + g.ld16(edge + 0xA) * 2;
        const uint32_t count = (g.ld16(starts + 2) - g.ld16(starts)) & 0xFFFF;
        if (count < 5)
            g.st32(out + 0x50, out + 0x10);
        g.st16(sp + 0x30, 0);
        for (uint32_t k = 0; k < count; k = (k + 1) & 0xFFFF)
        {
            h = hull();
            const uint32_t start = g.ld16(g.ld32(h + 0x10) + g.ld16(edge + 0xA) * 2);
            const uint32_t at = flip ? start + k : start - 1 + (count - k);
            const uint32_t from = g.ld32(h + 4) + g.ld16(g.ld32(h + 0x14) + at * kEdge + 4) * 12;
            const uint32_t n = g.ld16(sp + 0x30);
            if (!(static_cast<int32_t>(k * 8) < static_cast<int32_t>(n * count)))
            {
                g.st16(sp + 0x30, n + 1);
                copy12(g.ld32(out + 0x50) + n * 16, from);
            }
        }
        g.st16(out + 0x54, g.ld8(sp + 0x30));
    }
    else if (le_s(fbits(0xBF000000u), edgeDot))
    {
        // an edge: the normal (edge x dir) x edge, and both ends
        const uint32_t h = hull();
        const uint32_t at = g.ld16(sp + 0x30);
        const uint32_t edge = g.ld32(h + 0x14) + g.ld16(g.ld32(h + 0x18) + (g.ld16(g.ld32(h + 8) + at * 2) + bestEdge) * 2) * kEdge;
        const uint32_t points = g.ld32(h + 4);
        const uint32_t p = points + at * 12, q = points + g.ld16(edge + 6) * 12;
        const float ex = sub_s(g.ldf(q), g.ldf(p)), ey = sub_s(g.ldf(q + 4), g.ldf(p + 4)), ez = sub_s(g.ldf(q + 8), g.ldf(p + 8));
        const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
        const float cx = sub_s(mul_s(ey, z), mul_s(ez, y));
        const float cy = sub_s(mul_s(ez, x), mul_s(ex, z));
        const float cz = sub_s(mul_s(ex, y), mul_s(ey, x));
        g.stf(out + 8, sub_s(mul_s(cx, ey), mul_s(cy, ex)));
        g.stf(out + 4, sub_s(mul_s(cz, ex), mul_s(cx, ez)));
        g.stf(out, sub_s(mul_s(cy, ez), mul_s(cz, ey)));
        jal(rdram, ctx, runtime, 0x2B4830u, {out, out});
        g.st32(out + 0x50, out + 0x10);
        copy12(out + 0x10, sp + 0x20);
        copy12(g.ld32(out + 0x50) + 0x10, g.ld32(hull() + 4) + g.ld16(edge + 6) * 12);
        g.st16(out + 0x54, 2);
    }
    else
    {
        // the point alone
        copy12(out, dir);
        g.st32(out + 0x50, out + 0x10);
        copy12(out + 0x10, sp + 0x20);
        g.st16(out + 0x54, 1);
    }
    const float d = add_s(add_s(mul_s(g.ldf(sp + 0x20), g.ldf(out)), mul_s(g.ldf(sp + 0x24), g.ldf(out + 4))),
                          mul_s(g.ldf(sp + 0x28), g.ldf(out + 8)));
    g.stf(out + 0xC, d);
    ctx->f[0] = d;
    ret(ctx, out);
}
} // namespace fn_0030de68

// ===== 0x30E3E0 SweepSphereVsPolytope (was 0030e3e0_SweepSphereVsPolytope.cpp) =====
// 0x30E3E0 SweepSphereVsPolytope (poly, from, to, hit) with f12 = radius: moves a sphere from `from` toward `to` against a convex polytope.
// poly: +4 vertices (3 floats), +8 per vertex the start of its edge run in +0x18 (u16 edge numbers), +0xC face normals,
// +0x10 per face the start of its edge run, +0x14 edges of 12 bytes (+0 1 / length, +4 / +6 the end vertices,
// +8 / +0xA the two faces), +0x1C / +0x1E / +0x20 the vertex, face and half-edge counts.
// First it finds the feature nearest the start (the face it is most in front of, then that face's edge it is most
// outside of, then an end vertex of that edge): state 0 vertex, 1 edge, 2 face, 3 already inside. Then it walks, at most
// vertices + faces + edges steps: each step sweeps the sphere against the feature (0x2AA9B8 vertex, 0x2AA350 edge
// cylinder, 0x2AA8E8 face plane) and against the planes where the nearest feature changes (the edges around a vertex,
// the faces beside an edge, the edges of a face); the nearest crossing (num, den at sp+0x80) wins. Hitting the feature
// ends the walk: hit +4 the centre, +0x10 the normal, +0x1C the summed fraction, and 1 is returned. A change of feature
// moves the sphere there and steps again; 0 is returned when nothing is hit. Floats are kept at register level (the
// exact order, f0 at the end and the f12 each callee sees)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_0030e3e0 {
PS2X_DECOMP(0x30E3E0, SweepSphereVsPolytope, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), hit = arg(ctx, 3);
    float *const f = ctx->f;
    const float saved20 = f[20], saved21 = f[21], saved22 = f[22];
    const Frame frame(ctx, 0x1F0);
    // the frame: +0 delta (to - pos), +0x10 the normal, +0x20 to, +0x30 pos, +0x80 the nearest crossing (num, den),
    // +0x90 / +0xB0 / +0xC0 / +0xF0 candidates, +0xA0 / +0xD0 / +0x100 / +0x110 edge vectors, +0x120 the start face * 12
    const uint32_t sp = frame.at(0), delta = sp, normal = sp + 0x10, end = sp + 0x20, pos = sp + 0x30, best = sp + 0x80;
    auto copy8 = [&](uint32_t dst, uint32_t src) { g.st64(dst, g.ld64(src)); };
    auto copy12 = [&](uint32_t dst, uint32_t src) { copy8(dst, src); g.st32(dst + 8, g.ld32(src + 8)); };
    auto vertex = [&](uint32_t i) { return g.ld32(poly + 4) + 12 * i; };
    auto faceNormal = [&](uint32_t i) { return g.ld32(poly + 0xC) + 12 * i; };
    auto edge = [&](uint32_t i) { return g.ld32(poly + 0x14) + 12 * i; };
    auto lo = [&](uint32_t e) { return vertex(g.ld16(e + 4)); }; // an edge's first end
    auto hi = [&](uint32_t e) { return vertex(g.ld16(e + 6)); }; // its second end
    f[20] = f[12]; // the radius
    copy12(pos, from);
    copy12(end, to);
    f[1] = g.ldf(end + 0);
    f[3] = g.ldf(pos + 0);
    f[2] = g.ldf(end + 4);
    f[5] = g.ldf(pos + 4);
    f[1] = sub_s(f[1], f[3]);
    f[0] = g.ldf(end + 8);
    f[4] = g.ldf(pos + 8);
    f[2] = sub_s(f[2], f[5]);
    g.stf(delta + 0, f[1]);
    f[0] = sub_s(f[0], f[4]);
    g.stf(delta + 4, f[2]);
    g.stf(delta + 8, f[0]);
    const uint32_t faces = g.ld16(poly + 0x1E);
    uint32_t steps = (g.ld16(poly + 0x1C) + faces + (g.ld16(poly + 0x20) >> 1)) & 0xFFFF;
    uint32_t state, feature = 0, startFace = 0;
    int32_t r = 0;  // the result of the feature's own sweep
    // the face the start is most in front of
    f[8] = g.ldf(0x6B3DE0u); // -FLT_MAX
    if (faces != 0)
    {
        f[10] = f[3];
        f[9] = f[5];
        f[7] = f[4];
        for (uint32_t i = 0; i < faces; ++i)
        {
            const uint32_t n = faceNormal(i);
            const uint32_t v = lo(edge(g.ld16(g.ld32(poly + 0x10) + 2 * i)));
            f[4] = g.ldf(n + 0);
            f[6] = g.ldf(n + 4);
            f[5] = g.ldf(n + 8);
            f[3] = mul_s(f[10], f[4]);
            f[0] = mul_s(f[9], f[6]);
            f[1] = mul_s(f[7], f[5]);
            f[3] = add_s(f[3], f[0]);
            f[3] = add_s(f[3], f[1]);
            f[0] = g.ldf(v + 0);
            f[2] = g.ldf(v + 4);
            f[0] = mul_s(f[0], f[4]);
            f[1] = g.ldf(v + 8);
            f[2] = mul_s(f[2], f[6]);
            f[1] = mul_s(f[1], f[5]);
            f[0] = add_s(f[0], f[2]);
            f[0] = add_s(f[0], f[1]);
            f[3] = sub_s(f[3], f[0]);
            if (lt_s(f[8], f[3]))
            {
                f[8] = f[3];
                startFace = i;
            }
        }
    }
    f[0] = 0.0f;
    if (le_s(f[8], f[0]))
    {
        state = 3; // behind every face: inside already
        goto walk;
    }
    {
        // the edge of that face the start is most outside of
        const uint32_t run = g.ld32(poly + 0x10) + 2 * startFace;
        const uint32_t last = g.ld16(run + 2);
        int32_t bestEdge = -1;
        f[8] = g.ldf(0x6B3DE0u);
        uint32_t e = g.ld16(run);
        if (e < last)
        {
            const uint32_t n = faceNormal(startFace);
            f[11] = g.ldf(pos + 0);
            f[10] = g.ldf(pos + 4);
            f[9] = g.ldf(pos + 8);
            do
            {
                const uint32_t ed = edge(e), p0 = lo(ed), p1 = hi(ed);
                f[4] = g.ldf(p1 + 0);
                f[0] = g.ldf(p0 + 0);
                f[4] = sub_s(f[4], f[0]);
                g.stf(sp + 0x40, f[4]);
                f[0] = g.ldf(p0 + 4);
                f[3] = g.ldf(p1 + 4);
                f[3] = sub_s(f[3], f[0]);
                g.stf(sp + 0x44, f[3]);
                f[2] = g.ldf(p1 + 8);
                f[0] = g.ldf(p0 + 8);
                f[2] = sub_s(f[2], f[0]);
                g.stf(sp + 0x48, f[2]);
                // edge x normal, times the edge's 1 / length
                f[5] = g.ldf(n + 8);
                f[0] = g.ldf(n + 4);
                f[5] = mul_s(f[3], f[5]);
                f[0] = mul_s(f[2], f[0]);
                f[5] = sub_s(f[5], f[0]);
                g.stf(sp + 0x50, f[5]);
                f[1] = g.ldf(n + 0);
                f[0] = g.ldf(n + 8);
                f[2] = mul_s(f[2], f[1]);
                f[0] = mul_s(f[4], f[0]);
                f[2] = sub_s(f[2], f[0]);
                g.stf(sp + 0x54, f[2]);
                f[0] = g.ldf(n + 4);
                f[1] = g.ldf(n + 0);
                f[4] = mul_s(f[4], f[0]);
                f[3] = mul_s(f[3], f[1]);
                f[4] = sub_s(f[4], f[3]);
                g.stf(sp + 0x58, f[4]);
                f[0] = g.ldf(ed);
                f[5] = mul_s(f[5], f[0]);
                g.stf(sp + 0x50, f[5]);
                f[0] = g.ldf(ed);
                f[2] = mul_s(f[2], f[0]);
                g.stf(sp + 0x54, f[2]);
                f[0] = g.ldf(ed);
                f[4] = mul_s(f[4], f[0]);
                g.stf(sp + 0x58, f[4]);
                f[6] = mul_s(f[11], f[5]);
                f[1] = mul_s(f[10], f[2]);
                f[7] = mul_s(f[9], f[4]);
                f[6] = add_s(f[6], f[1]);
                f[6] = add_s(f[6], f[7]);
                f[0] = g.ldf(p0 + 0);
                f[3] = g.ldf(p0 + 4);
                f[0] = mul_s(f[0], f[5]);
                f[1] = g.ldf(p0 + 8);
                f[3] = mul_s(f[3], f[2]);
                f[1] = mul_s(f[1], f[4]);
                f[0] = add_s(f[0], f[3]);
                f[0] = add_s(f[0], f[1]);
                f[6] = sub_s(f[6], f[0]);
                if (lt_s(f[8], f[6]))
                {
                    f[8] = f[6];
                    bestEdge = static_cast<int32_t>(e);
                }
                e = (e + 1) & 0xFFFF;
            } while (e < last);
        }
        f[7] = 0.0f;
        if (le_s(f[8], f[7]))
        {
            state = 2; // inside every edge plane: over the face
            feature = startFace;
            goto walk;
        }
        // over that edge: is the start beside it, or past one of its ends?
        const uint32_t ed = edge(static_cast<uint32_t>(bestEdge)), p0 = lo(ed), p1 = hi(ed);
        f[6] = g.ldf(p1 + 0);
        f[0] = g.ldf(p0 + 0);
        f[6] = sub_s(f[6], f[0]);
        g.stf(sp + 0x60, f[6]);
        f[0] = g.ldf(p0 + 4);
        f[5] = g.ldf(p1 + 4);
        f[5] = sub_s(f[5], f[0]);
        g.stf(sp + 0x64, f[5]);
        f[4] = g.ldf(p1 + 8);
        f[0] = g.ldf(p0 + 8);
        f[4] = sub_s(f[4], f[0]);
        g.stf(sp + 0x68, f[4]);
        f[3] = g.ldf(pos + 0);
        f[2] = g.ldf(pos + 4);
        f[1] = g.ldf(pos + 8);
        f[0] = g.ldf(p0 + 0);
        f[3] = sub_s(f[3], f[0]);
        g.stf(sp + 0x70, f[3]);
        f[0] = g.ldf(p0 + 4);
        f[2] = sub_s(f[2], f[0]);
        g.stf(sp + 0x74, f[2]);
        f[0] = g.ldf(p0 + 8);
        f[1] = sub_s(f[1], f[0]);
        g.stf(sp + 0x78, f[1]);
        f[6] = mul_s(f[6], f[3]);
        f[5] = mul_s(f[5], f[2]);
        f[4] = mul_s(f[4], f[1]);
        f[6] = add_s(f[6], f[5]);
        f[1] = add_s(f[6], f[4]);
        state = 0;
        if (lt_s(f[1], f[7]))
        {
            feature = g.ld16(ed + 4); // before the first end
            goto walk;
        }
        f[0] = g.ldf(ed);
        f[2] = 1.0f;
        f[1] = mul_s(f[1], f[0]);
        f[1] = mul_s(f[1], f[0]);
        if (lt_s(f[2], f[1]))
        {
            feature = g.ld16(ed + 6); // past the second end
            goto walk;
        }
        feature = static_cast<uint32_t>(bestEdge) & 0xFFFF;
        state = 1;
    }

    walk:
    g.st32(hit + 0x1C, 0);
    g.st32(sp + 0x120, startFace * 12);
    f[22] = 1.0f;
    f[21] = g.ldf(hit + 0x1C); // 0
    for (;;)
    {
        if (state == 3)
        {
            copy12(normal, g.ld32(sp + 0x120) + g.ld32(poly + 0xC)); // the start face's normal
            goto found;
        }
        if (state == 2)
        {
            // over a face: its plane, pushed out by the radius
            const uint32_t n = faceNormal(feature);
            const uint32_t v = lo(edge(g.ld16(g.ld32(poly + 0x10) + 2 * feature)));
            f[3] = g.ldf(n + 0);
            f[4] = g.ldf(n + 4);
            f[2] = g.ldf(n + 8);
            f[12] = g.ldf(v + 0);
            f[1] = g.ldf(v + 4);
            f[12] = mul_s(f[12], f[3]);
            f[0] = g.ldf(v + 8);
            f[1] = mul_s(f[1], f[4]);
            f[0] = mul_s(f[0], f[2]);
            f[12] = add_s(f[12], f[1]);
            f[12] = add_s(f[12], f[0]);
            f[12] = add_s(f[12], f[20]);
            r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA8E8u, {best, pos, delta, n}));
            // PS2RECOMP-QUIRK: bltz / blez test only the low 32 bits of v0 in PS2Recomp (all 64 on the PS2); same for a sign-extended v0
            if (r < 0)
                goto miss;
            f[0] = g.ldf(best);
            if (r > 0 && eq_s(f[0], f[21])) // touching the face already
            {
                copy12(normal, faceNormal(feature));
                goto found;
            }
            // the face's edges: the planes out of the face
            int32_t next = -1;
            const uint32_t run = g.ld32(poly + 0x10) + 2 * feature;
            uint32_t e = g.ld16(run);
            if (e < g.ld16(run + 2))
            {
                f[9] = 0.0f;
                do
                {
                    const uint32_t ed = edge(e), p0 = lo(ed), p1 = hi(ed);
                    f[5] = g.ldf(p1 + 0);
                    f[0] = g.ldf(p0 + 0);
                    f[5] = sub_s(f[5], f[0]);
                    g.stf(sp + 0x100, f[5]);
                    f[0] = g.ldf(p0 + 4);
                    f[3] = g.ldf(p1 + 4);
                    f[3] = sub_s(f[3], f[0]);
                    g.stf(sp + 0x104, f[3]);
                    f[2] = g.ldf(p1 + 8);
                    f[0] = g.ldf(p0 + 8);
                    f[2] = sub_s(f[2], f[0]);
                    g.stf(sp + 0x108, f[2]);
                    const uint32_t fn = faceNormal(feature);
                    f[4] = g.ldf(fn + 8);
                    f[0] = g.ldf(fn + 4);
                    f[4] = mul_s(f[3], f[4]);
                    f[0] = mul_s(f[2], f[0]);
                    f[4] = sub_s(f[4], f[0]);
                    g.stf(sp + 0x110, f[4]);
                    f[1] = g.ldf(fn + 0);
                    f[0] = g.ldf(fn + 8);
                    f[2] = mul_s(f[2], f[1]);
                    f[0] = mul_s(f[5], f[0]);
                    f[2] = sub_s(f[2], f[0]);
                    g.stf(sp + 0x114, f[2]);
                    f[0] = g.ldf(fn + 0);
                    f[1] = g.ldf(fn + 4);
                    f[3] = mul_s(f[3], f[0]);
                    f[5] = mul_s(f[5], f[1]);
                    f[5] = sub_s(f[5], f[3]);
                    g.stf(sp + 0x118, f[5]);
                    f[0] = g.ldf(ed);
                    f[7] = mul_s(f[4], f[0]);
                    g.stf(sp + 0x110, f[7]);
                    f[0] = g.ldf(ed);
                    f[6] = mul_s(f[2], f[0]);
                    g.stf(sp + 0x114, f[6]);
                    f[0] = g.ldf(ed);
                    f[5] = mul_s(f[5], f[0]);
                    g.stf(sp + 0x118, f[5]);
                    f[0] = g.ldf(delta + 0);
                    f[2] = g.ldf(delta + 4);
                    f[0] = mul_s(f[0], f[7]);
                    f[1] = g.ldf(delta + 8);
                    f[2] = mul_s(f[2], f[6]);
                    f[1] = mul_s(f[1], f[5]);
                    f[0] = add_s(f[0], f[2]);
                    f[8] = add_s(f[0], f[1]);
                    g.stf(sp + 0xF4, f[8]);
                    if (lt_s(f[9], f[8])) // moving out through this edge's plane
                    {
                        f[2] = g.ldf(pos + 0);
                        f[1] = g.ldf(pos + 4);
                        f[2] = mul_s(f[7], f[2]);
                        f[4] = g.ldf(pos + 8);
                        f[1] = mul_s(f[6], f[1]);
                        f[4] = mul_s(f[5], f[4]);
                        f[0] = g.ldf(p0 + 0);
                        f[2] = add_s(f[2], f[1]);
                        f[3] = g.ldf(p0 + 4);
                        f[0] = mul_s(f[7], f[0]);
                        f[1] = g.ldf(p0 + 8);
                        f[3] = mul_s(f[6], f[3]);
                        f[1] = mul_s(f[5], f[1]);
                        f[2] = add_s(f[2], f[4]);
                        f[0] = add_s(f[0], f[3]);
                        f[0] = add_s(f[0], f[1]);
                        f[2] = sub_s(f[0], f[2]);
                        g.stf(sp + 0xF0, f[2]);
                        if (le_s(f[2], f[8])) // within this move
                        {
                            f[1] = g.ldf(best + 4);
                            f[0] = g.ldf(best);
                            f[1] = mul_s(f[2], f[1]);
                            f[0] = mul_s(f[0], f[8]);
                            if (lt_s(f[1], f[0])) // nearer than the best so far (which is not checked to exist)
                            {
                                copy8(best, sp + 0xF0);
                                r = 1;
                                next = static_cast<int32_t>(e);
                            }
                        }
                    }
                    e = (e + 1) & 0xFFFF;
                } while (e < g.ld16(g.ld32(poly + 0x10) + 2 * feature + 2));
            }
            if (r <= 0)
                goto miss;
            if (next >= 0)
            {
                feature = static_cast<uint32_t>(next) & 0xFFFF;
                state = 1;
                goto advance;
            }
            // the face is hit
            f[2] = g.ldf(hit + 0x1C);
            copy12(normal, faceNormal(feature));
            f[1] = g.ldf(best);
            f[0] = g.ldf(best + 4);
            f[6] = div_s(f[1], f[0]);
            f[2] = add_s(f[2], f[6]);
            g.stf(hit + 0x1C, f[2]);
            f[4] = g.ldf(delta + 0);
            f[5] = g.ldf(delta + 4);
            f[4] = mul_s(f[4], f[6]);
            f[3] = g.ldf(delta + 8);
            f[5] = mul_s(f[5], f[6]);
            f[2] = g.ldf(pos + 0);
            f[3] = mul_s(f[3], f[6]);
            f[0] = g.ldf(pos + 4);
            f[1] = g.ldf(pos + 8);
            f[2] = add_s(f[2], f[4]);
            f[0] = add_s(f[0], f[5]);
            f[1] = add_s(f[1], f[3]);
            g.stf(pos + 0, f[2]);
            g.stf(pos + 4, f[0]);
            g.stf(pos + 8, f[1]);
            goto found;
        }
        if (state == 1)
        {
            // beside an edge: the cylinder around it
            const uint32_t ed = edge(feature), p0 = lo(ed), p1 = hi(ed), axis = sp + 0xD0;
            f[3] = g.ldf(p1 + 0);
            f[0] = g.ldf(p0 + 0);
            f[3] = sub_s(f[3], f[0]);
            g.stf(axis + 0, f[3]);
            f[0] = g.ldf(p0 + 4);
            f[2] = g.ldf(p1 + 4);
            f[2] = sub_s(f[2], f[0]);
            g.stf(axis + 4, f[2]);
            f[1] = g.ldf(p1 + 8);
            f[0] = g.ldf(p0 + 8);
            f[1] = sub_s(f[1], f[0]);
            g.stf(axis + 8, f[1]);
            f[0] = g.ldf(ed);
            f[3] = mul_s(f[3], f[0]);
            g.stf(axis + 0, f[3]);
            f[0] = g.ldf(ed);
            f[2] = mul_s(f[2], f[0]);
            g.stf(axis + 4, f[2]);
            f[0] = g.ldf(ed);
            f[1] = mul_s(f[1], f[0]);
            g.stf(axis + 8, f[1]);
            f[12] = f[20];
            r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA350u, {best, pos, delta, p0, axis, 0, 0}));
            // PS2RECOMP-QUIRK: bltz / blez test only the low 32 bits of v0 in PS2Recomp (all 64 on the PS2); same for a sign-extended v0
            if (r < 0)
                goto miss;
            f[12] = 0.0f;
            if (le_s(f[20], f[12]))
                r = 0;
            f[0] = g.ldf(best);
            if (r > 0 && eq_s(f[0], f[12]))
            {
                // touching the edge already: the normal is the start minus the edge point, made square to the edge
                // (one axis at a time, each using the partly updated vector)
                f[3] = g.ldf(pos + 0);
                f[5] = g.ldf(pos + 4);
                f[6] = g.ldf(pos + 8);
                f[0] = g.ldf(p0 + 0);
                f[3] = sub_s(f[3], f[0]);
                g.stf(normal + 0, f[3]);
                f[0] = g.ldf(p0 + 4);
                f[5] = sub_s(f[5], f[0]);
                g.stf(normal + 4, f[5]);
                f[0] = g.ldf(p0 + 8);
                f[6] = sub_s(f[6], f[0]);
                f[2] = g.ldf(axis + 0);
                f[4] = g.ldf(axis + 4);
                f[0] = mul_s(f[3], f[2]);
                f[8] = g.ldf(axis + 8);
                f[1] = mul_s(f[5], f[4]);
                f[7] = mul_s(f[6], f[8]);
                f[0] = add_s(f[0], f[1]);
                f[0] = add_s(f[0], f[7]);
                f[0] = neg_s(f[0]);
                f[0] = mul_s(f[2], f[0]);
                f[3] = add_s(f[3], f[0]);
                f[2] = mul_s(f[3], f[2]);
                g.stf(normal + 0, f[3]);
                f[1] = add_s(f[2], f[1]);
                f[1] = add_s(f[1], f[7]);
                f[1] = neg_s(f[1]);
                f[1] = mul_s(f[4], f[1]);
                f[5] = add_s(f[5], f[1]);
                f[4] = mul_s(f[5], f[4]);
                g.stf(normal + 4, f[5]);
                f[2] = add_s(f[2], f[4]);
                f[2] = add_s(f[2], f[7]);
                f[2] = neg_s(f[2]);
                f[8] = mul_s(f[8], f[2]);
                f[6] = add_s(f[6], f[8]);
                g.stf(normal + 8, f[6]);
                jal(rdram, ctx, runtime, 0x2AA760u, {normal, normal, axis}); // normalise (f12 = 0)
                goto found;
            }
            // past an end: the plane square to the edge through the end it is moving toward
            const uint32_t cand = sp + 0xB0, other = sp + 0xC0;
            uint32_t nextState = 0, nextFeature;
            f[2] = g.ldf(delta + 0);
            f[6] = g.ldf(axis + 0);
            f[1] = g.ldf(delta + 4);
            f[7] = g.ldf(axis + 4);
            f[2] = mul_s(f[2], f[6]);
            f[0] = g.ldf(delta + 8);
            f[1] = mul_s(f[1], f[7]);
            f[8] = g.ldf(axis + 8);
            f[0] = mul_s(f[0], f[8]);
            f[2] = add_s(f[2], f[1]);
            f[0] = add_s(f[2], f[0]);
            g.stf(cand + 4, f[0]);
            if (lt_s(f[0], f[21])) // toward the first end
            {
                const uint32_t v = lo(ed);
                f[0] = neg_s(f[0]);
                f[1] = g.ldf(pos + 0);
                g.stf(cand + 4, f[0]);
                f[4] = g.ldf(pos + 4);
                f[1] = mul_s(f[6], f[1]);
                f[5] = g.ldf(pos + 8);
                f[4] = mul_s(f[7], f[4]);
                f[0] = g.ldf(v + 0);
                f[5] = mul_s(f[8], f[5]);
                f[2] = g.ldf(v + 4);
                f[0] = mul_s(f[6], f[0]);
                f[3] = g.ldf(v + 8);
                f[2] = mul_s(f[7], f[2]);
                nextFeature = g.ld16(ed + 4);
                f[1] = add_s(f[1], f[4]);
                f[3] = mul_s(f[8], f[3]);
                f[0] = add_s(f[0], f[2]);
                f[1] = add_s(f[1], f[5]);
                f[0] = add_s(f[0], f[3]);
                f[1] = sub_s(f[1], f[0]);
                g.stf(cand + 0, f[1]);
            }
            else // toward the second end
            {
                const uint32_t v = hi(ed);
                f[2] = g.ldf(pos + 0);
                f[1] = g.ldf(pos + 4);
                f[2] = mul_s(f[6], f[2]);
                f[4] = g.ldf(pos + 8);
                f[1] = mul_s(f[7], f[1]);
                nextFeature = g.ld16(ed + 6);
                f[4] = mul_s(f[8], f[4]);
                f[0] = g.ldf(v + 0);
                f[3] = g.ldf(v + 4);
                f[2] = add_s(f[2], f[1]);
                f[0] = mul_s(f[6], f[0]);
                f[1] = g.ldf(v + 8);
                f[3] = mul_s(f[7], f[3]);
                f[1] = mul_s(f[8], f[1]);
                f[2] = add_s(f[2], f[4]);
                f[0] = add_s(f[0], f[3]);
                f[0] = add_s(f[0], f[1]);
                f[0] = sub_s(f[0], f[2]);
                g.stf(cand + 0, f[0]);
            }
            f[10] = g.ldf(cand + 0);
            f[9] = g.ldf(cand + 4);
            int32_t have = le_s(f[10], f[9]) ? 1 : 0; // the end is reached within this move
            // the planes into the two faces beside the edge: face +0xA (axis x normal) and face +8 (normal x axis)
            {
                const uint32_t n = faceNormal(g.ld16(ed + 0xA));
                f[4] = g.ldf(axis + 4);
                f[2] = g.ldf(axis + 8);
                f[3] = g.ldf(axis + 0);
                f[1] = g.ldf(n + 4);
                f[0] = g.ldf(n + 8);
                f[1] = mul_s(f[2], f[1]);
                f[0] = mul_s(f[4], f[0]);
                f[8] = sub_s(f[0], f[1]);
                g.stf(sp + 0xE0, f[8]);
                f[1] = g.ldf(n + 0);
                f[0] = g.ldf(n + 8);
                f[2] = mul_s(f[2], f[1]);
                f[0] = mul_s(f[3], f[0]);
                f[6] = sub_s(f[2], f[0]);
                g.stf(sp + 0xE4, f[6]);
                f[0] = g.ldf(n + 0);
                f[1] = g.ldf(n + 4);
                f[4] = mul_s(f[4], f[0]);
                f[3] = mul_s(f[3], f[1]);
                f[5] = sub_s(f[3], f[4]);
                g.stf(sp + 0xE8, f[5]);
                f[0] = g.ldf(delta + 0);
                f[2] = g.ldf(delta + 4);
                f[0] = mul_s(f[0], f[8]);
                f[1] = g.ldf(delta + 8);
                f[2] = mul_s(f[2], f[6]);
                f[1] = mul_s(f[1], f[5]);
                f[0] = add_s(f[0], f[2]);
                f[0] = add_s(f[0], f[1]);
                f[7] = neg_s(f[0]);
                g.stf(other + 4, f[7]);
                if (lt_s(f[21], f[7]))
                {
                    const uint32_t v = lo(ed);
                    f[2] = g.ldf(pos + 0);
                    f[1] = g.ldf(pos + 4);
                    f[2] = mul_s(f[8], f[2]);
                    f[4] = g.ldf(pos + 8);
                    f[1] = mul_s(f[6], f[1]);
                    f[4] = mul_s(f[5], f[4]);
                    f[0] = g.ldf(v + 0);
                    f[3] = g.ldf(v + 4);
                    f[2] = add_s(f[2], f[1]);
                    f[0] = mul_s(f[8], f[0]);
                    f[1] = g.ldf(v + 8);
                    f[3] = mul_s(f[6], f[3]);
                    f[1] = mul_s(f[5], f[1]);
                    f[2] = add_s(f[2], f[4]);
                    f[0] = add_s(f[0], f[3]);
                    f[0] = add_s(f[0], f[1]);
                    f[0] = sub_s(f[2], f[0]);
                    g.stf(other + 0, f[0]);
                    if (le_s(f[0], f[7]))
                    {
                        bool take = have <= 0;
                        if (!take)
                        {
                            f[1] = mul_s(f[10], f[7]);
                            f[0] = mul_s(f[0], f[9]);
                            take = le_s(f[0], f[1]);
                        }
                        if (take)
                        {
                            nextFeature = g.ld16(ed + 0xA);
                            have = 1;
                            copy8(cand, other);
                            nextState = 2;
                        }
                    }
                }
            }
            {
                const uint32_t n = faceNormal(g.ld16(ed + 8));
                f[2] = g.ldf(axis + 8);
                f[4] = g.ldf(axis + 4);
                f[3] = g.ldf(axis + 0);
                f[1] = g.ldf(n + 8);
                f[0] = g.ldf(n + 4);
                f[1] = mul_s(f[1], f[4]);
                f[0] = mul_s(f[0], f[2]);
                f[7] = sub_s(f[0], f[1]);
                g.stf(sp + 0xE0, f[7]);
                f[1] = g.ldf(n + 0);
                f[0] = g.ldf(n + 8);
                f[1] = mul_s(f[1], f[2]);
                f[0] = mul_s(f[0], f[3]);
                f[6] = sub_s(f[0], f[1]);
                g.stf(sp + 0xE4, f[6]);
                f[1] = g.ldf(n + 4);
                f[0] = g.ldf(n + 0);
                f[1] = mul_s(f[1], f[3]);
                f[0] = mul_s(f[0], f[4]);
                f[5] = sub_s(f[0], f[1]);
                g.stf(sp + 0xE8, f[5]);
                f[0] = g.ldf(delta + 0);
                f[2] = g.ldf(delta + 4);
                f[0] = mul_s(f[0], f[7]);
                f[1] = g.ldf(delta + 8);
                f[2] = mul_s(f[2], f[6]);
                f[1] = mul_s(f[1], f[5]);
                f[0] = add_s(f[0], f[2]);
                f[0] = add_s(f[0], f[1]);
                f[8] = neg_s(f[0]);
                g.stf(other + 4, f[8]);
                if (lt_s(f[21], f[8]))
                {
                    const uint32_t v = lo(ed);
                    f[2] = g.ldf(pos + 0);
                    f[1] = g.ldf(pos + 4);
                    f[2] = mul_s(f[7], f[2]);
                    f[4] = g.ldf(pos + 8);
                    f[1] = mul_s(f[6], f[1]);
                    f[4] = mul_s(f[5], f[4]);
                    f[0] = g.ldf(v + 0);
                    f[3] = g.ldf(v + 4);
                    f[2] = add_s(f[2], f[1]);
                    f[0] = mul_s(f[7], f[0]);
                    f[1] = g.ldf(v + 8);
                    f[3] = mul_s(f[6], f[3]);
                    f[1] = mul_s(f[5], f[1]);
                    f[2] = add_s(f[2], f[4]);
                    f[0] = add_s(f[0], f[3]);
                    f[0] = add_s(f[0], f[1]);
                    f[2] = sub_s(f[2], f[0]);
                    g.stf(other + 0, f[2]);
                    if (le_s(f[2], f[8]))
                    {
                        bool take = have <= 0;
                        if (!take)
                        {
                            f[1] = g.ldf(cand + 0);
                            f[0] = g.ldf(cand + 4);
                            f[1] = mul_s(f[1], f[8]);
                            f[0] = mul_s(f[2], f[0]);
                            take = le_s(f[0], f[1]);
                        }
                        if (take)
                        {
                            nextFeature = g.ld16(ed + 8);
                            have = 1;
                            copy8(cand, other);
                            nextState = 2;
                        }
                    }
                }
            }
            f[3] = g.ldf(best);
            f[2] = g.ldf(best + 4);
            bool hitEdge = r > 0;
            if (hitEdge && have > 0)
            {
                f[1] = g.ldf(cand + 0);
                f[0] = g.ldf(cand + 4);
                f[1] = mul_s(f[1], f[2]);
                f[0] = mul_s(f[3], f[0]);
                hitEdge = le_s(f[0], f[1]); // the cylinder is reached before the feature changes
            }
            if (hitEdge)
            {
                f[6] = div_s(f[3], f[2]);
                f[0] = g.ldf(hit + 0x1C);
                f[0] = add_s(f[0], f[6]);
                g.stf(hit + 0x1C, f[0]);
                f[1] = g.ldf(delta + 0);
                f[2] = g.ldf(delta + 4);
                f[1] = mul_s(f[1], f[6]);
                f[0] = g.ldf(delta + 8);
                f[2] = mul_s(f[2], f[6]);
                f[5] = g.ldf(pos + 0);
                f[0] = mul_s(f[0], f[6]);
                f[4] = g.ldf(pos + 4);
                f[6] = g.ldf(pos + 8);
                f[5] = add_s(f[5], f[1]);
                f[4] = add_s(f[4], f[2]);
                f[6] = add_s(f[6], f[0]);
                g.stf(pos + 0, f[5]);
                g.stf(pos + 4, f[4]);
                g.stf(pos + 8, f[6]);
                // the normal: the centre minus the edge point, made square to the edge as above, over the radius
                const uint32_t v = lo(ed);
                f[0] = g.ldf(v + 0);
                f[5] = sub_s(f[5], f[0]);
                g.stf(normal + 0, f[5]);
                f[0] = g.ldf(v + 4);
                f[4] = sub_s(f[4], f[0]);
                g.stf(normal + 4, f[4]);
                f[0] = g.ldf(v + 8);
                f[6] = sub_s(f[6], f[0]);
                f[2] = g.ldf(axis + 0);
                f[3] = g.ldf(axis + 4);
                f[0] = mul_s(f[5], f[2]);
                f[8] = g.ldf(axis + 8);
                f[1] = mul_s(f[4], f[3]);
                f[7] = mul_s(f[6], f[8]);
                f[0] = add_s(f[0], f[1]);
                f[0] = add_s(f[0], f[7]);
                f[0] = neg_s(f[0]);
                f[0] = mul_s(f[2], f[0]);
                f[5] = add_s(f[5], f[0]);
                f[2] = mul_s(f[5], f[2]);
                f[1] = add_s(f[2], f[1]);
                f[1] = add_s(f[1], f[7]);
                f[1] = neg_s(f[1]);
                f[1] = mul_s(f[3], f[1]);
                f[4] = add_s(f[4], f[1]);
                f[3] = mul_s(f[4], f[3]);
                f[2] = add_s(f[2], f[3]);
                f[2] = add_s(f[2], f[7]);
                f[2] = neg_s(f[2]);
                f[8] = mul_s(f[8], f[2]);
                f[6] = add_s(f[6], f[8]);
                f[0] = div_s(f[22], f[20]);
                f[6] = mul_s(f[6], f[0]);
                f[5] = mul_s(f[5], f[0]);
                f[4] = mul_s(f[4], f[0]);
                g.stf(normal + 8, f[6]);
                g.stf(normal + 0, f[5]);
                g.stf(normal + 4, f[4]);
                goto found;
            }
            if (have <= 0)
                goto miss;
            copy8(best, cand);
            feature = nextFeature & 0xFFFF;
            state = nextState;
            goto advance;
        }
        {
            // at a vertex: the sphere against the point
            const uint32_t v = vertex(feature);
            f[12] = f[20];
            r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA9B8u, {best, pos, delta, v}));
            // PS2RECOMP-QUIRK: bltz / blez test only the low 32 bits of v0 in PS2Recomp (all 64 on the PS2); same for a sign-extended v0
            if (r < 0)
                goto miss;
            f[1] = 0.0f;
            if (le_s(f[20], f[1]))
                r = 0;
            f[0] = g.ldf(best);
            if (r > 0 && eq_s(f[0], f[1])) // touching the vertex already: the normal points from it to the centre
            {
                const uint32_t w = vertex(feature);
                f[1] = g.ldf(pos + 0);
                f[2] = g.ldf(pos + 4);
                f[0] = g.ldf(w + 0);
                f[3] = g.ldf(pos + 8);
                f[1] = sub_s(f[1], f[0]);
                g.stf(normal + 0, f[1]);
                f[0] = g.ldf(w + 4);
                f[2] = sub_s(f[2], f[0]);
                g.stf(normal + 4, f[2]);
                f[0] = g.ldf(w + 8);
                f[3] = sub_s(f[3], f[0]);
                g.stf(normal + 8, f[3]);
                f[12] = 1.0f;
                jal(rdram, ctx, runtime, 0x2AA760u, {normal, normal, w}); // normalise
                goto found;
            }
            // the vertex's edges: the planes square to each edge through the vertex
            int32_t next = -1;
            const uint32_t run = g.ld32(poly + 8) + 2 * feature;
            uint32_t k = g.ld16(run);
            if (k < g.ld16(run + 2))
            {
                f[9] = 0.0f;
                do
                {
                    const uint32_t slot = g.ld32(poly + 0x18) + 2 * k;
                    const uint32_t ed = edge(g.ld16(slot)), p0 = lo(ed), p1 = hi(ed);
                    f[3] = g.ldf(p1 + 0);
                    f[0] = g.ldf(p0 + 0);
                    f[3] = sub_s(f[3], f[0]);
                    g.stf(sp + 0xA0, f[3]);
                    f[0] = g.ldf(p0 + 4);
                    f[2] = g.ldf(p1 + 4);
                    f[2] = sub_s(f[2], f[0]);
                    g.stf(sp + 0xA4, f[2]);
                    f[1] = g.ldf(p1 + 8);
                    f[0] = g.ldf(p0 + 8);
                    f[1] = sub_s(f[1], f[0]);
                    g.stf(sp + 0xA8, f[1]);
                    f[0] = g.ldf(ed);
                    f[7] = mul_s(f[3], f[0]);
                    g.stf(sp + 0xA0, f[7]);
                    f[0] = g.ldf(ed);
                    f[6] = mul_s(f[2], f[0]);
                    g.stf(sp + 0xA4, f[6]);
                    f[0] = g.ldf(ed);
                    f[5] = mul_s(f[1], f[0]);
                    g.stf(sp + 0xA8, f[5]);
                    f[0] = g.ldf(delta + 0);
                    f[2] = g.ldf(delta + 4);
                    f[0] = mul_s(f[7], f[0]);
                    f[1] = g.ldf(delta + 8);
                    f[2] = mul_s(f[6], f[2]);
                    f[1] = mul_s(f[5], f[1]);
                    f[0] = add_s(f[0], f[2]);
                    f[8] = add_s(f[0], f[1]);
                    g.stf(sp + 0x94, f[8]);
                    if (lt_s(f[9], f[8])) // moving along the edge
                    {
                        f[2] = g.ldf(pos + 0);
                        f[1] = g.ldf(pos + 4);
                        f[2] = mul_s(f[2], f[7]);
                        f[4] = g.ldf(pos + 8);
                        f[1] = mul_s(f[1], f[6]);
                        f[4] = mul_s(f[4], f[5]);
                        f[0] = g.ldf(p0 + 0);
                        f[2] = add_s(f[2], f[1]);
                        f[3] = g.ldf(p0 + 4);
                        f[0] = mul_s(f[0], f[7]);
                        f[1] = g.ldf(p0 + 8);
                        f[3] = mul_s(f[3], f[6]);
                        f[1] = mul_s(f[1], f[5]);
                        f[2] = add_s(f[2], f[4]);
                        f[0] = add_s(f[0], f[3]);
                        f[0] = add_s(f[0], f[1]);
                        f[2] = sub_s(f[0], f[2]);
                        g.stf(sp + 0x90, f[2]);
                        if (le_s(f[2], f[8])) // within this move
                        {
                            bool take = r <= 0;
                            f[1] = g.ldf(best);
                            if (!take)
                            {
                                f[0] = g.ldf(best + 4);
                                f[1] = mul_s(f[1], f[8]);
                                f[0] = mul_s(f[2], f[0]);
                                take = le_s(f[0], f[1]);
                            }
                            if (take)
                            {
                                next = static_cast<int32_t>(g.ld16(slot));
                                r = 1;
                                copy8(best, sp + 0x90);
                            }
                        }
                    }
                    k = (k + 1) & 0xFFFF;
                } while (k < g.ld16(g.ld32(poly + 8) + 2 * feature + 2));
            }
            if (r <= 0)
                goto miss;
            if (next >= 0)
            {
                feature = static_cast<uint32_t>(next) & 0xFFFF;
                state = 1;
                goto advance;
            }
            // the vertex is hit: the normal from it to the centre, over the radius
            f[2] = g.ldf(best);
            f[1] = g.ldf(best + 4);
            f[0] = g.ldf(hit + 0x1C);
            f[6] = div_s(f[2], f[1]);
            f[0] = add_s(f[0], f[6]);
            g.stf(hit + 0x1C, f[0]);
            f[1] = g.ldf(delta + 0);
            f[5] = g.ldf(delta + 4);
            f[1] = mul_s(f[1], f[6]);
            f[0] = g.ldf(delta + 8);
            f[5] = mul_s(f[5], f[6]);
            f[4] = g.ldf(pos + 0);
            f[0] = mul_s(f[0], f[6]);
            f[3] = g.ldf(pos + 4);
            f[2] = g.ldf(pos + 8);
            f[4] = add_s(f[4], f[1]);
            f[3] = add_s(f[3], f[5]);
            f[2] = add_s(f[2], f[0]);
            g.stf(pos + 0, f[4]);
            g.stf(pos + 4, f[3]);
            g.stf(pos + 8, f[2]);
            const uint32_t w = vertex(feature);
            f[0] = g.ldf(w + 0);
            f[4] = sub_s(f[4], f[0]);
            g.stf(normal + 0, f[4]);
            f[0] = g.ldf(w + 4);
            f[3] = sub_s(f[3], f[0]);
            g.stf(normal + 4, f[3]);
            f[0] = g.ldf(w + 8);
            f[2] = sub_s(f[2], f[0]);
            f[1] = div_s(f[22], f[20]);
            f[2] = mul_s(f[2], f[1]);
            f[4] = mul_s(f[4], f[1]);
            f[3] = mul_s(f[3], f[1]);
            g.stf(normal + 8, f[2]);
            g.stf(normal + 0, f[4]);
            g.stf(normal + 4, f[3]);
            goto found;
        }

    advance:
        // move to the crossing, add its fraction, and step again
        f[2] = g.ldf(best);
        f[1] = g.ldf(best + 4);
        f[0] = g.ldf(hit + 0x1C);
        f[6] = div_s(f[2], f[1]);
        f[0] = add_s(f[0], f[6]);
        g.stf(hit + 0x1C, f[0]);
        f[1] = g.ldf(delta + 0);
        f[2] = g.ldf(delta + 4);
        f[1] = mul_s(f[1], f[6]);
        f[0] = g.ldf(delta + 8);
        f[2] = mul_s(f[2], f[6]);
        f[3] = g.ldf(pos + 0);
        f[0] = mul_s(f[0], f[6]);
        f[4] = g.ldf(pos + 4);
        f[5] = g.ldf(pos + 8);
        f[3] = add_s(f[3], f[1]);
        f[4] = add_s(f[4], f[2]);
        f[5] = add_s(f[5], f[0]);
        g.stf(pos + 0, f[3]);
        g.stf(pos + 4, f[4]);
        g.stf(pos + 8, f[5]);
        f[1] = g.ldf(end + 0);
        f[2] = g.ldf(end + 4);
        f[1] = sub_s(f[1], f[3]);
        f[0] = g.ldf(end + 8);
        f[2] = sub_s(f[2], f[4]);
        f[0] = sub_s(f[0], f[5]);
        g.stf(delta + 0, f[1]);
        g.stf(delta + 4, f[2]);
        steps = (steps - 1) & 0xFFFF;
        g.stf(delta + 8, f[0]);
        if (steps == 0)
            goto miss;
    }

    found:
    copy12(hit + 4, pos);
    copy12(hit + 0x10, normal);
    ret(ctx, 1);
    goto out;
    miss:
    ret(ctx, 0);
    out:
    f[20] = saved20;
    f[21] = saved21;
    f[22] = saved22;
}
} // namespace fn_0030e3e0

// ===== 0x30F7C8 CallField403101E8Return1 (was 0030f7c8_CallField403101E8Return1.cpp) =====
// 0x30F7C8 CallField403101E8Return1 (obj, ...): calls 0x3101E8(obj->+0x40, the rest unchanged); returns 1
#include "decomp_d.h"
namespace fn_0030f7c8 {
PS2X_DECOMP(0x30F7C8, CallField403101E8Return1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x3101E8u, {g.ld32(arg(ctx, 0) + 0x40)});
    ret(ctx, 1);
}
} // namespace fn_0030f7c8

// ===== 0x30F7E8 ConstructWithVtable6B0F88 (was 0030f7e8_ConstructWithVtable6B0F88.cpp) =====
// 0x30F7E8 ConstructWithVtable6B0F88 (obj, value): base constructor 0x2AA1C8(obj, 0x6B0F88), clears obj->+0x40, then
// 0x30F840(obj, value); returns obj
#include "decomp_d.h"
namespace fn_0030f7e8 {
PS2X_DECOMP(0x30F7E8, ConstructWithVtable6B0F88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6B0F88u});
    g.st32(obj + 0x40, 0);
    jal(rdram, ctx, runtime, 0x30F840u, {obj, value});
    ret(ctx, obj);
}
} // namespace fn_0030f7e8

// ===== 0x30F838 GetField40_30F838 (was 0030f838_GetField40_30F838.cpp) =====
// 0x30F838 GetField40_30F838(obj): the word at +0x40 of the object.
#include "ps2x_decomp.h"
namespace fn_0030f838 {
PS2X_DECOMP(0x30F838, GetField40_30F838, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x40));
}
} // namespace fn_0030f838

// ===== 0x30F840 SetRef40 (was 0030f840_SetRef40.cpp) =====
// 0x30F840 SetRef40 (obj, ref): nothing when ref is already obj->+0x40; else 0x3101E8(old), obj->+0x40 = ref, and ref->+0x90 += 1
// when ref != 0 (v0 = the new count)
#include "decomp_d.h"
namespace fn_0030f840 {
PS2X_DECOMP(0x30F840, SetRef40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ref = arg(ctx, 1);
    const uint64_t ref64 = reg64(ctx, 5);
    const uint32_t old = g.ld32(obj + 0x40);
    if (sext(old) == ref64)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x3101E8u, {old});
    g.st32(obj + 0x40, ref);
    if (ref64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t count = g.ld32(ref + 0x90) + 1;
    g.st32(ref + 0x90, count);
    ret(ctx, count);
}
} // namespace fn_0030f840

// ===== 0x30F898 GetBoundsWithRadius (was 0030f898_GetBoundsWithRadius.cpp) =====
// 0x30F898 GetBoundsWithRadius (obj, out): copies 16 bytes from obj->+0x40 + 0x50 to out (two unaligned doublewords), then
// out->+0xC += obj->+0x4C (a float); returns out, f0 = the new value
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_0030f898 {
PS2X_DECOMP(0x30F898, GetBoundsWithRadius, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t src = g.ld32(obj + 0x40) + 0x50;
    const uint64_t lo = g.ldu64(src), hi = g.ldu64(src + 8);
    g.stu64(out, lo);
    g.stu64(out + 8, hi);
    const float extra = g.ldf(obj + 0x4C);
    ctx->f[0] = add_s(g.ldf(out + 0xC), extra);
    g.stf(out + 0xC, ctx->f[0]);
    ret(ctx, out);
}
} // namespace fn_0030f898

// ===== 0x30F8D8 GetNodePose (was 0030f8d8_GetNodePose.cpp) =====
// 0x30F8D8 GetNodePose (obj, rot, pos): node = obj->+0x40; brings it up to date first (0x30FE90) unless its flags +0x94 have bit 1;
// copies its 28 bytes at +0x74 to rot and 12 bytes at +0x68 to pos (any alignment); f0 = node+0x60
#include "decomp_d.h"
namespace fn_0030f8d8 {
PS2X_DECOMP(0x30F8D8, GetNodePose, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = g.ld32(arg(ctx, 0) + 0x40), rot = arg(ctx, 1), pos = arg(ctx, 2);
    if ((g.ld32(node + 0x94) & 2) == 0)
        jal(rdram, ctx, runtime, 0x30FE90u, {node});
    const uint64_t r0 = g.ldu64(node + 0x74), r1 = g.ldu64(node + 0x7C), r2 = g.ldu64(node + 0x84);
    const uint32_t r3 = g.ld32(node + 0x8C);
    g.stu64(rot, r0);
    g.stu64(rot + 8, r1);
    g.stu64(rot + 0x10, r2);
    g.st32(rot + 0x18, r3);
    const uint64_t p0 = g.ldu64(node + 0x68);
    const uint32_t p1 = g.ld32(node + 0x70);
    g.stu64(pos, p0);
    g.st32(pos + 8, p1);
    ctx->f[0] = g.ldf(node + 0x60);
    // the registers the copy went through, as the game leaves them
    setReg64(ctx, 2, p0);
    setReg(ctx, 3, p1);
    setReg64(ctx, 4, r2);
    setReg(ctx, 5, r3);
    retVoid(ctx);
}
} // namespace fn_0030f8d8

// ===== 0x30F978 GetInsetBounds (was 0030f978_GetInsetBounds.cpp) =====
// 0x30F978 GetInsetBounds (object, matrix, unused, box): copies the bounding box (min / max, two quadwords at +0x30 of the
// object's +0x40 data) to box, transforms it by matrix when there is one (0x2B3678(box, box, matrix)), then moves
// min up and max down by the object's margin (+0x4C) on all three axes; returns box
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_0030f978 {
PS2X_DECOMP(0x30F978, GetInsetBounds, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), matrix = arg(ctx, 1);
    const uint64_t matrixReg = reg64(ctx, 5);
    const uint64_t boxReg = reg64(ctx, 7);
    const uint32_t box = arg(ctx, 3);
    const Frame frame(ctx, 0x30);
    const float margin = g.ldf(object + 0x4C);
    const uint32_t data = g.ld32(object + 0x40);
    g.stf(frame.at(8), margin);
    g.stf(frame.at(0), margin);
    g.stf(frame.at(4), margin);
    for (uint32_t i = 0; i < 0x20; i += 8) // two lq / sq
        g.st64((box & ~15u) + i, g.ld64(((data + 0x30) & ~15u) + i));
    setReg64(ctx, 6, matrixReg); // a2 = a1 (all 64 bits)
    if (matrixReg != 0)
        jal(rdram, ctx, runtime, 0x2B3678u, {box, box});
    const float m[3] = {g.ldf(frame.at(0)), g.ldf(frame.at(4)), g.ldf(frame.at(8))};
    for (uint32_t i = 0; i < 3; ++i)
        g.stf(box + i * 4, add_s(g.ldf(box + i * 4), m[i]));
    float last = 0;
    for (uint32_t i = 0; i < 3; ++i)
        g.stf(box + 0x10 + i * 4, last = sub_s(g.ldf(box + 0x10 + i * 4), m[i]));
    ctx->f[0] = last;
    setReg64(ctx, 2, boxReg);
    retVoid(ctx);
}
} // namespace fn_0030f978

// ===== 0x30FA28 GetNearestVertex (was 0030fa28_GetNearestVertex.cpp) =====
// 0x30FA28 GetNearestVertex (obj, a1, out): idx = the halfword 0x310030(obj->+0x40, a1, 0, &idx) leaves (f12 = the float at 0x6B3DE4; a
// 0x40-byte stack frame), then copies the 12-byte vertex idx of obj->+0x40->+4 to out; returns out
#include "decomp_d.h"
namespace fn_0030fa28 {
PS2X_DECOMP(0x30FA28, GetNearestVertex, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t out64 = reg64(ctx, 6);
    ctx->f[12] = g.ldf(0x6B3DE4u);
    jal(rdram, ctx, runtime, 0x310030u, {g.ld32(obj + 0x40), arg(ctx, 1), 0u, frame.at(0)});
    const uint32_t index = g.ld16(frame.at(0));
    const uint32_t vertex = index * 12 + g.ld32(g.ld32(obj + 0x40) + 4);
    const uint64_t xy = g.ldu64(vertex);
    const uint32_t z = g.ld32(vertex + 8);
    g.stu64(out, xy);
    g.st32(out + 8, z);
    setReg64(ctx, 2, out64);
    retVoid(ctx);
}
} // namespace fn_0030fa28

// ===== 0x30FAA0 ReturnFalse30FAA0 (was 0030faa0_ReturnFalse30FAA0.cpp) =====
// 0x30FAA0 ReturnFalse30FAA0 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_0030faa0 {
PS2X_DECOMP(0x30FAA0, ReturnFalse30FAA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_0030faa0

// ===== 0x30FAA8 Forward30FAA8To2AA240 (was 0030faa8_Forward30FAA8To2AA240.cpp) =====
// 0x30FAA8 Forward30FAA8To2AA240 (...): calls 0x2AA240 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_0030faa8 {
PS2X_DECOMP(0x30FAA8, Forward30FAA8To2AA240, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2AA240u)), retVoid(ctx));
}
} // namespace fn_0030faa8

// ===== 0x30FAC8 GetUpdatedValue64 (was 0030fac8_GetUpdatedValue64.cpp) =====
// 0x30FAC8 GetUpdatedValue64 (obj): s = obj->+0x40; unless flag 2 of s->+0x94 is set, calls 0x30FE90(s) first; f0 = s->+0x64; v0 = 2
// (the flag) or the call's v0
#include "decomp_d.h"
namespace fn_0030fac8 {
PS2X_DECOMP(0x30FAC8, GetUpdatedValue64, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = g.ld32(arg(ctx, 0) + 0x40);
    const uint32_t flag = g.ld32(s + 0x94) & 2;
    uint32_t r = flag;
    if (flag == 0)
        r = jal(rdram, ctx, runtime, 0x30FE90u, {s});
    ctx->f[0] = g.ldf(s + 0x64);
    ret(ctx, r);
}
} // namespace fn_0030fac8

// ===== 0x30FB08 ForwardWithScale4C (was 0030fb08_ForwardWithScale4C.cpp) =====
// 0x30FB08 ForwardWithScale4C (obj): returns 0x30E3E0(obj->+0x40, x f12 = obj->+0x4C)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_0030fb08 {
PS2X_DECOMP(0x30FB08, ForwardWithScale4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[12] = g.ldf(obj + 0x4C);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x30E3E0u, {g.ld32(obj + 0x40)})), retVoid(ctx));
}
} // namespace fn_0030fb08

// ===== 0x30FB28 AllocGeometryBlock (was 0030fb28_AllocGeometryBlock.cpp) =====
// 0x30FB28 AllocGeometryBlock (a, b, c): one allocation (alloc hook at 0x7310D0, flags 0x30900) holding a 0xA0-byte header and five arrays laid out
// from the 16-bit counts: a 12-byte entries (16-aligned), a + 1 halves (16-aligned), c 12-byte entries, c + 1 halves, b 12-byte
// entries (each 4-aligned) and b halves; the header gets the size (+0), pointers to each (+8 .. +0x18, +4 = header end),
// the counts (+0x1C a, +0x1E c, +0x20 b), +0x90 = 1, +0x94 = 0; returns it (no check for a failed allocation)
#include "decomp_d.h"
namespace fn_0030fb28 {
PS2X_DECOMP(0x30FB28, AllocGeometryBlock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0) & 0xFFFF, b = arg(ctx, 1) & 0xFFFF, c = arg(ctx, 2) & 0xFFFF;
    const uint32_t offA = ((((a * 12 + 0xA0) & 0xFFFF) + 0xF) & 0xFFF0);
    const uint32_t offA2 = ((((offA + (a + 1) * 2) & 0xFFFF) + 0xF) & 0xFFF0);
    const uint32_t offC = (offA2 + c * 12) & 0xFFFC;
    const uint32_t offC2 = ((((offC + (c + 1) * 2) & 0xFFFF) + 3) & 0xFFFC);
    const uint32_t offB = (offC2 + b * 12) & 0xFFFC;
    const uint32_t size = (offB + b * 2) & 0xFFFF;
    jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {size, 0x30900u});
    const uint32_t p = reg(ctx, 2);
    g.st32(p, size);
    g.st32(p + 8, p + offA);
    g.st32(p + 0xC, p + offA2);
    g.st32(p + 0x10, p + offC);
    g.st32(p + 0x14, p + offC2);
    g.st32(p + 0x18, p + offB);
    g.st16(p + 0x1C, static_cast<uint16_t>(a));
    g.st16(p + 0x20, static_cast<uint16_t>(b));
    g.st16(p + 0x1E, static_cast<uint16_t>(c));
    g.st32(p + 4, p + 0xA0);
    g.st32(p + 0x90, 1);
    g.st32(p + 0x94, 0);
    retVoid(ctx); // v0: the allocation, as the hook returned it
}
} // namespace fn_0030fb28

// ===== 0x30FC68 PrepareMeshBounds (was 0030fc68_PrepareMeshBounds.cpp) =====
// 0x30FC68 PrepareMeshBounds (mesh): for each of the +0x20 edges (12 bytes each at +0x14; vertex numbers at +4 / +6, vertices of 12
// bytes at +4) stores 1 / length at the edge's +0 (the length itself when it is 0); starts the box +0x30 (max) / +0x40 (min) at vertex 0
// and grows it over the other +0x1C vertices (0x2B4390(box, v)); centre +0x50 = min + size / 2, radius +0x5C = the largest size / 2;
// then 0x2B4588(centre, centre, v) for every vertex; sets bit 0 of +0x94 (left in v0)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_0030fc68 {
PS2X_DECOMP(0x30FC68, PrepareMeshBounds, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t sp = reg(ctx, 29), mesh = arg(ctx, 0);
    const float zero = fbits(0), one = fbits(0x3F800000u), half = fbits(0x3F000000u);

    // edges: inverse lengths
    const uint32_t edgeCount = g.ld16(mesh + 0x20);
    for (uint32_t i = 0; i < edgeCount; i = (i + 1) & 0xFFFF)
    {
        const uint32_t edge = g.ld32(mesh + 0x14) + i * 12, verts = g.ld32(mesh + 4);
        const uint32_t a = verts + g.ld16(edge + 4) * 12, b = verts + g.ld16(edge + 6) * 12;
        const float dx = sub_s(g.ldf(a), g.ldf(b)), dy = sub_s(g.ldf(a + 4), g.ldf(b + 4)), dz = sub_s(g.ldf(a + 8), g.ldf(b + 8));
        const float length = sqrt_s(add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz)));
        g.stf(edge, length);
        if (!eq_s(length, zero))
            g.stf(edge, div_s(one, length));
        ctx->f[0] = length;
    }

    // the box starts at vertex 0 and grows over the rest
    const uint32_t first = g.ld32(mesh + 4);
    g.stu64(mesh + 0x40, g.ldu64(first));
    g.st32(mesh + 0x48, g.ld32(first + 8));
    const uint32_t first2 = g.ld32(mesh + 4);
    g.stu64(mesh + 0x30, g.ldu64(first2));
    g.st32(mesh + 0x38, g.ld32(first2 + 8));
    for (uint32_t i = 1; i < g.ld16(mesh + 0x1C); i = (i + 1) & 0xFFFF)
        jal(rdram, ctx, runtime, 0x2B4390u, {mesh + 0x30, g.ld32(mesh + 4) + i * 12});

    // centre and radius
    const float minX = g.ldf(mesh + 0x40), minY = g.ldf(mesh + 0x44), minZ = g.ldf(mesh + 0x48);
    const float sx = sub_s(g.ldf(mesh + 0x30), minX), sy = sub_s(g.ldf(mesh + 0x34), minY), sz = sub_s(g.ldf(mesh + 0x38), minZ);
    g.stf(sp, sx);
    g.stf(sp + 4, sy);
    g.stf(sp + 8, sz);
    const float hx = mul_s(sx, half);
    g.stf(mesh + 0x50, add_s(minX, hx));
    g.stf(mesh + 0x54, add_s(minY, mul_s(sy, half)));
    g.stf(mesh + 0x58, add_s(minZ, mul_s(sz, half)));
    g.stf(mesh + 0x5C, mul_s(max_s(sx, max_s(sy, sz)), half));
    ctx->f[0] = hx;
    for (uint32_t i = 0; i < g.ld16(mesh + 0x1C); i = (i + 1) & 0xFFFF)
        jal(rdram, ctx, runtime, 0x2B4588u, {mesh + 0x50, mesh + 0x50, g.ld32(mesh + 4) + i * 12});

    const uint32_t flags = g.ld32(mesh + 0x94) | 1;
    g.st32(mesh + 0x94, flags);
    ret(ctx, flags);
}
} // namespace fn_0030fc68

// ===== 0x30FE90 UpdateBodyMass (was 0030fe90_UpdateBodyMass.cpp) =====
// 0x30FE90 UpdateBodyMass (body): mass (+0x60), centre (+0x68) and inertia tensor from ComputeInertiaTensor; the tensor's frame (0x2B4030) to
// +0x74; picks the axis the game's table (0x21312300 >> (comparison bits)) gives for the negated +0x74 vector, builds
// that unit axis and turns it with 0x2931D0(&dir, &axis, 1, body+0x80); +0x64 = the sum of 0x310030(body, &dir, 0, &tmp;
// f12 = the value at 0x6B3DE8) along the axis and against it; sets flag 2 in +0x94 (returned)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_0030fe90 {
PS2X_DECOMP(0x30FE90, UpdateBodyMass, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t sp = reg(ctx, 29), body = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x311EC8u, {body, body + 0x68, sp, body + 0x60});
    jal(rdram, ctx, runtime, 0x2B4030u, {body + 0x74, sp});
    const float nx = neg_s(g.ldf(body + 0x74)), ny = neg_s(g.ldf(body + 0x78)), nz = neg_s(g.ldf(body + 0x7C));
    g.stf(sp + 0x30, nx);
    g.stf(sp + 0x34, ny);
    g.stf(sp + 0x38, nz);
    uint32_t bits = lt_s(ny, nx) ? 0x10 : 0;
    if (lt_s(nz, nx))
        bits |= 8;
    if (lt_s(nz, ny))
        bits |= 4;
    const uint32_t axis = static_cast<uint32_t>(static_cast<int32_t>(0x21312300) >> bits) & 3;
    const float one = fbits(0x3F800000u);
    for (uint32_t i = 0; i < 3; i++)
    {
        if (axis != i)
            g.st32(sp + 0x30 + i * 4, 0);
        else
            g.stf(sp + 0x30 + i * 4, one);
    }
    const uint32_t dir = sp + 0x40, tmp = sp + 0x50;
    jal(rdram, ctx, runtime, 0x2931D0u, {dir, sp + 0x30, 1, body + 0x80});
    const float step = g.ldf(0x6B3DE8u);
    ctx->f[12] = step;
    jal(rdram, ctx, runtime, 0x310030u, {body, dir, 0, tmp});
    const float along = ctx->f[0];
    {
        const float x = neg_s(g.ldf(sp + 0x30)), y = neg_s(g.ldf(sp + 0x34)), z = neg_s(g.ldf(sp + 0x38));
        g.stf(dir, x);
        g.stf(dir + 4, y);
        g.stf(dir + 8, z);
    }
    ctx->f[12] = step;
    jal(rdram, ctx, runtime, 0x310030u, {body, dir, 0, tmp});
    const uint32_t flags = g.ld32(body + 0x94) | 2;
    g.stf(body + 0x64, add_s(along, ctx->f[0]));
    g.st32(body + 0x94, flags);
    ret(ctx, flags);
}
} // namespace fn_0030fe90

// ===== 0x310030 FindSupportVertex (was 00310030_FindSupportVertex.cpp) =====
// 0x310030 FindSupportVertex (mesh, dir, start, &best; f12 = good enough): hill-climbs the mesh's vertices (+4, 12 bytes each; +0x1C of them) for the
// largest dot product with dir: from start (0 when out of range) steps to the best neighbour (vertex adjacency offsets +8,
// edge list +0x18, edges +0x14 with the other vertex at +6, skipping the vertex it came from) until nothing improves, the
// dot passes f12 or count + 2 steps are done; *best = the vertex; f0 = its dot
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00310030 {
PS2X_DECOMP(0x310030, FindSupportVertex, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mesh = arg(ctx, 0), dir = arg(ctx, 1), bestOut = arg(ctx, 3);
    const float enough = ctx->f[12];
    const uint32_t count = g.ld16(mesh + 0x1C), verts = g.ld32(mesh + 4);
    const uint32_t start = arg(ctx, 2) & 0xFFFF;
    uint32_t best = start < count ? start : 0;
    auto dot = [&](uint32_t vi) {
        const uint32_t v = vi * 12 + verts;
        const float x = mul_s(g.ldf(dir), g.ldf(v)), y = mul_s(g.ldf(dir + 4), g.ldf(v + 4)), z = mul_s(g.ldf(dir + 8), g.ldf(v + 8));
        return add_s(add_s(x, y), z);
    };
    float bestDot = dot(best);
    const uint32_t steps = (count + 2) & 0xFFFF;
    uint64_t v0 = count + 2; // what the game leaves in v0
    if (steps != 0 && steps != best && !lt_s(enough, bestDot))
    {
        const uint32_t adj = g.ld32(mesh + 8);
        uint32_t at = steps; // (the game starts "the vertex it came from" at the step count)
        for (uint32_t step = 0;;)
        {
            const uint32_t from = at;
            at = best;
            const uint32_t n = (g.ld16(adj + at * 2 + 2) - g.ld16(adj + at * 2)) & 0xFFFF;
            if (n != 0)
            {
                const uint32_t list = g.ld32(mesh + 0x18), edges = g.ld32(mesh + 0x14);
                const uint32_t first = g.ld16(g.ld32(mesh + 8) + at * 2);
                for (uint32_t k = 0; k < n; k = (k + 1) & 0xFFFF)
                {
                    const uint32_t other = g.ld16(edges + g.ld16(list + (first + k) * 2) * 12 + 6);
                    if (other == from)
                        continue;
                    const float d = dot(other);
                    if (lt_s(bestDot, d))
                    {
                        bestDot = d;
                        best = other;
                    }
                }
            }
            step = (step + 1) & 0xFFFF;
            if (step >= steps)
            {
                v0 = 0;
                break;
            }
            v0 = 1;
            if (at == best || lt_s(enough, bestDot))
                break;
        }
    }
    g.st16(bestOut, static_cast<uint16_t>(best));
    ctx->f[0] = bestDot;
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
} // namespace fn_00310030

// ===== 0x3101E8 ReleaseRefCounted (was 003101e8_ReleaseRefCounted.cpp) =====
// 0x3101E8 ReleaseRefCounted (obj): drops one use (+0x90) and frees obj with the free hook at 0x7310D4 when none are left; returns 1 (0 for
// no obj)
#include "decomp_d.h"
namespace fn_003101e8 {
PS2X_DECOMP(0x3101E8, ReleaseRefCounted, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t uses = g.ld32(obj + 0x90) - 1;
    g.st32(obj + 0x90, uses);
    if (uses == 0)
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u));
    ret(ctx, 1);
}
} // namespace fn_003101e8

// ===== 0x310228 GetCapsuleBounds (was 00310228_GetCapsuleBounds.cpp) =====
// 0x310228 GetCapsuleBounds (object, matrix, oriented, box): the box round a capsule (radius +0x40, half length +0x44, margin
// +0x4C): without a matrix (h, h, r) about the origin; with one but not oriented a cube of sqrt(h*h + r*r); oriented,
// per axis sqrt|1 - at*at| * h + |at| * r (at = the matrix's +0x20 row); the margin is added and the box is centred on
// the matrix's position (+0x30), or on 0 without one; returns box (the sqrt.s here are the raw "c1" words the
// disassembler shows)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00310228 {
PS2X_DECOMP(0x310228, GetCapsuleBounds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t boxReg = reg64(ctx, 7);
    const uint32_t object = arg(ctx, 0), matrix = arg(ctx, 1), oriented = arg(ctx, 2), box = arg(ctx, 3);
    const float margin = g.ldf(object + 0x4C), r = g.ldf(object + 0x40), h = g.ldf(object + 0x44);
    float e[3];
    if (matrix == 0)
    {
        e[0] = h;
        e[1] = h;
        e[2] = r;
    }
    else if (oriented == 0)
    {
        const float s = sqrt_s(add_s(mul_s(h, h), mul_s(r, r)));
        e[0] = e[1] = e[2] = s;
    }
    else
    {
        // the at row, copied first (12 bytes, unaligned)
        const uint64_t xy = g.ldu64(matrix + 0x20);
        const uint32_t zBits = g.ld32(matrix + 0x28);
        float at[3];
        std::memcpy(at, &xy, 8);
        std::memcpy(&at[2], &zBits, 4);
        for (int i = 0; i < 3; ++i)
            e[i] = add_s(mul_s(sqrt_s(abs_s(sub_s(1.0f, mul_s(at[i], at[i])))), h), mul_s(abs_s(at[i]), r));
    }
    for (int i = 0; i < 3; ++i)
        e[i] = add_s(e[i], margin);
    float f0;
    if (matrix != 0)
    {
        for (uint32_t i = 0; i < 3; ++i)
            g.stf(box + i * 4, add_s(g.ldf(matrix + 0x30 + i * 4), e[i]));
        for (uint32_t i = 0; i < 3; ++i)
        {
            const float v = sub_s(g.ldf(matrix + 0x30 + i * 4), e[i]);
            g.stf(box + 0x10 + i * 4, v);
            if (i == 1)
                f0 = v;
        }
    }
    else
    {
        uint64_t xy;
        std::memcpy(&xy, e, 8);
        g.stu64(box, xy);
        g.stf(box + 8, e[2]);
        for (uint32_t i = 0; i < 3; ++i)
            g.stf(box + 0x10 + i * 4, neg_s(e[i]));
        f0 = neg_s(e[0]);
    }
    ctx->f[0] = f0;
    setReg64(ctx, 2, boxReg);
    retVoid(ctx);
}
} // namespace fn_00310228

// ===== 0x3103D8 CylinderSupport (was 003103d8_CylinderSupport.cpp) =====
// 0x3103D8 CylinderSupport (cyl, flip, dir, out): the support feature of a cylinder (half height +0x40, radius +0x44) in direction
// dir: |dir.z| above [gp-0x7CBC]: out = (0, 0, +-1) and the 8 corner points of the end cap (into out->+0x50, two layouts picked by flip,
// which counts inverted when dir.z < 0; k = [gp-0x7CB8] * radius), out->+0x54 = 8, out->+0xC = +-height; else the rim point(s): the xy of
// dir made unit (0x2B4830) times the radius, at +-height for one point (|dir.z| above [gp-0x7CB4]) or both for two, into out->+0x10 (with
// out->+0x50 pointing there), out->+0x54 = 1 / 2, out = dir and out->+0xC = dot(first point, dir) (left in f0); returns out
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_003103d8 {
PS2X_DECOMP(0x3103D8, CylinderSupport, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), cyl = arg(ctx, 0), dir = arg(ctx, 2), out = arg(ctx, 3), gp = reg(ctx, 28);
    bool flip = reg64(ctx, 5) != 0;
    const float zero = fbits(0);
    g.stf(sp + 0x60, ctx->f[20]);
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t w = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        g.stu64(to, w);
        g.st32(to + 8, z);
    };
    const auto finish = [&](float f0) {
        ctx->f[0] = f0;
        ctx->f[20] = g.ldf(sp + 0x60);
        ret(ctx, out);
    };
    // dot(p, out) in the game's order
    const auto dotOut = [&](uint32_t p) {
        return add_s(add_s(mul_s(g.ldf(p), g.ldf(out)), mul_s(g.ldf(p + 4), g.ldf(out + 4))), mul_s(g.ldf(p + 8), g.ldf(out + 8)));
    };

    // up = (0, 0, 1); the direction on the stack
    g.st32(sp + 0x10, 0);
    g.stf(sp + 0x18, fbits(0x3F800000u));
    g.st32(sp + 0x14, 0);
    copy12(sp, dir);
    ctx->f[20] = g.ldf(sp + 8); // dir.z, kept in f20 over the calls

    if (lt_s(g.ldf(gp - 0x7CBC), abs_s(ctx->f[20])))
    {
        // along the axis: the cap
        copy12(out, sp + 0x10);
        float h = g.ldf(cyl + 0x40);
        if (lt_s(ctx->f[20], zero))
        {
            g.stf(out, neg_s(g.ldf(out)));
            g.stf(out + 4, neg_s(g.ldf(out + 4)));
            g.stf(out + 8, neg_s(g.ldf(out + 8)));
            flip = !flip;
            h = neg_s(g.ldf(cyl + 0x40));
        }
        const float r = g.ldf(cyl + 0x44), k = mul_s(r, g.ldf(gp - 0x7CB8));
        const uint32_t p = g.ld32(out + 0x50);
        float f0;
        // eight (x, y, h) points round the rim: a / b are the layouts the game uses for the two windings
        static const int8_t a[8][2] = {{0, 1}, {2, 2}, {1, 0}, {2, -2}, {0, -1}, {-2, -2}, {-1, 0}, {-2, 2}};
        static const int8_t b[8][2] = {{0, 1}, {-2, 2}, {-1, 0}, {-2, -2}, {0, -1}, {2, -2}, {1, 0}, {2, 2}};
        const auto& layout = flip ? b : a;
        for (uint32_t i = 0; i < 8; i++)
        {
            // 1 = r, 2 = k (the 45-degree points), negated by the sign
            const auto pick = [&](int v) { return v == 0 ? zero : v == 1 ? r : v == -1 ? neg_s(r) : v == 2 ? k : neg_s(k); };
            g.stf(p + i * 0x10, pick(layout[i][0]));
            g.stf(p + i * 0x10 + 4, pick(layout[i][1]));
            g.stf(p + i * 0x10 + 8, h);
        }
        f0 = flip ? neg_s(k) : neg_s(r);
        g.stf(out + 0xC, h);
        g.st16(out + 0x54, 8);
        return finish(f0);
    }

    const bool one = lt_s(g.ldf(gp - 0x7CB4), abs_s(ctx->f[20]));
    // the rim direction: the xy of dir made unit, times the radius
    g.st32(sp + 8, 0);
    jal(rdram, ctx, runtime, 0x2B4830u, {sp, sp});
    const float r = g.ldf(cyl + 0x44);
    g.stf(sp, mul_s(g.ldf(sp), r));
    g.stf(sp + 4, mul_s(g.ldf(sp + 4), r));
    g.st32(out + 0x50, out + 0x10);
    if (one)
    {
        // one point, at the end the direction leans to
        const float h = g.ldf(cyl + 0x40);
        g.stf(sp + 8, h);
        if (lt_s(ctx->f[20], zero))
            g.stf(sp + 8, neg_s(h));
        copy12(out + 0x10, sp);
        g.st16(out + 0x54, 1);
        copy12(out, dir);
        const float d = dotOut(g.ld32(out + 0x50));
        g.stf(out + 0xC, d);
        return finish(d);
    }
    // two points, top and bottom
    g.stf(sp + 8, g.ldf(cyl + 0x40));
    copy12(out + 0x10, sp);
    const uint32_t points = g.ld32(out + 0x50);
    g.stf(sp + 8, neg_s(g.ldf(cyl + 0x40)));
    copy12(points + 0x10, sp);
    g.st16(out + 0x54, 2);
    copy12(out, dir);
    const float d = dotOut(sp);
    g.stf(out + 0xC, d);
    finish(d);
}
} // namespace fn_003103d8

// ===== 0x310750 SweepPointVsCapsule (was 00310750_SweepPointVsCapsule.cpp) =====
// 0x310750 SweepPointVsCapsule (obj, from, to, hit): moves a point from `from` toward `to` against obj's volume (half height +0x40,
// radius +0x44, +0x4C the extra radius of the rounded ends) for at most 4 steps. It classifies the point against the
// cylinder (bit 0: between the end planes, bit 1: inside the radius), then tests the side (0x2AA350 / 0x2AA550) and the
// end caps (0x2AA858), keeping the nearest hit as a fraction num / den at sp+0x60. On a hit, hit +0 = obj, +0x1C the
// summed fraction, +4 the point and +0x10 the surface normal (some normalised through 0x2AA760); returns 1, or 0 when
// nothing is hit. Float code is kept at register level (exact order and the f12-f13 the callees see)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00310750 {
PS2X_DECOMP(0x310750, SweepPointVsCapsule, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), hit = arg(ctx, 3);
    float *const f = ctx->f;
    float saved[9]; // f20-f28 are callee-saved
    for (int k = 0; k < 9; ++k)
        saved[k] = f[20 + k];
    const Frame frame(ctx, 0x180);
    // the frame: +0 pos, +0x10 to, +0x20 delta, +0x30 normal, +0x40 a copy of 0x6B1080, +0x50 scratch (+0x58 cap z),
    // +0x60 the best hit (num, den), +0x70 / +0x80 / +0x90 / +0xA0 the candidates
    const uint32_t sp = frame.at(0), pos = sp, end = sp + 0x10, delta = sp + 0x20, normal = sp + 0x30;
    const uint32_t axis = sp + 0x40, scratch = sp + 0x50, best = sp + 0x60;
    auto copy12 = [&](uint32_t dst, uint32_t src) { g.st64(dst, g.ld64(src)); g.st32(dst + 8, g.ld32(src + 8)); };
    auto copy8 = [&](uint32_t dst, uint32_t src) { g.st64(dst, g.ld64(src)); };
    uint32_t state = 0;  // s1: bit 0 between the end planes, bit 1 inside the radius
    int32_t found = 0;   // s0: the best hit's result (> 0: there is one)
    int32_t r = 0;       // a callee's v0
    uint32_t steps = 4;  // s6
    uint32_t capOk = 0;  // v1 of the side test
    copy12(axis, 0x6B1080u);
    jal(rdram, ctx, runtime, 0x3124F4u, {scratch, 0, 0xC}); // memset(scratch, 0, 12)
    f[23] = g.ldf(obj + 0x44);
    f[25] = g.ldf(obj + 0x4C);
    f[24] = g.ldf(obj + 0x40);
    copy12(pos, from);
    f[26] = add_s(f[23], f[25]);
    copy12(end, to);
    f[0] = g.ldf(end + 0);
    f[2] = g.ldf(pos + 0);
    f[1] = g.ldf(end + 4);
    f[0] = sub_s(f[0], f[2]);
    f[3] = g.ldf(pos + 4);
    f[4] = g.ldf(end + 8);
    f[2] = g.ldf(pos + 8);
    f[1] = sub_s(f[1], f[3]);
    g.stf(delta + 0, f[0]);
    f[4] = sub_s(f[4], f[2]);
    g.stf(delta + 4, f[1]);
    f[0] = 0.0f;
    g.stf(delta + 8, f[4]);
    // f28: the sign of delta z (0 when it is 0, -1 when it is not >= 0)
    f[28] = f[0];
    if (!le_s(f[0], f[4]))
        f[28] = -1.0f;
    else if (lt_s(f[0], f[4]))
        f[28] = 1.0f;
    f[0] = neg_s(f[24]);
    // f22: which end plane the point is beyond (-1 / +1), or 0 between them (state bit 0)
    f[1] = g.ldf(pos + 8);
    if (le_s(f[1], f[0]))
    {
        f[22] = -1.0f;
        f[0] = g.ldf(pos + 0);
    }
    else
    {
        f[0] = g.ldf(pos + 0);
        if (le_s(f[24], f[1]))
            f[22] = 1.0f;
        else
        {
            f[22] = 0.0f;
            state = 1;
        }
    }
    f[2] = mul_s(f[23], f[23]);
    f[1] = g.ldf(pos + 4);
    f[0] = mul_s(f[0], f[0]);
    f[1] = mul_s(f[1], f[1]);
    f[20] = add_s(f[0], f[1]); // the squared distance from the axis
    if (lt_s(f[20], f[2]))
        state |= 2;
    g.st32(hit + 0x1C, 0);
    g.st32(hit + 0, obj);
    f[21] = g.ldf(hit + 0x1C);
    f[27] = 1.0f;

    step:
    f[0] = mul_s(f[22], f[24]);
    g.stf(scratch + 8, f[0]);
    if (state & 2)
        goto insideRadius;
    if (state != 0)
    {
        f[0] = mul_s(f[26], f[26]);
        goto beside;
    }
    // outside the radius and beyond an end plane: the rounded rim (0x2AA550) and the side
    if (lt_s(f[21], f[25]))
    {
        f[12] = f[23];
        f[13] = f[25];
        found = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA550u, {best, pos, delta, scratch, axis}));
    }
    else
        found = 0;
    if (found > 0)
    {
        f[0] = g.ldf(best);
        if (eq_s(f[0], f[21])) // touching already: the normal from the axis out to the point
        {
            f[0] = rsqrt_s(f[27], f[20]);
            f[0] = mul_s(f[23], f[0]);
            f[3] = g.ldf(pos + 4);
            f[2] = g.ldf(pos + 0);
            f[4] = mul_s(f[3], f[0]);
            f[0] = mul_s(f[2], f[0]);
            g.stf(scratch + 4, f[4]);
            g.stf(scratch + 0, f[0]);
            f[2] = sub_s(f[2], f[0]);
            f[1] = g.ldf(pos + 8);
            f[3] = sub_s(f[3], f[4]);
            f[0] = g.ldf(scratch + 8);
            g.stf(normal + 0, f[2]);
            f[1] = sub_s(f[1], f[0]);
            g.stf(normal + 4, f[3]);
            g.stf(normal + 8, f[1]);
            f[12] = 0.0f;
            jal(rdram, ctx, runtime, 0x2AA760u, {normal, normal, axis});
            goto hitDone;
        }
    }
    f[12] = f[23];
    r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA350u, {sp + 0x70, pos, delta, scratch, axis, 0, 1}));
    if (r > 0)
    {
        f[1] = g.ldf(best);
        bool take = found <= 0;
        if (!take)
        {
            f[3] = g.ldf(sp + 0x74);
            f[0] = g.ldf(sp + 0x70);
            f[2] = g.ldf(best + 4);
            f[1] = mul_s(f[1], f[3]);
            f[0] = mul_s(f[0], f[2]);
            take = le_s(f[0], f[1]); // nearer: 0x70/0x74 <= best (cross-multiplied)
        }
        if (take)
        {
            copy8(best, sp + 0x70);
            found = r;
            state = 2;
        }
    }
    f[0] = mul_s(f[28], f[22]);
    if (lt_s(f[0], f[21])) // moving toward the end plane it is beyond: the cap
    {
        f[12] = f[22];
        f[13] = f[24];
        r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA858u, {sp + 0x80, pos, delta, 2}));
        if (r > 0)
        {
            f[1] = g.ldf(best);
            bool take = found <= 0;
            if (!take)
            {
                f[3] = g.ldf(sp + 0x84);
                f[0] = g.ldf(sp + 0x80);
                f[2] = g.ldf(best + 4);
                f[1] = mul_s(f[1], f[3]);
                f[0] = mul_s(f[0], f[2]);
                take = le_s(f[0], f[1]);
            }
            if (take)
            {
                f[22] = 0.0f;
                found = r;
                copy8(best, sp + 0x80);
                state = 1;
            }
        }
    }
    if (found <= 0)
    {
        ret(ctx, 0);
        goto out;
    }
    f[2] = g.ldf(best);
    if (state != 0)
        goto advance;
    // hit the rounded rim: move there, the normal from the rim circle out to the point, over the rim radius
    f[1] = g.ldf(best + 4);
    f[0] = g.ldf(hit + 0x1C);
    f[6] = div_s(f[2], f[1]);
    f[0] = add_s(f[0], f[6]);
    g.stf(hit + 0x1C, f[0]);
    f[1] = g.ldf(delta + 0);
    f[5] = g.ldf(delta + 4);
    f[1] = mul_s(f[1], f[6]);
    f[0] = g.ldf(delta + 8);
    f[5] = mul_s(f[5], f[6]);
    f[3] = g.ldf(pos + 0);
    f[0] = mul_s(f[0], f[6]);
    f[2] = g.ldf(pos + 4);
    f[4] = g.ldf(pos + 8);
    f[3] = add_s(f[3], f[1]);
    f[2] = add_s(f[2], f[5]);
    f[4] = add_s(f[4], f[0]);
    g.stf(pos + 0, f[3]);
    g.stf(pos + 4, f[2]);
    g.stf(pos + 8, f[4]);
    f[0] = mul_s(f[3], f[3]);
    f[1] = mul_s(f[2], f[2]);
    f[0] = add_s(f[0], f[1]);
    f[0] = rsqrt_s(f[27], f[0]);
    f[0] = mul_s(f[23], f[0]);
    f[5] = mul_s(f[2], f[0]);
    f[0] = mul_s(f[3], f[0]);
    g.stf(scratch + 4, f[5]);
    g.stf(scratch + 0, f[0]);
    f[3] = sub_s(f[3], f[0]);
    f[1] = g.ldf(scratch + 8);
    f[2] = sub_s(f[2], f[5]);
    f[4] = sub_s(f[4], f[1]);
    f[0] = div_s(f[27], f[25]);
    f[4] = mul_s(f[4], f[0]);
    f[3] = mul_s(f[3], f[0]);
    f[2] = mul_s(f[2], f[0]);
    g.stf(normal + 8, f[4]);
    g.stf(normal + 0, f[3]);
    g.stf(normal + 4, f[2]);
    goto hitDone;

    beside: // between the end planes, outside the radius (f0 = (radius + rim)^2)
    if (le_s(f[20], f[0]))
    {
        // within the rim radius already: the normal is the point flattened onto z = 0, normalised
        copy12(normal, pos);
        g.st32(normal + 8, 0);
        f[12] = g.ldf(normal + 8);
        jal(rdram, ctx, runtime, 0x2AA760u, {normal, normal, axis});
        goto hitDone;
    }
    f[12] = f[26];
    r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA350u, {best, pos, delta, scratch, axis, 0, 0}));
    // PS2RECOMP-QUIRK: bltz tests only the low 32 bits of v0 in PS2Recomp (all 64 on the PS2); same for a sign-extended v0
    if (r < 0)
        goto miss;
    f[7] = g.ldf(pos + 8);
    capOk = 1;
    f[4] = g.ldf(delta + 8);
    f[0] = mul_s(f[28], f[7]);
    f[3] = mul_s(f[28], f[4]);
    f[1] = sub_s(f[24], f[0]);
    g.stf(sp + 0x94, f[3]);
    if (!le_s(f[1], f[3]))
        capOk = 0;
    g.stf(sp + 0x90, f[1]); // the distance to the end plane it moves toward, over its z speed
    f[5] = g.ldf(best);
    if (r > 0)
    {
        f[2] = g.ldf(best + 4);
        bool side = true;
        if (static_cast<int32_t>(capOk) > 0)
        {
            f[1] = mul_s(f[1], f[2]);
            f[0] = mul_s(f[5], f[3]);
            side = le_s(f[0], f[1]); // the side is reached before the end plane
        }
        if (side) // hit the side: move there, the normal is the point flattened, over the radius + rim
        {
            f[6] = div_s(f[5], f[2]);
            f[0] = g.ldf(hit + 0x1C);
            f[0] = add_s(f[0], f[6]);
            g.stf(hit + 0x1C, f[0]);
            f[2] = g.ldf(delta + 0);
            f[3] = g.ldf(delta + 4);
            f[4] = mul_s(f[4], f[6]);
            f[2] = mul_s(f[2], f[6]);
            f[1] = g.ldf(pos + 0);
            f[3] = mul_s(f[3], f[6]);
            f[0] = g.ldf(pos + 4);
            f[4] = add_s(f[7], f[4]);
            f[1] = add_s(f[1], f[2]);
            f[0] = add_s(f[0], f[3]);
            g.stf(pos + 8, f[4]);
            g.stf(pos + 0, f[1]);
            g.stf(pos + 4, f[0]);
            copy12(normal, pos);
            f[2] = div_s(f[27], f[26]);
            f[0] = g.ldf(normal + 0);
            f[1] = g.ldf(normal + 4);
            f[0] = mul_s(f[0], f[2]);
            g.stf(normal + 8, f[21]);
            f[1] = mul_s(f[1], f[2]);
            g.stf(normal + 0, f[0]);
            g.stf(normal + 4, f[1]);
            goto hitDone;
        }
    }
    f[22] = f[28];
    if (static_cast<int32_t>(capOk) <= 0)
        goto miss;
    copy8(best, sp + 0x90); // it leaves through the end plane first: step there and go on
    state = 0;
    goto advanceBest;

    insideRadius:
    f[1] = g.ldf(pos + 8);
    if (state != 2)
        goto inside;
    // inside the radius, beyond an end plane: the cap (0x2AA858), then the side from inside
    f[13] = add_s(f[24], f[25]);
    f[12] = f[22];
    found = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA858u, {best, pos, delta, 2}));
    // PS2RECOMP-QUIRK: bltz tests only the low 32 bits of v0 in PS2Recomp (all 64 on the PS2); same for a sign-extended v0
    if (found < 0)
        goto miss;
    f[0] = g.ldf(best);
    if (found > 0 && eq_s(f[0], f[21])) // on the cap already: the normal is its axis direction
    {
        g.stf(normal + 8, f[22]);
        goto flatNormal;
    }
    f[12] = f[23];
    r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA350u, {sp + 0xA0, pos, delta, scratch, axis, 1, 1}));
    if (r > 0)
    {
        f[1] = g.ldf(best);
        bool take = found <= 0;
        if (!take)
        {
            f[3] = g.ldf(sp + 0xA4);
            f[0] = g.ldf(sp + 0xA0);
            f[2] = g.ldf(best + 4);
            f[1] = mul_s(f[1], f[3]);
            f[0] = mul_s(f[0], f[2]);
            take = le_s(f[0], f[1]);
        }
        if (take)
        {
            copy8(best, sp + 0xA0);
            state = 0;
        }
    }
    f[2] = g.ldf(best);
    if (state == 0)
        goto advanceBest;
    // hit the cap: move there, the normal is (0, 0, f22)
    f[0] = g.ldf(best + 4);
    f[1] = g.ldf(hit + 0x1C);
    f[6] = div_s(f[2], f[0]);
    g.stf(normal + 0, f[21]);
    g.stf(normal + 8, f[22]);
    g.stf(normal + 4, f[21]);
    f[1] = add_s(f[1], f[6]);
    g.stf(hit + 0x1C, f[1]);
    f[4] = g.ldf(delta + 0);
    f[5] = g.ldf(delta + 4);
    f[4] = mul_s(f[4], f[6]);
    f[3] = g.ldf(delta + 8);
    f[5] = mul_s(f[5], f[6]);
    f[2] = g.ldf(pos + 0);
    f[3] = mul_s(f[3], f[6]);
    f[0] = g.ldf(pos + 4);
    f[1] = g.ldf(pos + 8);
    f[2] = add_s(f[2], f[4]);
    f[0] = add_s(f[0], f[5]);
    f[1] = add_s(f[1], f[3]);
    g.stf(pos + 0, f[2]);
    g.stf(pos + 4, f[0]);
    g.stf(pos + 8, f[1]);
    goto hitDone;

    inside: // inside the volume: pick the normal by which is nearer, the side or an end
    f[0] = mul_s(f[1], f[1]);
    if (lt_s(f[20], f[0]))
    {
        g.stf(normal + 8, f[21]);
        g.stf(normal + 4, f[21]);
        g.stf(normal + 0, f[21]);
        if (lt_s(f[1], f[21]))
        {
            f[0] = -1.0f;
            g.stf(normal + 8, f[0]);
        }
        else
            g.stf(normal + 8, f[27]);
        goto hitDone;
    }
    copy12(normal, pos);
    f[12] = f[21];
    g.st32(normal + 8, 0);
    jal(rdram, ctx, runtime, 0x2AA760u, {normal, normal, axis});
    goto hitDone;

    flatNormal:
    g.st32(normal + 4, 0);
    g.st32(normal + 0, 0);
    goto hitDone;

    advanceBest:
    f[2] = g.ldf(best);
    advance: // step to the best hit (f2 = its num) and go round again from there
    f[1] = g.ldf(best + 4);
    f[0] = g.ldf(hit + 0x1C);
    f[6] = div_s(f[2], f[1]);
    f[0] = add_s(f[0], f[6]);
    g.stf(hit + 0x1C, f[0]);
    f[1] = g.ldf(delta + 0);
    f[2] = g.ldf(delta + 4);
    f[1] = mul_s(f[1], f[6]);
    f[0] = g.ldf(delta + 8);
    f[2] = mul_s(f[2], f[6]);
    f[4] = g.ldf(pos + 0);
    f[0] = mul_s(f[0], f[6]);
    f[3] = g.ldf(pos + 4);
    f[5] = g.ldf(pos + 8);
    f[4] = add_s(f[4], f[1]);
    f[3] = add_s(f[3], f[2]);
    f[5] = add_s(f[5], f[0]);
    g.stf(pos + 0, f[4]);
    g.stf(pos + 4, f[3]);
    g.stf(pos + 8, f[5]);
    f[1] = g.ldf(end + 0);
    f[2] = g.ldf(end + 4);
    f[1] = sub_s(f[1], f[4]);
    f[0] = g.ldf(end + 8);
    f[2] = sub_s(f[2], f[3]);
    f[0] = sub_s(f[0], f[5]);
    g.stf(delta + 0, f[1]);
    g.stf(delta + 4, f[2]);
    g.stf(delta + 8, f[0]);
    f[4] = mul_s(f[4], f[4]);
    f[3] = mul_s(f[3], f[3]);
    --steps;
    f[20] = add_s(f[4], f[3]);
    if (steps != 0)
        goto step;
    miss:
    ret(ctx, 0);
    goto out;

    hitDone:
    copy12(hit + 4, pos);
    copy12(hit + 0x10, normal);
    ret(ctx, 1);
    out:
    for (int k = 0; k < 9; ++k)
        f[20 + k] = saved[k];
}
} // namespace fn_00310750

// ===== 0x310F88 ReturnTrue310F88 (was 00310f88_ReturnTrue310F88.cpp) =====
// 0x310F88 ReturnTrue310F88 (): an empty handler: returns 1
#include "decomp_d.h"
namespace fn_00310f88 {
PS2X_DECOMP(0x310F88, ReturnTrue310F88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 1);
}
} // namespace fn_00310f88

// ===== 0x310F90 Init6B1028WithXY (was 00310f90_Init6B1028WithXY.cpp) =====
// 0x310F90 Init6B1028WithXY (obj, x f12, y f13): 0x2AA1C8(obj, 0x6B1028), then the two floats into obj
// (f12 at +0x44, f13 at +0x40); returns obj
#include "decomp_d.h"
namespace fn_00310f90 {
PS2X_DECOMP(0x310F90, Init6B1028WithXY, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float f12 = ctx->f[12], f13 = ctx->f[13];
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6B1028u});
    g.stf(obj + 0x44, f12);
    g.stf(obj + 0x40, f13);
    ret(ctx, obj);
}
} // namespace fn_00310f90

// ===== 0x310FE0 GetFloat44_310FE0 (was 00310fe0_GetFloat44_310FE0.cpp) =====
// 0x310FE0 GetFloat44_310FE0(obj): the float at +0x44 of the object (in f0).
#include "ps2x_decomp.h"
namespace fn_00310fe0 {
PS2X_DECOMP(0x310FE0, GetFloat44_310FE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x44);
    retVoid(ctx);
}
} // namespace fn_00310fe0

// ===== 0x310FE8 GetFloatField40 (was 00310fe8_GetFloatField40.cpp) =====
// 0x310FE8 GetFloatField40 (obj): f0 = obj->+0x40 (a float), v0 untouched
#include "decomp_d.h"
namespace fn_00310fe8 {
PS2X_DECOMP(0x310FE8, GetFloatField40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ctx->f[0] = g.ldf(arg(ctx, 0) + 0x40);
    retVoid(ctx);
}
} // namespace fn_00310fe8

// ===== 0x310FF0 GetRadialBounds (was 00310ff0_GetRadialBounds.cpp) =====
// 0x310FF0 GetRadialBounds (obj, v): v.xyz = 0 (x, z, y order), v.w = sqrt(obj->+0x44^2 + obj->+0x40^2) + obj->+0x4C; returns v,
// f0 = v.w
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00310ff0 {
PS2X_DECOMP(0x310FF0, GetRadialBounds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    g.stf(v + 0, 0.0f);
    g.stf(v + 8, 0.0f);
    g.stf(v + 4, 0.0f);
    const float b = g.ldf(obj + 0x44), a = g.ldf(obj + 0x40);
    const float len = sqrt_s(add_s(mul_s(b, b), mul_s(a, a)));
    ctx->f[0] = add_s(len, g.ldf(obj + 0x4C));
    g.stf(v + 0xC, ctx->f[0]);
    ret(ctx, v);
}
} // namespace fn_00310ff0

// ===== 0x311030 BuildCurveTerms (was 00311030_BuildCurveTerms.cpp) =====
// 0x311030 BuildCurveTerms (src, out, zero): zero's three floats = 0; out +0xC, +0x10, +0x14 = 0 and +0x18 = 1; with a = src+0x40 +
// src+0x4C and b = src+0x44 + src+0x4C: out+8 = b*b/2 and out+0, +4 = (3b*b + 8a*2a) * (gp-0x7CAC); f0 = b*b*(gp-0x7CB0)*2a
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00311030 {
PS2X_DECOMP(0x311030, BuildCurveTerms, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), out = arg(ctx, 1), zero = arg(ctx, 2), gp = reg(ctx, 28);
    const float z = fbits(0);
    g.stf(zero, z);
    g.stf(zero + 8, z);
    g.stf(zero + 4, z);
    g.stf(out + 0xC, z);
    g.stf(out + 0x14, z);
    g.stf(out + 0x18, fbits(0x3F800000u));
    g.stf(out + 0x10, z);
    const float b = add_s(g.ldf(src + 0x44), g.ldf(src + 0x4C));
    const float a2 = [&] { const float a = add_s(g.ldf(src + 0x40), g.ldf(src + 0x4C)); return add_s(a, a); }();
    const float k1 = g.ldf(gp - 0x7CB0), k2 = g.ldf(gp - 0x7CAC);
    const float b3b = mul_s(b, mul_s(b, fbits(0x40400000u)));   // 3b * b
    const float a8a = mul_s(a2, mul_s(a2, fbits(0x40800000u))); // 2a * 4 * 2a
    const float bkb = mul_s(b, mul_s(b, k1));
    g.stf(out + 8, mul_s(mul_s(b, b), fbits(0x3F000000u)));
    const float r = mul_s(add_s(b3b, a8a), k2);
    g.stf(out + 4, r);
    g.stf(out, r);
    ctx->f[0] = mul_s(bkb, a2);
    retVoid(ctx);
}
} // namespace fn_00311030

// ===== 0x3110D0 CylinderSupportPoint (was 003110d0_CylinderSupportPoint.cpp) =====
// 0x3110D0 CylinderSupportPoint (obj, dir, out): the point of obj's cylinder (radius +0x44, half height +0x40) farthest along dir: (0, 0, +-h) when
// dir is nearly vertical (|z| > gp-0x7CA8); else the normalised (x, y) (0x2B4830) times the radius with z = +-h, or z = 0
// when |z| is within gp-0x7CA4 (then all three are scaled); returns out
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_003110d0 {
PS2X_DECOMP(0x3110D0, CylinderSupportPoint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), dir = arg(ctx, 1), out = arg(ctx, 2), gp = reg(ctx, 28);
    const uint64_t out64 = reg64(ctx, 6);
    g.stu64(sp, g.ldu64(dir));
    g.st32(sp + 8, g.ld32(dir + 8));
    const float z = g.ldf(sp + 8);
    if (!le_s(abs_s(z), g.ldf(gp - 0x7CA8)))
    {
        g.st32(sp, 0);
        ctx->f[0] = g.ldf(sp);
        const float h = g.ldf(obj + 0x40);
        g.st32(sp + 4, 0);
        g.stf(sp + 8, h);
        if (lt_s(z, ctx->f[0]))
        {
            ctx->f[0] = neg_s(h);
            g.stf(sp + 8, ctx->f[0]);
        }
    }
    else if (lt_s(g.ldf(gp - 0x7CA4), abs_s(z)))
    {
        g.st32(sp + 8, 0);
        jal(rdram, ctx, runtime, 0x2B4830u, {sp, sp});
        const float r = g.ldf(obj + 0x44);
        const float x = mul_s(g.ldf(sp), r), y = mul_s(g.ldf(sp + 4), r);
        g.stf(sp, x);
        g.stf(sp + 4, y);
        const float h = g.ldf(obj + 0x40);
        ctx->f[0] = fbits(0);
        g.stf(sp + 8, h);
        if (lt_s(z, ctx->f[0]))
        {
            ctx->f[0] = neg_s(h);
            g.stf(sp + 8, ctx->f[0]);
        }
    }
    else
    {
        g.st32(sp + 8, 0);
        jal(rdram, ctx, runtime, 0x2B4830u, {sp, sp});
        ctx->f[0] = g.ldf(obj + 0x44);
        const float x = mul_s(g.ldf(sp), ctx->f[0]), y = mul_s(g.ldf(sp + 4), ctx->f[0]), w = mul_s(g.ldf(sp + 8), ctx->f[0]);
        g.stf(sp, x);
        g.stf(sp + 4, y);
        g.stf(sp + 8, w);
    }
    g.stu64(out, g.ldu64(sp));
    g.st32(out + 8, g.ld32(sp + 8));
    setReg64(ctx, 2, out64);
    retVoid(ctx);
}
} // namespace fn_003110d0

// ===== 0x311208 ReturnFalse311208 (was 00311208_ReturnFalse311208.cpp) =====
// 0x311208 ReturnFalse311208 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_00311208 {
PS2X_DECOMP(0x311208, ReturnFalse311208, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_00311208

// ===== 0x311210 GetConeExtent (was 00311210_GetConeExtent.cpp) =====
// 0x311210 GetConeExtent (obj, dir, &min, &max): with z = dir.z: r = |z| * obj->+0x40 + sqrt(|1 - z*z|) * obj->+0x44 (a cylinder's
// reach along dir); max = r, min = -r; returns 1, f0 = -r
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00311210 {
PS2X_DECOMP(0x311210, GetConeExtent, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float z = g.ldf(arg(ctx, 1) + 8);
    const float across = sqrt_s(abs_s(sub_s(1.0f, mul_s(z, z))));
    const float r = add_s(mul_s(abs_s(z), g.ldf(obj + 0x40)), mul_s(g.ldf(obj + 0x44), across));
    ctx->f[0] = neg_s(r);
    g.stf(arg(ctx, 2), ctx->f[0]);
    g.stf(arg(ctx, 3), r);
    ret(ctx, 1);
}
} // namespace fn_00311210

// ===== 0x311278 TwiceMin40_44 (was 00311278_TwiceMin40_44.cpp) =====
// 0x311278 TwiceMin40_44 (obj): f0 = 2 * min(obj->+0x40, obj->+0x44) (floats); v0 untouched
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00311278 {
PS2X_DECOMP(0x311278, TwiceMin40_44, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float b = g.ldf(obj + 0x44), a = g.ldf(obj + 0x40);
    const float m = min_s(a, b);
    ctx->f[0] = add_s(m, m);
    retVoid(ctx);
}
} // namespace fn_00311278

// ===== 0x311290 ReturnTrue311290 (was 00311290_ReturnTrue311290.cpp) =====
// 0x311290 ReturnTrue311290 (): an empty handler: returns 1
#include "decomp_d.h"
namespace fn_00311290 {
PS2X_DECOMP(0x311290, ReturnTrue311290, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 1);
}
} // namespace fn_00311290

// ===== 0x311298 Call2AA1C8WithTable (was 00311298_Call2AA1C8WithTable.cpp) =====
// 0x311298 Call2AA1C8WithTable (obj): calls 0x2AA1C8(obj, 0x6B10D8) (a table); returns obj
#include "decomp_d.h"
namespace fn_00311298 {
PS2X_DECOMP(0x311298, Call2AA1C8WithTable, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6B10D8u});
    ret(ctx, obj);
}
} // namespace fn_00311298

// ===== 0x3112C8 GetDefaultVector (was 003112c8_GetDefaultVector.cpp) =====
// 0x3112C8 GetDefaultVector (unused, v): v = {0, 0, 0, w} with w the float at 0x6B3DEC (stored x, w, z, y); returns v, f0 = 0
#include "decomp_d.h"
namespace fn_003112c8 {
PS2X_DECOMP(0x3112C8, GetDefaultVector, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 1);
    ctx->f[0] = 0.0f;
    const float w = g.ldf(0x6B3DECu);
    g.stf(v + 0, 0.0f);
    g.stf(v + 0xC, w);
    g.stf(v + 8, 0.0f);
    g.stf(v + 4, 0.0f);
    ret(ctx, v);
}
} // namespace fn_003112c8

// ===== 0x3112F0 ResetScaleAndRotation (was 003112f0_ResetScaleAndRotation.cpp) =====
// 0x3112F0 ResetScaleAndRotation (-, scale, offset): scale = (1, 1, 1) followed by a unit quaternion (0, 0, 0, 1) at +0xC; offset = (0, 0, 0);
// returns scale + 0xC
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_003112f0 {
PS2X_DECOMP(0x3112F0, ResetScaleAndRotation, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scale = arg(ctx, 1), offset = arg(ctx, 2), quat = scale + 0xC;
    const float one = fbits(0x3F800000u);
    g.stf(scale, one);
    g.stf(scale + 4, one);
    g.stf(scale + 8, one);
    g.stf(offset, 0.0f);
    g.stf(offset + 8, 0.0f);
    g.stf(offset + 4, 0.0f);
    g.stf(quat + 4, 0.0f);
    g.stf(quat + 8, 0.0f);
    g.stf(scale + 0x18, one);
    g.stf(scale + 0xC, 0.0f);
    ctx->f[0] = 0.0f;
    ret(ctx, quat);
}
} // namespace fn_003112f0

// ===== 0x311330 SetBoxSideFromDirection (was 00311330_SetBoxSideFromDirection.cpp) =====
// 0x311330 SetBoxSideFromDirection (obj, dir, -, box): box = the empty box (+0..8 = the big value at 0x6B3DF0, +0x10..0x18 = minus it); then the
// first axis of dir+0x20 beyond the threshold gp-0x7CA0 (either way) sets that one side to dir+0x30's coordinate plus or
// minus obj's radius +0x4C; without dir, box+8 = the radius; returns box
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00311330 {
PS2X_DECOMP(0x311330, SetBoxSideFromDirection, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), box = arg(ctx, 3), gp = reg(ctx, 28);
    const uint64_t dir64 = reg64(ctx, 5);
    const uint32_t dir = static_cast<uint32_t>(dir64);
    const float radius = g.ldf(obj + 0x4C), big = g.ldf(0x6B3DF0u);
    g.stf(box, big);
    g.stf(box + 4, big);
    g.stf(box + 8, big);
    float f0 = neg_s(big);
    g.stf(box + 0x18, f0);
    g.stf(box + 0x10, f0);
    g.stf(box + 0x14, f0);
    if (dir64 == 0)
        g.stf(box + 8, radius);
    else
    {
        const float limit = g.ldf(gp - 0x7CA0);
        for (uint32_t axis = 0; axis < 3; axis++)
        {
            f0 = g.ldf(dir + 0x20 + axis * 4);
            if (lt_s(limit, f0))
            {
                f0 = add_s(g.ldf(dir + 0x30 + axis * 4), radius);
                g.stf(box + axis * 4, f0); // the high side
                break;
            }
            if (lt_s(f0, neg_s(limit)))
            {
                f0 = sub_s(g.ldf(dir + 0x30 + axis * 4), radius);
                g.stf(box + 0x10 + axis * 4, f0); // the low side
                break;
            }
        }
    }
    ctx->f[0] = f0;
    setReg64(ctx, 2, reg64(ctx, 7));
    retVoid(ctx);
}
} // namespace fn_00311330

// ===== 0x311428 ScaleXYClampZ (was 00311428_ScaleXYClampZ.cpp) =====
// 0x311428 ScaleXYClampZ (unused, v, out): out.xy = v.xy * k, out.z = 0 when v.z > 0, else v.z * k (k = the float at
// 0x6B3DF4); returns out, f0 = v.z when it was > 0, else out.z
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00311428 {
PS2X_DECOMP(0x311428, ScaleXYClampZ, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 1), out = arg(ctx, 2);
    const float k = g.ldf(0x6B3DF4u);
    g.stf(out, mul_s(g.ldf(v), k));
    ctx->f[0] = mul_s(g.ldf(v + 4), k);
    g.stf(out + 4, ctx->f[0]);
    const float z = g.ldf(v + 8);
    if (lt_s(0.0f, z))
    {
        ctx->f[0] = z;
        g.stf(out + 8, 0.0f);
    }
    else
    {
        ctx->f[0] = mul_s(z, k);
        g.stf(out + 8, ctx->f[0]);
    }
    ret(ctx, out);
}
} // namespace fn_00311428

// ===== 0x311478 InitSpan (was 00311478_InitSpan.cpp) =====
// 0x311478 InitSpan (unused, unused, unused, s): s->+0x50 = &s->+0x10, +8 = 1.0, the halfword +0x54 = 0, +0 = +4 = +0xC = 0;
// returns s, f0 = 1.0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00311478 {
PS2X_DECOMP(0x311478, InitSpan, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 3);
    ctx->f[0] = fbits(0x3F800000u);
    g.st32(s + 0x50, s + 0x10);
    g.stf(s + 8, ctx->f[0]);
    g.st16(s + 0x54, 0);
    g.st32(s + 0, 0);
    g.st32(s + 4, 0);
    g.st32(s + 0xC, 0);
    ret(ctx, s);
}
} // namespace fn_00311478

// ===== 0x3114A8 GetPlaneFrom (was 003114a8_GetPlaneFrom.cpp) =====
// 0x3114A8 GetPlaneFrom (unused, src, out): out.xyz = src's vector at +0x20 (or {0, 0, 1} when src is 0), out->+0x10 = src->+0x38 (or 0),
// out->+0xC = the float at 0x6B3DF8; returns 1, f0 = that float
#include "decomp_d.h"
namespace fn_003114a8 {
PS2X_DECOMP(0x3114A8, GetPlaneFrom, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 1), out = arg(ctx, 2);
    const bool none = reg64(ctx, 5) == 0;
    if (none)
    {
        g.st32(out + 0, 0);
        g.stf(out + 8, 1.0f);
        g.st32(out + 4, 0);
        g.st32(out + 0x10, 0);
    }
    else
    {
        const uint64_t xy = g.ldu64(src + 0x20);
        const uint32_t z = g.ld32(src + 0x28);
        g.stu64(out, xy);
        g.st32(out + 8, z);
        g.stf(out + 0x10, g.ldf(src + 0x38));
    }
    ctx->f[0] = g.ldf(0x6B3DF8u);
    g.stf(out + 0xC, ctx->f[0]);
    ret(ctx, 1);
}
} // namespace fn_003114a8

// ===== 0x311508 GetHeightWeights (was 00311508_GetHeightWeights.cpp) =====
// 0x311508 GetHeightWeights (unused, v, &above, &below): above = the float at 0x6B3DFC when v.z > the limit at gp-0x7C9C, else 0;
// below = the float at 0x6B3E00 when v.z < the limit at gp-0x7C98, else 0; returns 1, f0 = below
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00311508 {
PS2X_DECOMP(0x311508, GetHeightWeights, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 1);
    const uint32_t gp = reg(ctx, 28);
    const float high = g.ldf(gp - 0x7C9C);
    g.stf(arg(ctx, 2), lt_s(high, g.ldf(v + 8)) ? g.ldf(0x6B3DFCu) : 0.0f);
    const float low = g.ldf(gp - 0x7C98);
    ctx->f[0] = lt_s(g.ldf(v + 8), low) ? g.ldf(0x6B3E00u) : 0.0f;
    g.stf(arg(ctx, 3), ctx->f[0]);
    ret(ctx, 1);
}
} // namespace fn_00311508

// ===== 0x311560 GetGlobalFloat7C94 (was 00311560_GetGlobalFloat7C94.cpp) =====
// 0x311560 GetGlobalFloat7C94 (): f0 = the float at gp-0x7C94, v0 untouched
#include "decomp_d.h"
namespace fn_00311560 {
PS2X_DECOMP(0x311560, GetGlobalFloat7C94, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ctx->f[0] = g.ldf(reg(ctx, 28) - 0x7C94);
    retVoid(ctx);
}
} // namespace fn_00311560

// ===== 0x311570 SweepAgainstObject (was 00311570_SweepAgainstObject.cpp) =====
// 0x311570 SweepAgainstObject (obj, from, to, hit): tests the move from -> to against obj (radius +0x4C) with 0x2AA8E8(&res, from, &move, &normal;
// f12 = radius; normal starts as (0, 0, 1)); on a hit (> 0) hit = {obj, the point from + move * t (t = res.x / res.y), the
// normal, t at +0x1C} and returns 1; else 0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00311570 {
PS2X_DECOMP(0x311570, SweepAgainstObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), hit = arg(ctx, 3);
    ctx->f[0] = fbits(0x3F800000u);
    g.stf(sp + 0x28, ctx->f[0]);
    g.st32(sp + 0x20, 0);
    g.st32(sp + 0x24, 0);
    const float dx = sub_s(g.ldf(to), g.ldf(from));
    const float dy = sub_s(g.ldf(to + 4), g.ldf(from + 4));
    const float dz = sub_s(g.ldf(to + 8), g.ldf(from + 8));
    g.stf(sp, dx);
    g.stf(sp + 4, dy);
    g.stf(sp + 8, dz);
    ctx->f[12] = g.ldf(obj + 0x4C);
    jal(rdram, ctx, runtime, 0x2AA8E8u, {sp + 0x10, from, sp, sp + 0x20});
    if (static_cast<int32_t>(reg(ctx, 2)) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    const float t = div_s(g.ldf(sp + 0x10), g.ldf(sp + 0x14));
    const float mx = g.ldf(sp), my = g.ldf(sp + 4), mz = g.ldf(sp + 8);
    g.st32(hit, obj);
    g.stf(hit + 0x1C, t);
    const float ox = mul_s(mx, t), oy = mul_s(my, t), oz = mul_s(mz, t);
    g.stf(hit + 4, add_s(g.ldf(from), ox));
    ctx->f[0] = add_s(g.ldf(from + 4), oy);
    g.stf(hit + 8, ctx->f[0]);
    g.stf(hit + 0xC, add_s(g.ldf(from + 8), oz));
    const uint64_t n01 = g.ldu64(sp + 0x20);
    const uint32_t n2 = g.ld32(sp + 0x28);
    g.stu64(hit + 0x10, n01);
    g.st32(hit + 0x18, n2);
    ret(ctx, 1);
}
} // namespace fn_00311570
