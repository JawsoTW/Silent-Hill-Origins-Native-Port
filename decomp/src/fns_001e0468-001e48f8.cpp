// Hand-written game functions 0x1E0468 to 0x1E48F8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1E0468 Field8At_33E6D4
//   0x1E0498 RegisterPluginA01
//   0x1E0558 ResetRecordAtOffset_1E0558
//   0x1E05B0 FreeSlot33E6D4Parts
//   0x1E0628 CopySlot33E6D4
//   0x1E0708 ReadSlot33E6D4
//   0x1E0830 ReadSlot33E6D4Triple
//   0x1E08B8 Return12_1E08B8
//   0x1E08C0 WriteKeyBlock
//   0x1E0B18 ReadKeyBlock
//   0x1E0D70 DecodeQuatKeys
//   0x1E11E0 DecodeQuatScaleKeys
//   0x1E1760 UnpackKeyPair
//   0x1E1A38 UnpackKeyPair1104
//   0x1E1DD8 FreeOldestSlot_1E1DD8
//   0x1E1F10 ReleaseSlotById
//   0x1E2078 AnimCacheRef
//   0x1E2408 ReleaseKeyList
//   0x1E2618 RegisterKeyTypes
//   0x1E28B0 WriteChunkData
//   0x1E2958 ReadMeshBlock1101
//   0x1E2A40 ChunkHeaderSize
//   0x1E2AC8 SnapCloseKeys_1E2AC8
//   0x1E2BB8 QuatToMatrix
//   0x1E2D20 SlerpKeys
//   0x1E2F38 UncomposeKeys
//   0x1E30E0 ComposeKeys
//   0x1E3260 RegisterPlugin44A07195
//   0x1E3300 Call1E2D20Normalized
//   0x1E3338 WriteRecords30
//   0x1E33F8 ReadRecords30
//   0x1E34B8 Count4Times48
//   0x1E34C8 RegisterMeshTypes1108
//   0x1E3630 ReadSlotHeader_1E3630
//   0x1E36E0 Copy34ThenVcall24
//   0x1E3748 Vcall275F30Slot28Plus34
//   0x1E3788 ReadMeshKeyAt
//   0x1E3880 ReadTable_1E3880
//   0x1E3A40 VcallOf24CB50Slot4_2
//   0x1E3A70 SumSizes_1E3B20
//   0x1E3B18 GetField0_1E3B18
//   0x1E3B20 OffsetTableEntry
//   0x1E3B38 GetBlockEntryField4
//   0x1E3B50 GetBlockEntryData
//   0x1E3B68 GetBlockEntryData_1E3B68
//   0x1E3B80 OffsetTableEntry8
//   0x1E3B98 GetChunkPtrAndWord
//   0x1E3BD0 Call1E3E30
//   0x1E3BF0 ReadKeyList
//   0x1E3D10 WriteKeyList
//   0x1E3E20 Count4Times16
//   0x1E3E30 RegisterPluginA0BDesc
//   0x1E3EC8 CopyFloatsC8To01
//   0x1E3EE0 LerpVecZW
//   0x1E3F18 LerpVecZW_2
//   0x1E3F50 AddVecZW
//   0x1E3F78 DivVecZW
//   0x1E3FA8 BuildFadeTables_1E3FA8
//   0x1E4198 CyclePalette6F9680
//   0x1E4230 InitDraw_1E4230
//   0x1E43B0 DrawScreenEffects_1E43B0
//   0x1E45A8 SetupTextureDraw_1E45A8
//   0x1E4778 SetGlobalFloat33E708
//   0x1E4788 Global33E730_1E4788
//   0x1E4798 Nothing_1E4798
//   0x1E47A0 Run1E69C8OnCurrent
//   0x1E47E0 Run1E7240OnCurrent
//   0x1E4818 SetColor_33E720
//   0x1E4888 SetClamped14_33E720
//   0x1E48B8 SetGlobal33E72C
//   0x1E48C8 SetGlobal33E6F4_1E48C8
//   0x1E48D8 Nothing_1E48D8
//   0x1E48E0 Nothing_1E48E0
//   0x1E48E8 SetGlobal33E710_1E48E8
//   0x1E48F8 SetGlobal33E700_1E48F8

// ===== 0x1E0468 Field8At_33E6D4 (was 001e0468_Field8At_33E6D4.cpp) =====
// 0x1E0468 Field8At_33E6D4(p): the word at p + (word at 0x33E6D4) + 8.
#include "ps2x_decomp.h"
namespace fn_001e0468 {
PS2X_DECOMP(0x1E0468, Field8At_33E6D4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + g.ld32(0x33E6D4u) + 8u));
}
} // namespace fn_001e0468

// ===== 0x1E0498 RegisterPluginA01 (was 001e0498_RegisterPluginA01.cpp) =====
// 0x1E0498 RegisterPluginA01(): the RenderWare plugin 0xA01: if 0x257EB0(0xA01) already gives its offset (kept at
// 0x33E6D4), returns 1. Else registers it: offset = 0x257E00(0x14 bytes, 0xA01, constructor 0x1E0558, destructor
// 0x1E05B0, copy 0x1E0628) (kept at 0x33E6D4); returns 0 if that fails, else whether the stream registration
// 0x257E48(0xA01, read 0x1E0708, write 0x1E0830, size 0x1E08B8) gave the same offset.
#include "ps2x_decomp.h"
namespace fn_001e0498 {
PS2X_DECOMP(0x1E0498, RegisterPluginA01, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x257EB0u, {0xA01u});
    g.st32(0x33E6D4u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) >= 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x257E00u, {0x14u, 0xA01u, 0x1E0558u, 0x1E05B0u, 0x1E0628u});
    g.st32(0x33E6D4u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x257E48u, {0xA01u, 0x1E0708u, 0x1E0830u, 0x1E08B8u});
    const uint64_t offset = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x33E6D4u))));
    setReg(ctx, 3, static_cast<uint32_t>(offset));
    ret(ctx, reg64(ctx, 2) == offset ? 1u : 0u);
}
} // namespace fn_001e0498

// ===== 0x1E0558 ResetRecordAtOffset_1E0558 (was 001e0558_ResetRecordAtOffset_1E0558.cpp) =====
// 0x1E0558 ResetRecordAtOffset_1E0558(obj): when the offset word at 0x33E6D4 is above 0, the five words at
// obj + offset get {0, 0, -1, 0, 0} (the offset is re-read before each store, as the game does). Returns obj.
// Starts past two dead instructions of the 0x1E0530 entry.
#include "ps2x_decomp.h"
namespace fn_001e0558 {
PS2X_DECOMP(0x1E0558, ResetRecordAtOffset_1E0558, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    constexpr uint32_t kOffset = 0x33E6D4u;
    setReg(ctx, 6, 0x340000u);
    setReg64(ctx, 5, reg64(ctx, 4));
    const uint32_t first = g.ld32(kOffset);
    setReg(ctx, 2, first);
    if (static_cast<int32_t>(first) > 0)
    {
        setReg64(ctx, 4, 0xFFFFFFFFFFFFFFFFull); // addiu a0, zero, -1
        g.st32(obj + g.ld32(kOffset) + 0x0u, 0u);
        g.st32(obj + g.ld32(kOffset) + 0x4u, 0u);
        g.st32(obj + g.ld32(kOffset) + 0x8u, 0xFFFFFFFFu);
        const uint32_t off3 = g.ld32(kOffset);
        setReg(ctx, 2, obj + off3);
        g.st32(obj + off3 + 0xCu, 0u);
        const uint32_t off4 = g.ld32(kOffset);
        setReg(ctx, 3, obj + off4);
        g.st32(obj + off4 + 0x10u, 0u);
    }
    setReg64(ctx, 2, reg64(ctx, 5));
    retVoid(ctx);
}
} // namespace fn_001e0558

// ===== 0x1E05B0 FreeSlot33E6D4Parts (was 001e05b0_FreeSlot33E6D4Parts.cpp) =====
// 0x1E05B0 FreeSlot33E6D4Parts(obj): in the slot at obj + (word at 0x33E6D4, read again each time): if its word at
// +0x10 is set, the function in the word at 0x7310D4 (RwEngineInstance) is called with it; if its word at +0xC is
// set, 0x276428(it) and that word = 0. Returns obj (whole register).
#include "ps2x_decomp.h"
namespace fn_001e05b0 {
PS2X_DECOMP(0x1E05B0, FreeSlot33E6D4Parts, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const uint32_t a = g.ld32(obj + g.ld32(0x33E6D4u) + 0x10u);
    setReg(ctx, 4, a);
    if (a != 0)
    {
        const uint32_t fn = g.ld32(0x7310D4u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn);
    }
    const uint32_t b = g.ld32(obj + g.ld32(0x33E6D4u) + 0xCu);
    setReg(ctx, 4, b);
    if (b != 0)
    {
        call(rdram, ctx, runtime, 0x276428u);
        g.st32(obj + g.ld32(0x33E6D4u) + 0xCu, 0);
    }
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_001e05b0

// ===== 0x1E0628 CopySlot33E6D4 (was 001e0628_CopySlot33E6D4.cpp) =====
// 0x1E0628 CopySlot33E6D4(dst, src): copies words +0, +4, +8 of src's slot (obj + word at 0x33E6D4, the offset re-read
// each time) to dst's, clears dst slot+0x10; when src slot+0xC is set, dst slot+0xC = 0x276380(0x276338(its first
// word), 0x18) and, when that is not 0, 0x276460(it, src slot+0xC); otherwise dst slot+0xC = 0. Returns dst (whole
// register). 0x40-byte frame: return address at +0, s2 at +0x10, s1 at +0x20, s0 at +0x30.
#include "ps2x_decomp.h"
namespace fn_001e0628 {
PS2X_DECOMP(0x1E0628, CopySlot33E6D4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dst64 = reg64(ctx, 4), src64 = reg64(ctx, 5);
    const uint32_t dst = static_cast<uint32_t>(dst64), src = static_cast<uint32_t>(src64);
    Frame f(ctx, 0x40);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), s[4]);
    g.st64(f.at(0x18), s[5]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, dst64);
    setReg(ctx, 17, 0x340000u);
    setReg64(ctx, 18, src64);
    const auto off = [&] { return g.ld32(0x33E6D4u); };
    for (const uint32_t w : {0u, 4u, 8u})
    {
        const uint32_t o = off();
        g.st32(dst + o + w, g.ld32(src + o + w));
    }
    g.st32(dst + off() + 0x10u, 0);
    uint32_t o = off();
    const uint32_t from = g.ld32(src + o + 0xCu);
    setReg(ctx, 4, from);
    setReg(ctx, 3, o);
    if (from == 0)
    {
        g.st32(dst + o + 0xCu, 0);
    }
    else
    {
        call(rdram, ctx, runtime, 0x276338u, {g.ld32(from)});
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg(ctx, 5, 0x18u);
        call(rdram, ctx, runtime, 0x276380u);
        g.st32(dst + off() + 0xCu, reg(ctx, 2));
        o = off();
        setReg(ctx, 3, o);
        const uint32_t copy = g.ld32(dst + o + 0xCu);
        setReg(ctx, 4, copy);
        setReg(ctx, 2, src + o);
        if (copy != 0)
        {
            setReg(ctx, 5, g.ld32(src + o + 0xCu));
            call(rdram, ctx, runtime, 0x276460u);
        }
    }
    std::memcpy(&ctx->r[16], s, 48);
    setReg64(ctx, 2, dst64);
    retVoid(ctx);
}
} // namespace fn_001e0628

// ===== 0x1E0708 ReadSlot33E6D4 (was 001e0708_ReadSlot33E6D4.cpp) =====
// 0x1E0708 ReadSlot33E6D4(stream, unused, obj): reads three words (0x249EF8, 4 bytes each, into a record on the stack:
// 0x70-byte frame, return address at +0x20, s3..s0 at +0x30..+0x60) into obj's slot (obj + word at 0x33E6D4, re-read
// each time): +0 = the first, +4 = (+4 & 0xFFFF0000) + the second, +8 = the third (an id). For an id >= 0 with an
// object s = 0x1DDB80(id): slot+0xC = 0x276380(0x276338(s), 0x18) and 0x275570(it, s) must work. Returns stream, or 0
// when a read or that setup fails.
#include "ps2x_decomp.h"
namespace fn_001e0708 {
PS2X_DECOMP(0x1E0708, ReadSlot33E6D4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), obj64 = reg64(ctx, 6);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x70);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], 64);
    g.st64(f.at(0x60), s[0]);
    g.st64(f.at(0x68), s[1]);
    g.st64(f.at(0x50), s[2]);
    g.st64(f.at(0x58), s[3]);
    g.st64(f.at(0x40), s[4]);
    g.st64(f.at(0x48), s[5]);
    g.st64(f.at(0x30), s[6]);
    g.st64(f.at(0x38), s[7]);
    g.st64(f.at(0x20), reg64(ctx, 31));
    setReg64(ctx, 17, obj64);
    setReg64(ctx, 19, stream);
    const auto done = [&](uint64_t v0)
    {
        std::memcpy(&ctx->r[16], s, 64);
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    for (const uint32_t at : {0u, 4u, 8u})
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, f.at(at));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x249EF8u);
        if (reg64(ctx, 2) == 0)
        {
            setReg64(ctx, 4, stream);
            return done(0);
        }
    }
    setReg(ctx, 18, 0x340000u);
    const uint32_t w0 = g.ld32(f.at(0)), w1 = g.ld32(f.at(4)), id = g.ld32(f.at(8));
    setReg(ctx, 6, w1);
    setReg(ctx, 7, id);
    setReg64(ctx, 5, 0xFFFFFFFFFFFF0000ull);
    setReg(ctx, 3, w0);
    g.st32(obj + g.ld32(0x33E6D4u), w0);
    uint32_t slot = obj + g.ld32(0x33E6D4u);
    const uint32_t mixed = (g.ld32(slot + 4u) & 0xFFFF0000u) + w1;
    g.st32(slot + 4u, mixed);
    setReg(ctx, 4, slot);
    setReg(ctx, 2, mixed);
    slot = obj + g.ld32(0x33E6D4u);
    setReg(ctx, 3, slot);
    g.st32(slot + 8u, id);
    if (static_cast<int32_t>(id) < 0)
        return done(stream);
    call(rdram, ctx, runtime, 0x1DDB80u, {id});
    const uint64_t res = reg64(ctx, 2);
    setReg64(ctx, 16, res);
    if (res == 0)
        return done(stream);
    setReg64(ctx, 4, res);
    call(rdram, ctx, runtime, 0x276338u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0x18u);
    call(rdram, ctx, runtime, 0x276380u);
    g.st32(obj + g.ld32(0x33E6D4u) + 0xCu, reg(ctx, 2));
    const uint32_t made = g.ld32(obj + g.ld32(0x33E6D4u) + 0xCu);
    setReg(ctx, 4, made);
    if (made == 0)
        return done(0);
    setReg64(ctx, 5, res);
    call(rdram, ctx, runtime, 0x275570u);
    done(reg64(ctx, 2) == 0 ? 0 : stream);
}
} // namespace fn_001e0708

// ===== 0x1E0830 ReadSlot33E6D4Triple (was 001e0830_ReadSlot33E6D4Triple.cpp) =====
// 0x1E0830 ReadSlot33E6D4Triple(stream, unused, obj): copies the three words at obj + (word at 0x33E6D4) to a record
// on the stack (0x40-byte frame: return address at +0x20, s0 at +0x30), then reads three 4-byte values with
// 0x249E08(stream, dst, 4) over that copy (each only if the one before worked; the object itself is not changed).
// Returns stream (whole register) if all three worked, else 0.
#include "ps2x_decomp.h"
namespace fn_001e0830 {
PS2X_DECOMP(0x1E0830, ReadSlot33E6D4Triple, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    Frame f(ctx, 0x40);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x30), s0[0]);
    g.st64(f.at(0x38), s0[1]);
    g.st64(f.at(0x20), reg64(ctx, 31));
    const uint32_t off = g.ld32(0x33E6D4u);
    const uint32_t src = arg(ctx, 2) + off;
    setReg(ctx, 8, off);
    setReg(ctx, 7, src);
    for (uint32_t i = 0; i < 3; ++i)
        g.st32(f.at(i * 4u), g.ld32(src + i * 4u));
    setReg(ctx, 2, g.ld32(src + 4u));
    setReg(ctx, 3, g.ld32(src + 8u));
    for (uint32_t i = 0; i < 3; ++i)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, f.at(0) | (i * 4u));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x249E08u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
} // namespace fn_001e0830

// ===== 0x1E08B8 Return12_1E08B8 (was 001e08b8_Return12_1E08B8.cpp) =====
// 0x1E08B8 Return12_1E08B8(): returns 12.
#include "ps2x_decomp.h"
namespace fn_001e08b8 {
PS2X_DECOMP(0x1E08B8, Return12_1E08B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 12u);
}
} // namespace fn_001e08b8

// ===== 0x1E08C0 WriteKeyBlock (was 001e08c0_WriteKeyBlock.cpp) =====
// 0x1E08C0 WriteKeyBlock(block, stream): the writer for ReadKeyBlock (0x1E0B18). Null block or a type other than
// 0x1103 / 0x1104: returns 0. Writes the header (0x18 / 0x30 bytes from block+0x14, 0x249D70), then for each of the
// block+4 keys (stride = the type's +8 word, from block+0x10) the offset key - key+0 as a 4-byte value from sp
// (0x249E08) and the word at key+4 (0x249D70); then per type the word and four halves of each 0x1103 key, or the
// ten halves of each 0x1104 key (0x249E08 / 0x249E30). Returns 1.
// 0x80-byte frame: offset at +0, return address +0x10, s5 +0x20, s4 +0x30, s3 +0x40, s2 +0x50, s1 +0x60, s0 +0x70.
#include "ps2x_decomp.h"
namespace fn_001e08c0 {
PS2X_DECOMP(0x1E08C0, WriteKeyBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t block = arg(ctx, 0), stream = arg(ctx, 1);
    Frame f(ctx, 0x80);
    uint64_t s[12];
    std::memcpy(s, &ctx->r[16], sizeof s);
    const uint32_t slotOff[6] = {0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u};
    for (int i = 0; i < 6; ++i)
    {
        g.st64(f.at(slotOff[i]), s[2 * i]);
        g.st64(f.at(slotOff[i] + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 17, stream);
    setReg64(ctx, 19, block);

    uint32_t result = 0;
    if (block != 0)
    {
        const uint32_t type = g.ld32(g.ld32(block));
        int32_t size = -1;
        uint32_t src = 0;
        if (type == 0x1103u)
        {
            src = g.ld32(block + 0x14u);
            size = 0x18;
        }
        if (type == 0x1104u)
        {
            src = g.ld32(block + 0x14u);
            size = 0x30;
        }
        if (size >= 0)
        {
            call(rdram, ctx, runtime, 0x249D70u, {stream, src, static_cast<uint32_t>(size)});
            const int32_t count = static_cast<int32_t>(g.ld32(block + 4u));
            uint32_t k = g.ld32(block + 0x10u);
            const uint32_t stride = g.ld32(g.ld32(block) + 8u);
            for (int32_t i = 0; i < count; ++i)
            {
                g.st32(f.at(0), k - g.ld32(k));
                call(rdram, ctx, runtime, 0x249E08u, {stream, f.at(0), 4u});
                const uint32_t at = k + 4u;
                k += stride;
                call(rdram, ctx, runtime, 0x249D70u, {stream, at, 4u});
            }
            const uint32_t type2 = g.ld32(g.ld32(block));
            if (type2 == 0x1103u)
            {
                k = g.ld32(block + 0x10u);
                for (int32_t i = 0; i < count; ++i)
                {
                    call(rdram, ctx, runtime, 0x249E08u, {stream, k + 8u, 4u});
                    for (uint32_t h = 0xCu; h <= 0x12u; h += 2u)
                        call(rdram, ctx, runtime, 0x249E30u, {stream, k + h, 2u});
                    k += 0x14u;
                }
            }
            else if (type2 == 0x1104u)
            {
                k = g.ld32(block + 0x10u);
                for (int32_t i = 0; i < count; ++i)
                {
                    for (uint32_t h = 8u; h <= 0x1Au; h += 2u)
                        call(rdram, ctx, runtime, 0x249E30u, {stream, k + h, 2u});
                    k += 0x1Cu;
                }
            }
            result = 1;
        }
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0x10)));
    ret(ctx, result);
}
} // namespace fn_001e08c0

// ===== 0x1E0B18 ReadKeyBlock (was 001e0b18_ReadKeyBlock.cpp) =====
// 0x1E0B18 ReadKeyBlock(stream, block): reads a key block's data from the stream. Null block: returns 0. The block's
// type word (block+0 points to it) picks the header size: 0x1103 = 0x18 bytes, 0x1104 = 0x30 bytes (read to the
// pointer at block+0x14 with 0x249EA8); other types return 0. Then for each of the block+4 keys (stride = the
// type's +8 word, from block+0x10): reads a 4-byte offset to sp with 0x249EF8 and 4 bytes to key+4 with 0x249EA8,
// and stores key - offset at key+0. Then per type: 0x1103 keys (0x14 bytes) get a word at +8 and four halves at
// +0xC..+0x12; 0x1104 keys (0x1C bytes) ten halves at +8..+0x1A (0x249EF8 / 0x249E58). Returns the block.
// 0x80-byte frame: offset at +0, return address +0x10, s5 +0x20, s4 +0x30, s3 +0x40, s2 +0x50, s1 +0x60, s0 +0x70.
#include "ps2x_decomp.h"
namespace fn_001e0b18 {
PS2X_DECOMP(0x1E0B18, ReadKeyBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), block = arg(ctx, 1);
    Frame f(ctx, 0x80);
    uint64_t s[12];
    std::memcpy(s, &ctx->r[16], sizeof s);
    const uint32_t slotOff[6] = {0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u};
    for (int i = 0; i < 6; ++i)
    {
        g.st64(f.at(slotOff[i]), s[2 * i]);
        g.st64(f.at(slotOff[i] + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 17, stream);
    setReg64(ctx, 20, block);

    uint32_t result = 0;
    if (block != 0)
    {
        const uint32_t type = g.ld32(g.ld32(block));
        int32_t size = -1;
        uint32_t dst = 0;
        if (type == 0x1103u)
        {
            dst = g.ld32(block + 0x14u);
            size = 0x18;
        }
        if (type == 0x1104u)
        {
            dst = g.ld32(block + 0x14u);
            size = 0x30;
        }
        if (size >= 0)
        {
            call(rdram, ctx, runtime, 0x249EA8u, {stream, dst, static_cast<uint32_t>(size)});
            const int32_t count = static_cast<int32_t>(g.ld32(block + 4u));
            uint32_t k = g.ld32(block + 0x10u);
            const uint32_t stride = g.ld32(g.ld32(block) + 8u);
            for (int32_t i = 0; i < count; ++i)
            {
                g.st32(f.at(0), 0u);
                call(rdram, ctx, runtime, 0x249EF8u, {stream, f.at(0), 4u});
                call(rdram, ctx, runtime, 0x249EA8u, {stream, k + 4u, 4u});
                g.st32(k, k - g.ld32(f.at(0)));
                k += stride;
            }
            const uint32_t type2 = g.ld32(g.ld32(block));
            if (type2 == 0x1103u)
            {
                k = g.ld32(block + 0x10u);
                for (int32_t i = 0; i < count; ++i)
                {
                    call(rdram, ctx, runtime, 0x249EF8u, {stream, k + 8u, 4u});
                    for (uint32_t h = 0xCu; h <= 0x12u; h += 2u)
                        call(rdram, ctx, runtime, 0x249E58u, {stream, k + h, 2u});
                    k += 0x14u;
                }
            }
            else if (type2 == 0x1104u)
            {
                k = g.ld32(block + 0x10u);
                for (int32_t i = 0; i < count; ++i)
                {
                    for (uint32_t h = 8u; h <= 0x1Au; h += 2u)
                        call(rdram, ctx, runtime, 0x249E58u, {stream, k + h, 2u});
                    k += 0x1Cu;
                }
            }
            result = block;
        }
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0x10)));
    ret(ctx, result);
}
} // namespace fn_001e0b18

// ===== 0x1E0D70 DecodeQuatKeys (was 001e0d70_DecodeQuatKeys.cpp) =====
// 0x1E0D70 DecodeQuatKeys(track, keys): unpacks a compressed rotation / position key stream into 0x24-byte keys.
// track+4 = key count, +0xC = duration, +0x14 -> packed data (+4 -> number of channels, +8 -> 0x18-byte ranges
// (min xyz, scale xyz), +0xC -> u16 stream). Per key a flag word: 1 = time follows (0xFFFF = the duration, else
// t / 65535 * duration; else the last time), 2 = reference distance follows (kept), 4/8/0x10 = quaternion x/y/z
// (s16 / 32767), 0x40/0x80/0x100 = position x/y/z (u16 / 65535 * scale + min), 0x20 = negative w. Keys below the
// channel count use their own 0x1C-byte record on the stack (100 records, cleared with 0x3124F4); later keys take
// the record of the key they refer to (searched without a bound). key+0 = the referenced key, +4 = time,
// +8..+0x14 = the normalised quaternion (w = sqrt(1 - x² - y² - z²); sqrtf 0x26D4B8 only for a NaN), +0x18 = position.
// Returns 1. 0xBD0-byte frame: ra at +0xB10, fp at +0xB20, s7..s0 at +0xB30..+0xBA0, f20..f23 at +0xBB0..+0xBC8.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e0d70 {
PS2X_DECOMP(0x1E0D70, DecodeQuatKeys, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t track = arg(ctx, 0), keys = arg(ctx, 1);
    Frame f(ctx, 0xBD0);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xBA0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xBA8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0xB20u), fpSave[0]);
    g.st64(f.at(0xB28u), fpSave[1]);
    g.st64(f.at(0xB10u), reg64(ctx, 31));
    for (int i = 0; i < 4; ++i)
        g.stf(f.at(0xBB0u + 8u * i), ctx->f[20 + i]);
    const uint32_t packed = g.ld32(track + 0x14u);
    const float duration = g.ldf(track + 0xCu);
    call(rdram, ctx, runtime, 0x3124F4u, {sp, 0, 0xAF0u});
    g.st32(f.at(0xB00u), 0);
    uint32_t in = g.ld32(packed + 0xCu);
    float time = 0.0f;
    const float k65535 = fbits(0x477FFF00u), k32767 = fbits(0x46FFFE00u);
    const auto u16 = [&]() { const uint32_t v = g.ld16(in); in += 2u; return v; };
    const auto s16 = [&]() { const uint32_t v = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(in))); in += 2u; return v; };
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(track + 4u)); ++i)
    {
        const uint32_t flags = u16();
        const uint32_t key = keys + static_cast<uint32_t>(i) * 0x24u;
        if (flags & 1u)
        {
            const uint32_t t = g.ld16(in);
            time = t == 0xFFFFu ? duration : mul_s(div_s(cvtsw(static_cast<int32_t>(t)), k65535), duration);
            in += 2u;
        }
        if (flags & 2u)
            g.st32(f.at(0xB00u), s16());
        const uint32_t ref = keys + (static_cast<uint32_t>(i) - g.ld32(f.at(0xB00u))) * 0x24u;
        uint32_t rec = static_cast<uint32_t>(i);
        if (!(i < static_cast<int32_t>(g.ld32(g.ld32(packed + 4u)))))
        {
            rec = 0;
            for (uint32_t p = sp; g.ld32(p) != ref; p += 0x1Cu)
                ++rec;
        }
        const uint32_t r = sp + rec * 0x1Cu;
        g.st32(r, key);
        if (flags & 4u)
            g.st32(r + 4u, s16());
        if (flags & 8u)
            g.st32(r + 8u, s16());
        if (flags & 0x10u)
            g.st32(r + 0xCu, s16());
        if (flags & 0x40u)
            g.st32(r + 0x10u, u16());
        if (flags & 0x80u)
            g.st32(r + 0x14u, u16());
        if (flags & 0x100u)
            g.st32(r + 0x18u, u16());
        g.st32(key, ref);
        g.stf(key + 4u, time);
        const uint64_t old0 = g.ldu64(key + 8u), old1 = g.ldu64(key + 0x10u);
        g.st64(f.at(0xAF0u), old0);
        g.st64(f.at(0xAF8u), old1);
        const auto I = [&](uint32_t o) { return cvtsw(static_cast<int32_t>(g.ld32(r + o))); };
        const float x = div_s(I(4u), k32767);
        g.stf(key + 8u, x);
        const float y = div_s(I(8u), k32767);
        g.stf(key + 0xCu, y);
        const float z = div_s(I(0xCu), k32767);
        g.stf(key + 0x10u, z);
        const float sum = add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z));
        const uint32_t range = g.ld32(packed + 8u) + rec * 0x18u;
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(key + 0x18u + 4u * c,
                  add_s(mul_s(div_s(I(0x10u + 4u * c), k65535), g.ldf(range + 0xCu + 4u * c)), g.ldf(range + 4u * c)));
        float w2 = sub_s(fbits(0x3F800000u), sum);
        if (lt_s(w2, 0.0f))
            w2 = 0.0f;
        bool regsSet = false;
        const auto setCallRegs = [&]() {
            const uint32_t o = rec * 0x1Cu;
            setReg(ctx, 4, sp + 8u + o);
            setReg(ctx, 5, sp + 0xCu + o);
            setReg(ctx, 6, sp + 0x10u + o);
            setReg(ctx, 7, sp + 0x14u + o);
            setReg(ctx, 8, sp + 0x18u + o);
            setReg(ctx, 9, rec);
            setReg64(ctx, 10, old1);
            setReg(ctx, 11, sp + 8u);
            regsSet = true;
        };
        ctx->f[12] = w2;
        float w = sqrt_s(w2);
        if (!eq_s(w, w))
        {
            setCallRegs();
            call(rdram, ctx, runtime, 0x26D4B8u, {});
            w = ctx->f[0];
        }
        g.stf(key + 0x14u, w);
        if (flags & 0x20u)
            g.stf(key + 0x14u, neg_s(w));
        const float qx = g.ldf(key + 8u), qy = g.ldf(key + 0xCu), qz = g.ldf(key + 0x10u), qw = g.ldf(key + 0x14u);
        ctx->f[12] = add_s(add_s(add_s(mul_s(qx, qx), mul_s(qy, qy)), mul_s(qz, qz)), mul_s(qw, qw));
        float len = sqrt_s(ctx->f[12]);
        if (!eq_s(len, len))
        {
            if (!regsSet)
                setCallRegs();
            call(rdram, ctx, runtime, 0x26D4B8u, {});
            len = ctx->f[0];
        }
        ctx->f[12] = len;
        const float nx = div_s(g.ldf(key + 8u), len), ny = div_s(g.ldf(key + 0xCu), len);
        const float nz = div_s(g.ldf(key + 0x10u), len), nw = div_s(g.ldf(key + 0x14u), len);
        g.stf(key + 8u, nx);
        g.stf(key + 0xCu, ny);
        g.stf(key + 0x10u, nz);
        g.stf(key + 0x14u, nw);
        ctx->f[0] = nw;
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, g.ldu64(f.at(0xB10u)));
    for (int i = 0; i < 4; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0xBB0u + 8u * i));
    ret(ctx, 1);
}
} // namespace fn_001e0d70

// ===== 0x1E11E0 DecodeQuatScaleKeys (was 001e11e0_DecodeQuatScaleKeys.cpp) =====
// 0x1E11E0 DecodeQuatScaleKeys(track, keys): the 0x30-byte-key sibling of DecodeQuatKeys (0x1E0D70): rotation,
// position and scale. track+4 = key count, +0xC = duration, +0x14 -> packed data (+4 -> number of channels,
// +8 -> 0x30-byte ranges (min xyz, scale xyz for position at +0 / +0xC, scale's at +0x18 / +0x24), +0xC -> u16
// stream). Flags: 1 = time (0xFFFF = the duration, else t / 65535 * duration), 2 = reference distance (kept),
// 4/8/0x10 = quaternion x/y/z (s16 / 32767), 0x20 = negative w, 0x40/0x80/0x100 = position, 0x200/0x400/0x800 =
// scale (u16 / 65535 * range + min). Keys below the channel count own a 0x28-byte record on the stack (100,
// cleared with 0x3124F4); later keys take the record of the key they refer to (searched without a bound).
// key+0 = the referenced key, +4 = time, +8..+0x14 = normalised quaternion (w = sqrt(1 - x² - y² - z²), sqrtf
// 0x26D4B8 only for a NaN), +0x18 = position, +0x24 = scale. Returns 1. 0x1090-byte frame: locals at
// +0xFA0..+0xFC8, ra at +0xFD0, fp +0xFE0, s7..s0 at +0xFF0..+0x1060, f20..f23 at +0x1070..+0x1088.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e11e0 {
PS2X_DECOMP(0x1E11E0, DecodeQuatScaleKeys, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t track = arg(ctx, 0), keys = arg(ctx, 1);
    Frame f(ctx, 0x1090);
    const uint32_t sp = f.at(0);
    g.st32(f.at(0xFB0u), track);
    g.st32(f.at(0xFB4u), keys);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x1060u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x1068u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0xFE0u), fpSave[0]);
    g.st64(f.at(0xFE8u), fpSave[1]);
    g.st64(f.at(0xFD0u), reg64(ctx, 31));
    for (int i = 0; i < 4; ++i)
        g.stf(f.at(0x1070u + 8u * i), ctx->f[20 + i]);
    const uint32_t packed = g.ld32(track + 0x14u);
    const float duration = g.ldf(g.ld32(f.at(0xFB0u)) + 0xCu);
    call(rdram, ctx, runtime, 0x3124F4u, {sp, 0, 0xFA0u});
    g.st32(f.at(0xFB8u), 0);
    uint32_t in = g.ld32(packed + 0xCu);
    float time = 0.0f;
    const float k65535 = fbits(0x477FFF00u), k32767 = fbits(0x46FFFE00u);
    const auto u16 = [&]() { const uint32_t v = g.ld16(in); in += 2u; return v; };
    const auto s16 = [&]() { const uint32_t v = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(in))); in += 2u; return v; };
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(g.ld32(f.at(0xFB0u)) + 4u)); ++i)
    {
        const uint32_t flags = u16();
        const uint32_t key = g.ld32(f.at(0xFB4u)) + static_cast<uint32_t>(i) * 0x30u;
        if (flags & 1u)
        {
            const uint32_t t = g.ld16(in);
            time = t == 0xFFFFu ? duration : mul_s(div_s(cvtsw(static_cast<int32_t>(t)), k65535), duration);
            in += 2u;
        }
        if (flags & 2u)
            g.st32(f.at(0xFB8u), s16());
        g.st32(f.at(0xFC0u), static_cast<uint32_t>(i + 1));
        const uint32_t ref = g.ld32(f.at(0xFB4u)) + (static_cast<uint32_t>(i) - g.ld32(f.at(0xFB8u))) * 0x30u;
        g.st32(f.at(0xFC8u), flags & 0x20u);
        g.st32(f.at(0xFC4u), flags & 0x400u);
        g.st32(f.at(0xFBCu), flags & 0x800u);
        uint32_t rec = static_cast<uint32_t>(i);
        if (!(i < static_cast<int32_t>(g.ld32(g.ld32(packed + 4u)))))
        {
            rec = 0;
            for (uint32_t p = sp; g.ld32(p) != ref; p += 0x28u)
                ++rec;
        }
        const uint32_t r = sp + rec * 0x28u;
        g.st32(r, key);
        if (flags & 4u)
            g.st32(r + 4u, s16());
        if (flags & 8u)
            g.st32(r + 8u, s16());
        if (flags & 0x10u)
            g.st32(r + 0xCu, s16());
        for (uint32_t c = 0; c < 6u; ++c)
            if (flags & (0x40u << c))
                g.st32(r + 0x10u + 4u * c, u16());
        g.st32(key, ref);
        g.stf(key + 4u, time);
        const uint64_t old0 = g.ldu64(key + 8u), old1 = g.ldu64(key + 0x10u);
        g.st64(f.at(0xFA0u), old0);
        g.st64(f.at(0xFA8u), old1);
        const auto I = [&](uint32_t o) { return cvtsw(static_cast<int32_t>(g.ld32(r + o))); };
        const float x = div_s(I(4u), k32767);
        g.stf(key + 8u, x);
        const float y = div_s(I(8u), k32767);
        g.stf(key + 0xCu, y);
        const float z = div_s(I(0xCu), k32767);
        g.stf(key + 0x10u, z);
        const float sum = add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z));
        const uint32_t rangeOff = rec * 0x30u;
        static constexpr uint32_t kScale[6] = {0xCu, 0x10u, 0x14u, 0x24u, 0x28u, 0x2Cu};
        static constexpr uint32_t kMin[6] = {0u, 4u, 8u, 0x18u, 0x1Cu, 0x20u};
        for (uint32_t c = 0; c < 6u; ++c)
        {
            const uint32_t range = rangeOff + g.ld32(packed + 8u);
            g.stf(key + 0x18u + 4u * c,
                  add_s(mul_s(div_s(I(0x10u + 4u * c), k65535), g.ldf(range + kScale[c])), g.ldf(range + kMin[c])));
        }
        float w2 = sub_s(fbits(0x3F800000u), sum);
        if (lt_s(w2, 0.0f))
            w2 = 0.0f;
        bool regsSet = false;
        const auto setCallRegs = [&]() {
            const uint32_t o = rec * 0x28u;
            for (int k = 0; k < 8; ++k)
                setReg(ctx, 4 + k, sp + 8u + o + 4u * static_cast<uint32_t>(k));
            setReg(ctx, 12, rec);
            setReg(ctx, 14, 0x30u);
            setReg64(ctx, 15, old1);
            regsSet = true;
        };
        ctx->f[12] = w2;
        float w = sqrt_s(w2);
        if (!eq_s(w, w))
        {
            setCallRegs();
            call(rdram, ctx, runtime, 0x26D4B8u, {});
            w = ctx->f[0];
        }
        g.stf(key + 0x14u, w);
        if (g.ld32(f.at(0xFC8u)) != 0)
            g.stf(key + 0x14u, neg_s(w));
        const float qx = g.ldf(key + 8u), qy = g.ldf(key + 0xCu), qz = g.ldf(key + 0x10u), qw = g.ldf(key + 0x14u);
        ctx->f[12] = add_s(add_s(add_s(mul_s(qx, qx), mul_s(qy, qy)), mul_s(qz, qz)), mul_s(qw, qw));
        float len = sqrt_s(ctx->f[12]);
        if (!eq_s(len, len))
        {
            if (!regsSet)
                setCallRegs();
            call(rdram, ctx, runtime, 0x26D4B8u, {});
            len = ctx->f[0];
        }
        ctx->f[12] = len;
        const float nx = div_s(g.ldf(key + 8u), len), ny = div_s(g.ldf(key + 0xCu), len);
        const float nz = div_s(g.ldf(key + 0x10u), len), nw = div_s(g.ldf(key + 0x14u), len);
        g.stf(key + 8u, nx);
        g.stf(key + 0xCu, ny);
        g.stf(key + 0x10u, nz);
        g.stf(key + 0x14u, nw);
        ctx->f[0] = nw;
        i = static_cast<int32_t>(g.ld32(f.at(0xFC0u))) - 1;
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, g.ldu64(f.at(0xFD0u)));
    for (int i = 0; i < 4; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0x1070u + 8u * i));
    ret(ctx, 1);
}
} // namespace fn_001e11e0

// ===== 0x1E1760 UnpackKeyPair (was 001e1760_UnpackKeyPair.cpp) =====
// 0x1E1760 UnpackKeyPair(a0, packedA, packedB, range): unpacks two compressed keys into full ones on the stack
// (key A at sp, key B at sp+0x30: word 0, time from +4, quaternion, position) and calls 0x251230(a0, &A, &B, 0).
// Packed key: +4 time (float), +8 a word holding the first three 12-bit quaternion parts (bits 20-31, 8-19, and
// bits 0-7 above the top 4 bits of the half at +0xC), +0xC's low 12 bits the fourth; each part p -> (p - 2048) /
// 2047. +0xE..+0x12: position halves h -> h / 65535 * range+0xC.. + range+0.. (x, y, z).
// 0xA0-byte frame: return address at +0x60, f20..f25 at +0x70..+0x98.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e1760 {
PS2X_DECOMP(0x1E1760, UnpackKeyPair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a0 = arg(ctx, 0), pa = arg(ctx, 1), pb = arg(ctx, 2), range = arg(ctx, 3);
    Frame f(ctx, 0xA0);
    g.st64(f.at(0x60), reg64(ctx, 31));
    for (int i = 0; i < 6; ++i)
        g.stf(f.at(0x70u + 8u * i), ctx->f[20 + i]);

    const float k65535 = fbits(0x477FFF00u), k2048 = fbits(0x45000000u), k2047 = fbits(0x44FFE000u);
    const auto half = [&](uint32_t a) { return static_cast<int32_t>(g.ld16(a)); };
    const uint32_t wa = g.ld32(pa + 8u), wb = g.ld32(pb + 8u);
    const uint32_t ca = g.ld16(pa + 0xCu), cb = g.ld16(pb + 0xCu);
    const uint32_t a1x = wa >> 20, a1y = (wa >> 8) & 0xFFFu, a1z = ((wa << 4) & 0xFFFu) | (ca >> 12), a1w = ca & 0xFFFu;
    const uint32_t b1x = wb >> 20, b1y = (wb >> 8) & 0xFFFu, b1z = ((wb << 4) & 0xFFFu) | (cb >> 12), b1w = cb & 0xFFFu;
    const auto part = [&](uint32_t p) { return div_s(sub_s(cvtsw(static_cast<int32_t>(p)), k2048), k2047); };
    const auto pos = [&](int32_t h, uint32_t o)
    { return add_s(mul_s(div_s(cvtsw(h), k65535), g.ldf(range + 0xCu + o)), g.ldf(range + o)); };

    const float timeA = g.ldf(pa + 4u), timeB = g.ldf(pb + 4u);
    const uint32_t A = f.at(0), B = f.at(0x30);
    g.stf(A + 4u, timeA);
    g.st32(A, 0u);
    const float qa[4] = {part(a1x), part(a1y), part(a1z), part(a1w)};
    const float qb[4] = {part(b1x), part(b1y), part(b1z), part(b1w)};
    for (uint32_t i = 0; i < 4; ++i)
    {
        g.stf(A + 8u + 4u * i, qa[i]);
        g.stf(B + 8u + 4u * i, qb[i]);
    }
    for (uint32_t i = 0; i < 3; ++i)
    {
        g.stf(B + 0x18u + 4u * i, pos(half(pb + 0xEu + 2u * i), 4u * i));
        g.stf(A + 0x18u + 4u * i, pos(half(pa + 0xEu + 2u * i), 4u * i));
    }
    g.stf(B + 4u, timeB);
    g.st32(B, 0u);

    // registers as the original leaves them at the call
    ctx->f[13] = qb[1];
    ctx->f[14] = qb[2];
    ctx->f[15] = qa[0];
    setReg(ctx, 8, a1y);
    setReg(ctx, 9, b1y);
    setReg(ctx, 10, a1w);
    setReg(ctx, 11, a1z);
    call(rdram, ctx, runtime, 0x251230u, {a0, A, B, 0u});
    for (int i = 0; i < 6; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0x70u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0x60)));
    retVoid(ctx);
}
} // namespace fn_001e1760

// ===== 0x1E1A38 UnpackKeyPair1104 (was 001e1a38_UnpackKeyPair1104.cpp) =====
// 0x1E1A38 UnpackKeyPair1104(a0, packedA, packedB, range): the 0x1104-type sibling of UnpackKeyPair (0x1E1760):
// unpacks two packed keys into full ones on the stack (A at sp, B at sp+0x30: word 0, time from +4, quaternion,
// six position / scale floats) and calls the function at 0x6F8D00 with (a0, &A, &B, 0).
// Packed key: +4 time, +8..+0xE four signed halves h -> h / 16383 (quaternion), +0x10..+0x1A six halves
// h -> h / 65535 * scale + offset, where range holds offsets at +0..+8 and +0x18..+0x20 and scales at +0xC..+0x14
// and +0x24..+0x2C. 0xA0-byte frame: return address at +0x60, f20..f25 at +0x70..+0x98.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e1a38 {
PS2X_DECOMP(0x1E1A38, UnpackKeyPair1104, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a0 = arg(ctx, 0), pa = arg(ctx, 1), pb = arg(ctx, 2), range = arg(ctx, 3);
    Frame f(ctx, 0xA0);
    g.st64(f.at(0x60), reg64(ctx, 31));
    for (int i = 0; i < 6; ++i)
        g.stf(f.at(0x70u + 8u * i), ctx->f[20 + i]);

    const float k65535 = fbits(0x477FFF00u), k16383 = fbits(0x467FFC00u);
    const uint32_t scaleOff[6] = {0xCu, 0x10u, 0x14u, 0x24u, 0x28u, 0x2Cu};
    const uint32_t baseOff[6] = {0x0u, 0x4u, 0x8u, 0x18u, 0x1Cu, 0x20u};
    const auto unpack = [&](uint32_t p, uint32_t out)
    {
        for (uint32_t i = 0; i < 4; ++i)
        {
            const int32_t h = static_cast<int16_t>(g.ld16(p + 8u + 2u * i));
            g.stf(out + 8u + 4u * i, div_s(cvtsw(h), k16383));
        }
        for (uint32_t i = 0; i < 6; ++i)
        {
            const int32_t h = g.ld16(p + 0x10u + 2u * i);
            const float v = mul_s(div_s(cvtsw(h), k65535), g.ldf(range + scaleOff[i]));
            g.stf(out + 0x18u + 4u * i, add_s(v, g.ldf(range + baseOff[i])));
        }
        g.stf(out + 4u, g.ldf(p + 4u));
        g.st32(out, 0u);
    };
    const uint32_t A = f.at(0), B = f.at(0x30);
    unpack(pa, A);
    const uint32_t bx = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(pb + 8u)));
    const uint32_t by = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(pb + 0xAu)));
    unpack(pb, B);
    const uint32_t fn = g.ld32(0x6F8D00u);

    // registers as the original leaves them at the call
    ctx->f[13] = g.ldf(pa + 4u);
    ctx->f[14] = g.ldf(range + 0x18u);
    ctx->f[15] = g.ldf(range + 0x1Cu);
    setReg(ctx, 8, bx);
    setReg(ctx, 9, by);
    setReg(ctx, 10, fn);
    setReg(ctx, 11, 0x700000u);
    call(rdram, ctx, runtime, fn, {a0, A, B, 0u});
    for (int i = 0; i < 6; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0x70u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0x60)));
    retVoid(ctx);
}
} // namespace fn_001e1a38

// ===== 0x1E1DD8 FreeOldestSlot_1E1DD8 (was 001e1dd8_FreeOldestSlot_1E1DD8.cpp) =====
// 0x1E1DD8 FreeOldestSlot_1E1DD8(): finds, in the used list at 0x33E6D8 (next +0), the free-able entry (+8 == 0)
// with the lowest age +0xC below the limit 0x33E6E8. Returns 0 when there is none. Otherwise rebuilds the used list
// (in reverse order) without it, releases its resource +0x10 (through the renderer's 0x730FC8 +0x10C when +0x14 is
// set, else 0x203448) and pushes it on the free list 0x33E6DC. An emptied used list clears the limit. Returns 1.
// The function list runs this entry on into the next function; only this first function is written here.
#include "ps2x_decomp.h"
namespace fn_001e1dd8 {
PS2X_DECOMP(0x1E1DD8, FreeOldestSlot_1E1DD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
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
    const uint32_t usedList = 0x33E6D8u, freeList = 0x33E6DCu, limit = 0x33E6E8u;
    int32_t best = static_cast<int32_t>(g.ld32(limit));
    uint32_t found = 0;
    for (uint32_t e = g.ld32(usedList); e != 0; e = g.ld32(e))
    {
        if (g.ld32(e + 8u) != 0)
            continue;
        const int32_t age = static_cast<int32_t>(g.ld32(e + 0xCu));
        if (age < best)
        {
            best = age;
            found = e;
        }
    }
    if (found == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t e = g.ld32(usedList);
    g.st32(usedList, 0);
    while (e != 0)
    {
        const uint32_t next = g.ld32(e);
        if (e != found)
        {
            g.st32(e, g.ld32(usedList));
            g.st32(usedList, e);
        }
        else
        {
            if (g.ld32(e + 0x14u) != 0)
                call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x10Cu), {g.ld32(e + 0x10u), static_cast<uint32_t>(best)}); // a1 still holds the lowest age
            else
                call(rdram, ctx, runtime, 0x203448u, {g.ld32(e + 0x10u), static_cast<uint32_t>(best)});
            g.st32(e, g.ld32(freeList));
            g.st32(freeList, e);
        }
        e = next;
    }
    if (g.ld32(usedList) == 0)
        g.st32(limit, 0);
    ret(ctx, 1);
}
} // namespace fn_001e1dd8

// ===== 0x1E1F10 ReleaseSlotById (was 001e1f10_ReleaseSlotById.cpp) =====
// 0x1E1F10 ReleaseSlotById(id, release): finds the slot with this id in the list at 0x33E6D8 (next +0, data +4,
// busy +8, id +0x10, own free function +0x14). Not found: returns 0.
// release == 0: stores the id at data+0x10 (data may be 0: the original writes to address 0x10 then), and when data
// is set calls 0x1E0D70 (type 0x1101) or 0x1E11E0 (type 0x1102) with (data, data+0x10) by the type word that data+0
// points to. Returns 1.
// release != 0: busy slot: returns 1. Else empties the list and walks it, pushing each slot back on the front (so the
// order reverses) except the found one, which is freed (the function at 0x7310D4 when +0x14 is set, else 0x203448,
// with its id) and pushed on the free list at 0x33E6DC. If the list ends up empty clears 0x33E6E8. Returns 0.
// 0x80-byte frame: return address at +0, s6 +0x10, s5 +0x20, s4 +0x30, s3 +0x40, s2 +0x50, s1 +0x60, s0 +0x70.
#include "ps2x_decomp.h"
namespace fn_001e1f10 {
PS2X_DECOMP(0x1E1F10, ReleaseSlotById, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kList = 0x33E6D8u, kFree = 0x33E6DCu, kCount = 0x33E6E8u, kFreeFn = 0x7310D4u;
    const uint64_t id = reg64(ctx, 4);
    const uint32_t release = arg(ctx, 1);
    Frame f(ctx, 0x80);
    uint64_t s[14];
    std::memcpy(s, &ctx->r[16], sizeof s);
    const uint32_t slotOff[7] = {0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u, 0x10u};
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(slotOff[i]), s[2 * i]);
        g.st64(f.at(slotOff[i] + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));

    uint32_t result = 0;
    uint32_t slot = g.ld32(kList);
    uint64_t slotId = 0;
    while (slot != 0)
    {
        slotId = static_cast<uint64_t>(sext(g.ld32(slot + 0x10u)));
        if (slotId == id)
            break;
        slot = g.ld32(slot);
    }
    if (slot != 0)
    {
        if (release == 0)
        {
            const uint32_t data = g.ld32(slot + 4u);
            g.st32(data + 0x10u, static_cast<uint32_t>(slotId));
            const uint32_t obj = g.ld32(slot + 4u);
            if (obj != 0)
            {
                const uint32_t type = g.ld32(g.ld32(obj));
                if (type == 0x1101u)
                    call(rdram, ctx, runtime, 0x1E0D70u, {obj, g.ld32(obj + 0x10u)});
                else if (type == 0x1102u)
                    call(rdram, ctx, runtime, 0x1E11E0u, {obj, g.ld32(obj + 0x10u)});
            }
            result = 1;
        }
        else if (g.ld32(slot + 8u) != 0)
        {
            result = 1;
        }
        else
        {
            uint32_t next = g.ld32(kList);
            g.st32(kList, 0u);
            uint32_t cur = next;
            while (next != 0)
            {
                next = g.ld32(next);
                if (cur == slot)
                {
                    if (g.ld32(slot + 0x14u) != 0)
                    {
                        const uint32_t fn = g.ld32(kFreeFn);
                        setReg(ctx, 2, fn);
                        call(rdram, ctx, runtime, fn, {g.ld32(slot + 0x10u)});
                    }
                    else
                    {
                        call(rdram, ctx, runtime, 0x203448u, {g.ld32(slot + 0x10u)});
                    }
                    g.st32(cur, g.ld32(kFree));
                    g.st32(kFree, cur);
                }
                else
                {
                    g.st32(cur, g.ld32(kList));
                    g.st32(kList, cur);
                }
                cur = next;
            }
            if (g.ld32(kList) == 0)
                g.st32(kCount, 0u);
            result = 0;
        }
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    ret(ctx, result);
}
} // namespace fn_001e1f10

// ===== 0x1E2078 AnimCacheRef (was 001e2078_AnimCacheRef.cpp) =====
// 0x1E2078 AnimCacheRef(anim, acquire): reference-counts an animation's decoded-key buffer in the cache.
// Cache globals: used entries 0x33E6D8, free entries 0x33E6DC, entries in use 0x33E6E0, bytes in use 0x33E6E4, a use
// clock 0x33E6E8. Entry: {next +0, anim +4, in use +8, last use +0xC, buffer +0x10, own allocation +0x14}. The
// anim's count is at *(anim+0x14); its size is anim+4 keys of (header anim+0)+8 bytes; its buffer pointer is +0x10.
// acquire, first reference: clock++, in use++, bytes += size. If the anim already has an entry its buffer is checked
// with 0x203478(buffer, size); when that moved it, the entry and the anim get the new one and the keys are decoded
// again (0x1E0D70 for header type 0x1101, 0x1E11E0 for 0x1102). Otherwise (no free entry: 0x1E1DD8() first) a
// buffer comes from the pool 0x203420(size, 0x1E1F10), or, when 0x1E1DD8() frees nothing more, from the engine's
// malloc (0x730FC8+0x108)(size, 0x40000) after 0x203470() (own allocation = 1), retried until one is got; a free
// entry takes it, the keys are decoded into it and it goes on the used list. Then the count goes up.
// release: the count goes down; at 0 clock++, in use--, bytes -= size, the anim's entry (searched without an end
// check, as the original does) is marked unused (+8 = 0, +0xC = clock) and the anim's buffer cleared. If it owns its
// allocation, the used list is rebuilt without it (reversed), its buffer freed (engine free +0x10C, else 0x203448)
// and it goes on the free list; with no used entry left the clock restarts at 0. Returns anim.
// 0xA0-byte frame: ra at +0, fp at +0x10, s7 +0x20, s6 +0x30, s5 +0x40, s4 +0x50, s3 +0x60, s2 +0x70, s1 +0x80, s0 +0x90.
#include "ps2x_decomp.h"
namespace fn_001e2078 {
PS2X_DECOMP(0x1E2078, AnimCacheRef, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kUsed = 0x33E6D8u, kFree = 0x33E6DCu, kCount = 0x33E6E0u, kBytes = 0x33E6E4u, kClock = 0x33E6E8u;
    constexpr uint32_t kEngine = 0x730FC8u;
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t anim64 = reg64(ctx, 4), acquire = reg64(ctx, 5);
    const uint32_t anim = static_cast<uint32_t>(anim64);
    Frame f(ctx, 0xA0);
    uint64_t s[18]; // s0-s7, then fp
    std::memcpy(s, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(s + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    static const uint32_t kSlot[8] = {0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u};
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(kSlot[i]), s[2 * i]);
        g.st64(f.at(kSlot[i] + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0x10u), s[16]);
    g.st64(f.at(0x18u), s[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], s + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, anim64);
        retVoid(ctx);
    };
    setReg64(ctx, 19, anim64);
    const uint32_t refs = g.ld32(anim + 0x14u);
    setReg(ctx, 21, refs);
    const auto addRef = [&]() { g.st32(refs, g.ld32(refs) + 1u); };
    // the anim's keys into a buffer: 0x1E0D70 / 0x1E11E0 by the header type; v1 / a0 as the type test leaves them
    const auto decode = [&](uint64_t buffer, bool passBuffer) {
        const uint32_t type = g.ld32(g.ld32(anim));
        setReg(ctx, 3, 0x1101u);
        setReg(ctx, 4, type);
        if (type == 0x1101u || type == 0x1102u)
        {
            if (passBuffer)
                setReg64(ctx, 5, buffer);
            setReg64(ctx, 4, anim64);
            call(rdram, ctx, runtime, type == 0x1101u ? 0x1E0D70u : 0x1E11E0u);
        }
    };
    if (acquire != 0)
    {
        if (g.ld32(refs) != 0)
        {
            addRef();
            finish();
            return;
        }
        g.st32(kClock, g.ld32(kClock) + 1u);
        g.st32(kCount, g.ld32(kCount) + 1u);
        const uint32_t size = g.ld32(anim + 4u) * g.ld32(g.ld32(anim) + 8u);
        const uint32_t bytes = g.ld32(kBytes) + size;
        g.st32(kBytes, bytes);
        setReg(ctx, 4, g.ld32(anim + 4u));
        setReg(ctx, 5, bytes);
        setReg(ctx, 6, 0x340000u);
        setReg(ctx, 7, 0x340000u);
        setReg(ctx, 8, 0x340000u);
        setReg(ctx, 30, 0x340000u);
        setReg(ctx, 18, size);
        // the anim's entry on the used list
        uint32_t entry = g.ld32(kUsed);
        while (entry != 0 && sx(g.ld32(entry + 4u)) != anim64)
            entry = g.ld32(entry);
        setReg(ctx, 16, entry);
        if (entry != 0)
        {
            call(rdram, ctx, runtime, 0x203478u, {g.ld32(entry + 0x10u), size});
            const uint64_t buffer = reg64(ctx, 2);
            setReg64(ctx, 5, buffer);
            if (sx(g.ld32(entry + 0x10u)) != buffer)
            {
                g.st32(entry + 0x10u, static_cast<uint32_t>(buffer));
                g.st32(anim + 0x10u, static_cast<uint32_t>(buffer));
                if (anim64 != 0)
                    decode(buffer, false);
            }
            g.st32(anim + 0x10u, g.ld32(entry + 0x10u));
            g.st32(entry + 8u, 1u);
            setReg(ctx, 3, 0x340000u);
            g.st32(entry + 0xCu, g.ld32(kClock));
            addRef();
            finish();
            return;
        }
        setReg(ctx, 3, 0x340000u);
        setReg(ctx, 23, 0x340000u);
        if (g.ld32(kFree) == 0)
            call(rdram, ctx, runtime, 0x1E1DD8u);
        setReg(ctx, 20, 0);
        setReg(ctx, 22, kEngine);
        setReg(ctx, 16, 0x1E0000u);
        uint32_t own = 0;
        uint64_t buffer = 0;
        for (;;)
        {
            call(rdram, ctx, runtime, 0x203420u, {size, 0x1E1F10u});
            buffer = reg64(ctx, 2);
            setReg64(ctx, 17, buffer);
            if (buffer != 0)
                break;
            call(rdram, ctx, runtime, 0x1E1DD8u);
            if (reg64(ctx, 2) != 0)
                continue;
            own = 1;
            setReg(ctx, 20, own);
            call(rdram, ctx, runtime, 0x203470u);
            call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {size, 0x40000u});
            buffer = reg64(ctx, 2);
            setReg64(ctx, 17, buffer);
            if (buffer != 0)
                break;
        }
        const uint32_t fresh = g.ld32(kFree);
        setReg(ctx, 16, fresh);
        setReg(ctx, 3, g.ld32(fresh));
        g.st32(kFree, g.ld32(fresh));
        g.st32(fresh + 8u, 1u);
        setReg(ctx, 3, 0x340000u);
        g.st32(fresh + 0x10u, static_cast<uint32_t>(buffer));
        g.st32(fresh + 4u, anim);
        g.st32(fresh + 0x14u, own);
        g.st32(fresh + 0xCu, g.ld32(kClock));
        g.st32(anim + 0x10u, static_cast<uint32_t>(buffer));
        if (anim64 != 0)
            decode(buffer, true);
        g.st32(fresh, g.ld32(kUsed));
        g.st32(kUsed, fresh);
        addRef();
        finish();
        return;
    }
    // release
    const uint32_t left = g.ld32(refs) - 1u;
    g.st32(refs, left);
    if (left != 0)
    {
        finish();
        return;
    }
    g.st32(kClock, g.ld32(kClock) + 1u);
    g.st32(kCount, g.ld32(kCount) - 1u);
    const uint32_t header = g.ld32(anim);
    const uint32_t bytes = g.ld32(kBytes) - g.ld32(anim + 4u) * g.ld32(header + 8u);
    g.st32(kBytes, bytes);
    setReg(ctx, 4, header);
    setReg(ctx, 5, bytes);
    setReg(ctx, 6, 0x340000u);
    setReg(ctx, 7, 0x340000u);
    setReg(ctx, 8, 0x340000u);
    setReg(ctx, 30, 0x340000u);
    uint32_t entry = g.ld32(kUsed); // no end check
    while (sx(g.ld32(entry + 4u)) != anim64)
        entry = g.ld32(entry);
    setReg(ctx, 18, entry);
    g.st32(entry + 8u, 0);
    setReg(ctx, 3, 0x340000u);
    g.st32(entry + 0xCu, g.ld32(kClock));
    g.st32(anim + 0x10u, 0);
    uint32_t rest = g.ld32(kUsed);
    setReg(ctx, 17, rest);
    if (g.ld32(entry + 0x14u) == 0)
    {
        finish();
        return;
    }
    g.st32(kUsed, 0);
    if (rest != 0)
    {
        setReg(ctx, 21, 0x340000u);
        setReg(ctx, 22, kEngine);
        setReg(ctx, 20, 0x340000u);
        for (uint32_t e = rest; e != 0; e = rest)
        {
            setReg(ctx, 16, e);
            rest = g.ld32(rest);
            setReg(ctx, 17, rest);
            if (e == entry)
            {
                if (g.ld32(e + 0x14u) != 0)
                    call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {g.ld32(e + 0x10u)});
                else
                    call(rdram, ctx, runtime, 0x203448u, {g.ld32(e + 0x10u)});
                g.st32(e, g.ld32(kFree));
                g.st32(kFree, e);
            }
            else
            {
                g.st32(e, g.ld32(kUsed));
                g.st32(kUsed, e);
            }
        }
    }
    if (g.ld32(kUsed) == 0)
        g.st32(kClock, 0);
    finish();
}
} // namespace fn_001e2078

// ===== 0x1E2408 ReleaseKeyList (was 001e2408_ReleaseKeyList.cpp) =====
// 0x1E2408 ReleaseKeyList(list): null: returns -1. For a 0x1101 / 0x1102 list (type word via list+0) with a
// positive count (the word list+0x14 points to), calls 0x1E2078(list, 0) that many times. Then finds the slot of
// the slot list at 0x33E6D8 whose data (+4) is this list; if there is one, empties the slot list and walks it,
// pushing each slot back on the front (the order reverses) except that one, which is freed (the function at
// 0x7310D4 when +0x14 is set, else 0x203448, with its id at +0x10) and pushed on the free list at 0x33E6DC; if the
// slot list ends up empty, clears 0x33E6E8. Returns 0 when there was a count, else 1.
// (The same walk as ReleaseSlotById 0x1E1F10.) 0x80-byte frame: return address at +0, s6..s0 at +0x10..+0x70.
#include "ps2x_decomp.h"
namespace fn_001e2408 {
PS2X_DECOMP(0x1E2408, ReleaseKeyList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kList = 0x33E6D8u, kFree = 0x33E6DCu, kCount = 0x33E6E8u, kFreeFn = 0x7310D4u;
    const uint64_t list64 = reg64(ctx, 4);
    const uint32_t list = static_cast<uint32_t>(list64);
    Frame f(ctx, 0x80);
    uint64_t s[14];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(0x70u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x78u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));

    int32_t result = -1;
    if (list64 != 0)
    {
        const uint32_t type = g.ld32(g.ld32(list));
        setReg(ctx, 5, type);
        int32_t count = -1;
        if (type == 0x1101u)
        {
            const int32_t n = static_cast<int32_t>(g.ld32(g.ld32(list + 0x14u)));
            if (n >= 1)
                count = n;
        }
        if (type == 0x1102u)
        {
            const int32_t n = static_cast<int32_t>(g.ld32(g.ld32(list + 0x14u)));
            if (n >= 1)
                count = n;
        }
        uint32_t slot = g.ld32(kList);
        while (slot != 0 && static_cast<uint64_t>(sext(g.ld32(slot + 4u))) != list64)
            slot = g.ld32(slot);
        result = 1;
        if (count > 0)
        {
            do
            {
                call(rdram, ctx, runtime, 0x1E2078u, {list, 0u});
                --count;
            } while (count > 0);
            result = 0;
        }
        if (slot != 0)
        {
            uint32_t next = g.ld32(kList);
            g.st32(kList, 0u);
            uint32_t cur = next;
            while (next != 0)
            {
                next = g.ld32(next);
                if (cur == slot)
                {
                    if (g.ld32(cur + 0x14u) != 0)
                    {
                        const uint32_t fn = g.ld32(kFreeFn);
                        setReg(ctx, 2, fn);
                        call(rdram, ctx, runtime, fn, {g.ld32(cur + 0x10u)});
                    }
                    else
                    {
                        call(rdram, ctx, runtime, 0x203448u, {g.ld32(cur + 0x10u)});
                    }
                    g.st32(cur, g.ld32(kFree));
                    g.st32(kFree, cur);
                }
                else
                {
                    g.st32(cur, g.ld32(kList));
                    g.st32(kList, cur);
                }
                cur = next;
            }
            if (g.ld32(kList) == 0)
                g.st32(kCount, 0u);
        }
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    ret(ctx, static_cast<uint32_t>(result));
}
} // namespace fn_001e2408

// ===== 0x1E2618 RegisterKeyTypes (was 001e2618_RegisterKeyTypes.cpp) =====
// 0x1E2618 RegisterKeyTypes(): puts the 100 0x18-byte slots at 0x6F8D08..0x6F9668 on the free list at 0x33E6DC
// (each pushed on the front), then registers the key chunk types with 0x275CF8(&desc), desc being a 0x34-byte
// descriptor on the stack: 0x1101 (key lists: 0x1E2958 / 0x1E28B0 / 0x1E2A40 / 0x1E2078), 0x1103 (packed keys,
// 0x14 bytes: UnpackKeyPair 0x1E1760, ReadKeyBlock 0x1E0B18, WriteKeyBlock 0x1E08C0), then, from a copy of the
// descriptor 0x275F30(0x44A07195) finds (none there: returns 1), 0x1102 (its +0x14 function kept at 0x6F8D00), and
// 0x1104 (packed keys, 0x1C bytes: UnpackKeyPair1104 0x1E1A38). Returns 1 when the last registration works, 0 when
// any fails. 0xE0-byte frame: return address at +0x40, fp +0x50, s7..s0 at +0x60..+0xD0.
#include "ps2x_decomp.h"
namespace fn_001e2618 {
PS2X_DECOMP(0x1E2618, RegisterKeyTypes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kFree = 0x33E6DCu, kPool = 0x6F8D08u, kPoolEnd = kPool + 0x960u, kFn1102 = 0x6F8D00u;
    Frame f(ctx, 0xE0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8); // s0..s7
    std::memcpy(s + 16, &ctx->r[30], 16);  // fp
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xD0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xD8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x50), s[16]);
    g.st64(f.at(0x58), s[17]);
    g.st64(f.at(0x40), reg64(ctx, 31));

    uint32_t head = g.ld32(kFree);
    for (uint32_t slot = kPool; static_cast<int32_t>(slot) < static_cast<int32_t>(kPoolEnd); slot += 0x18u)
    {
        g.st32(kFree, slot);
        g.st32(slot, head);
        head = g.ld32(kFree);
    }

    const uint32_t d = f.at(0);
    const auto put = [&](uint32_t o, uint32_t v) { g.st32(d + o, v); };
    // s registers hold the shared reader functions through the calls, as in the original
    setReg(ctx, 16, 0x24u);
    setReg(ctx, 17, 0x14u);
    setReg(ctx, 18, 0x1E2A40u);
    setReg(ctx, 19, 0x251120u);
    setReg(ctx, 20, 0x251868u);
    setReg(ctx, 21, 0x2521A8u);
    setReg(ctx, 30, 0x1E2958u);
    put(0x0u, 0x1101u);
    put(0x14u, 0x251230u);
    put(0x1Cu, 0x252038u);
    put(0x4u, 0x24u);
    put(0x8u, 0x24u);
    put(0xCu, 0x251120u);
    put(0x10u, 0x251868u);
    put(0x18u, 0x2521A8u);
    put(0x20u, 0x1E2958u);
    put(0x24u, 0x1E28B0u);
    put(0x28u, 0x1E2A40u);
    put(0x2Cu, 0x14u);
    put(0x30u, 0x1E2078u);
    setReg(ctx, 2, 0x1E28B0u);
    setReg(ctx, 3, 0x1E2078u);
    uint32_t result = 0;
    call(rdram, ctx, runtime, 0x275CF8u, {d, 0x252038u, 0x251230u});
    if (reg64(ctx, 2) != 0)
    {
        setReg(ctx, 22, 0x1E08C0u);
        setReg(ctx, 23, 0x1E0B18u);
        put(0x0u, 0x1103u);
        put(0x4u, 0x24u);
        put(0xCu, 0x251120u);
        put(0x10u, 0x251868u);
        put(0x14u, 0x1E1760u);
        put(0x18u, 0x2521A8u);
        put(0x2Cu, 0x18u);
        put(0x8u, 0x14u);
        put(0x1Cu, 0u);
        put(0x20u, 0x1E0B18u);
        put(0x24u, 0x1E08C0u);
        put(0x28u, 0x1E2A40u);
        put(0x30u, 0u);
        setReg(ctx, 2, 0x1103u);
        setReg(ctx, 3, 0x18u);
        call(rdram, ctx, runtime, 0x275CF8u, {d, 0x1E1760u});
        if (reg64(ctx, 2) != 0)
        {
            const uint32_t base = call(rdram, ctx, runtime, 0x275F30u, {0x44A07195u});
            if (reg64(ctx, 2) == 0)
            {
                result = 1;
            }
            else
            {
                uint8_t copy[0x30];
                for (uint32_t i = 0; i < 0x30u; ++i)
                    copy[i] = g.ld8(base + i);
                const uint32_t last = g.ld32(base + 0x30u);
                for (uint32_t i = 0; i < 0x30u; ++i)
                    g.st8(d + i, copy[i]);
                g.st32(d + 0x30u, last);
                uint64_t q[6];
                std::memcpy(q, copy, sizeof q);
                setReg64(ctx, 3, q[3]);
                g.st32(kFn1102, g.ld32(d + 0x14u));
                put(0x20u, 0x1E2958u);
                put(0x0u, 0x1102u);
                put(0x24u, 0x1E28B0u);
                put(0x2Cu, 0x14u);
                put(0x30u, 0x1E2078u);
                put(0x28u, 0x1E2A40u);
                setReg(ctx, 3, 0x1102u);
                call(rdram, ctx, runtime, 0x275CF8u, {d, 0x1E28B0u, 0x1E2078u});
                if (reg64(ctx, 2) != 0)
                {
                    put(0x0u, 0x1104u);
                    put(0x8u, 0x1Cu);
                    put(0x14u, 0x1E1A38u);
                    put(0x20u, 0x1E0B18u);
                    put(0x24u, 0x1E08C0u);
                    put(0x28u, 0x1E2A40u);
                    put(0x2Cu, 0x30u);
                    put(0x1Cu, 0u);
                    put(0x30u, 0u);
                    setReg(ctx, 2, 0x1E1A38u);
                    setReg(ctx, 3, 0x1Cu);
                    call(rdram, ctx, runtime, 0x275CF8u, {d, 0x30u});
                    setReg64(ctx, 3, reg64(ctx, 2));
                    result = reg64(ctx, 2) != 0 ? 1u : 0u;
                }
            }
        }
    }
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    setReg64(ctx, 31, g.ldu64(f.at(0x40)));
    ret(ctx, result);
}
} // namespace fn_001e2618

// ===== 0x1E28B0 WriteChunkData (was 001e28b0_WriteChunkData.cpp) =====
// 0x1E28B0 WriteChunkData(chunk, stream): for chunks of kind 0x1101 / 0x1102 (word at the record chunk+0 points to)
// the data {size +0x10, bytes +4} of the object at chunk+0x14: when the size is not 0 it is written as a 4-byte
// value (0x249E08(stream, &size, 4), size on the stack: 0x40-byte frame, return address at +0x10, s1 at +0x20, s0 at
// +0x30), then the bytes (0x24D6A8(stream, bytes, size)), and 1 is returned. Else (or for no chunk) returns 0.
#include "ps2x_decomp.h"
namespace fn_001e28b0 {
PS2X_DECOMP(0x1E28B0, WriteChunkData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t chunk = arg(ctx, 0);
    const uint64_t stream = reg64(ctx, 5);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(f.at(0), 0);
    const uint32_t head = g.ld32(chunk);
    uint32_t bytes = 0;
    for (const uint32_t kind : {0x1101u, 0x1102u})
    {
        if (g.ld32(head) == kind)
        {
            const uint32_t data = g.ld32(chunk + 0x14u);
            g.st32(f.at(0), g.ld32(data + 0x10u));
            bytes = g.ld32(data + 4u);
        }
    }
    if (g.ld32(f.at(0)) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, f.at(0));
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    setReg(ctx, 6, g.ld32(f.at(0)));
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, bytes);
    call(rdram, ctx, runtime, 0x24D6A8u);
    ret(ctx, 1);
}
} // namespace fn_001e28b0

// ===== 0x1E2958 ReadMeshBlock1101 (was 001e2958_ReadMeshBlock1101.cpp) =====
// 0x1E2958 ReadMeshBlock1101(stream, chunk): reads into the chunk's buffer (+0x10) a 0x10-byte header, then the two
// parts whose sizes it gives (+4, +8) right after it (0x24D518(stream, dst, size) each). When the chunk's type word
// (first word of +0) is 0x1101 or 0x1102, fills the record at +0x14: +0 = 0, +4 = buffer, +8 = first part, +0xC =
// second part, +0x10 = 0x10 + both sizes. Returns chunk (whole register). 0x60-byte frame: return address at +0,
// s4..s0 at +0x10..+0x50.
#include "ps2x_decomp.h"
namespace fn_001e2958 {
PS2X_DECOMP(0x1E2958, ReadMeshBlock1101, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), chunk64 = reg64(ctx, 5);
    const uint32_t chunk = static_cast<uint32_t>(chunk64);
    Frame f(ctx, 0x60);
    uint64_t s[10];
    std::memcpy(s, &ctx->r[16], 80);
    g.st64(f.at(0x50), s[0]);
    g.st64(f.at(0x58), s[1]);
    g.st64(f.at(0x40), s[2]);
    g.st64(f.at(0x48), s[3]);
    g.st64(f.at(0x30), s[4]);
    g.st64(f.at(0x38), s[5]);
    g.st64(f.at(0x20), s[6]);
    g.st64(f.at(0x28), s[7]);
    g.st64(f.at(0x10), s[8]);
    g.st64(f.at(0x18), s[9]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 18, chunk64);
    const uint32_t buf = g.ld32(chunk + 0x10u);
    const uint32_t first = buf + 0x10u;
    setReg(ctx, 17, buf);
    setReg(ctx, 20, first);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, buf);
    setReg(ctx, 6, 0x10u);
    call(rdram, ctx, runtime, 0x24D518u);
    setReg(ctx, 6, g.ld32(buf + 4u));
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, first);
    call(rdram, ctx, runtime, 0x24D518u);
    const uint32_t size1 = g.ld32(buf + 4u);
    const uint32_t second = first + size1;
    setReg(ctx, 19, second);
    setReg(ctx, 16, size1 + 0x10u);
    setReg64(ctx, 4, stream);
    setReg(ctx, 6, g.ld32(buf + 8u));
    setReg(ctx, 5, second);
    call(rdram, ctx, runtime, 0x24D518u);
    const uint32_t total = size1 + 0x10u + g.ld32(buf + 8u);
    // Fills the chunk's record (the order of the stores differs between the two types).
    const uint32_t type = g.ld32(g.ld32(chunk));
    if (type == 0x1101u)
    {
        const uint32_t rec = g.ld32(chunk + 0x14u);
        g.st32(rec, 0);
        g.st32(rec + 0x10u, total);
        g.st32(rec + 4u, buf);
        g.st32(rec + 0xCu, second);
        g.st32(rec + 8u, first);
    }
    if (g.ld32(g.ld32(chunk)) == 0x1102u)
    {
        const uint32_t rec = g.ld32(chunk + 0x14u);
        g.st32(rec + 0x10u, total);
        g.st32(rec + 4u, buf);
        g.st32(rec + 0xCu, second);
        g.st32(rec + 8u, first);
        g.st32(rec, 0);
    }
    setReg(ctx, 3, g.ld32(g.ld32(chunk)));
    setReg(ctx, 4, 0x1102u);
    setReg(ctx, 5, 0x1101u);
    std::memcpy(&ctx->r[16], s, 80);
    setReg64(ctx, 2, chunk64);
    retVoid(ctx);
}
} // namespace fn_001e2958

// ===== 0x1E2A40 ChunkHeaderSize (was 001e2a40_ChunkHeaderSize.cpp) =====
// 0x1E2A40 ChunkHeaderSize(chunk): by the kind word at the record the first word of chunk points to: 0x1101 or 0x1102
// -> (word at +0x10 of the object at chunk+0x14) + 4; 0x1103 -> count (chunk+4) * 20 + 0x18; 0x1104 -> count * 28 +
// 0x30; anything else (or chunk 0) -> 0.
#include "ps2x_decomp.h"
namespace fn_001e2a40 {
PS2X_DECOMP(0x1E2A40, ChunkHeaderSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t chunk = arg(ctx, 0);
    uint32_t size = 0;
    if (chunk != 0)
    {
        const uint32_t kind = g.ld32(g.ld32(chunk));
        if (kind == 0x1101u || kind == 0x1102u)
            size = g.ld32(g.ld32(chunk + 0x14u) + 0x10u) + 4u;
        else if (kind == 0x1103u)
            size = g.ld32(chunk + 4u) * 20u + 0x18u;
        else if (kind == 0x1104u)
            size = g.ld32(chunk + 4u) * 28u + 0x30u;
    }
    ret(ctx, size);
}
} // namespace fn_001e2a40

// ===== 0x1E2AC8 SnapCloseKeys_1E2AC8 (was 001e2ac8_SnapCloseKeys_1E2AC8.cpp) =====
// 0x1E2AC8 SnapCloseKeys_1E2AC8(set): set +4 items of size *(set +0)+8 at set +0x10, each with a pointer at +0 to its
// previous key and a time at +4. For every item with time t > 0 whose previous key's time p is just before it
// (0 < t - p <= 0.002), every item with a time in (p, t] is moved back to p. The count +4 is re-read each step.
// Returns 0 once the loop ran (the last count compare), else v0 as it was.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e2ac8 {
PS2X_DECOMP(0x1E2AC8, SnapCloseKeys_1E2AC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0);
    const float snapGap = asFloat(0x3B03126Fu); // 0.002
    auto item = [&](int32_t i) { return g.ld32(set + 0x10u) + static_cast<uint32_t>(i * static_cast<int32_t>(g.ld32(g.ld32(set) + 8u))); };
    auto count = [&]() { return static_cast<int32_t>(g.ld32(set + 4u)); };
    int32_t n = count();
    if (n <= 0)
    {
        retVoid(ctx);
        return;
    }
    float f0 = ctx->f[0];
    for (int32_t i = 0; i < n; n = count())
    {
        const uint32_t it = item(i);
        const float t = g.ldf(it + 4u);
        ++i;
        if (!setCC(ctx, FPU_C_LT_S(0.0f, t)))
            continue;
        const float p = g.ldf(g.ld32(it) + 4u);
        const float d = FPU_SUB_S(t, p);
        f0 = d;
        if (!setCC(ctx, FPU_C_LT_S(0.0f, d)) || !setCC(ctx, FPU_C_LE_S(d, snapGap)))
            continue;
        if (n <= 0)
            continue;
        for (int32_t j = 0; j < count(); ++j)
        {
            const uint32_t other = item(j);
            const float v = g.ldf(other + 4u);
            f0 = v;
            if (setCC(ctx, FPU_C_LT_S(p, v)) && setCC(ctx, FPU_C_LE_S(v, t)))
                g.stf(other + 4u, p);
        }
    }
    ctx->f[0] = f0;
    ret(ctx, 0);
}
} // namespace fn_001e2ac8

// ===== 0x1E2BB8 QuatToMatrix (was 001e2bb8_QuatToMatrix.cpp) =====
// 0x1E2BB8 QuatToMatrix(out, key): builds a rotation matrix on the stack from the quaternion (x, y, z, w) at
// key+8..+0x14 (rows at sp+0x40, +0x50, +0x60, the w column untouched, int 3 at +0x4C, the products kept at
// sp+0x80..+0xA8), makes a second matrix at sp with 0x24BA90(sp, key+0x24, 0), multiplies them into out with
// 0x24B670(out, sp, sp+0x40), copies the 12 bytes at key+0x18 (maybe unaligned) to out+0x30 and clears bit 17 of
// out+0xC. Returns that word. 0xE0-byte frame: return address at +0xB0, s1 at +0xC0, s0 at +0xD0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e2bb8 {
PS2X_DECOMP(0x1E2BB8, QuatToMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), key = arg(ctx, 1);
    Frame f(ctx, 0xE0);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0xD0), s[0]);
    g.st64(f.at(0xD8), s[1]);
    g.st64(f.at(0xC0), s[2]);
    g.st64(f.at(0xC8), s[3]);
    g.st64(f.at(0xB0), reg64(ctx, 31));
    setReg64(ctx, 16, key);
    setReg64(ctx, 17, out);

    const float x = g.ldf(key + 8u), y = g.ldf(key + 0xCu), z = g.ldf(key + 0x10u), w = g.ldf(key + 0x14u);
    const float xx = mul_s(x, x), yy = mul_s(y, y), zz = mul_s(z, z);
    const float wz = mul_s(w, z), yz = mul_s(y, z), wx = mul_s(w, x), zx = mul_s(z, x);
    const float wy = mul_s(w, y), xy = mul_s(x, y);
    g.stf(f.at(0x80), xx);
    g.st32(f.at(0x4C), 3u);
    g.stf(f.at(0x84), yy);
    g.stf(f.at(0x88), zz);
    g.stf(f.at(0xA8), wz);
    g.stf(f.at(0x90), yz);
    g.stf(f.at(0xA0), wx);
    g.stf(f.at(0x94), zx);
    g.st32(f.at(0x70), 0u);
    g.stf(f.at(0xA4), wy);
    g.stf(f.at(0x98), xy);
    g.st32(f.at(0x74), 0u);
    g.st32(f.at(0x78), 0u);
    const float one = fbits(0x3F800000u);
    const float xxyy = add_s(xx, yy), yyzz = add_s(yy, zz), xxzz = add_s(xx, zz);
    const float m22 = sub_s(one, add_s(xxyy, xxyy));
    const float m00 = sub_s(one, add_s(yyzz, yyzz));
    const float m11 = sub_s(one, add_s(xxzz, xxzz));
    const float a = add_s(xy, wz), b = sub_s(zx, wy), c = sub_s(xy, wz);
    const float d = add_s(yz, wx), e = add_s(zx, wy), h = sub_s(yz, wx);
    g.stf(f.at(0x68), m22);
    g.stf(f.at(0x40), m00);
    g.stf(f.at(0x44), add_s(a, a));
    g.stf(f.at(0x48), add_s(b, b));
    g.stf(f.at(0x50), add_s(c, c));
    g.stf(f.at(0x54), m11);
    g.stf(f.at(0x58), add_s(d, d));
    g.stf(f.at(0x60), add_s(e, e));
    g.stf(f.at(0x64), add_s(h, h));

    // Registers as the original leaves them at the first call.
    ctx->f[12] = m11;
    setReg(ctx, 2, 3u);
    call(rdram, ctx, runtime, 0x24BA90u, {f.at(0), key + 0x24u, 0u});
    call(rdram, ctx, runtime, 0x24B670u, {out, f.at(0), f.at(0x40)});

    // ldl/ldr + sdl/sdr: 8 bytes that may be unaligned, then one word.
    uint8_t bytes[8];
    for (uint32_t i = 0; i < 8; ++i)
        bytes[i] = g.ld8(key + 0x18u + i);
    const uint32_t tail = g.ld32(key + 0x20u);
    for (uint32_t i = 0; i < 8; ++i)
        g.st8(out + 0x30u + i, bytes[i]);
    g.st32(out + 0x38u, tail);
    const uint32_t flags = g.ld32(out + 0xCu) & 0xFFFDFFFFu;
    g.st32(out + 0xCu, flags);
    std::memcpy(&ctx->r[16], s, 32);
    ret(ctx, flags);
}
} // namespace fn_001e2bb8

// ===== 0x1E2D20 SlerpKeys (was 001e2d20_SlerpKeys.cpp) =====
// 0x1E2D20 SlerpKeys(out, a, b, t in f12): spherical blend of a's and b's quaternions (+8..+0x14) into out. When
// their dot product is negative, b's quaternion is negated in place (and the dot). Below a dot of 0.999 the weights
// are sin((1-t)θ)/sinθ and sin(tθ)/sinθ with θ = acos(dot) (0x26CC80 acos, 0x26C590 sin), else 1-t and t. The six
// floats at +0x18..+0x2C are then blended as a + w * (b - a) using the second weight, as the original does (so not
// with t itself when the slerp path ran). f0 = the last w * (b - a).
// 0x60-byte frame: return address at +0, s2 +0x10, s1 +0x20, s0 +0x30, f20 +0x40, f21 +0x48, f22 +0x50, f23 +0x58.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e2d20 {
PS2X_DECOMP(0x1E2D20, SlerpKeys, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float t = ctx->f[12];
    Frame f(ctx, 0x60);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), s[4]);
    g.st64(f.at(0x18), s[5]);
    g.stf(f.at(0x50), ctx->f[22]);
    g.st64(f.at(0), reg64(ctx, 31));
    g.stf(f.at(0x58), ctx->f[23]);
    g.stf(f.at(0x48), ctx->f[21]);
    g.stf(f.at(0x40), ctx->f[20]);
    setReg64(ctx, 16, b);
    setReg64(ctx, 17, a);
    setReg64(ctx, 18, out);

    const float bx = g.ldf(b + 8u), by = g.ldf(b + 0xCu);
    float dot = add_s(mul_s(g.ldf(a + 8u), bx), mul_s(g.ldf(a + 0xCu), by));
    const float bz = g.ldf(b + 0x10u);
    dot = add_s(dot, mul_s(g.ldf(a + 0x10u), bz));
    const float bw = g.ldf(b + 0x14u);
    dot = add_s(dot, mul_s(g.ldf(a + 0x14u), bw));
    if (lt_s(dot, 0.0f))
    {
        dot = neg_s(dot);
        g.stf(b + 8u, neg_s(bx));
        g.stf(b + 0xCu, neg_s(by));
        g.stf(b + 0x10u, neg_s(bz));
        g.stf(b + 0x14u, neg_s(bw));
    }
    const float one = fbits(0x3F800000u);
    float wa = sub_s(one, t), wb = t;
    if (lt_s(dot, fbits(0x3F7FBE77u)))
    {
        ctx->f[12] = dot;
        call(rdram, ctx, runtime, 0x26CC80u);
        const float theta = ctx->f[0];
        ctx->f[12] = theta;
        call(rdram, ctx, runtime, 0x26C590u);
        const float inv = div_s(one, ctx->f[0]);
        ctx->f[12] = mul_s(wa, theta);
        call(rdram, ctx, runtime, 0x26C590u);
        ctx->f[12] = mul_s(t, theta);
        wa = mul_s(inv, ctx->f[0]);
        call(rdram, ctx, runtime, 0x26C590u);
        wb = mul_s(inv, ctx->f[0]);
    }
    for (uint32_t o = 8u; o <= 0x14u; o += 4u)
    {
        const float va = g.ldf(a + o), vb = g.ldf(b + o);
        g.stf(out + o, add_s(mul_s(wa, va), mul_s(wb, vb)));
    }
    float last = 0.0f;
    for (uint32_t o = 0x18u; o <= 0x2Cu; o += 4u)
    {
        // the loads go a-then-b at +0x1C, +0x20, +0x28 and +0x2C, b-then-a at +0x18 and +0x24
        float va, vb;
        if (o == 0x18u || o == 0x24u)
        {
            vb = g.ldf(b + o);
            va = g.ldf(a + o);
        }
        else
        {
            va = g.ldf(a + o);
            vb = g.ldf(b + o);
        }
        last = mul_s(wb, sub_s(vb, va));
        g.stf(out + o, add_s(va, last));
    }
    ctx->f[0] = last;
    std::memcpy(&ctx->r[16], s, sizeof s);
    ctx->f[23] = g.ldf(f.at(0x58));
    ctx->f[21] = g.ldf(f.at(0x48));
    ctx->f[20] = g.ldf(f.at(0x40));
    ctx->f[22] = g.ldf(f.at(0x50));
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
} // namespace fn_001e2d20

// ===== 0x1E2F38 UncomposeKeys (was 001e2f38_UncomposeKeys.cpp) =====
// 0x1E2F38 UncomposeKeys(key, by): undoes ComposeKeys (0x1E30E0) in place: key's quaternion at +8..+0x14 becomes
// inverse(by) * key (the inverse = (-x, -y, -z, w) / |q|^2, written to sp+0..+0xC only when |q|^2 > 0; otherwise
// the old stack words there are used, as in the original), then by's six floats at +0x18..+0x2C are subtracted
// from key's. key's old quaternion is copied to sp+0x10 first (ldl/ldr: it may be unaligned; v0 and v1 keep
// it). f0 = by+0x2C.
// 0x20 bytes of stack, sp itself unchanged.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e2f38 {
PS2X_DECOMP(0x1E2F38, UncomposeKeys, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0), by = arg(ctx, 1);
    const uint32_t sp = reg(ctx, 29) - 0x20u;
    uint8_t old[16];
    for (uint32_t i = 0; i < 16; ++i)
        old[i] = g.ld8(key + 8u + i);
    for (uint32_t i = 0; i < 16; ++i)
        g.st8(sp + 0x10u + i, old[i]);
    uint64_t lo = 0, hi = 0;
    std::memcpy(&lo, old, 8);
    std::memcpy(&hi, old + 8, 8);
    setReg64(ctx, 2, lo); // v0 / v1 keep the copied doublewords
    setReg64(ctx, 3, hi);

    const float w = g.ldf(by + 0x14u), x = g.ldf(by + 8u), y = g.ldf(by + 0xCu), z = g.ldf(by + 0x10u);
    const float n = add_s(mul_s(w, w), add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z)));
    if (lt_s(0.0f, n))
    {
        float r = div_s(fbits(0x3F800000u), n);
        g.stf(sp + 0xCu, mul_s(w, r));
        r = neg_s(r);
        g.stf(sp + 0u, mul_s(x, r));
        g.stf(sp + 8u, mul_s(z, r));
        g.stf(sp + 4u, mul_s(y, r));
    }
    const float ix = g.ldf(sp + 0u), iy = g.ldf(sp + 4u), iz = g.ldf(sp + 8u), iw = g.ldf(sp + 0xCu);
    const float kx = g.ldf(sp + 0x10u), ky = g.ldf(sp + 0x14u), kz = g.ldf(sp + 0x18u), kw = g.ldf(sp + 0x1Cu);
    const float dot = add_s(add_s(mul_s(ix, kx), mul_s(iy, ky)), mul_s(iz, kz));
    g.stf(key + 0x14u, sub_s(mul_s(iw, kw), dot));
    float rx = sub_s(mul_s(iy, kz), mul_s(iz, ky));
    float rz = sub_s(mul_s(ix, ky), mul_s(iy, kx));
    float ry = sub_s(mul_s(iz, kx), mul_s(ix, kz));
    rx = add_s(rx, mul_s(kx, iw));
    rz = add_s(rz, mul_s(kz, iw));
    ry = add_s(ry, mul_s(ky, iw));
    rx = add_s(rx, mul_s(ix, kw));
    rz = add_s(rz, mul_s(iz, kw));
    ry = add_s(ry, mul_s(iy, kw));
    g.stf(key + 8u, rx);
    g.stf(key + 0x10u, rz);
    g.stf(key + 0xCu, ry);

    // two groups of three, each loading key's three words up front as the original does
    float last = 0.0f;
    for (uint32_t o = 0x18u; o <= 0x24u; o += 0xCu)
    {
        const float k0 = g.ldf(key + o), b0 = g.ldf(by + o), k1 = g.ldf(key + o + 4u);
        const float d0 = sub_s(k0, b0);
        const float k2 = g.ldf(key + o + 8u);
        g.stf(key + o, d0);
        const float b1 = g.ldf(by + o + 4u);
        g.stf(key + o + 4u, sub_s(k1, b1));
        const float b2 = g.ldf(by + o + 8u);
        g.stf(key + o + 8u, sub_s(k2, b2));
        last = b2;
    }
    ctx->f[0] = last;
    retVoid(ctx);
}
} // namespace fn_001e2f38

// ===== 0x1E30E0 ComposeKeys (was 001e30e0_ComposeKeys.cpp) =====
// 0x1E30E0 ComposeKeys(out, a, b): out+8..+0x14 = the quaternion product of a's and b's (x, y, z, w) at +8..+0x14
// (w = wa*wb - dot; xyz = cross(a, b) + wb*a + wa*b, built up in place in out), then the six floats at
// +0x18..+0x2C added. Same order of loads and stores as the original, so out may overlap a or b. f0 = b+0x2C.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e30e0 {
PS2X_DECOMP(0x1E30E0, ComposeKeys, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const auto A = [&](uint32_t o) { return g.ldf(a + o); };
    const auto B = [&](uint32_t o) { return g.ldf(b + o); };

    const float dot = add_s(add_s(mul_s(A(8), B(8)), mul_s(A(0xC), B(0xC))), mul_s(A(0x10), B(0x10)));
    g.stf(out + 0x14u, sub_s(mul_s(A(0x14), B(0x14)), dot));
    float x = sub_s(mul_s(A(0xC), B(0x10)), mul_s(A(0x10), B(0xC)));
    g.stf(out + 8u, x);
    float y = sub_s(mul_s(A(0x10), B(8)), mul_s(A(8), B(0x10)));
    g.stf(out + 0xCu, y);
    float z = sub_s(mul_s(A(8), B(0xC)), mul_s(A(0xC), B(8)));
    g.stf(out + 0x10u, z);
    x = add_s(x, mul_s(B(8), A(0x14)));
    g.stf(out + 8u, x);
    y = add_s(y, mul_s(B(0xC), A(0x14)));
    g.stf(out + 0xCu, y);
    z = add_s(z, mul_s(B(0x10), A(0x14)));
    g.stf(out + 0x10u, z);
    x = add_s(x, mul_s(A(8), B(0x14)));
    g.stf(out + 8u, x);
    y = add_s(y, mul_s(A(0xC), B(0x14)));
    g.stf(out + 0xCu, y);
    z = add_s(z, mul_s(A(0x10), B(0x14)));
    g.stf(out + 0x10u, z);
    for (uint32_t o = 0x18u; o <= 0x2Cu; o += 4u)
    {
        const float va = A(o), vb = B(o);
        g.stf(out + o, add_s(va, vb));
        if (o == 0x2Cu)
            ctx->f[0] = vb; // the last pair is loaded the other way round: f0 keeps b+0x2C
    }
    retVoid(ctx);
}
} // namespace fn_001e30e0

// ===== 0x1E3260 RegisterPlugin44A07195 (was 001e3260_RegisterPlugin44A07195.cpp) =====
// 0x1E3260 RegisterPlugin44A07195(): registers the RenderWare plugin 0x44A07195 with 0x275CF8(&desc), the descriptor
// on the stack (0x50-byte frame, return address at +0x40): {0x44A07195, size 0x30, 0x30, 0x1E2BB8, 0x1E2D20,
// 0x1E3300, 0x1E30E0, 0x1E2F38, 0x1E33F8, 0x1E3338, 0x1E34B8, 0, 0} (the callbacks are also left in v1 and a1-t3).
// Returns 1 if it worked, else 0.
#include "ps2x_decomp.h"
namespace fn_001e3260 {
PS2X_DECOMP(0x1E3260, RegisterPlugin44A07195, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x50);
    g.st64(f.at(0x40), reg64(ctx, 31));
    static const uint32_t desc[13] = {0x44A07195u, 0x30u, 0x30u, 0x1E2BB8u, 0x1E2D20u, 0x1E3300u, 0x1E30E0u,
                                      0x1E2F38u, 0x1E33F8u, 0x1E3338u, 0x1E34B8u, 0u, 0u};
    for (uint32_t i = 0; i < 13; ++i)
        g.st32(f.at(i * 4u), desc[i]);
    setReg(ctx, 2, desc[0]);
    setReg(ctx, 3, desc[3]);
    for (int r = 5; r <= 11; ++r)
        setReg(ctx, r, desc[r - 1]);
    setReg(ctx, 12, desc[1]);
    setReg(ctx, 4, f.at(0));
    call(rdram, ctx, runtime, 0x275CF8u);
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
} // namespace fn_001e3260

// ===== 0x1E3300 Call1E2D20Normalized (was 001e3300_Call1E2D20Normalized.cpp) =====
// 0x1E3300 Call1E2D20Normalized(a, lo, hi, x f12): 0x1E2D20(a, lo, hi) with f12 = (x - lo.y) / (hi.y - lo.y) (y =
// the float at +4).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e3300 {
PS2X_DECOMP(0x1E3300, Call1E2D20Normalized, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float lo = g.ldf(arg(ctx, 1) + 4u);
    const float hi = g.ldf(arg(ctx, 2) + 4u);
    const float num = FPU_SUB_S(ctx->f[12], lo);
    const float den = FPU_SUB_S(hi, lo);
    ctx->f[1] = lo;
    ctx->f[0] = den;
    ctx->f[12] = FPU_DIV_S(num, den);
    call(rdram, ctx, runtime, 0x1E2D20u);
    retVoid(ctx);
}
} // namespace fn_001e3300

// ===== 0x1E3338 WriteRecords30 (was 001e3338_WriteRecords30.cpp) =====
// 0x1E3338 WriteRecords30(arr, stream): for each of the count (+4) 0x30-byte records at arr+0x10's base: writes its
// 0x2C bytes from +4 (0x249D70(stream, rec+4, 0x2C)), then its first word turned into an offset from the base
// (0x249E08(stream, &offset, 4), the offset on the stack: 0x80-byte frame, return address at +0x10, s5..s0 at
// +0x20..+0x70). Returns 0 as soon as a write fails, else 1.
#include "ps2x_decomp.h"
namespace fn_001e3338 {
PS2X_DECOMP(0x1E3338, WriteRecords30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arr = arg(ctx, 0);
    const uint64_t stream = reg64(ctx, 5);
    Frame f(ctx, 0x80);
    static const int kSaved[6] = {21, 20, 19, 18, 17, 16}; // s5 at +0x20 ... s0 at +0x70
    for (int i = 0; i < 6; ++i)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[kSaved[i]], 16);
        g.st64(f.at(0x20u + i * 0x10u), q[0]);
        g.st64(f.at(0x28u + i * 0x10u), q[1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t base = g.ld32(arr + 0x10u);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(arr + 4u)); ++i)
    {
        const uint32_t rec = base + static_cast<uint32_t>(i) * 0x30u;
        const uint32_t offset = g.ld32(rec) - base;
        setReg(ctx, 2, offset);
        g.st32(f.at(0), offset);
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, rec + 4u);
        setReg(ctx, 6, 0x2Cu);
        call(rdram, ctx, runtime, 0x249D70u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, f.at(0));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x249E08u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    ret(ctx, 1);
}
} // namespace fn_001e3338

// ===== 0x1E33F8 ReadRecords30 (was 001e33f8_ReadRecords30.cpp) =====
// 0x1E33F8 ReadRecords30(stream, arr): for each of the count (+4, read again each step) 0x30-byte records at arr+0x10's
// base: reads its 0x2C bytes at +4 (0x249EA8(stream, rec+4, 0x2C)), then a 4-byte offset (0x249EF8(stream, &offset,
// 4), on the stack: 0x80-byte frame, return address at +0x10, s5..s0 at +0x20..+0x70) and makes its first word base +
// offset. Returns 0 as soon as a read fails, else arr (whole register).
#include "ps2x_decomp.h"
namespace fn_001e33f8 {
PS2X_DECOMP(0x1E33F8, ReadRecords30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), arr64 = reg64(ctx, 5);
    const uint32_t arr = static_cast<uint32_t>(arr64);
    Frame f(ctx, 0x80);
    static const int kSaved[6] = {21, 20, 19, 18, 17, 16}; // s5 at +0x20 ... s0 at +0x70
    for (int i = 0; i < 6; ++i)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[kSaved[i]], 16);
        g.st64(f.at(0x20u + i * 0x10u), q[0]);
        g.st64(f.at(0x28u + i * 0x10u), q[1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t base = g.ld32(arr + 0x10u);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(arr + 4u)); ++i)
    {
        const uint32_t rec = base + static_cast<uint32_t>(i) * 0x30u;
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, rec + 4u);
        setReg(ctx, 6, 0x2Cu);
        call(rdram, ctx, runtime, 0x249EA8u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, f.at(0));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x249EF8u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(rec, base + g.ld32(f.at(0)));
    }
    setReg64(ctx, 2, arr64);
    retVoid(ctx);
}
} // namespace fn_001e33f8

// ===== 0x1E34B8 Count4Times48 (was 001e34b8_Count4Times48.cpp) =====
// 0x1E34B8 Count4Times48(obj): the word at obj+4 times 0x30 (the byte size of that many 48-byte items).
#include "ps2x_decomp.h"
namespace fn_001e34b8 {
PS2X_DECOMP(0x1E34B8, Count4Times48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 4u) * 0x30u);
}
} // namespace fn_001e34b8

// ===== 0x1E34C8 RegisterMeshTypes1108 (was 001e34c8_RegisterMeshTypes1108.cpp) =====
// 0x1E34C8 RegisterMeshTypes1108(): registers chunk type 0x1108 with 0x275CF8(&desc) (a 0x34-byte descriptor on the
// stack: id, 0x24, 0x24, 0x251120, 0x251868, 0x1E3788, 0x2521A8, 0x252038, 0x1E3630, 0x1E36E0, 0x1E3748, 0x34);
// then, when 0x275F30(0x44A07195) finds the base type, copies its descriptor, sets the id to 0x1109 and the reader
// functions (+0x14 0x1E3788, +0x20 0x1E3630, +0x24 0x1E36E0, +0x28 0x1E3748, +0x2C 0x34) and registers that too.
// Returns 1. 0xA0-byte frame: return address at +0x40, s4..s0 at +0x50..+0x90.
#include "ps2x_decomp.h"
namespace fn_001e34c8 {
PS2X_DECOMP(0x1E34C8, RegisterMeshTypes1108, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0xA0);
    uint64_t s[10];
    std::memcpy(s, &ctx->r[16], 80);
    for (int i = 0; i < 5; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x40), reg64(ctx, 31));
    setReg(ctx, 20, 0x1E3788u);
    setReg(ctx, 18, 0x1E3630u);
    setReg(ctx, 19, 0x1E36E0u);
    setReg(ctx, 17, 0x1E3748u);
    setReg(ctx, 16, 0x34u);
    const uint32_t d = f.at(0);
    const uint32_t desc[12] = {0x1108u, 0x24u, 0x24u, 0x251120u, 0x251868u, 0x1E3788u,
                               0x2521A8u, 0x252038u, 0x1E3630u, 0x1E36E0u, 0x1E3748u, 0x34u};
    for (uint32_t i = 0; i < 12; ++i)
        g.st32(d + i * 4u, desc[i]);
    setReg(ctx, 3, 0x24u);
    setReg(ctx, 2, 0x1108u);
    call(rdram, ctx, runtime, 0x275CF8u, {d, 0x252038u, 0x2521A8u, 0x251120u, 0x251868u});
    call(rdram, ctx, runtime, 0x275F30u, {0x44A07195u});
    const uint64_t base64 = reg64(ctx, 2);
    const uint32_t base = static_cast<uint32_t>(base64);
    setReg64(ctx, 3, base64);
    setReg(ctx, 2, 0x1109u);
    if (base64 != 0)
    {
        // ldl/ldr pairs: 8 bytes from a possibly unaligned address, as two aligned doublewords.
        const auto ld8u = [&](uint32_t a) -> uint64_t
        {
            const uint32_t sh = (a & 7u) * 8u;
            const uint64_t lo = g.ld64(a & ~7u);
            if (sh == 0)
                return lo;
            const uint64_t hi = g.ld64((a + 7u) & ~7u);
            return (lo >> sh) | (hi << (64u - sh));
        };
        uint64_t q[6];
        for (uint32_t i = 0; i < 6; ++i)
            q[i] = ld8u(base + i * 8u);
        const uint32_t last = g.ld32(base + 0x30u);
        for (uint32_t i = 0; i < 6; ++i)
            g.st64(d + i * 8u, q[i]);
        g.st32(d + 0x30u, last);
        g.st32(d, 0x1109u);
        g.st32(d + 0x14u, 0x1E3788u);
        g.st32(d + 0x20u, 0x1E3630u);
        g.st32(d + 0x24u, 0x1E36E0u);
        g.st32(d + 0x28u, 0x1E3748u);
        g.st32(d + 0x2Cu, 0x34u);
        setReg64(ctx, 4, d);
        setReg64(ctx, 5, q[5]);
        setReg(ctx, 6, last);
        setReg64(ctx, 7, q[3]);
        call(rdram, ctx, runtime, 0x275CF8u);
    }
    std::memcpy(&ctx->r[16], s, 80);
    ret(ctx, 1u);
}
} // namespace fn_001e34c8

// ===== 0x1E3630 ReadSlotHeader_1E3630 (was 001e3630_ReadSlotHeader_1E3630.cpp) =====
// 0x1E3630 ReadSlotHeader_1E3630(stream, obj): reads the 0x34-byte header into obj+0x14's record (0x24D518
// RwStreamRead(stream, rec, 0x34)), looks up its slot by id (+0x20; 0x275F30 FindSlotById) and keeps it at rec+0x24,
// asks the slot's reader (+0x20) for the data block (reader(stream, obj)), then fills the block's table (+0x10):
// for each of rec+0x30 entries, the word = rec+0x2C + index, stepping by the slot's stride (+8). Returns the block.
// 0x50-byte frame: ra +0, s3 +0x10, s2 +0x20, s1 +0x30, s0 +0x40 (128-bit saves).
// Set aside before because a fake block / stride sent the table walk past the end of RAM; written by hand.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_001e3630 {
PS2X_DECOMP(0x1E3630, ReadSlotHeader_1E3630, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lq = [&](int r, uint32_t a) {
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->r[r], w, 16);
    };
    const auto sq = [&](int r, uint32_t a) {
        uint64_t w[2];
        std::memcpy(w, &ctx->r[r], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    sq(16, sp + 0x40u);
    sq(17, sp + 0x30u);
    sq(19, sp + 0x10u);
    g.st64(sp, reg64(ctx, 31));
    sq(18, sp + 0x20u);
    setReg64(ctx, 16, reg64(ctx, 4));
    setReg64(ctx, 17, reg64(ctx, 5));
    const uint32_t obj = arg(ctx, 1);
    const uint32_t rec = g.ld32(obj + 0x14u);
    setReg(ctx, 18, rec);
    setReg(ctx, 6, 0x34u);
    setReg(ctx, 5, rec);
    call(rdram, ctx, runtime, 0x24D518u); // RwStreamRead(stream, rec, 0x34)
    setReg(ctx, 4, g.ld32(rec + 0x20u));
    const uint32_t slot = call(rdram, ctx, runtime, 0x275F30u); // FindSlotById(id)
    setReg64(ctx, 19, reg64(ctx, 2));
    setReg64(ctx, 4, reg64(ctx, 16));
    g.st32(rec + 0x24u, slot);
    setReg64(ctx, 5, reg64(ctx, 17));
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(slot + 0x20u)); // reader(stream, obj)
    setReg64(ctx, 6, reg64(ctx, 2));
    setReg(ctx, 4, 0u);
    uint32_t p = g.ld32(block + 0x10u);
    setReg(ctx, 5, p);
    if (g.ld32(rec + 0x30u) != 0)
    {
        uint32_t i = 0;
        do
        {
            g.st32(p, i + g.ld32(rec + 0x2Cu));
            ++i;
            const uint32_t stride = g.ld32(slot + 8u);
            setReg(ctx, 3, stride);
            setReg(ctx, 4, i);
            p += stride;
            setReg(ctx, 5, p);
        } while (i < g.ld32(rec + 0x30u));
        setReg(ctx, 2, 0u);
    }
    lq(16, sp + 0x40u);
    setReg64(ctx, 2, reg64(ctx, 6));
    lq(17, sp + 0x30u);
    lq(18, sp + 0x20u);
    lq(19, sp + 0x10u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_001e3630

// ===== 0x1E36E0 Copy34ThenVcall24 (was 001e36e0_Copy34ThenVcall24.cpp) =====
// 0x1E36E0 Copy34ThenVcall24(obj, dst): t = 0x275F30(word at (word at obj+0x14)+0x20); 0x24D6A8(dst, word at
// obj+0x14, 0x34) (copies 0x34 bytes); then the function at t+0x24 is called as fn(obj, dst).
#include "ps2x_decomp.h"
namespace fn_001e36e0 {
PS2X_DECOMP(0x1E36E0, Copy34ThenVcall24, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), dst = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t inner = g.ld32(o + 0x14u);
    setReg(ctx, 2, inner);
    const uint32_t t = call(rdram, ctx, runtime, 0x275F30u, {g.ld32(inner + 0x20u)});
    setReg(ctx, 5, g.ld32(o + 0x14u));
    setReg(ctx, 6, 0x34);
    setReg64(ctx, 4, dst);
    call(rdram, ctx, runtime, 0x24D6A8u);
    const uint32_t fn = g.ld32(t + 0x24u);
    setReg(ctx, 2, fn);
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, dst);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001e36e0

// ===== 0x1E3748 Vcall275F30Slot28Plus34 (was 001e3748_Vcall275F30Slot28Plus34.cpp) =====
// 0x1E3748 Vcall275F30Slot28Plus34(obj): t = 0x275F30(word at (word at obj+0x14)+0x20); calls the function at t+0x28
// with obj; returns its result + 0x34.
#include "ps2x_decomp.h"
namespace fn_001e3748 {
PS2X_DECOMP(0x1E3748, Vcall275F30Slot28Plus34, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t inner = g.ld32(static_cast<uint32_t>(obj) + 0x14u);
    setReg(ctx, 2, inner);
    const uint32_t t = call(rdram, ctx, runtime, 0x275F30u, {g.ld32(inner + 0x20u)});
    const uint32_t fn = g.ld32(t + 0x28u);
    setReg(ctx, 2, fn);
    setReg64(ctx, 4, obj);
    const uint32_t r = call(rdram, ctx, runtime, fn);
    ret(ctx, r + 0x34u);
}
} // namespace fn_001e3748

// ===== 0x1E3788 ReadMeshKeyAt (was 001e3788_ReadMeshKeyAt.cpp) =====
// 0x1E3788 ReadMeshKeyAt(a0, key, a2, mesh, t in f12): picks the pair of keys around t and hands it to the mesh's
// reader. Pair = (key, a2) by default. When the anim set at 0x338A30 is loaded, its table (+0x1C, 16-byte rows by
// the key's first word) gives the row's keys at +4 and +8: if both are set with key4+4 < t < key8+4 they become the
// pair; else 0x184E50(set, index, mesh+0x24's +8 word, &pair[0], &pair[1], t) looks the pair up.
// Then the function at (mesh+0x24)+0x14 is called with (a0, pair[0], pair[1], mesh, t), and its v0 is returned.
// 0x50-byte frame: the pair at +0/+4, return address +0x10, s1 +0x20, s0 +0x30, f20 +0x40.
#include "upper_fpu.h"
namespace fn_001e3788 {
PS2X_DECOMP(0x1E3788, ReadMeshKeyAt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kSet = 0x338A30u;
    const uint32_t a0 = arg(ctx, 0), key = arg(ctx, 1), a2 = arg(ctx, 2), mesh = arg(ctx, 3);
    const float t = ctx->f[12];
    Frame f(ctx, 0x50);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    const float f20 = ctx->f[20];
    g.stf(f.at(0x40), f20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 16, mesh);
    setReg64(ctx, 17, a0);

    const uint32_t set = g.ld32(kSet);
    const uint32_t index = g.ld32(key);
    g.st32(f.at(4), a2);
    g.st32(f.at(0), key);
    const uint32_t reader = g.ld32(mesh + 0x24u);
    const uint32_t readerArg = g.ld32(reader + 8u);
    if (set != 0)
    {
        const uint32_t row = g.ld32(set + 0x1Cu) + (index << 4);
        const uint32_t k4 = g.ld32(row + 4u);
        bool found = false;
        if (k4 != 0 && lt_s(g.ldf(k4 + 4u), t))
        {
            const uint32_t k8 = g.ld32(row + 8u);
            if (lt_s(t, g.ldf(k8 + 4u)))
            {
                g.st32(f.at(0), k4);
                g.st32(f.at(4), g.ld32(row + 8u));
                found = true;
            }
        }
        if (!found)
        {
            setReg(ctx, 8, f.at(4));
            setReg(ctx, 9, index);
            setReg(ctx, 10, 0x340000u);
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x184E50u, {g.ld32(kSet), index, readerArg, f.at(0)});
        }
        else
        {
            setReg(ctx, 8, f.at(4));
            setReg(ctx, 9, index);
            setReg(ctx, 10, 0x340000u);
        }
    }
    else
    {
        setReg(ctx, 8, f.at(4));
        setReg(ctx, 9, index);
        setReg(ctx, 10, 0x340000u);
    }
    ctx->f[20] = t;
    ctx->f[12] = t;
    const uint32_t fn = g.ld32(g.ld32(mesh + 0x24u) + 0x14u);
    call(rdram, ctx, runtime, fn, {a0, g.ld32(f.at(0)), g.ld32(f.at(4)), mesh});
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ld64(f.at(0x10)));
    ctx->f[20] = g.ldf(f.at(0x40));
    retVoid(ctx);
}
} // namespace fn_001e3788

// ===== 0x1E3880 ReadTable_1E3880 (was 001e3880_ReadTable_1E3880.cpp) =====
// 0x1E3880 ReadTable_1E3880(stream): reads (0x249EF8(stream, buf, bytes)) a count n, allocates n words through the
// allocator table (*0x24CB50())(n, 0), and fills it: header {n, kind}, n words of data, then n - 1 more blocks of
// {count, kind} plus count words, read with 0x249EF8 for kind 0, 0x249EA8 for kind 1 and skipped for other kinds
// (which then take no room). Returns the table, or 0 when a read or the allocation fails.
#include "ps2x_decomp.h"
namespace fn_001e3880 {
PS2X_DECOMP(0x1E3880, ReadTable_1E3880, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    Frame f(ctx, 0x90);
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t offs[7] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t count = f.at(0), kind = f.at(4u);
    auto read = [&](uint32_t to, uint32_t bytes)
    {
        return call(rdram, ctx, runtime, 0x249EF8u, {stream, to, bytes}) != 0;
    };
    if (!read(count, 4u))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t alloc = g.ld32(call(rdram, ctx, runtime, 0x24CB50u, {}));
    const uint32_t table = call(rdram, ctx, runtime, alloc, {g.ld32(count), 0});
    if (table == 0)
    {
        setReg(ctx, 4, stream);
        ret(ctx, 0);
        return;
    }
    if (!read(count, 4u))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(table, g.ld32(count));
    if (!read(kind, 4u))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(table + 4u, g.ld32(kind));
    if (!read(table + 8u, g.ld32(count) << 2))
    {
        ret(ctx, 0);
        return;
    }
    const int32_t blocks = static_cast<int32_t>(g.ld32(count));
    uint32_t at = table + 8u + (static_cast<uint32_t>(blocks) << 2);
    for (int32_t i = 1; i < blocks; ++i)
    {
        if (!read(count, 4u))
        {
            setReg(ctx, 4, stream);
            ret(ctx, 0);
            return;
        }
        if (!read(kind, 4u))
        {
            ret(ctx, 0);
            return;
        }
        g.st32(at, g.ld32(count));
        g.st32(at + 4u, g.ld32(kind));
        at += 8u;
        const uint32_t type = g.ld32(kind);
        const int32_t n = static_cast<int32_t>(g.ld32(count));
        if (type != 0 && type != 1)
        {
            setReg(ctx, 6, static_cast<uint32_t>(n));
            setReg(ctx, 4, stream);
            continue;
        }
        setReg(ctx, 6, static_cast<uint32_t>(n) << 2);
        if (n > 0 && call(rdram, ctx, runtime, type == 0 ? 0x249EF8u : 0x249EA8u, {stream, at, static_cast<uint32_t>(n) << 2}) == 0)
        {
            ret(ctx, 0);
            return;
        }
        at += g.ld32(count) << 2;
        setReg(ctx, 4, stream);
    }
    ret(ctx, table);
}
} // namespace fn_001e3880

// ===== 0x1E3A40 VcallOf24CB50Slot4_2 (was 001e3a40_VcallOf24CB50Slot4_2.cpp) =====
// 0x1E3A40 VcallOf24CB50Slot4_2(obj, ...): t = 0x24CB50(obj, ...), then the function at t+4 is called with obj (as
// 0x1EA058 without the null test).
#include "ps2x_decomp.h"
namespace fn_001e3a40 {
PS2X_DECOMP(0x1E3A40, VcallOf24CB50Slot4_2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t t = call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(t + 4u);
    setReg(ctx, 3, fn);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_001e3a40

// ===== 0x1E3A70 SumSizes_1E3B20 (was 001e3a70_SumSizes_1E3B20.cpp) =====
// 0x1E3A70 SumSizes_1E3B20(obj): n = 0x1E3B18(obj); total = 0, and for i = 0..n-1 whose 0x1E3B38(obj, i) is 0 or 1:
// total += 8 + 0x1E3B20(obj, i) * 4. Returns total + 4. (n compared as the whole register.)
#include "ps2x_decomp.h"
namespace fn_001e3a70 {
PS2X_DECOMP(0x1E3A70, SumSizes_1E3B20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a0 = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1E3B18u);
    const int64_t n = static_cast<int64_t>(reg64(ctx, 2));
    uint32_t total = 0;
    for (uint32_t i = 0; static_cast<int64_t>(static_cast<int32_t>(i)) < n; ++i)
    {
        setReg64(ctx, 4, a0);
        setReg(ctx, 5, i);
        call(rdram, ctx, runtime, 0x1E3B38u);
        const uint64_t k = reg64(ctx, 2);
        setReg64(ctx, 4, a0);
        if (k == 0 || k == 1)
        {
            setReg(ctx, 5, i);
            call(rdram, ctx, runtime, 0x1E3B20u);
            total = total + 8u + (reg(ctx, 2) << 2);
        }
    }
    ret(ctx, total + 4u);
}
} // namespace fn_001e3a70

// ===== 0x1E3B18 GetField0_1E3B18 (was 001e3b18_GetField0_1E3B18.cpp) =====
// 0x1E3B18 GetField0_1E3B18(obj): the word at +0 of the object.
#include "ps2x_decomp.h"
namespace fn_001e3b18 {
PS2X_DECOMP(0x1E3B18, GetField0_1E3B18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj));
}
} // namespace fn_001e3b18

// ===== 0x1E3B20 OffsetTableEntry (was 001e3b20_OffsetTableEntry.cpp) =====
// 0x1E3B20 OffsetTableEntry(block, i): a block with a table of offsets at +8: the word at block + offset[i].
// (Name is a guess.)
#include "ps2x_decomp.h"
namespace fn_001e3b20 {
PS2X_DECOMP(0x1E3B20, OffsetTableEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t block = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t offset = g.ld32(block + 8 + i * 4);
    ret(ctx, g.ld32(block + offset));
}
} // namespace fn_001e3b20

// ===== 0x1E3B38 GetBlockEntryField4 (was 001e3b38_GetBlockEntryField4.cpp) =====
// 0x1E3B38 GetBlockEntryField4(value, value2): the word +4 of entry i of a block (block + the offset at block+8+i*4).
#include "ps2x_decomp.h"
namespace fn_001e3b38 {
PS2X_DECOMP(0x1E3B38, GetBlockEntryField4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    ret(ctx, g.ld32(value + g.ld32(value + (value2 << 2) + 8) + 4));
}
} // namespace fn_001e3b38

// ===== 0x1E3B50 GetBlockEntryData (was 001e3b50_GetBlockEntryData.cpp) =====
// 0x1E3B50 GetBlockEntryData(value, value2): the address +8 of entry i of a block (block + the offset at
// block+8+i*4).
#include "ps2x_decomp.h"
namespace fn_001e3b50 {
PS2X_DECOMP(0x1E3B50, GetBlockEntryData, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    ret(ctx, value + g.ld32(value + (value2 << 2) + 8) + 8);
}
} // namespace fn_001e3b50

// ===== 0x1E3B68 GetBlockEntryData_1E3B68 (was 001e3b68_GetBlockEntryData_1E3B68.cpp) =====
// 0x1E3B68 GetBlockEntryData_1E3B68(value, value2): the same as 0x1E3B50.
#include "ps2x_decomp.h"
namespace fn_001e3b68 {
PS2X_DECOMP(0x1E3B68, GetBlockEntryData_1E3B68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    ret(ctx, value + g.ld32(value + (value2 << 2) + 8) + 8);
}
} // namespace fn_001e3b68

// ===== 0x1E3B80 OffsetTableEntry8 (was 001e3b80_OffsetTableEntry8.cpp) =====
// 0x1E3B80 OffsetTableEntry8(block, i): like OffsetTableEntry, the word 8 bytes further on (block + offset[i] + 8).
#include "ps2x_decomp.h"
namespace fn_001e3b80 {
PS2X_DECOMP(0x1E3B80, OffsetTableEntry8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t block = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t offset = g.ld32(block + 8 + i * 4);
    ret(ctx, g.ld32(block + offset + 8));
}
} // namespace fn_001e3b80

// ===== 0x1E3B98 GetChunkPtrAndWord (was 001e3b98_GetChunkPtrAndWord.cpp) =====
// 0x1E3B98 GetChunkPtrAndWord(base, i, out): for a non-null base (whole register): off = the word at base + 8 + i * 4;
// out[0] = base + off + 8, out[1] = the word at base + off (the offset read again). Returns that word; for a null base
// returns at once (v0 untouched).
#include "ps2x_decomp.h"
namespace fn_001e3b98 {
PS2X_DECOMP(0x1E3B98, GetChunkPtrAndWord, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t base64 = reg64(ctx, 4);
    if (base64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t base = static_cast<uint32_t>(base64), out = arg(ctx, 2);
    const uint32_t slot = (arg(ctx, 1) << 2) + base;
    g.st32(out, base + g.ld32(slot + 8u) + 8u);
    const uint32_t word = g.ld32(base + g.ld32(slot + 8u));
    g.st32(out + 4u, word);
    ret(ctx, word);
}
} // namespace fn_001e3b98

// ===== 0x1E3BD0 Call1E3E30 (was 001e3bd0_Call1E3E30.cpp) =====
// 0x1E3BD0 Call1E3E30(...): passes its arguments on to 0x1E3E30.
#include "ps2x_decomp.h"
namespace fn_001e3bd0 {
PS2X_DECOMP(0x1E3BD0, Call1E3E30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1E3E30u);
    retVoid(ctx);
}
} // namespace fn_001e3bd0

// ===== 0x1E3BF0 ReadKeyList (was 001e3bf0_ReadKeyList.cpp) =====
// 0x1E3BF0 ReadKeyList(stream, list): reads the list's keys back (+4 count, +0x10 array of 0x10-byte keys): for each
// an index (0x249EF8, 4 bytes) and three floats (0x249EA8, 4 bytes each, into +4, +0xC, +8) through a record on the
// stack (0xA0-byte frame, return address at +0x10, s7..s0 at +0x20..+0x90); the key's first word becomes the address
// of key `index` (0 for -1). Returns list, or 0 as soon as a read fails.
#include "ps2x_decomp.h"
namespace fn_001e3bf0 {
PS2X_DECOMP(0x1E3BF0, ReadKeyList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), list64 = reg64(ctx, 5);
    const uint32_t list = static_cast<uint32_t>(list64);
    Frame f(ctx, 0xA0);
    uint64_t s[16];
    std::memcpy(s, &ctx->r[16], 128);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 17, stream);
    setReg64(ctx, 20, list64);
    setReg(ctx, 21, 1);
    setReg64(ctx, 23, ~0ull);
    const uint32_t keys = g.ld32(list + 0x10u);
    const int32_t count = static_cast<int32_t>(g.ld32(list + 4u));
    setReg(ctx, 18, keys);
    setReg(ctx, 22, static_cast<uint32_t>(count));
    uint32_t key = keys;
    uint64_t result = list64;
    for (int32_t i = 0;; ++i, key += 0x10u)
    {
        setReg(ctx, 16, key);
        setReg(ctx, 19, static_cast<uint32_t>(i));
        if (i >= count)
            break;
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, f.at(0));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x249EF8u);
        bool good = reg64(ctx, 2) != 0;
        for (const uint32_t at : {4u, 0xCu, 8u})
        {
            if (!good)
                break;
            setReg64(ctx, 4, stream);
            setReg(ctx, 5, f.at(at));
            setReg(ctx, 6, 4);
            call(rdram, ctx, runtime, 0x249EA8u);
            good = reg64(ctx, 2) != 0;
        }
        if (!good)
        {
            setReg64(ctx, 4, stream);
            result = 0;
            break;
        }
        const uint32_t index = g.ld32(f.at(0));
        g.st32(key, index == 0xFFFFFFFFu ? 0u : keys + (index << 4));
        std::memcpy(&ctx->f[0], &rdram[ps2xRamOff9711(f.at(4))], 4);
        g.st32(key + 4u, g.ld32(f.at(4)));
        std::memcpy(&ctx->f[1], &rdram[ps2xRamOff9711(f.at(0xC))], 4);
        g.st32(key + 0xCu, g.ld32(f.at(0xC)));
        std::memcpy(&ctx->f[0], &rdram[ps2xRamOff9711(f.at(8))], 4);
        g.st32(key + 8u, g.ld32(f.at(8)));
        setReg(ctx, 2, index << 4);
    }
    if (result != 0)
    {
        setReg(ctx, 2, 0);
        setReg64(ctx, 4, stream);
    }
    std::memcpy(&ctx->r[16], s, 128);
    setReg64(ctx, 31, g.ldu64(f.at(0x10))); // ra comes back from the frame (a callee may have written over it)
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_001e3bf0

// ===== 0x1E3D10 WriteKeyList (was 001e3d10_WriteKeyList.cpp) =====
// 0x1E3D10 WriteKeyList(list, stream): writes each of the list's keys (+4 count, +0x10 array of 0x10-byte keys) as
// {index of the key its first word points at (or -1 when 0), then the floats +4, +0xC, +8}: the index with 0x249E08,
// the floats with 0x249D70 (4 bytes each, from a record on the stack: 0x90-byte frame, return address at +0x10,
// s6..s0 at +0x20..+0x80). Returns 1, or 0 as soon as a write fails.
#include "ps2x_decomp.h"
namespace fn_001e3d10 {
PS2X_DECOMP(0x1E3D10, WriteKeyList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t stream = reg64(ctx, 5);
    Frame f(ctx, 0x90);
    uint64_t s[14];
    std::memcpy(s, &ctx->r[16], 112);
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(0x80u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x88u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    const int32_t count = static_cast<int32_t>(g.ld32(list + 4u));
    const uint32_t keys = g.ld32(list + 0x10u);
    setReg64(ctx, 17, stream);
    setReg(ctx, 19, static_cast<uint32_t>(count));
    setReg(ctx, 20, keys);
    setReg(ctx, 21, 1);
    uint64_t ok = 1;
    if (count > 0)
    {
        setReg64(ctx, 22, ~0ull);
        uint32_t key = keys;
        for (int32_t i = 0; i < count; ++i, key += 0x10u)
        {
            setReg(ctx, 16, key);
            setReg(ctx, 18, static_cast<uint32_t>(i));
            const uint32_t to = g.ld32(key);
            g.st32(f.at(0), to != 0 ? static_cast<uint32_t>(static_cast<int32_t>(to - keys) >> 4) : 0xFFFFFFFFu);
            g.st32(f.at(4), g.ld32(key + 4u));
            g.st32(f.at(0xC), g.ld32(key + 0xCu));
            g.st32(f.at(8), g.ld32(key + 8u));
            std::memcpy(&ctx->f[1], &rdram[ps2xRamOff9711(key + 0xCu)], 4);
            std::memcpy(&ctx->f[0], &rdram[ps2xRamOff9711(key + 8u)], 4);
            setReg(ctx, 2, to - keys);
            bool good = true;
            setReg64(ctx, 4, stream);
            setReg(ctx, 5, f.at(0));
            setReg(ctx, 6, 4);
            call(rdram, ctx, runtime, 0x249E08u);
            for (const uint32_t at : {4u, 0xCu, 8u})
            {
                if (reg64(ctx, 2) == 0)
                {
                    good = false;
                    break;
                }
                setReg64(ctx, 4, stream);
                setReg(ctx, 5, f.at(at));
                setReg(ctx, 6, 4);
                call(rdram, ctx, runtime, 0x249D70u);
            }
            if (good && reg64(ctx, 2) == 0)
                good = false;
            if (!good)
            {
                setReg64(ctx, 4, stream);
                ok = 0;
                break;
            }
        }
    }
    std::memcpy(&ctx->r[16], s, 112);
    setReg64(ctx, 31, g.ldu64(f.at(0x10))); // ra comes back from the frame (a callee may have written over it)
    setReg64(ctx, 2, ok);
    retVoid(ctx);
}
} // namespace fn_001e3d10

// ===== 0x1E3E20 Count4Times16 (was 001e3e20_Count4Times16.cpp) =====
// 0x1E3E20 Count4Times16(obj): the word at obj+4 times 16 (the byte size of that many 16-byte items).
#include "ps2x_decomp.h"
namespace fn_001e3e20 {
PS2X_DECOMP(0x1E3E20, Count4Times16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 4u) << 4);
}
} // namespace fn_001e3e20

// ===== 0x1E3E30 RegisterPluginA0BDesc (was 001e3e30_RegisterPluginA0BDesc.cpp) =====
// 0x1E3E30 RegisterPluginA0BDesc(): registers the RenderWare plugin 0xA0B with 0x275CF8(&desc), the descriptor on the
// stack (0x50-byte frame, return address at +0x40): {0xA0B, size 0x10, 0x10, 0x1E3EC8, 0x1E3F18, 0x1E3EE0, 0x1E3F50,
// 0x1E3F78, 0x1E3BF0, 0x1E3D10, 0x1E3E20, 0, 0} (the callbacks are also left in v1 and a1-t3). Returns what it gives.
#include "ps2x_decomp.h"
namespace fn_001e3e30 {
PS2X_DECOMP(0x1E3E30, RegisterPluginA0BDesc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x50);
    g.st64(f.at(0x40), reg64(ctx, 31));
    static const uint32_t desc[13] = {0xA0Bu, 0x10u, 0x10u, 0x1E3EC8u, 0x1E3F18u, 0x1E3EE0u, 0x1E3F50u,
                                      0x1E3F78u, 0x1E3BF0u, 0x1E3D10u, 0x1E3E20u, 0u, 0u};
    for (uint32_t i = 0; i < 13; ++i)
        g.st32(f.at(i * 4u), desc[i]);
    setReg(ctx, 2, desc[0]);
    setReg(ctx, 3, desc[3]);
    for (int r = 5; r <= 11; ++r)
        setReg(ctx, r, desc[r - 1]);
    setReg(ctx, 12, desc[1]);
    setReg(ctx, 4, f.at(0));
    call(rdram, ctx, runtime, 0x275CF8u);
    retVoid(ctx);
}
} // namespace fn_001e3e30

// ===== 0x1E3EC8 CopyFloatsC8To01 (was 001e3ec8_CopyFloatsC8To01.cpp) =====
// 0x1E3EC8 CopyFloatsC8To01(dst, src): dst[0] = float src+0xC, dst[1] = float src+8 (bits copied as they are; f0 is
// left holding the first one).
#include "ps2x_decomp.h"
namespace fn_001e3ec8 {
PS2X_DECOMP(0x1E3EC8, CopyFloatsC8To01, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t a = g.ld32(src + 0xCu);
    g.st32(dst, a);
    const uint32_t b = g.ld32(src + 8u);
    g.st32(dst + 4u, b);
    ctx->f[0] = asFloat(a);
    ctx->f[1] = asFloat(b);
    retVoid(ctx);
}
} // namespace fn_001e3ec8

// ===== 0x1E3EE0 LerpVecZW (was 001e3ee0_LerpVecZW.cpp) =====
// 0x1E3EE0 LerpVecZW(dst, a, b, t f12): float dst+0xC = a.z + (b.z - a.z) * t, then dst+8 = a.y + (b.y - a.y) * t, with
// z at +0xC and y at +8 (f0 = the second result, f1 = a+8).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e3ee0 {
PS2X_DECOMP(0x1E3EE0, LerpVecZW, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float t = ctx->f[12];
    const float az = g.ldf(a + 0xCu);
    const float bz = g.ldf(b + 0xCu);
    g.stf(dst + 0xCu, FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(bz, az), t), az));
    const float ay = g.ldf(a + 8u);
    const float by = g.ldf(b + 8u);
    const float y = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(by, ay), t), ay);
    g.stf(dst + 8u, y);
    ctx->f[0] = y;
    ctx->f[1] = ay;
    retVoid(ctx);
}
} // namespace fn_001e3ee0

// ===== 0x1E3F18 LerpVecZW_2 (was 001e3f18_LerpVecZW_2.cpp) =====
// 0x1E3F18 LerpVecZW_2(dst, a, b, t f12): float dst+0xC = a.z + (b.z - a.z) * t, then dst+8 = a.y + (b.y - a.y) * t, with
// z at +0xC and y at +8 (f0 = the second result, f1 = a+8). The same code as 0x1E3EE0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e3f18 {
PS2X_DECOMP(0x1E3F18, LerpVecZW_2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float t = ctx->f[12];
    const float az = g.ldf(a + 0xCu);
    const float bz = g.ldf(b + 0xCu);
    g.stf(dst + 0xCu, FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(bz, az), t), az));
    const float ay = g.ldf(a + 8u);
    const float by = g.ldf(b + 8u);
    const float y = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(by, ay), t), ay);
    g.stf(dst + 8u, y);
    ctx->f[0] = y;
    ctx->f[1] = ay;
    retVoid(ctx);
}
} // namespace fn_001e3f18

// ===== 0x1E3F50 AddVecZW (was 001e3f50_AddVecZW.cpp) =====
// 0x1E3F50 AddVecZW(dst, a, b): float dst+0xC = a+0xC + b+0xC, then float dst+8 = a+8 + b+8 (f0 = the second sum,
// f1 = b+8).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e3f50 {
PS2X_DECOMP(0x1E3F50, AddVecZW, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float bz = g.ldf(b + 0xCu);
    const float az = g.ldf(a + 0xCu);
    g.stf(dst + 0xCu, FPU_ADD_S(az, bz));
    const float ay = g.ldf(a + 8u);
    const float by = g.ldf(b + 8u);
    const float y = FPU_ADD_S(ay, by);
    g.stf(dst + 8u, y);
    ctx->f[0] = y;
    ctx->f[1] = by;
    retVoid(ctx);
}
} // namespace fn_001e3f50

// ===== 0x1E3F78 DivVecZW (was 001e3f78_DivVecZW.cpp) =====
// 0x1E3F78 DivVecZW(v, d): float v+0xC /= d+0xC, then v+8 /= d+8 (f0 = the first quotient, f2 = the second).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e3f78 {
PS2X_DECOMP(0x1E3F78, DivVecZW, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0), d = arg(ctx, 1);
    const float dz = g.ldf(d + 0xCu);
    const float vz = g.ldf(v + 0xCu);
    const float vy = g.ldf(v + 8u);
    const float z = FPU_DIV_S(vz, dz);
    g.stf(v + 0xCu, z);
    const float dy = g.ldf(d + 8u);
    const float y = FPU_DIV_S(vy, dy);
    g.stf(v + 8u, y);
    ctx->f[0] = z;
    ctx->f[1] = dy;
    ctx->f[2] = y;
    retVoid(ctx);
}
} // namespace fn_001e3f78

// ===== 0x1E3FA8 BuildFadeTables_1E3FA8 (was 001e3fa8_BuildFadeTables_1E3FA8.cpp) =====
// 0x1E3FA8 BuildFadeTables_1E3FA8(): fills two global tables. 256 colours at 0x6F9680 (4 bytes each): for t = i / 255,
// red and blue = 247 * 0.3 * t^0.8 + 4 and green = 247 * t^0.35 + 4 (0x26CFB0 = powf), each kept in 4..251; the
// alpha bytes go to the next table's spacing (0x6F9B83 + 4 * i) as 255. Then 64 words at 0x6F9A80 = (int)(4 *
// sin(2 * pi * i / 64)) (0x26C590 = sinf).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001e3fa8 {
PS2X_DECOMP(0x1E3FA8, BuildFadeTables_1E3FA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ramp = 0x6F9680u, alpha = 0x6F9B83u, wave = 0x6F9A80u;
    auto clampByte = [](int32_t v) { return v < 4 ? 4 : (v < 0xFC ? v : 0xFB); };
    auto plus4 = [](int32_t v) { return static_cast<int32_t>(static_cast<uint32_t>(v) + 4u); };
    int32_t green = 0;
    for (int32_t i = 0; i < 0x100; ++i)
    {
        const float t = FPU_DIV_S(static_cast<float>(i), 255.0f);
        ctx->f[12] = t;
        ctx->f[13] = asFloat(0x3EB33333u);
        call(rdram, ctx, runtime, 0x26CFB0u, {});
        float greenF = ctx->f[0];
        ctx->f[12] = t;
        ctx->f[13] = asFloat(0x3F4CCCCDu);
        call(rdram, ctx, runtime, 0x26CFB0u, {});
        const float redF = FPU_MUL_S(FPU_MUL_S(ctx->f[0], asFloat(0x3E99999Au)), 247.0f);
        greenF = FPU_MUL_S(FPU_MUL_S(greenF, 1.0f), 247.0f);
        const int32_t redRaw = plus4(cvtWS(redF)), red = clampByte(redRaw);
        green = clampByte(plus4(cvtWS(greenF)));
        setReg(ctx, 4, static_cast<uint32_t>(red)); // left for the next call, as the game leaves them
        setReg(ctx, 5, static_cast<uint32_t>(redRaw));
        setReg(ctx, 6, static_cast<uint32_t>(red));
        g.st8(ramp + i * 4u, static_cast<uint8_t>(red));
        g.st8(ramp + i * 4u + 1u, static_cast<uint8_t>(green));
        g.st8(ramp + i * 4u + 2u, static_cast<uint8_t>(red));
        g.st8(alpha + i * 4u, 0xFF);
    }
    for (int32_t i = 0; i < 0x40; ++i)
    {
        const float a = FPU_MUL_S(FPU_MUL_S(static_cast<float>(i), 0.015625f), asFloat(0x40490FDBu));
        ctx->f[12] = FPU_ADD_S(a, a);
        call(rdram, ctx, runtime, 0x26C590u, {});
        ctx->f[0] = FPU_MUL_S(ctx->f[0], 4.0f);
        const int32_t w = cvtWS(ctx->f[0]);
        std::memcpy(&ctx->f[1], &w, 4);
        g.st32(wave + i * 4u, static_cast<uint32_t>(w));
    }
    setReg(ctx, 3, static_cast<uint32_t>(green));
    ret(ctx, 0);
}
} // namespace fn_001e3fa8

// ===== 0x1E4198 CyclePalette6F9680 (was 001e4198_CyclePalette6F9680.cpp) =====
// 0x1E4198 CyclePalette6F9680(dt in f12): the phase float at 0x33E714 goes up by dt * 47; then each of the 256 colours
// at 0x6F9680 (RGBA bytes) is copied to 0x6F9B80 with the offset from the 64-entry table at 0x6F9A80 (entry (i +
// phase) & 63) added to its R, G and B bytes (alpha left alone).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001e4198 {
PS2X_DECOMP(0x1E4198, CyclePalette6F9680, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const float step = mul_s(ctx->f[12], fbits(0x423C0000u));
    const float phase = add_s(g.ldf(0x33E714u), step);
    const int32_t shift = cvtws(phase);
    g.stf(0x33E714u, phase);
    for (uint32_t i = 0; i < 0x100u; ++i)
    {
        const uint32_t src = 0x6F9680u + i * 4u, dst = 0x6F9B80u + i * 4u;
        const uint32_t r = g.ld8(src), gr = g.ld8(src + 1u), b = g.ld8(src + 2u);
        const uint32_t add = g.ld32(0x6F9A80u + ((i + static_cast<uint32_t>(shift)) & 0x3Fu) * 4u);
        g.st8(dst, static_cast<uint8_t>(r + add));
        g.st8(dst + 1u, static_cast<uint8_t>(gr + add));
        g.st8(dst + 2u, static_cast<uint8_t>(b + add));
    }
    ctx->f[0] = phase;
    ret(ctx, 0);
}
} // namespace fn_001e4198

// ===== 0x1E4230 InitDraw_1E4230 (was 001e4230_InitDraw_1E4230.cpp) =====
// 0x1E4230 InitDraw_1E4230(width, height): makes the 64x32 work texture 0x2286C0(0x40, 0x20, 0x20, 0x505) into
// *0x33E730 (0x247148(tex, 1), 0x22AD40(tex), its address from 0x247788(tex, &a, &b), kept as b & 0x3FFF), runs
// 0x1E3FA8(), then builds the draw parts 0x1E59C8 / 0x1E61E8 / 0x1E6450 / 0x1E61C8 (with the address) / 0x1E5E00
// (each in a new 0x202160 block of 0x18 / 0x10 / 0x2C / 0x28 / 0xC bytes) into 0x33E718..0x33E728, and once the
// part 0x1E7CA0 into *0x33E780 with its +8 = the address.
#include "ps2x_decomp.h"
namespace fn_001e4230 {
PS2X_DECOMP(0x1E4230, InitDraw_1E4230, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t width = arg(ctx, 0), height = arg(ctx, 1);
    Frame f(ctx, 0xB0);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x247788 sees next to its out-values
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(&q[16], &ctx->r[30], 16);
        const uint32_t at[9] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s7, fp
        for (uint32_t k = 0; k < 9; ++k)
        {
            g.st64(f.at(at[k]), q[k * 2]);
            g.st64(f.at(at[k] + 8u), q[k * 2 + 1]);
        }
    }
    const uint32_t kTex = 0x33E730u;
    const uint32_t tex = call(rdram, ctx, runtime, 0x2286C0u, {0x40u, 0x20u, 0x20u, 0x505u});
    g.st32(kTex, tex);
    call(rdram, ctx, runtime, 0x247148u, {tex, 1});
    call(rdram, ctx, runtime, 0x22AD40u, {g.ld32(kTex)});
    call(rdram, ctx, runtime, 0x247788u, {g.ld32(kTex), f.at(0), f.at(4u)});
    const uint32_t addr = g.ld32(f.at(4u)) & 0x3FFFu;
    call(rdram, ctx, runtime, 0x1E3FA8u, {});
    struct Part { uint32_t size, init, slot; };
    static const Part kParts[] = {{0x18u, 0x1E59C8u, 0x33E718u}, {0x10u, 0x1E61E8u, 0x33E71Cu}, {0x2Cu, 0x1E6450u, 0x33E720u},
                                  {0x28u, 0x1E61C8u, 0x33E724u}, {0xCu, 0x1E5E00u, 0x33E728u}};
    uint32_t part = 0;
    for (const Part &p : kParts)
    {
        const uint32_t mem = call(rdram, ctx, runtime, 0x202160u, {p.size});
        part = p.init == 0x1E61C8u ? call(rdram, ctx, runtime, p.init, {mem, width, height, addr})
                                   : call(rdram, ctx, runtime, p.init, {mem, width, height});
        g.st32(p.slot, part);
    }
    const uint32_t kOnce = 0x33E780u;
    if (g.ld32(kOnce) != 0)
    {
        setReg(ctx, 3, g.ld32(kOnce));
        ret(ctx, part);
        return;
    }
    const uint32_t mem = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    part = call(rdram, ctx, runtime, 0x1E7CA0u, {mem, width, height});
    g.st32(kOnce, part);
    g.st32(part + 8u, addr);
    ret(ctx, part);
}
} // namespace fn_001e4230

// ===== 0x1E43B0 DrawScreenEffects_1E43B0 (was 001e43b0_DrawScreenEffects_1E43B0.cpp) =====
// 0x1E43B0 DrawScreenEffects_1E43B0(view): draws each screen effect whose object and enable flag are set (globals
// at 0x33E6F4..0x33E72C): 0x1E55B8(*0x33E718, view +0xC, f12 = view +4); 0x1E5F98(*0x33E724, +0xC, *0x33E72C)
// when *0x33E72C is set, then 0x1E5F98(*0x33E724, +0xC, the fade table 0x6F9B80) and 0x1E4198(f12 = +4) under its
// second flag 0x33E704; 0x1E6C70(*0x33E720, +0xC, +0x10 != 0, f12 = +4); 0x1E6330(*0x33E71C, +0xC, f12 =
// *0x33E708); and with a positive alpha *0x33E710 the tint 0x1E5A80(*0x33E728, +0xC, size *0x33E70C kept in 5..90,
// colour 0xFF | alpha << 24). Then puts back the GS registers 0x42 / 0x47 / 0x4E / 0x4C / 0x18 from 0x6B3500 /
// 0x6B34D0 / 0x6B34C0 / 0x6B34C8 / 0x6B34D8 in a packet (0x1E73E8(1), 0x1E7438, 0x1E7280(0)).
#include "ps2x_decomp.h"
namespace fn_001e43b0 {
PS2X_DECOMP(0x1E43B0, DrawScreenEffects_1E43B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x40u), q[0]);
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    auto on = [&](uint32_t object, uint32_t flag) { return g.ld32(object) != 0 && g.ld32(flag) != 0; };
    if (on(0x33E718u, 0x33E6F4u))
    {
        ctx->f[12] = g.ldf(view + 4u);
        call(rdram, ctx, runtime, 0x1E55B8u, {g.ld32(0x33E718u), g.ld32(view + 0xCu)});
    }
    if (g.ld32(0x33E724u) != 0)
    {
        if (g.ld32(0x33E6F8u) != 0)
        {
            const uint32_t table = g.ld32(0x33E72Cu);
            setReg(ctx, 6, table);
            if (table != 0)
                call(rdram, ctx, runtime, 0x1E5F98u, {g.ld32(0x33E724u), g.ld32(view + 0xCu), table});
        }
        if (g.ld32(0x33E724u) != 0)
            setReg(ctx, 6, 0x700000u); // the game's lui of the table address, before the flag test
        if (on(0x33E724u, 0x33E704u))
        {
            call(rdram, ctx, runtime, 0x1E5F98u, {g.ld32(0x33E724u), g.ld32(view + 0xCu), 0x6F9B80u});
            ctx->f[12] = g.ldf(view + 4u);
            call(rdram, ctx, runtime, 0x1E4198u, {});
        }
    }
    if (on(0x33E720u, 0x33E700u))
    {
        ctx->f[12] = g.ldf(view + 4u);
        call(rdram, ctx, runtime, 0x1E6C70u, {g.ld32(0x33E720u), g.ld32(view + 0xCu), g.ld32(view + 0x10u) != 0 ? 1u : 0u});
    }
    if (on(0x33E71Cu, 0x33E6FCu))
    {
        ctx->f[12] = g.ldf(0x33E708u);
        call(rdram, ctx, runtime, 0x1E6330u, {g.ld32(0x33E71Cu), g.ld32(view + 0xCu)});
    }
    setReg(ctx, 6, 0x340000u); // the game's lui of the globals' page, before each test
    if (g.ld32(0x33E728u) != 0)
        setReg(ctx, 5, 0x340000u);
    if (on(0x33E728u, 0x33E70Cu) && static_cast<int32_t>(g.ld32(0x33E710u)) > 0)
    {
        if (static_cast<int32_t>(g.ld32(0x33E70Cu)) < 5)
            g.st32(0x33E70Cu, 5);
        if (!(static_cast<int32_t>(g.ld32(0x33E70Cu)) < 0x5B))
            g.st32(0x33E70Cu, 0x5A);
        const uint32_t colour = f.at(0);
        g.st8(colour, 0xFF);
        g.st8(colour + 3u, g.ld8(0x33E710u));
        g.st8(colour + 1u, 0);
        g.st8(colour + 2u, 0);
        g.st32(f.at(0x10u), g.ld32(colour));
        setReg64(ctx, 7, g.ld32(f.at(0x10u))); // zero-extended (and with 0xFFFFFFFF)
        setReg64(ctx, 8, 0xFFFFFFFFull);
        call(rdram, ctx, runtime, 0x1E5A80u, {g.ld32(0x33E728u), g.ld32(view + 0xCu), g.ld32(0x33E70Cu)});
    }
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    const uint32_t regs[5][2] = {{0x42u, 0x6B3500u}, {0x47u, 0x6B34D0u}, {0x4Eu, 0x6B34C0u}, {0x4Cu, 0x6B34C8u}, {0x18u, 0x6B34D8u}};
    for (const auto &r : regs)
    {
        setReg64(ctx, 5, g.ld64(r[1]));
        call(rdram, ctx, runtime, 0x1E7438u, {r[0]});
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    retVoid(ctx); // v0 as 0x1E7280 left it
}
} // namespace fn_001e43b0

// ===== 0x1E45A8 SetupTextureDraw_1E45A8 (was 001e45a8_SetupTextureDraw_1E45A8.cpp) =====
// 0x1E45A8 SetupTextureDraw_1E45A8(tex): binds the texture (0x246AF8(tex, 0)), gets its two sizes words
// (0x247788(tex, &a, &b)), starts a GS packet (0x1E73E8(1)) and queues the register writes (0x1E7438(reg, value)):
// TEXFLUSH, XYOFFSET from the width +0x10 / height +0xC, TEST from the saved 0x6B34C0 with bit 32 set, TEX0-style
// 0x4C from b's fields, 0x47 = 0x30002, FRAME from 0x6B34C8, PRMODECONT, PRIM, RGBAQ 0x80808080, the two corners
// (0x80008 and 0x1C082008 to 3, sizes * 16 to 5) and finally restores 0x18 / 0x42 / 0x40 / 0x4E from the saved
// copies at 0x6B34D8 / 0x6B3500 / 0x6B34E0 / 0x6B34C0. Ends with 0x1E7280(0) and returns its result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_001e45a8 {
PS2X_DECOMP(0x1E45A8, SetupTextureDraw_1E45A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tex = arg(ctx, 0);
    Frame f(ctx, 0x60);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    auto put = [&](uint32_t reg, uint64_t value)
    {
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    call(rdram, ctx, runtime, 0x246AF8u, {tex, 0});
    call(rdram, ctx, runtime, 0x247788u, {tex, f.at(0), f.at(0) | 4u});
    const int64_t width = static_cast<int32_t>(g.ld32(tex + 0x10u));
    const int64_t height = static_cast<int32_t>(g.ld32(tex + 0xCu));
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    put(0x18u, 0);
    put(0x40u, static_cast<uint64_t>(height) << 16 | static_cast<uint64_t>(width) << 48);
    put(0x4Eu, g.ld64(0x6B34C0u) | 0x100000000ull);
    {
        const uint32_t b = g.ld32(f.at(4u));
        put(0x4Cu, ((b & 0x3FFFu) >> 5) | (((b >> 14) & 0x3Fu) << 16) | (static_cast<uint64_t>((b >> 20) & 0x3Fu) << 24));
    }
    put(0x47u, 0x30002u);
    setReg(ctx, 6, 0x20000u); // left from building the value
    put(0x06u, ((g.ld64(0x6B34C8u) & 0x1FFu) << 5) | 0x20000u | 0x264000000ull);
    put(0x14u, 0x261u);
    put(0x00u, 0x116u);
    put(0x01u, 0x80808080ull);
    put(0x03u, 0x80008u);
    put(0x05u, 0);
    put(0x03u, 0x1C082008u);
    {
        const int64_t w16 = static_cast<int32_t>(static_cast<uint32_t>(width) << 4);
        const int64_t h16 = static_cast<int32_t>(static_cast<uint32_t>(height) << 4);
        put(0x05u, static_cast<uint64_t>(h16) | (static_cast<uint64_t>(w16) << 16));
    }
    put(0x18u, g.ld64(0x6B34D8u));
    put(0x42u, g.ld64(0x6B3500u));
    put(0x40u, g.ld64(0x6B34E0u));
    put(0x4Eu, g.ld64(0x6B34C0u));
    (static_cast<void>(call(rdram, ctx, runtime, 0x1E7280u, {0})), retVoid(ctx));
}
} // namespace fn_001e45a8

// ===== 0x1E4778 SetGlobalFloat33E708 (was 001e4778_SetGlobalFloat33E708.cpp) =====
// 0x1E4778 SetGlobalFloat33E708(f12): the float at 0x33E708 = the float argument (v0 keeps the upper half of that
// address).
#include "ps2x_decomp.h"
namespace fn_001e4778 {
PS2X_DECOMP(0x1E4778, SetGlobalFloat33E708, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(0x33E708u, farg(ctx, 0));
    ret(ctx, 0x340000u);
}
} // namespace fn_001e4778

// ===== 0x1E4788 Global33E730_1E4788 (was 001e4788_Global33E730_1E4788.cpp) =====
// 0x1E4788 Global33E730_1E4788(): the word at 0x33E730.
#include "ps2x_decomp.h"
namespace fn_001e4788 {
PS2X_DECOMP(0x1E4788, Global33E730_1E4788, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33E730u));
}
} // namespace fn_001e4788

// ===== 0x1E4798 Nothing_1E4798 (was 001e4798_Nothing_1E4798.cpp) =====
// 0x1E4798 Nothing_1E4798(): does nothing.
#include "ps2x_decomp.h"
namespace fn_001e4798 {
PS2X_DECOMP(0x1E4798, Nothing_1E4798, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001e4798

// ===== 0x1E47A0 Run1E69C8OnCurrent (was 001e47a0_Run1E69C8OnCurrent.cpp) =====
// 0x1E47A0 Run1E69C8OnCurrent(x): 0x1E69C8(obj, x) for the object at (word at 0x33E720) when there is one and the
// word at 0x33E700 is not 0. v0 is left as 0x340000 otherwise, as in the game.
#include "ps2x_decomp.h"
namespace fn_001e47a0 {
PS2X_DECOMP(0x1E47A0, Run1E69C8OnCurrent, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 5, reg64(ctx, 4));
    const uint32_t obj = g.ld32(0x33E720u);
    setReg(ctx, 4, obj);
    if (obj == 0 || g.ld32(0x33E700u) == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x1E69C8u);
    retVoid(ctx);
}
} // namespace fn_001e47a0

// ===== 0x1E47E0 Run1E7240OnCurrent (was 001e47e0_Run1E7240OnCurrent.cpp) =====
// 0x1E47E0 Run1E7240OnCurrent(): 0x1E7240(obj) for the object at (word at 0x33E720) when there is one and the word
// at 0x33E700 is not 0. v0 is left as 0x340000 otherwise, as in the game.
#include "ps2x_decomp.h"
namespace fn_001e47e0 {
PS2X_DECOMP(0x1E47E0, Run1E7240OnCurrent, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = g.ld32(0x33E720u);
    setReg(ctx, 4, obj);
    if (obj == 0 || g.ld32(0x33E700u) == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x1E7240u);
    retVoid(ctx);
}
} // namespace fn_001e47e0

// ===== 0x1E4818 SetColor_33E720 (was 001e4818_SetColor_33E720.cpp) =====
// 0x1E4818 SetColor_33E720(rgba): if the object at 0x33E720 is set: when the word at 0x33E704 is set the alpha
// (top byte) gets + 0x50, 0xFF at most; then 0x1E71F0(object, rgba) (SetColorAndAlpha; rgba zero-extended). Goes
// through the stack as the game does (0x30-byte frame, return address at +0x20).
#include "ps2x_decomp.h"
namespace fn_001e4818 {
PS2X_DECOMP(0x1E4818, SetColor_33E720, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    const uint32_t obj = g.ld32(0x33E720u);
    g.st64(f.at(0x20), reg64(ctx, 31));
    g.st32(f.at(0), arg(ctx, 0));
    if (obj == 0)
        return ret(ctx, 0);
    const uint32_t boost = g.ld32(0x33E704u);
    uint32_t a = g.ld8(f.at(3));
    if (boost != 0)
    {
        a += 0x50u;
        if (!(static_cast<int32_t>(a) < 0x100))
            a = 0xFF;
        g.st8(f.at(3), static_cast<uint8_t>(a));
    }
    const uint32_t c = g.ld32(f.at(0));
    g.st32(f.at(0x10), c);
    setReg64(ctx, 5, g.ld32(f.at(0x10)));
    setReg(ctx, 4, g.ld32(0x33E720u));
    call(rdram, ctx, runtime, 0x1E71F0u);
    retVoid(ctx);
}
} // namespace fn_001e4818

// ===== 0x1E4888 SetClamped14_33E720 (was 001e4888_SetClamped14_33E720.cpp) =====
// 0x1E4888 SetClamped14_33E720(v): v (all 64 bits, signed) clamped to 0..0x8000 goes to +0x14 of the object at
// (word at 0x33E720) when there is one. v0 is left as 0x8000, as in the game.
#include "ps2x_decomp.h"
namespace fn_001e4888 {
PS2X_DECOMP(0x1E4888, SetClamped14_33E720, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    int64_t v = static_cast<int64_t>(reg64(ctx, 4));
    if (v <= 0)
        v = 0;
    if (v > 0x7FFF)
        v = 0x8000;
    const uint32_t obj = g.ld32(0x33E720u);
    if (obj != 0)
        g.st32(obj + 0x14u, static_cast<uint32_t>(v));
    ret(ctx, 0x8000u);
}
} // namespace fn_001e4888

// ===== 0x1E48B8 SetGlobal33E72C (was 001e48b8_SetGlobal33E72C.cpp) =====
// 0x1E48B8 SetGlobal33E72C(value): the word at 0x33E72C = value.
#include "ps2x_decomp.h"
namespace fn_001e48b8 {
PS2X_DECOMP(0x1E48B8, SetGlobal33E72C, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x33E72Cu, arg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_001e48b8

// ===== 0x1E48C8 SetGlobal33E6F4_1E48C8 (was 001e48c8_SetGlobal33E6F4_1E48C8.cpp) =====
// 0x1E48C8 SetGlobal33E6F4_1E48C8(value): the word at 0x33E6F4 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_001e48c8 {
PS2X_DECOMP(0x1E48C8, SetGlobal33E6F4_1E48C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x33E6F4u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_001e48c8

// ===== 0x1E48D8 Nothing_1E48D8 (was 001e48d8_Nothing_1E48D8.cpp) =====
// 0x1E48D8 Nothing_1E48D8(): does nothing.
#include "ps2x_decomp.h"
namespace fn_001e48d8 {
PS2X_DECOMP(0x1E48D8, Nothing_1E48D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001e48d8

// ===== 0x1E48E0 Nothing_1E48E0 (was 001e48e0_Nothing_1E48E0.cpp) =====
// 0x1E48E0 Nothing_1E48E0(): does nothing.
#include "ps2x_decomp.h"
namespace fn_001e48e0 {
PS2X_DECOMP(0x1E48E0, Nothing_1E48E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001e48e0

// ===== 0x1E48E8 SetGlobal33E710_1E48E8 (was 001e48e8_SetGlobal33E710_1E48E8.cpp) =====
// 0x1E48E8 SetGlobal33E710_1E48E8(value): the word at 0x33E710 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_001e48e8 {
PS2X_DECOMP(0x1E48E8, SetGlobal33E710_1E48E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x33E710u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_001e48e8

// ===== 0x1E48F8 SetGlobal33E700_1E48F8 (was 001e48f8_SetGlobal33E700_1E48F8.cpp) =====
// 0x1E48F8 SetGlobal33E700_1E48F8(value): the word at 0x33E700 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_001e48f8 {
PS2X_DECOMP(0x1E48F8, SetGlobal33E700_1E48F8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x33E700u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_001e48f8
