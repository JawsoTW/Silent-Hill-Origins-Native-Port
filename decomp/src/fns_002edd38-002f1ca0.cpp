// Hand-written game functions 0x2EDD38 to 0x2F1CA0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2EDD38 MarkMatchingKeys
//   0x2EDE10 CreateBitmapPool2EDE10
//   0x2EE028 FindFreeRun2EE028
//   0x2EE1B0 SplitBitsCall2EE1F0
//   0x2EE1F0 SetBits
//   0x2EE2F0 ReleaseVoice
//   0x2EE380 SetBlockBits
//   0x2EE498 ReadGroup
//   0x2EE808 AllocBuffer10
//   0x2EE858 CallField1024A4C8Return1
//   0x2EE880 GetField14_2EE880
//   0x2EE888 SetField14_RetObj
//   0x2EE898 DestroyGroupMember
//   0x2EEB08 FindInList2EEB08
//   0x2EEBC8 CreateHandle
//   0x2EEC58 ReadSharedEntry
//   0x2EEE68 ReadTextureSlots
//   0x2EF0C8 ApplyAnimationsToMatrices
//   0x2EF3F0 CreateNamePair
//   0x2EF478 ReadHeaderPair
//   0x2EF4D8 ReturnSize40
//   0x2EF4E8 RegisterPlugin135
//   0x2EF588 CreateStreamEntry
//   0x2EF678 ReleaseOwnerRef
//   0x2EF6E0 IncrementChild40
//   0x2EF6F8 GetField14_2EF6F8
//   0x2EF700 TableWord2EF700
//   0x2EF720 SetStreamEntryVolume
//   0x2EF800 IsSlotInUse
//   0x2EF878 ClearSlot28
//   0x2EF8B0 ReleaseStreamEntry
//   0x2EF9B8 CopyTextureSlots
//   0x2EFBD0 WriteTextureSlots
//   0x2EFDC8 GetStreamEntrySize
//   0x2EFE70 AcquireShared6F54
//   0x2EFEF0 ReleaseShared6F54
//   0x2EFF48 StreamReadLinkedRecords
//   0x2F0030 WriteRecordTable
//   0x2F0120 GetEntryAddress
//   0x2F0158 SetTransformKey
//   0x2F01F8 ApplyInverseTransform
//   0x2F02F0 MakeMatrixFromRows
//   0x2F0358 LerpTransform
//   0x2F03F8 LerpTransformKeys
//   0x2F04B0 CombineTransforms
//   0x2F0560 CopyRows2x2Of4x4
//   0x2F0598 AngleTransformToMatrix
//   0x2F0678 LerpAngleTransform
//   0x2F0758 LerpAngleTransformKeys
//   0x2F0848 DoNothing2F0848
//   0x2F0850 DoNothing2F0850
//   0x2F0858 MatrixToEulerY
//   0x2F0950 AsciiToFullWidth
//   0x2F0AA8 Mc2StartThread
//   0x2F0C50 ShutdownStreamSystem
//   0x2F0D28 OpenStreamChecked
//   0x2F0DC8 SetThreadPriorityChecked
//   0x2F0E00 PostRequest3
//   0x2F0EB0 PostRequest4
//   0x2F0F60 PostRequest2
//   0x2F1020 PostRequest5Named
//   0x2F1140 PostRequest6Named
//   0x2F1260 PostRequest7Named
//   0x2F1358 PostRequest8Named
//   0x2F1440 PostRequestANamed
//   0x2F1570 PostRequestBNamed
//   0x2F1668 PostRequestCNamed
//   0x2F1768 PostRequest9TwoNames
//   0x2F1888 MemoryCardServer_2F1888
//   0x2F1AA0 TakeResult70F100
//   0x2F1B48 Call2F1AA0On
//   0x2F1B70 Call2F1AA0Off
//   0x2F1B98 GetOrCreate2F0F60
//   0x2F1C40 StrIndexOf
//   0x2F1CA0 NameFits2F1CA0

// ===== 0x2EDD38 MarkMatchingKeys (was 002edd38_MarkMatchingKeys.cpp) =====
// 0x2EDD38 MarkMatchingKeys(obj, desc, a, value, b, f): for each 16-byte entry from obj+0x18 (count desc->+4) whose
// key (+0, without bit 31) is in [a, a + 1) (a = -1: [0, desc->+8)) and +8 in [b, b + 1) (b = -1: [0, 4)), and whose
// +4 is value (value < 0: any): bit 31 of the key is set and +0xC = f. Then obj->+0 gets flag 0x10 (returned).
#include "ps2x_decomp.h"
namespace fn_002edd38 {
PS2X_DECOMP(0x2EDD38, MarkMatchingKeys, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), desc = arg(ctx, 1);
    const int32_t a = static_cast<int32_t>(arg(ctx, 2)), value = static_cast<int32_t>(arg(ctx, 3));
    const int32_t b = static_cast<int32_t>(arg(ctx, 4));
    int32_t lo1 = 0, hi1 = static_cast<int32_t>(g.ld32(desc + 8)), lo2 = 0, hi2 = 4;
    if (a != -1)
    {
        lo1 = a;
        hi1 = a + 1;
    }
    if (b != -1)
    {
        lo2 = b;
        hi2 = b + 1;
    }
    uint32_t fbits;
    std::memcpy(&fbits, &ctx->f[12], 4);
    uint32_t e = obj + 0x18;
    for (uint32_t i = 0; i < g.ld32(desc + 4); ++i, e += 16)
    {
        uint32_t key = g.ld32(e);
        if (key & 0x80000000u)
            key &= 0x7FFFFFFFu;
        const int32_t k = static_cast<int32_t>(key);
        if (k < lo1 || !(k < hi1))
            continue;
        const int32_t v8 = static_cast<int32_t>(g.ld32(e + 8));
        if (v8 < lo2 || !(v8 < hi2))
            continue;
        if (static_cast<int32_t>(g.ld32(e + 4)) != value && value >= 0)
            continue;
        g.st32(e + 0xC, fbits);
        g.st32(e, key | 0x80000000u);
    }
    const uint32_t flags = g.ld32(obj) | 0x10u;
    g.st32(obj, flags);
    ret(ctx, flags);
}
} // namespace fn_002edd38

// ===== 0x2EDE10 CreateBitmapPool2EDE10 (was 002ede10_CreateBitmapPool2EDE10.cpp) =====
// 0x2EDE10 CreateBitmapPool2EDE10 (tag, total, unit, pool, buffer): sets up a unit allocator over `total` bytes in units of `unit` (see
// FindFreeRun2EE028): the header comes from the pool 0x70F0D0 when not given (bit 0 of +9 then), its bitmap of
// (total / unit) rounded up to 8 bits is `buffer` or allocated with 0x2DC1D8(.., 0x30000) (bit 1), cleared (0x3124F4 =
// memset). +8 = the bit length of the rounded count (table 0x5C0300), +0 bitmap, +4 its bytes, +0xC tag, +0x10 total,
// +0x14 unit. A failed bitmap allocation gives the header back to 0x70F0D0 (even a given one) and returns 0
#include "decomp_d.h"
namespace fn_002ede10 {
PS2X_DECOMP(0x2EDE10, CreateBitmapPool2EDE10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tag = arg(ctx, 0), total = arg(ctx, 1), unit = arg(ctx, 2), buffer = arg(ctx, 4);
    uint32_t pool = arg(ctx, 3);
    const Frame frame(ctx, 0xB0);
    g.st32(frame.at(0), tag);
    g.st32(frame.at(4), 0);
    if (pool == 0)
    {
        pool = jal(rdram, ctx, runtime, 0x2E0600u, {0x70F0D0u, 0x30800u});
        g.st32(frame.at(4), 1);
        if (pool == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t units = (total / unit + 7) & 0xFFFFFFF8u; // unit 0 traps (break 7) in the game
    const uint32_t bitLength = 0x5C0300u; // u8 table: the number of bits in an 8-bit value
    uint32_t shift;
    if (units & 0xFFFF0000u)
        shift = (units >> 16) & 0xFF00 ? (g.ld8(bitLength + (units >> 24)) + 24) & 0xFF : (g.ld8(bitLength + (units >> 16)) + 16) & 0xFF;
    else
        shift = units & 0xFF00 ? (g.ld8(bitLength + (units >> 8)) + 8) & 0xFF : g.ld8(bitLength + units);
    const uint32_t bytes = units >> 3;
    uint32_t bitmap = buffer, owned = 0;
    if (bitmap == 0)
    {
        bitmap = jal(rdram, ctx, runtime, 0x2DC1D8u, {bytes, 0x30000u});
        owned = 2;
        if (bitmap == 0)
        {
            jal(rdram, ctx, runtime, 0x2E07A8u, {0x70F0D0u, pool});
            ret(ctx, 0);
            return;
        }
    }
    g.st8(pool + 8, static_cast<uint8_t>(shift));
    g.st32(pool + 0, bitmap);
    jal(rdram, ctx, runtime, 0x3124F4u, {bitmap, 0, bytes});
    g.st32(pool + 4, bytes);
    g.st8(pool + 9, static_cast<uint8_t>(owned));
    g.st32(pool + 0x14, unit);
    g.st8(pool + 9, static_cast<uint8_t>(g.ld8(pool + 9) | g.ld32(frame.at(4))));
    g.st32(pool + 0xC, g.ld32(frame.at(0)));
    g.st32(pool + 0x10, total);
    ret(ctx, pool);
}
} // namespace fn_002ede10

// ===== 0x2EE028 FindFreeRun2EE028 (was 002ee028_FindFreeRun2EE028.cpp) =====
// 0x2EE028 FindFreeRun2EE028 (pool, size, out): looks in the pool's in-use bitmap (+0 the bytes, +4 how many) for a run of free units big enough
// for size (rounded up to the unit +0x14, then counted in units). A whole free byte adds 8, a full byte restarts the run,
// mixed bytes go bit by bit; the first byte is always looked at, even for a size of 0. Found: 0x2EE1F0(pool, start, units,
// 1) marks it and *out = start | (units << pool +8), returning 1; else *out = 0 and 0
#include "decomp_d.h"
namespace fn_002ee028 {
PS2X_DECOMP(0x2EE028, FindFreeRun2EE028, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), out = arg(ctx, 2);
    const uint32_t unit = g.ld32(pool + 0x14); // 0 traps (break 7) in the game
    const uint32_t need = ((arg(ctx, 1) - 1 + unit) & (0u - unit)) / unit;
    const uint32_t bytes = g.ld32(pool + 4);
    uint32_t start = 0, run = 0;
    if (bytes != 0)
    {
        const uint32_t bitmap = g.ld32(pool);
        uint32_t i = 0;
        do
        {
            const uint32_t bits = g.ld8(bitmap + i), base = i * 8;
            if (bits == 0)
            {
                if (run == 0)
                    start = base;
                run += 8;
            }
            else if (bits == 0xFF)
            {
                start = base;
                run = 0;
            }
            else
                for (uint32_t b = 0; b < 8; ++b)
                {
                    if ((bits >> b) & 1)
                    {
                        start = base + b;
                        run = 0;
                    }
                    else
                    {
                        if (run == 0)
                            start = base + b;
                        ++run;
                    }
                    if (run == need)
                        break;
                }
            ++i;
        } while (run < need && i < bytes);
    }
    if (run < need)
    {
        g.st32(out, 0);
        ret(ctx, 0);
        return;
    }
    run = need;
    jal(rdram, ctx, runtime, 0x2EE1F0u, {pool, start, run, 1});
    g.st32(out, start | (run << (g.ld8(pool + 8) & 31)));
    ret(ctx, 1);
}
} // namespace fn_002ee028

// ===== 0x2EE1B0 SplitBitsCall2EE1F0 (was 002ee1b0_SplitBitsCall2EE1F0.cpp) =====
// 0x2EE1B0 SplitBitsCall2EE1F0 (obj, p): n = obj->+8 (byte), w = *p: returns 0x2EE1F0(obj, w & low n bits, w >> n with those
// bits cleared, 0) (shift counts use the low 5 bits, as the EE's sllv / srlv)
#include "decomp_d.h"
namespace fn_002ee1b0 {
PS2X_DECOMP(0x2EE1B0, SplitBitsCall2EE1F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t n = g.ld8(obj + 8), w = g.ld32(p);
    const uint32_t mask = (1u << (n & 31)) - 1u;
    jal(rdram, ctx, runtime, 0x2EE1F0u, {obj, w & mask, (w & ~mask) >> (n & 31), 0u});
    retVoid(ctx);
}
} // namespace fn_002ee1b0

// ===== 0x2EE1F0 SetBits (was 002ee1f0_SetBits.cpp) =====
// 0x2EE1F0 SetBits (map, first, count, on): sets (on != 0) or clears bits first .. first + count - 1 of the byte bitmap at
// map->+0 (bit 0 = the lowest of each byte), whole bytes at once; the bitmap pointer is read again for every byte
// touched. As in the game the last byte is always visited (count 0 still looks at one byte). v0 is left as (last byte + 1) ^ first byte, or 1 when no byte is visited
#include "decomp_d.h"
namespace fn_002ee1f0 {
PS2X_DECOMP(0x2EE1F0, SetBits, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t map = arg(ctx, 0), first = arg(ctx, 1), count = arg(ctx, 2);
    const uint32_t on = reg64(ctx, 7) != 0 ? 1u : 0u;
    const uint32_t firstByte = first >> 3, end = first + count, lastByte = end >> 3;
    for (uint32_t byte = firstByte; byte <= lastByte; ++byte)
    {
        const uint32_t lo = byte == firstByte ? (first & 7u) : 0u;
        const uint32_t hi = byte == lastByte ? (end & 7u) : 8u;
        if (lo == 0 && hi == 8) // a whole byte
        {
            g.st8(g.ld32(map) + byte, static_cast<uint8_t>(~(on - 1)));
            continue;
        }
        for (uint32_t bit = lo; bit < hi; ++bit)
        {
            const uint32_t p = g.ld32(map) + byte;
            g.st8(p, static_cast<uint8_t>(g.ld8(p) & ~(1u << bit)));
            const uint32_t q = g.ld32(map) + byte;
            g.st8(q, static_cast<uint8_t>(g.ld8(q) | (on << bit)));
        }
    }
    // v0 is left by the loop's delay slot: (lastByte + 1) ^ firstByte, or 1 if the loop never ran
    ret(ctx, lastByte < firstByte ? 1u : ((lastByte + 1u) ^ firstByte));
}
} // namespace fn_002ee1f0

// ===== 0x2EE2F0 ReleaseVoice (was 002ee2f0_ReleaseVoice.cpp) =====
// 0x2EE2F0 ReleaseVoice (v): clears bit 0 of the flags byte +9 (remembering it was set); bit 1: 0x2DC200(v->+0); then, when bit 0 is
// still set, 0x2E07A8(0x70F0A8, v), and when it was cleared here, 0x2E07A8(0x70F0D0, v)
#include "decomp_d.h"
namespace fn_002ee2f0 {
PS2X_DECOMP(0x2EE2F0, ReleaseVoice, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t v64 = reg64(ctx, 4);
    const uint32_t v = static_cast<uint32_t>(v64);
    bool wasActive = false;
    if ((g.ld8(v + 9) & 1) != 0)
    {
        g.st8(v + 9, g.ld8(v + 9) & 0xFE);
        wasActive = true;
    }
    if ((g.ld8(v + 9) & 2) != 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {g.ld32(v)});
    if ((g.ld8(v + 9) & 1) != 0)
    {
        setReg64(ctx, 5, v64);
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x70F0A8u});
    }
    else
        setReg(ctx, 2, 0); // v0 is left holding the clear bit (the function returns nothing)
    if (wasActive)
    {
        setReg64(ctx, 5, v64);
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x70F0D0u});
    }
    retVoid(ctx);
}
} // namespace fn_002ee2f0

// ===== 0x2EE380 SetBlockBits (was 002ee380_SetBlockBits.cpp) =====
// 0x2EE380 SetBlockBits (map, addr, size, on): SetBits for the blocks of a heap: first = (addr - map->+0xC) / map->+0x14 (block size;
// 0 divides by zero: break 7), count = size / block size (that division has no check, as in the game). v0 as SetBits
#include "decomp_d.h"
namespace fn_002ee380 {
PS2X_DECOMP(0x2EE380, SetBlockBits, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t map = arg(ctx, 0);
    const uint32_t blockSize = g.ld32(map + 0x14);
    const uint32_t first = divuLo(ctx, arg(ctx, 1) - g.ld32(map + 0xC), blockSize);
    if (blockSize == 0)
        divZeroBreak(rdram, ctx, runtime);
    const uint32_t count = divuLo(ctx, arg(ctx, 2), blockSize);
    const uint32_t on = reg64(ctx, 7) != 0 ? 1u : 0u;
    const uint32_t firstByte = first >> 3, end = first + count, lastByte = end >> 3;
    for (uint32_t byte = firstByte; byte <= lastByte; ++byte)
    {
        const uint32_t lo = byte == firstByte ? (first & 7u) : 0u;
        const uint32_t hi = byte == lastByte ? (end & 7u) : 8u;
        if (lo == 0 && hi == 8) // a whole byte
        {
            g.st8(g.ld32(map) + byte, static_cast<uint8_t>(~(on - 1)));
            continue;
        }
        for (uint32_t bit = lo; bit < hi; ++bit)
        {
            const uint32_t p = g.ld32(map) + byte;
            g.st8(p, static_cast<uint8_t>(g.ld8(p) & ~(1u << bit)));
            const uint32_t q = g.ld32(map) + byte;
            g.st8(q, static_cast<uint8_t>(g.ld8(q) | (on << bit)));
        }
    }
    // v0 is left by the loop's delay slot: (lastByte + 1) ^ firstByte, or 1 if the loop never ran
    ret(ctx, lastByte < firstByte ? 1u : ((lastByte + 1u) ^ firstByte));
}
} // namespace fn_002ee380

// ===== 0x2EE498 ReadGroup (was 002ee498_ReadGroup.cpp) =====
// 0x2EE498 ReadGroup(type, stream): reads a group of type's kind from a stream. Its struct chunk (0x249C28(stream,
// 1, &length, &version)) must be there (else 0); a version under type +0xC goes to type's old reader +0x2C(stream,
// ?, length) instead, returning what it returns. Then the member count (0x24D518(stream, &count)); the group is
// made with the alloc hook 0x7310D0(8, type +4 | 0x30000) (none: error 0x80000013 with 0x24A120 / 0x24A068 and 0)
// and set up by 0x2EEBC8(type, group) (failing: freed with 0x7310D4 and 0). Each member: its chunk (type +8) and
// type's reader +0x28(stream); it goes into the group's array (+4; 0x24A270(array, owner +4 | 0x30000)), then to
// the owner's (+0) add callback +0x18 and type's +0x1C. A missing member destroys the group as DestroyGroupMember
// 0x2EE898 does (inlined: out of its owner's array, its members to the owner's callback +0x1C, its array freed
// with 0x24A4C8, freed itself) and returns 0. Returns the group.
// 0xD0-byte frame: an error record +0, the member walk +0x10 / +0x14, length +0x20, version +0x24, count +0x28,
// ra +0x30, fp +0x40, s7..s0 +0x50..+0xC0.
#include "ps2x_decomp.h"
namespace fn_002ee498 {
PS2X_DECOMP(0x2EE498, ReadGroup, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t type = reg(ctx, 4), stream = reg(ctx, 5); // s1, s4
    Frame f(ctx, 0xD0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x30u, ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    const uint32_t length = sp + 0x20u, version = sp + 0x24u, count = sp + 0x28u;
    constexpr uint32_t kHooks = 0x730FC8u; // +0x108 alloc, +0x10C free

    setReg(ctx, 4, stream);
    setReg(ctx, 5, 1);
    setReg(ctx, 6, length);
    setReg(ctx, 7, version);
    if (fn(0x249C28u) == 0)
        return finish(0);
    setReg(ctx, 6, g.ld32(length));
    if (g.ld32(version) < g.ld32(type + 0xCu))
    {
        setReg(ctx, 4, stream);
        call(rdram, ctx, runtime, g.ld32(type + 0x2Cu));
        return finish(reg64(ctx, 2));
    }
    setReg(ctx, 4, stream);
    setReg(ctx, 5, count);
    if (fn(0x24D518u) == 0)
        return finish(0);
    setReg(ctx, 4, 8);
    setReg(ctx, 5, g.ld32(type + 4u) | 0x30000u);
    const uint32_t made = fn(g.ld32(kHooks + 0x108u));
    uint32_t group = 0; // s2
    if (made == 0)
    {
        g.st32(sp, 0x1BF);
        setReg(ctx, 4, 0x80000013u);
        setReg(ctx, 5, 8);
        const uint32_t code = fn(0x24A120u);
        setReg(ctx, 4, sp);
        g.st32(sp + 4u, code);
        call(rdram, ctx, runtime, 0x24A068u);
    }
    else
    {
        setReg(ctx, 4, type);
        setReg(ctx, 5, made);
        if (fn(0x2EEBC8u) != 0)
            group = made;
        else
        {
            setReg(ctx, 4, made);
            call(rdram, ctx, runtime, g.ld32(kHooks + 0x10Cu));
        }
    }
    if (group == 0)
        return finish(0);

    // the group destroyed again (a member is missing), as DestroyGroupMember 0x2EE898
    const auto destroy = [&]() {
        if (const uint32_t owner = g.ld32(group); g.ld32(owner + 0x14u) == group)
            g.st32(owner + 0x14u, 0);
        const uint32_t owner = g.ld32(group);
        setReg(ctx, 4, g.ld32(owner + 0x10u));
        const uint32_t begin = fn(0x24A5D0u);
        setReg(ctx, 4, g.ld32(owner + 0x10u));
        const uint32_t end = fn(0x24A5D8u);
        setReg(ctx, 5, end); // a1 keeps the end
        uint32_t slot = 0;
        if (begin != end)
        {
            const uint32_t rest = (end - begin) & 0xFu;
            uint32_t at = begin;
            bool done = false;
            if (rest != 0 && rest < 13u)
            {
                const uint32_t words = rest < 5u ? 1u : rest < 9u ? 2u : 3u;
                for (uint32_t k = 0; k < words && slot == 0; ++k, at += 4u)
                    if (g.ld32(at) == group)
                        slot = at;
                done = slot == 0 && at == end;
            }
            while (slot == 0 && !done)
            {
                for (uint32_t k = 0; k < 4 && slot == 0; ++k)
                    if (g.ld32(at + k * 4u) == group)
                        slot = at + k * 4u;
                if (slot == 0)
                {
                    at += 0x10u;
                    done = at == end;
                }
            }
        }
        if (slot != 0)
        {
            setReg(ctx, 4, g.ld32(owner + 0x10u));
            const uint32_t n = fn(0x24A530u);
            setReg(ctx, 4, g.ld32(owner + 0x10u));
            setReg(ctx, 5, n - 1u);
            const uint32_t lastAt = fn(0x24A5B8u);
            const uint32_t moved = g.ld32(lastAt);
            setReg(ctx, 5, 1);
            setReg(ctx, 4, g.ld32(owner + 0x10u));
            g.st32(slot, moved);
            call(rdram, ctx, runtime, 0x24A498u);
        }
        setReg(ctx, 4, g.ld32(group + 4u));
        g.st32(sp + 0x14u, fn(0x24A5D8u));
        setReg(ctx, 4, g.ld32(group + 4u));
        g.st32(sp + 0x10u, fn(0x24A5D0u));
        while (g.ld32(sp + 0x10u) != g.ld32(sp + 0x14u))
        {
            const uint32_t at = g.ld32(sp + 0x10u), groupOwner = g.ld32(group);
            setReg(ctx, 5, groupOwner);
            setReg(ctx, 4, g.ld32(at));
            const uint32_t callback = g.ld32(groupOwner + 0x1Cu);
            g.st32(sp + 0x10u, at + 4u);
            call(rdram, ctx, runtime, callback);
        }
        setReg(ctx, 4, g.ld32(group + 4u));
        call(rdram, ctx, runtime, 0x24A4C8u);
        setReg(ctx, 4, group);
        call(rdram, ctx, runtime, g.ld32(kHooks + 0x10Cu));
        finish(0);
    };
    // the members
    for (;;)
    {
        const uint32_t left = g.ld32(count) - 1u;
        g.st32(count, left);
        if (left == 0xFFFFFFFFu)
            break;
        setReg(ctx, 5, g.ld32(type + 8u));
        setReg(ctx, 4, stream);
        setReg(ctx, 6, length);
        setReg(ctx, 7, version);
        if (fn(0x249C28u) == 0)
            return destroy();
        setReg(ctx, 4, stream);
        const uint32_t member = fn(g.ld32(type + 0x28u)); // s0
        if (member == 0)
            return destroy();
        const uint32_t owner = g.ld32(group);
        setReg(ctx, 4, g.ld32(group + 4u));
        setReg(ctx, 5, g.ld32(owner + 4u) | 0x30000u);
        const uint32_t slot = fn(0x24A270u);
        const uint32_t groupOwner = g.ld32(group);
        g.st32(slot, member);
        setReg(ctx, 4, member);
        call(rdram, ctx, runtime, g.ld32(groupOwner + 0x18u));
        setReg(ctx, 4, member);
        call(rdram, ctx, runtime, g.ld32(type + 0x1Cu));
    }
    finish(group);
}
} // namespace fn_002ee498

// ===== 0x2EE808 AllocBuffer10 (was 002ee808_AllocBuffer10.cpp) =====
// 0x2EE808 AllocBuffer10 (obj): obj->+0x10 = 0x24A160(4, obj->+4 | 0x40000); when that worked clears obj->+0x14 and returns
// obj, else 0
#include "decomp_d.h"
namespace fn_002ee808 {
PS2X_DECOMP(0x2EE808, AllocBuffer10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t p = jal(rdram, ctx, runtime, 0x24A160u, {4u, g.ld32(obj + 4) | 0x40000u});
    const uint64_t ok = reg64(ctx, 2);
    g.st32(obj + 0x10, p);
    if (ok == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0x14, 0);
    ret(ctx, obj);
}
} // namespace fn_002ee808

// ===== 0x2EE858 CallField1024A4C8Return1 (was 002ee858_CallField1024A4C8Return1.cpp) =====
// 0x2EE858 CallField1024A4C8Return1 (obj, ...): calls 0x24A4C8(obj->+0x10, the rest unchanged); returns 1
#include "decomp_d.h"
namespace fn_002ee858 {
PS2X_DECOMP(0x2EE858, CallField1024A4C8Return1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(arg(ctx, 0) + 0x10)});
    ret(ctx, 1);
}
} // namespace fn_002ee858

// ===== 0x2EE880 GetField14_2EE880 (was 002ee880_GetField14_2EE880.cpp) =====
// 0x2EE880 GetField14_2EE880(obj): the word at +0x14 of the object.
#include "ps2x_decomp.h"
namespace fn_002ee880 {
PS2X_DECOMP(0x2EE880, GetField14_2EE880, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x14));
}
} // namespace fn_002ee880

// ===== 0x2EE888 SetField14_RetObj (was 002ee888_SetField14_RetObj.cpp) =====
// 0x2EE888 SetField14_RetObj(obj, value): obj+0x14 = value; returns obj.
#include "ps2x_decomp.h"
namespace fn_002ee888 {
PS2X_DECOMP(0x2EE888, SetField14_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x14, value);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_002ee888

// ===== 0x2EE898 DestroyGroupMember (was 002ee898_DestroyGroupMember.cpp) =====
// 0x2EE898 DestroyGroupMember(member): takes member out of its group (+0; the group's current member +0x14 is
// cleared when it is this one) and destroys it. The group's member array (+0x10: begin 0x24A5D0, end ArrayElementAddr
// 0x24A5D8) is searched for member, as the game's unrolled loop does (the leftover 1-3 words first, the end checked
// after them and after each four); the one found gets the array's last element (ArrayAt 0x24A5B8(array, count - 1),
// count 0x24A530) and the array shrinks by one (0x24A498(array, 1)). Then every element of member's own array (+4)
// goes to the group's callback +0x1C(element, group), that array is freed (FreeBlockAndData 0x24A4C8) and so is
// member (the free hook at 0x7310D4). Returns 1.
// 0x60-byte frame: the own array's position +0 and end +4, ra +0x10, s3..s0 +0x20..+0x50.
#include "ps2x_decomp.h"
namespace fn_002ee898 {
PS2X_DECOMP(0x2EE898, DestroyGroupMember, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t member = reg(ctx, 4); // s3
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const int slotOf[4] = {0x50, 0x40, 0x30, 0x20}; // s0..s3
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x10u, ra);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };

    if (const uint32_t group = g.ld32(member); g.ld32(group + 0x14u) == member)
        g.st32(group + 0x14u, 0);
    const uint32_t group = g.ld32(member); // s0
    setReg(ctx, 4, g.ld32(group + 0x10u));
    const uint32_t begin = fn(0x24A5D0u);
    setReg(ctx, 4, g.ld32(group + 0x10u));
    const uint32_t end = fn(0x24A5D8u);
    // the slot holding member, if any
    uint32_t slot = 0;
    if (begin != end)
    {
        const uint32_t rest = (end - begin) & 0xFu;
        uint32_t at = begin;
        bool done = false;
        if (rest != 0 && rest < 13u)
        {
            const uint32_t words = rest < 5u ? 1u : rest < 9u ? 2u : 3u;
            for (uint32_t k = 0; k < words && slot == 0; ++k, at += 4u)
                if (g.ld32(at) == member)
                    slot = at;
            done = slot == 0 && at == end;
        }
        while (slot == 0 && !done)
        {
            for (uint32_t k = 0; k < 4 && slot == 0; ++k)
                if (g.ld32(at + k * 4u) == member)
                    slot = at + k * 4u;
            if (slot == 0)
            {
                at += 0x10u;
                done = at == end;
            }
        }
    }
    if (slot != 0)
    {
        setReg(ctx, 4, g.ld32(group + 0x10u));
        const uint32_t count = fn(0x24A530u);
        setReg(ctx, 4, g.ld32(group + 0x10u));
        setReg(ctx, 5, count - 1u);
        const uint32_t lastAt = fn(0x24A5B8u);
        const uint32_t moved = g.ld32(lastAt);
        setReg(ctx, 5, 1);
        setReg(ctx, 4, g.ld32(group + 0x10u));
        g.st32(slot, moved);
        call(rdram, ctx, runtime, 0x24A498u);
    }
    // member's own elements, each to the group's callback
    setReg(ctx, 4, g.ld32(member + 4u));
    g.st32(sp + 4u, fn(0x24A5D8u));
    setReg(ctx, 4, g.ld32(member + 4u));
    g.st32(sp, fn(0x24A5D0u));
    while (g.ld32(sp) != g.ld32(sp + 4u))
    {
        const uint32_t at = g.ld32(sp), owner = g.ld32(member);
        setReg(ctx, 5, owner);
        setReg(ctx, 4, g.ld32(at));
        const uint32_t callback = g.ld32(owner + 0x1Cu);
        g.st32(sp, at + 4u);
        call(rdram, ctx, runtime, callback);
    }
    setReg(ctx, 4, g.ld32(member + 4u));
    call(rdram, ctx, runtime, 0x24A4C8u);
    setReg(ctx, 4, member);
    call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x10Cu));
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, 1);
    retVoid(ctx);
}
} // namespace fn_002ee898

// ===== 0x2EEB08 FindInList2EEB08 (was 002eeb08_FindInList2EEB08.cpp) =====
// 0x2EEB08 FindInList2EEB08 (list, key): walks the pointer array of list +4 (0x24A5D0 gives its start, 0x24A5D8 its end) and returns the first
// entry e for which the matcher at 0x730FC8 +0xE8, called with (list's +0 -> +0x20 hook(e), key), answers 0;
// returns 0 when none does
#include "decomp_d.h"
namespace fn_002eeb08 {
PS2X_DECOMP(0x2EEB08, FindInList2EEB08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), key = arg(ctx, 1);
    const uint32_t hook = g.ld32(g.ld32(list) + 0x20);
    const uint32_t end = jal(rdram, ctx, runtime, 0x24A5D8u, {g.ld32(list + 4)});
    uint32_t at = jal(rdram, ctx, runtime, 0x24A5D0u, {g.ld32(list + 4)});
    for (; at != end; at += 4)
    {
        const uint32_t entry = g.ld32(at);
        const uint32_t v = jal(rdram, ctx, runtime, hook, {entry});
        jal(rdram, ctx, runtime, g.ld32(0x730FC8u + 0xE8), {v, key});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, entry);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_002eeb08

// ===== 0x2EEBC8 CreateHandle (was 002eebc8_CreateHandle.cpp) =====
// 0x2EEBC8 CreateHandle (src, h): h->+4 = 0x24A160(4, src->+4 | 0x30000) (0 gives 0); h->+0 = src, and p = 0x24A270(src->+0x10, src->+4 |
// 0x30000) gets *p = h; when p is 0 (or src is), frees h->+4 with 0x24A4C8 and returns 0; else returns h
#include "decomp_d.h"
namespace fn_002eebc8 {
PS2X_DECOMP(0x2EEBC8, CreateHandle, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t src64 = reg64(ctx, 4), h64 = reg64(ctx, 5);
    const uint32_t src = static_cast<uint32_t>(src64), h = static_cast<uint32_t>(h64);
    const uint32_t mem = jal(rdram, ctx, runtime, 0x24A160u, {4u, g.ld32(src + 4) | 0x30000u});
    g.st32(h + 4, mem);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t kind = g.ld32(src + 4) | 0x30000u;
    g.st32(h, src);
    const uint32_t p = jal(rdram, ctx, runtime, 0x24A270u, {g.ld32(src + 0x10), kind});
    uint64_t ok = 0;
    if (reg64(ctx, 2) != 0)
    {
        g.st32(p, h);
        ok = src64;
    }
    if (ok == 0)
    {
        jal(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(h + 4)});
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 2, h64);
    retVoid(ctx);
}
} // namespace fn_002eebc8

// ===== 0x2EEC58 ReadSharedEntry (was 002eec58_ReadSharedEntry.cpp) =====
// 0x2EEC58 ReadSharedEntry(stream, out): reads a 0x20-byte entry header from stream (0x24D518(stream, header,
// 0x20); 0 when that fails). When the group 0x686290 has a current member (GetField14 0x2EE880) and that holds an
// entry with this header (FindInList2EEB08), *out = it and it gains a reference (IncrementChild40 0x2EF6E0).
// Otherwise *out = a new entry (CreateStreamEntry 0x2EF588(header, 1, 2, &count, 0) with f12 = 1, the count a
// zeroed word of the frame; 0 when it cannot be made) with two transform keys (SetTransformKey 0x2F0158(entry,
// first, 0, transform) at time 0 and (entry, first + key size, first) at time 1, first = entry +0x10, key size =
// its class (+0) +8) from an identity matrix (flags +0xC |= 0x20003) on the stack. Returns stream, or 0 when *out
// ends up 0. The game keeps a second copy of the "new entry" code (frame +0x60 matrix, +0xA4 count) for when the
// group has no current member.
// 0x130-byte frame: the header +0, the matrices +0x20 / +0x60, the counts +0xA0 / +0xA4, ra +0xB0, s5..s0
// +0xC0..+0x110, f20 +0x120.
#include "ps2x_decomp.h"
namespace fn_002eec58 {
PS2X_DECOMP(0x2EEC58, ReadSharedEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = reg(ctx, 4), out = reg(ctx, 5); // s5, s4
    Frame f(ctx, 0x130);
    const uint32_t sp = f.at(0);
    uint64_t saved[12]; // s0-s5
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const int slotOf[6] = {0x110, 0x100, 0xF0, 0xE0, 0xD0, 0xC0}; // s0..s5
    for (int i = 0; i < 6; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0xB0u, ra);
    const float f20 = ctx->f[20];
    g.stf(sp + 0x120u, f20);
    const auto finish = [&](uint32_t result) {
        ctx->f[20] = g.ldf(sp + 0x120u);
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    const uint32_t header = sp;

    setReg(ctx, 4, stream);
    setReg(ctx, 5, header);
    setReg(ctx, 6, 0x20);
    if (fn(0x24D518u) == 0)
        return finish(0);
    setReg(ctx, 4, 0x686290u);
    const uint32_t current = fn(0x2EE880u);
    uint32_t matrix = sp + 0x60u, counter = sp + 0xA4u; // (the second copy)
    if (current != 0)
    {
        setReg(ctx, 4, current);
        setReg(ctx, 5, header);
        const uint32_t found = fn(0x2EEB08u);
        g.st32(out, found);
        if (found != 0)
        {
            setReg(ctx, 4, found);
            call(rdram, ctx, runtime, 0x2EF6E0u);
            return finish(g.ld32(out) != 0 ? stream : 0u);
        }
        matrix = sp + 0x20u;
        counter = sp + 0xA0u;
    }
    // a new entry
    ctx->f[12] = 1.0f; // 1
    g.st32(counter, 0);
    setReg(ctx, 4, header);
    setReg(ctx, 5, 1);
    setReg(ctx, 6, 2);
    setReg(ctx, 7, counter);
    setReg(ctx, 8, 0);
    const uint32_t entry = fn(0x2EF588u); // s2
    if (entry != 0)
    {
        const uint32_t first = g.ld32(entry + 0x10u);                 // s1
        const uint32_t second = first + g.ld32(g.ld32(entry) + 8u);   // s0
        ctx->f[20] = 1.0f;
        const uint32_t flags = g.ld32(matrix + 0xCu) | 0x20003u;
        g.stf(matrix + 0x28u, ctx->f[20]);
        g.stf(matrix + 0x14u, ctx->f[20]);
        g.st32(matrix + 0xCu, flags);
        g.stf(matrix, ctx->f[20]);
        for (const uint32_t zero : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
            g.st32(matrix + zero, 0);
        setReg(ctx, 4, entry);
        ctx->f[12] = 0.0f;
        setReg(ctx, 5, first);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, matrix);
        call(rdram, ctx, runtime, 0x2F0158u);
        setReg(ctx, 5, second);
        setReg(ctx, 6, first);
        ctx->f[12] = ctx->f[20];
        setReg(ctx, 7, matrix);
        setReg(ctx, 4, entry);
        call(rdram, ctx, runtime, 0x2F0158u);
    }
    g.st32(out, entry);
    finish(g.ld32(out) != 0 ? stream : 0u);
}
} // namespace fn_002eec58

// ===== 0x2EEE68 ReadTextureSlots (was 002eee68_ReadTextureSlots.cpp) =====
// 0x2EEE68 ReadTextureSlots(stream, unused, offset): reads back what WriteTextureSlots wrote, into the eight slots at
// (the base at gp-0x6F58) + offset + 8: after the chunk (0x249C28(stream, 1, 0, 0)) and the mask word
// (0x249EF8(stream, &mask, 4)), each slot k with bit k set gets 0x2EEC58(stream, &texture); a texture read gives the
// slot 0x276380(0x276338(texture), word +4 of its first word), which is then filled with 0x275570(slot, texture).
// Any failure returns 0, a failed copy first releasing the texture (0x2EF678).
// Then for the words w0 / w1 before the slots (k = 0 / 1): when some slot (from slot 0, each non-empty one with its
// entries 0..+0x2C - 1, at least entry 0) has entry +0x20 (in the table at +0x14 of its first word) equal to k,
// an empty wk becomes 0x24BFD0() (0 returns 0); otherwise a set wk is released (0x24BF90) and cleared.
// Returns stream (0 when the slots' address is 0). 0x70-byte frame: the mask +0, the texture +4, ra +0x10, s4..s0
// +0x20..+0x60. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_002eee68 {
PS2X_DECOMP(0x2EEE68, ReadTextureSlots, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x70);
    const uint32_t sp = f.at(0);
    uint64_t saved[10]; // s0-s4
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[5] = {0x60u, 0x50u, 0x40u, 0x30u, 0x20u};
    for (int i = 0; i < 5; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t words = reg(ctx, 6) + g.ld32(gp - 0x6F58u), slots = words + 8u;
    setReg64(ctx, 18, stream);
    setReg(ctx, 20, words);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 5; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp + 0x10u));
        retVoid(ctx);
    };
    setReg(ctx, 5, 1);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x249C28u);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, sp);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249EF8u);
    setReg(ctx, 17, 0);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    setReg(ctx, 19, 1);
    for (uint32_t k = 0; k < 8u; ++k)
    {
        setReg(ctx, 16, slots + (k & ~1u) * 4u);
        setReg(ctx, 17, k & ~1u);
        if ((g.ld32(sp) & (1u << k)) == 0)
            continue;
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, sp + 4u);
        call(rdram, ctx, runtime, 0x2EEC58u);
        if (reg64(ctx, 2) == 0)
            return finish(0);
        const uint32_t texture = g.ld32(sp + 4u);
        if (texture == 0)
            continue;
        setReg(ctx, 4, texture);
        call(rdram, ctx, runtime, 0x276338u);
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg(ctx, 5, g.ld32(g.ld32(g.ld32(sp + 4u)) + 4u));
        call(rdram, ctx, runtime, 0x276380u);
        const uint64_t copy = reg64(ctx, 2);
        g.st32(slots + k * 4u, static_cast<uint32_t>(copy));
        bool ok = copy != 0;
        if (ok)
        {
            setReg(ctx, 5, g.ld32(sp + 4u));
            setReg64(ctx, 4, copy);
            call(rdram, ctx, runtime, 0x275570u);
            ok = reg64(ctx, 2) != 0;
        }
        if (!ok)
        {
            setReg(ctx, 4, g.ld32(sp + 4u));
            call(rdram, ctx, runtime, 0x2EF678u);
            return finish(0);
        }
    }
    setReg(ctx, 19, slots);
    uint64_t a0 = reg64(ctx, 4);
    for (uint32_t k = 0; k < 2u; ++k)
    {
        const uint32_t w = words + k * 4u;
        setReg(ctx, 17, k);
        setReg(ctx, 16, w);
        uint32_t slot = g.ld32(slots), index = 0, entry = 0, found = 0;
        const uint32_t word = g.ld32(w);
        // the search as the game walks it: entry 0 of each non-empty slot is checked before the count is
        bool check = slot != 0, first = true;
        for (;;)
        {
            if (check)
            {
                const uint32_t v = g.ld32(g.ld32(g.ld32(slot) + 0x14u) + entry * 4u + 0x20u);
                if (first)
                    a0 = sext(v);
                if (v == k)
                {
                    found = 1;
                    break;
                }
                if (++entry < g.ld32(slot + 0x2Cu))
                    goto fetch;
                entry = 0;
            }
            ++index;
        fetch:
            if (index >= 8u)
                break;
            slot = g.ld32(slots + index * 4u);
            a0 = sext(entry << 2);
            check = slot != 0;
            first = false;
        }
        setReg64(ctx, 4, a0);
        setReg(ctx, 5, slot);
        setReg(ctx, 6, index);
        setReg(ctx, 7, entry);
        setReg(ctx, 8, word);
        setReg(ctx, 9, found);
        if (found != 0)
        {
            if (word != 0)
                continue;
            call(rdram, ctx, runtime, 0x24BFD0u);
            g.st32(w, reg(ctx, 2));
            if (reg64(ctx, 2) == 0)
                return finish(0);
            a0 = reg64(ctx, 4);
        }
        else if (word != 0)
        {
            setReg(ctx, 4, word);
            call(rdram, ctx, runtime, 0x24BF90u);
            g.st32(w, 0);
            a0 = reg64(ctx, 4);
        }
    }
    finish(words != 0 ? stream : 0);
}
} // namespace fn_002eee68

// ===== 0x2EF0C8 ApplyAnimationsToMatrices (was 002ef0c8_ApplyAnimationsToMatrices.cpp) =====
// 0x2EF0C8 ApplyAnimationsToMatrices(object): rebuilds the object's two matrices (its plugin data at object +
// gp-0x6F58: matrices +0 / +4, each reset to identity with flags +0xC |= 0x20003 when there) from up to eight
// animations (+8..+0x24). For each key of an animation (count +0x2C, size +0x24, keys from +0x54, the callback's
// data from +0x4C) the matrix it drives (the word at its class's +0x14 table + 0x20, only 0 or 1, and only when that
// matrix is there) gets the key's transform applied (MatrixTransform 0x24BE90(matrix, transform, 1)). The
// transform is made from the key on the stack by the animation's callback +0x3C, except for the two the game knows:
//   MakeMatrixFromRows 0x2F02F0: rows (+0, +4), (+8, +0xC), translation (+0x10, +0x14), the rest 0, flags cleared
//     (ClearFlags20003 0x24B650);
//   AngleTransformToMatrix 0x2F0598: rows (+4, +0xC), (0, +8) and translation (+0x10, +0x14), moved by the
//     vector at 0x6AFFB8 (MatrixTranslate 0x24BCD0), turned by +0 * gp-0x7CFC degrees about the axis at 0x6AFFD8
//     (copied to the frame; MatrixRotate 0x24B8C8) and moved back by 0x6AFFC8.
// A key whose matrix is skipped does not move the key / data pointers on (as the game does). Then SetState5Slot
// 0x2811C8(object, matrix 0, matrix 1). Returns object.
// 0x110-byte frame: the transform +0, the axis +0x40, the axis address +0x54, object +0x50, the slot list +0x58,
// the next slot +0x5C, ra +0x60, fp +0x70, s7..s0 +0x80..+0xF0, f20 +0x100.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002ef0c8 {
PS2X_DECOMP(0x2EF0C8, ApplyAnimationsToMatrices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = reg(ctx, 4);
    Frame f(ctx, 0x110);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    g.st32(sp + 0x50u, object);
    const int slotOf[9] = {0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70}; // s0..s7, fp
    const uint32_t data = g.ld32(sp + 0x50u) + g.ld32(reg(ctx, 28) - 0x6F58u); // fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x60u, ra);
    g.stf(sp + 0x100u, ctx->f[20]);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); };

    // both matrices back to identity
    if (const uint32_t m = g.ld32(data); m != 0)
    {
        const uint32_t flags = g.ld32(m + 0xCu);
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        g.st32(m + 0xCu, flags | 0x20003u);
        g.stf(m, 1.0f);
        for (const uint32_t zero : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
            g.st32(m + zero, 0);
    }
    if (const uint32_t m = g.ld32(data + 4u); m != 0)
    {
        const uint32_t flags = g.ld32(m + 0xCu);
        g.stf(m, 1.0f);
        g.st32(m + 0x30u, 0);
        g.st32(m + 0xCu, flags | 0x20003u);
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        for (const uint32_t zero : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.st32(m + zero, 0);
    }
    setReg(ctx, 4, 0x20003);
    setReg(ctx, 5, data + 8u);
    g.st32(sp + 0x58u, data + 8u);

    const uint32_t transform = sp, axis = sp + 0x40u;
    for (uint32_t k = 0; k < 8;)
    {
        const uint32_t animation = g.ld32(g.ld32(sp + 0x58u) + k * 4u); // s1
        g.st32(sp + 0x5Cu, ++k);
        if (animation == 0)
            continue;
        const uint32_t which = g.ld32(g.ld32(animation) + 0x14u) + 0x20u; // s3
        const uint32_t keySize = g.ld32(animation + 0x24u);              // s7
        const uint32_t make = g.ld32(animation + 0x3Cu);                  // s4
        if (static_cast<int32_t>(g.ld32(animation + 0x2Cu)) <= 0)
            continue;
        setReg(ctx, 5, axis);
        const float degrees = g.ldf(reg(ctx, 28) - 0x7CFCu); // f20
        ctx->f[20] = degrees;
        g.st32(sp + 0x54u, axis);
        uint32_t key = animation + 0x54u, userData = animation + 0x4Cu; // s0, s6
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(animation + 0x2Cu)); ++i)
        {
            const uint32_t index = g.ld32(which + static_cast<uint32_t>(i) * 4u);
            if (index >= 2u)
                continue;
            const uint32_t matrix = g.ld32(data + index * 4u); // s2
            if (matrix == 0)
                continue;
            setReg(ctx, 6, 0x2F02F0u);
            if (make == 0x2F02F0u)
            {
                g.stf(transform, g.ldf(key));
                g.st32(transform + 0x8u, 0);
                g.stf(transform + 0x4u, g.ldf(key + 4u));
                g.stf(transform + 0x10u, g.ldf(key + 8u));
                g.st32(transform + 0x18u, 0);
                g.stf(transform + 0x14u, g.ldf(key + 0xCu));
                g.st32(transform + 0x20u, 0);
                g.st32(transform + 0x24u, 0);
                g.st32(transform + 0x28u, 0);
                g.stf(transform + 0x30u, g.ldf(key + 0x10u));
                g.st32(transform + 0x38u, 0);
                g.stf(transform + 0x34u, g.ldf(key + 0x14u));
                setReg(ctx, 4, transform);
                fn(0x24B650u);
            }
            else if (make == 0x2F0598u)
            {
                const uint32_t axisFrom = 0x6AFFD8u;
                uint8_t bytes[8];
                for (uint32_t b = 0; b < 8; ++b)
                    bytes[b] = static_cast<uint8_t>(g.ld8(axisFrom + b));
                const uint32_t z = g.ld32(axisFrom + 8u);
                for (uint32_t b = 0; b < 8; ++b)
                    g.st8(axis + b, bytes[b]);
                g.st32(axis + 8u, z);
                setReg(ctx, 5, z);
                g.stf(transform, g.ldf(key + 4u));
                g.st32(transform + 0x8u, 0);
                g.stf(transform + 0x4u, g.ldf(key + 0xCu));
                g.st32(transform + 0x10u, 0);
                g.st32(transform + 0x18u, 0);
                g.stf(transform + 0x14u, g.ldf(key + 8u));
                g.st32(transform + 0x20u, 0);
                g.st32(transform + 0x24u, 0);
                g.st32(transform + 0x28u, 0);
                g.stf(transform + 0x30u, g.ldf(key + 0x10u));
                g.st32(transform + 0x38u, 0);
                g.stf(transform + 0x34u, g.ldf(key + 0x14u));
                setReg(ctx, 4, transform);
                fn(0x24B650u);
                setReg(ctx, 4, transform);
                setReg(ctx, 5, 0x6AFFB8u);
                setReg(ctx, 6, 2);
                fn(0x24BCD0u);
                setReg(ctx, 4, transform);
                setReg(ctx, 5, g.ld32(sp + 0x54u));
                setReg(ctx, 6, 2);
                ctx->f[12] = mul_s(g.ldf(key), ctx->f[20]);
                fn(0x24B8C8u);
                setReg(ctx, 4, transform);
                setReg(ctx, 5, 0x6AFFC8u);
                setReg(ctx, 6, 2);
                fn(0x24BCD0u);
            }
            else
            {
                setReg(ctx, 4, transform);
                setReg(ctx, 5, userData);
                fn(make);
            }
            setReg(ctx, 4, matrix);
            setReg(ctx, 5, transform);
            setReg(ctx, 6, 1);
            fn(0x24BE90u);
            key += keySize;
            userData += keySize;
        }
    }
    setReg(ctx, 6, g.ld32(data + 4u));
    setReg(ctx, 5, g.ld32(data));
    setReg(ctx, 4, g.ld32(sp + 0x50u));
    fn(0x2811C8u);
    ctx->f[20] = g.ldf(sp + 0x100u);
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, g.ld32(sp + 0x50u));
    retVoid(ctx);
}
} // namespace fn_002ef0c8

// ===== 0x2EF3F0 CreateNamePair (was 002ef3f0_CreateNamePair.cpp) =====
// 0x2EF3F0 CreateNamePair (src): allocates through the hook at 0x7310E0(gp-0x6F54 word, 0x30135); then 0x24D518(src, p, 0x20)
// and 0x249EF8(src, p + 0x20, 0x20) (two 32-byte copies); returns 0 if any step fails, else p with p->+0x40 = 1
#include "decomp_d.h"
namespace fn_002ef3f0 {
PS2X_DECOMP(0x2EF3F0, CreateNamePair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0);
    const uint32_t p = jal(rdram, ctx, runtime, g.ld32(0x7310E0u), {g.ld32(reg(ctx, 28) - 0x6F54), 0x30135u});
    if (p == 0 || jal(rdram, ctx, runtime, 0x24D518u, {src, p, 0x20u}) == 0 ||
        jal(rdram, ctx, runtime, 0x249EF8u, {src, p + 0x20, 0x20u}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(p + 0x40, 1);
    ret(ctx, p);
}
} // namespace fn_002ef3f0

// ===== 0x2EF478 ReadHeaderPair (was 002ef478_ReadHeaderPair.cpp) =====
// 0x2EF478 ReadHeaderPair (obj, file): 0 when 0x24D6A8(file, obj, 0x20) fails; else 0x249E08(file, obj + 0x20, 0x20) and returns obj,
// or 0 when that fails
#include "decomp_d.h"
namespace fn_002ef478 {
PS2X_DECOMP(0x2EF478, ReadHeaderPair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0), file = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x24D6A8u, {file, obj, 0x20u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249E08u, {file, obj + 0x20, 0x20u});
    ret(ctx, reg64(ctx, 2) == 0 ? 0u : obj);
}
} // namespace fn_002ef478

// ===== 0x2EF4D8 ReturnSize40 (was 002ef4d8_ReturnSize40.cpp) =====
// 0x2EF4D8 ReturnSize40 (): returns 0x40 (a fixed size)
#include "decomp_d.h"
namespace fn_002ef4d8 {
PS2X_DECOMP(0x2EF4D8, ReturnSize40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0x40);
}
} // namespace fn_002ef4d8

// ===== 0x2EF4E8 RegisterPlugin135 (was 002ef4e8_RegisterPlugin135.cpp) =====
// 0x2EF4E8 RegisterPlugin135(): registers plugin id 0x135: with the engine (RwEngineRegisterPlugin 0x225798(0,
// 0x135, 0x2EFE70, 0x2EFEF0)), then as a 0x28-byte material plugin (RpMaterialRegisterPlugin 0x257E00(0x28, 0x135,
// 0x2EF878, 0x2EF8B0, 0x2EF9B8); its offset at gp-0x6F58) and its stream callbacks (0x257E48(0x135, 0x2EEE68,
// 0x2EFBD0, 0x2EFDC8)). Returns 0 when the first or the last gives a negative result (whole registers, as the game's
// bgez / bltz), else 1 when the offset is not negative.
// 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x2EF4E0 starts with two dead
// instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_002ef4e8 {
PS2X_DECOMP(0x2EF4E8, RegisterPlugin135, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    const auto finish = [&](uint32_t result) {
        setReg(ctx, 2, result);
        setReg64(ctx, 31, g.ld64(sp));
        retVoid(ctx);
    };
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x135u);
    setReg(ctx, 6, 0x2EFE70u);
    setReg(ctx, 7, 0x2EFEF0u);
    call(rdram, ctx, runtime, 0x225798u);
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
        return finish(0);
    setReg(ctx, 4, 0x28u);
    setReg(ctx, 5, 0x135u);
    setReg(ctx, 6, 0x2EF878u);
    setReg(ctx, 7, 0x2EF8B0u);
    setReg(ctx, 8, 0x2EF9B8u);
    call(rdram, ctx, runtime, 0x257E00u);
    g.st32(gp - 0x6F58u, reg(ctx, 2));
    setReg(ctx, 4, 0x135u);
    setReg(ctx, 5, 0x2EEE68u);
    setReg(ctx, 6, 0x2EFBD0u);
    setReg(ctx, 7, 0x2EFDC8u);
    call(rdram, ctx, runtime, 0x257E48u);
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
        return finish(0);
    finish(static_cast<int32_t>(g.ld32(gp - 0x6F58u)) < 0 ? 0u : 1u);
}
} // namespace fn_002ef4e8

// ===== 0x2EF588 CreateStreamEntry (was 002ef588_CreateStreamEntry.cpp) =====
// 0x2EF588 CreateStreamEntry (name, n, key, data, kind): finds the stream 0x276040(table, key, 0) in the table 0x6862C8 (kind 0) or 0x6862F8
// (kind 1; other kinds give 0); then an entry from the hook at 0x7310E0(gp-0x6F54 heap, 0x30135) gets the name (31 chars, ends in
// 0), n words of data at +0x20 and +0x40 = 1, and becomes the stream's +0x14; returns the stream, or 0
#include "decomp_d.h"
namespace fn_002ef588 {
PS2X_DECOMP(0x2EF588, CreateStreamEntry, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t name = reg64(ctx, 4), key = reg64(ctx, 6), data = reg64(ctx, 7);
    const uint32_t n = arg(ctx, 1);
    uint32_t table;
    if (reg64(ctx, 8) == 0)
        table = 0x6862C8u;
    else if (reg64(ctx, 8) == 1)
        table = 0x6862F8u;
    else
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, g.ld32(table));
    setReg64(ctx, 5, key);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x276040u);
    const uint64_t stream = reg64(ctx, 2);
    if (stream == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, g.ld32(0x7310E0u), {g.ld32(0x6BB070u - 0x6F54u), 0x30135u});
    const uint64_t entry64 = reg64(ctx, 2);
    if (entry64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t entry = static_cast<uint32_t>(entry64);
    setReg64(ctx, 4, entry64);
    setReg64(ctx, 5, name);
    setReg(ctx, 6, 0x20);
    jal(rdram, ctx, runtime, 0x312FA8u);
    g.st8(entry + 0x1F, 0);
    setReg(ctx, 4, entry + 0x20);
    setReg64(ctx, 5, data);
    setReg(ctx, 6, n << 2);
    jal(rdram, ctx, runtime, 0x1D7F70u);
    g.st32(static_cast<uint32_t>(stream) + 0x14, entry);
    g.st32(entry + 0x40, 1);
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
} // namespace fn_002ef588

// ===== 0x2EF678 ReleaseOwnerRef (was 002ef678_ReleaseOwnerRef.cpp) =====
// 0x2EF678 ReleaseOwnerRef (obj): owner = obj->+0x14; --owner->+0x40 (reference count). While references are left nothing
// else happens; at 0 it calls the hook at 0x7310E4(gp-0x6F54 word, owner), then 0x276200(obj). Returns 1 either way
#include "decomp_d.h"
namespace fn_002ef678 {
PS2X_DECOMP(0x2EF678, ReleaseOwnerRef, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t owner = g.ld32(obj + 0x14);
    const uint32_t refs = g.ld32(owner + 0x40) - 1;
    g.st32(owner + 0x40, refs);
    if (refs != 0)
    {
        ret(ctx, 1);
        return;
    }
    jal(rdram, ctx, runtime, g.ld32(0x7310E4u), {g.ld32(reg(ctx, 28) - 0x6F54), owner});
    jal(rdram, ctx, runtime, 0x276200u, {obj});
    ret(ctx, 1);
}
} // namespace fn_002ef678

// ===== 0x2EF6E0 IncrementChild40 (was 002ef6e0_IncrementChild40.cpp) =====
// 0x2EF6E0 IncrementChild40(obj): obj->+0x14->+0x40 += 1; returns obj.
#include "ps2x_decomp.h"
namespace fn_002ef6e0 {
PS2X_DECOMP(0x2EF6E0, IncrementChild40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x14);
    const uint32_t t2 = g.ld32(t1 + 0x40) + 1;
    g.st32(t1 + 0x40, t2);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_002ef6e0

// ===== 0x2EF6F8 GetField14_2EF6F8 (was 002ef6f8_GetField14_2EF6F8.cpp) =====
// 0x2EF6F8 GetField14_2EF6F8(obj): the word at +0x14 of the object.
#include "ps2x_decomp.h"
namespace fn_002ef6f8 {
PS2X_DECOMP(0x2EF6F8, GetField14_2EF6F8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x14));
}
} // namespace fn_002ef6f8

// ===== 0x2EF700 TableWord2EF700 (was 002ef700_TableWord2EF700.cpp) =====
// 0x2EF700 TableWord2EF700 (base, i): the word at base + (gp-0x6F58's word) + i * 4 + 8
#include "decomp_d.h"
namespace fn_002ef700 {
PS2X_DECOMP(0x2EF700, TableWord2EF700, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x6F58u) + (arg(ctx, 1) << 2) + 8));
}
} // namespace fn_002ef700

// ===== 0x2EF720 SetStreamEntryVolume (was 002ef720_SetStreamEntryVolume.cpp) =====
// 0x2EF720 SetStreamEntryVolume (i, vol): 0x275930(voice, vol) on each of the 8 voices (+8..+0x24, when set) of the entry i bytes into the table at
// gp-0x6F58; returns i
#include "decomp_d.h"
namespace fn_002ef720 {
PS2X_DECOMP(0x2EF720, SetStreamEntryVolume, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t i64 = reg64(ctx, 4);
    const float vol = farg(ctx, 0);
    const uint32_t voices = static_cast<uint32_t>(i64) + g.ld32(0x6BB070u - 0x6F58u) + 8;
    for (uint32_t k = 0; k < 8; ++k)
    {
        const uint32_t voice = g.ld32(voices + k * 4);
        if (voice == 0)
            continue;
        ctx->f[12] = vol;
        jal(rdram, ctx, runtime, 0x275930u, {voice});
    }
    setReg64(ctx, 2, i64);
    retVoid(ctx);
}
} // namespace fn_002ef720

// ===== 0x2EF800 IsSlotInUse (was 002ef800_IsSlotInUse.cpp) =====
// 0x2EF800 IsSlotInUse (offset): whether any of the 8 words at +8 of the slot at offset in the table at gp-0x6F58 is set
#include "decomp_d.h"
namespace fn_002ef800 {
PS2X_DECOMP(0x2EF800, IsSlotInUse, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slot = arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x6F58);
    for (uint32_t off = 8; off < 0x28; off += 4)
        if (g.ld32(slot + off) != 0)
        {
            ret(ctx, 1);
            return;
        }
    ret(ctx, 0);
}
} // namespace fn_002ef800

// ===== 0x2EF878 ClearSlot28 (was 002ef878_ClearSlot28.cpp) =====
// 0x2EF878 ClearSlot28 (base): clears 0x28 bytes at base + (gp-0x6F58 word) (memset 0x3124F4); returns base
#include "decomp_d.h"
namespace fn_002ef878 {
PS2X_DECOMP(0x2EF878, ClearSlot28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t base = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {base + g.ld32(reg(ctx, 28) - 0x6F58), 0u, 0x28u});
    ret(ctx, base);
}
} // namespace fn_002ef878

// ===== 0x2EF8B0 ReleaseStreamEntry (was 002ef8b0_ReleaseStreamEntry.cpp) =====
// 0x2EF8B0 ReleaseStreamEntry (i): for the entry i bytes into the table at gp-0x6F58: frees its two buffers +0 and +4 (0x24BF90) and clears them,
// then for each of its 8 voices (+8..+0x24, when set) 0x2EF678(voice->+0) and 0x276428(voice); returns i
#include "decomp_d.h"
namespace fn_002ef8b0 {
PS2X_DECOMP(0x2EF8B0, ReleaseStreamEntry, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t i64 = reg64(ctx, 4);
    const uint32_t e = static_cast<uint32_t>(i64) + g.ld32(0x6BB070u - 0x6F58u);
    if (g.ld32(e) != 0)
        jal(rdram, ctx, runtime, 0x24BF90u, {g.ld32(e)});
    const uint32_t second = g.ld32(e + 4);
    g.st32(e, 0);
    if (second != 0)
        jal(rdram, ctx, runtime, 0x24BF90u, {second});
    g.st32(e + 4, 0);
    for (uint32_t k = 0; k < 8; ++k)
    {
        const uint32_t voice = g.ld32(e + 8 + k * 4);
        if (voice == 0)
            continue;
        jal(rdram, ctx, runtime, 0x2EF678u, {g.ld32(voice)});
        jal(rdram, ctx, runtime, 0x276428u, {voice});
    }
    setReg64(ctx, 2, i64);
    retVoid(ctx);
}
} // namespace fn_002ef8b0

// ===== 0x2EF9B8 CopyTextureSlots (was 002ef9b8_CopyTextureSlots.cpp) =====
// 0x2EF9B8 CopyTextureSlots(to, from): copies the eight slots at (the base at gp-0x6F58) + from + 8 into the same
// place of to. An empty slot is copied as 0; for one in use (its first word the texture t) the copy is
// 0x276380(0x276338(t), word +4 of t's first word), then 0x276460(copy, slot) and 0x2EF6E0(t).
// When a copy fails (0) it is stored as 0 and the copies made before it are undone (for each one in use:
// 0x2EF678(its first word), 0x276428(it)) and 0 is returned; otherwise to is returned.
// 0x90-byte frame: ra +0, s7..s0 +0x10..+0x80. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_002ef9b8 {
PS2X_DECOMP(0x2EF9B8, CopyTextureSlots, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t to = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[8] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u, 0x10u}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp, reg64(ctx, 31));
    const uint32_t base = g.ld32(gp - 0x6F58u);
    const uint32_t toBase = static_cast<uint32_t>(to) + base;
    const uint32_t fromSlots = reg(ctx, 5) + base + 8u, toSlots = toBase + 8u;
    setReg(ctx, 5, reg(ctx, 5) + base); // a1 keeps from + base into the first call
    setReg64(ctx, 23, to);
    setReg(ctx, 20, toBase);
    uint32_t done = 0;
    bool ok = true;
    for (; done < 8u; ++done)
    {
        setReg(ctx, 18, toSlots + done * 4u);
        setReg(ctx, 19, fromSlots + done * 4u);
        setReg(ctx, 21, done);
        const uint32_t slot = g.ld32(fromSlots + done * 4u);
        setReg(ctx, 16, slot);
        if (slot == 0)
        {
            g.st32(toSlots + done * 4u, 0);
            continue;
        }
        const uint32_t texture = g.ld32(slot);
        setReg(ctx, 17, texture);
        setReg(ctx, 4, texture);
        call(rdram, ctx, runtime, 0x276338u);
        const uint64_t raster = reg64(ctx, 2);
        setReg64(ctx, 4, raster);
        setReg(ctx, 5, g.ld32(g.ld32(texture) + 4u));
        call(rdram, ctx, runtime, 0x276380u);
        const uint64_t copy = reg64(ctx, 2);
        g.st32(toSlots + done * 4u, static_cast<uint32_t>(copy));
        if (copy == 0)
        {
            ok = false;
            break;
        }
        setReg64(ctx, 4, copy);
        setReg(ctx, 5, slot);
        call(rdram, ctx, runtime, 0x276460u);
        setReg(ctx, 4, texture);
        call(rdram, ctx, runtime, 0x2EF6E0u);
    }
    uint64_t result = to;
    if (!ok)
    {
        result = 0;
        for (uint32_t j = 0; j < done; ++j)
        {
            const uint32_t at = toSlots + j * 4u;
            setReg(ctx, 16, at);
            setReg(ctx, 17, j);
            const uint32_t slot = g.ld32(at);
            if (slot == 0)
                continue;
            setReg(ctx, 4, g.ld32(slot));
            call(rdram, ctx, runtime, 0x2EF678u);
            setReg(ctx, 4, g.ld32(at));
            call(rdram, ctx, runtime, 0x276428u);
        }
    }
    setReg64(ctx, 2, result);
    for (int i = 0; i < 8; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_002ef9b8

// ===== 0x2EFBD0 WriteTextureSlots (was 002efbd0_WriteTextureSlots.cpp) =====
// 0x2EFBD0 WriteTextureSlots(stream, unused, offset): writes the eight slots at (the base at gp-0x6F58) + offset + 8
// to the stream as chunk 0x65: a mask word of the slots in use (bit k for slot k) goes in after the chunk header
// (0x249BD0(stream, 1, 4 + 0x20 per slot in use, 0x37002, 0x65); 0x249E08(stream, &mask, 4)), then each slot in
// use, in order, as 0x24D6A8(stream, 0x2EF6F8(the slot's first word), 0x20).
// Returns stream, or 0 when either write fails. 0x60-byte frame: the mask +0, ra +0x10, s3..s0 +0x20..+0x50.
// Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_002efbd0 {
PS2X_DECOMP(0x2EFBD0, WriteTextureSlots, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[4] = {0x50u, 0x40u, 0x30u, 0x20u};
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t slots = reg(ctx, 6) + g.ld32(gp - 0x6F58u) + 8u;
    setReg64(ctx, 18, stream);
    setReg(ctx, 16, slots);
    g.st32(sp, 0);
    uint32_t size = 4;
    for (uint32_t k = 0; k < 8u; ++k)
        if (g.ld32(slots + k * 4u) != 0)
        {
            size += 0x20u;
            g.st32(sp, g.ld32(sp) | (1u << k));
        }
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 4; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp + 0x10u));
        retVoid(ctx);
    };
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, 1);
    setReg(ctx, 6, size);
    setReg(ctx, 7, 0x37002u);
    setReg(ctx, 8, 0x65u);
    call(rdram, ctx, runtime, 0x249BD0u);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    setReg64(ctx, 4, stream);
    setReg64(ctx, 5, reg64(ctx, 29));
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    setReg(ctx, 17, slots);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    setReg(ctx, 19, slots + 0x20u);
    for (uint32_t k = 0; k < 8u; ++k)
    {
        const uint32_t slot = g.ld32(slots + k * 4u);
        if (slot == 0)
            continue;
        setReg(ctx, 4, g.ld32(slot));
        call(rdram, ctx, runtime, 0x2EF6F8u);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg64(ctx, 4, stream);
        setReg(ctx, 6, 0x20u);
        call(rdram, ctx, runtime, 0x24D6A8u);
    }
    finish(stream);
}
} // namespace fn_002efbd0

// ===== 0x2EFDC8 GetStreamEntrySize (was 002efdc8_GetStreamEntrySize.cpp) =====
// 0x2EFDC8 GetStreamEntrySize (i): when 0x2EF800(i) says the entry is valid, the size of the entry at i bytes into the table at gp-0x6F58:
// 0x10 plus 0x20 for each of its 8 words +8..+0x24 that is set; else 0
#include "decomp_d.h"
namespace fn_002efdc8 {
PS2X_DECOMP(0x2EFDC8, GetStreamEntrySize, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0);
    const uint32_t ok = jal(rdram, ctx, runtime, 0x2EF800u);
    const uint32_t table = g.ld32(0x6BB070u - 0x6F58u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    (void)ok;
    const uint32_t e = i + table;
    uint32_t size = 0x10;
    for (uint32_t k = 0; k < 8; ++k)
        if (g.ld32(e + 8 + k * 4) != 0)
            size += 0x20;
    ret(ctx, size);
}
} // namespace fn_002efdc8

// ===== 0x2EFE70 AcquireShared6F54 (was 002efe70_AcquireShared6F54.cpp) =====
// 0x2EFE70 AcquireShared6F54 (x): the object at gp-0x6F54 = 0x24C338(0x44, gp-0x7330's word, 4, gp-0x732C's word, t0 = the old object,
// t1 = 0x40135), then 0x2EE808(0x686290), 0x275CF8(0x6862C8), 0x275CF8(0x6862F8) and the count at gp-0x7334 += 1;
// returns x, or 0 when no object came back
#include "decomp_d.h"
namespace fn_002efe70 {
PS2X_DECOMP(0x2EFE70, AcquireShared6F54, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint64_t x = reg64(ctx, 4);
    setReg(ctx, 8, g.ld32(gp - 0x6F54));
    setReg(ctx, 9, 0x40135u);
    const uint32_t shared = jal(rdram, ctx, runtime, 0x24C338u, {0x44u, g.ld32(gp - 0x7330), 4u, g.ld32(gp - 0x732C)});
    const uint64_t result = reg64(ctx, 2) == 0 ? 0 : x;
    g.st32(gp - 0x6F54, shared);
    jal(rdram, ctx, runtime, 0x2EE808u, {0x686290u});
    jal(rdram, ctx, runtime, 0x275CF8u, {0x6862C8u});
    jal(rdram, ctx, runtime, 0x275CF8u, {0x6862F8u});
    g.st32(gp - 0x7334, g.ld32(gp - 0x7334) + 1);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_002efe70

// ===== 0x2EFEF0 ReleaseShared6F54 (was 002efef0_ReleaseShared6F54.cpp) =====
// 0x2EFEF0 ReleaseShared6F54 (x): takes one off the count at gp-0x7334, 0x2EE858(0x686290), then 0x24C418(the object at gp-0x6F54)
// and clears it when it is set; returns x
#include "decomp_d.h"
namespace fn_002efef0 {
PS2X_DECOMP(0x2EFEF0, ReleaseShared6F54, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint64_t x = reg64(ctx, 4);
    g.st32(gp - 0x7334, g.ld32(gp - 0x7334) - 1);
    jal(rdram, ctx, runtime, 0x2EE858u, {0x686290u});
    const uint32_t shared = g.ld32(gp - 0x6F54);
    if (shared != 0)
    {
        jal(rdram, ctx, runtime, 0x24C418u, {shared});
        g.st32(gp - 0x6F54, 0);
    }
    setReg64(ctx, 2, x);
    retVoid(ctx);
}
} // namespace fn_002efef0

// ===== 0x2EFF48 StreamReadLinkedRecords (was 002eff48_StreamReadLinkedRecords.cpp) =====
// 0x2EFF48 StreamReadLinkedRecords(stream, object): reads a word (RwStreamReadInt32 0x249EF8(stream, &w, 4)), then
// CreateNamePair 0x2EF3F0(stream) into object+0x14; then object+4 records of 0x20 bytes into the array object+0x10:
// for each its 0x1C bytes from +4 (RwStreamReadReal 0x249EA8(stream, record + 4, 0x1C)) and a word index, the
// record's word +0 = the array + index * 0x20. Any read or the pair failing gives 0; otherwise object (all of a1).
// 0x80-byte frame: the two words +0 / +4, ra +0x10, s5..s0 +0x20..+0x70. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_002eff48 {
PS2X_DECOMP(0x2EFF48, StreamReadLinkedRecords, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), object = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(object);
    Frame f(ctx, 0x80);
    const uint32_t sp = f.at(0);
    uint64_t saved[12]; // s0-s5
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const int slotOf[6] = {0x70, 0x60, 0x50, 0x40, 0x30, 0x20};
    for (int i = 0; i < 6; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, reg64(ctx, 31));
    setReg64(ctx, 20, stream);
    setReg64(ctx, 21, object);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 6; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp + 0x10u));
        retVoid(ctx);
    };
    const auto read = [&](uint32_t fn, uint64_t to, uint32_t size) {
        setReg64(ctx, 4, stream);
        setReg64(ctx, 5, to);
        setReg(ctx, 6, size);
        call(rdram, ctx, runtime, fn);
        return reg(ctx, 2) != 0;
    };
    if (!read(0x249EF8u, reg64(ctx, 29), 4))
        return finish(0);
    setReg64(ctx, 4, stream);
    call(rdram, ctx, runtime, 0x2EF3F0u);
    const uint32_t pair = reg(ctx, 2);
    if (pair == 0)
        return finish(0);
    const int32_t count = static_cast<int32_t>(g.ld32(o + 4u)); // (read before the stores, as the game does)
    g.st32(o + 0x14u, pair);
    const uint32_t records = g.ld32(o + 0x10u);
    if (count > 0)
    {
        int32_t i = 0;
        bool more;
        do
        {
            const uint32_t record = records + static_cast<uint32_t>(i) * 0x20u;
            if (!read(0x249EA8u, sext(record + 4u), 0x1C))
                return finish(0);
            if (!read(0x249EF8u, sext(sp + 4u), 4))
                return finish(0);
            ++i;
            more = i < static_cast<int32_t>(g.ld32(o + 4u));
            g.st32(record, records + (g.ld32(sp + 4u) << 5));
        } while (more);
    }
    finish(object);
}
} // namespace fn_002eff48

// ===== 0x2F0030 WriteRecordTable (was 002f0030_WriteRecordTable.cpp) =====
// 0x2F0030 WriteRecordTable (table, stream): writes a 0 tag word (0x249E08(stream, &tag, 4), an 0x80-byte stack frame), then the header (0x2EF478(
// table->+0x14, stream)), then for each of the table->+4 records (0x20 bytes each from table->+0x10): its 0x1C bytes from
// +4 (0x249D70) and the record index its first word points at ((word - base) >> 5); 0 when any write fails, else 1
#include "decomp_d.h"
namespace fn_002f0030 {
PS2X_DECOMP(0x2F0030, WriteRecordTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t table = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t tag = frame.at(0), index = frame.at(4);
    g.st32(tag, 0);
    jal(rdram, ctx, runtime, 0x249E08u, {stream, tag, 4u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2EF478u, {g.ld32(table + 0x14), stream});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t base = g.ld32(table + 0x10);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(table + 4)); ++i)
    {
        const uint32_t record = base + static_cast<uint32_t>(i) * 0x20;
        jal(rdram, ctx, runtime, 0x249D70u, {stream, record + 4, 0x1Cu});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(index, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(record) - base) >> 5));
        jal(rdram, ctx, runtime, 0x249E08u, {stream, index, 4u});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    ret(ctx, 1);
}
} // namespace fn_002f0030

// ===== 0x2F0120 GetEntryAddress (was 002f0120_GetEntryAddress.cpp) =====
// 0x2F0120 GetEntryAddress (obj): returns 0x2EF4D8(obj->+0x14) (a header size) + 4 + obj->+4 * 32
#include "decomp_d.h"
namespace fn_002f0120 {
PS2X_DECOMP(0x2F0120, GetEntryAddress, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t header = jal(rdram, ctx, runtime, 0x2EF4D8u, {g.ld32(obj + 0x14)});
    ret(ctx, header + 4 + (g.ld32(obj + 4) << 5));
}
} // namespace fn_002f0120

// ===== 0x2F0158 SetTransformKey (was 002f0158_SetTransformKey.cpp) =====
// 0x2F0158 SetTransformKey (track, key, time, src; f12 = value): key->+0 = time, +4 = f12; the transform at key+8 is copied from src by
// the track type's reader: 0x2F0560 when track->+0->+0 is the type at 0x6862C8 (and only when that gives 0, the next
// check), 0x2F0858 when it is the type at 0x6862F8; returns 0
#include "decomp_d.h"
namespace fn_002f0158 {
PS2X_DECOMP(0x2F0158, SetTransformKey, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t track = arg(ctx, 0), key = arg(ctx, 1);
    const uint64_t time = reg64(ctx, 6), src64 = reg64(ctx, 7);
    const uint32_t typeA = g.ld32(0x6862C8u);
    const uint32_t desc = g.ld32(track);
    g.st32(key, static_cast<uint32_t>(time));
    const uint32_t type = g.ld32(desc);
    g.stf(key + 4, ctx->f[12]);
    if (type == typeA)
    {
        setReg(ctx, 4, key + 8);
        setReg64(ctx, 5, src64);
        jal(rdram, ctx, runtime, 0x2F0560u);
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (g.ld32(g.ld32(track)) == g.ld32(0x6862F8u))
    {
        setReg(ctx, 4, key + 8);
        setReg64(ctx, 5, src64);
        jal(rdram, ctx, runtime, 0x2F0858u);
    }
    ret(ctx, 0);
}
} // namespace fn_002f0158

// ===== 0x2F01F8 ApplyInverseTransform (was 002f01f8_ApplyInverseTransform.cpp) =====
// 0x2F01F8 ApplyInverseTransform (dst, src): dst = inverse(src) * dst for the 2x2 part (when src's determinant is not 0) and dst's translation
// minus src's; as in the game, the lower row uses -c/det for both terms (the d/det term is computed but not used)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002f01f8 {
PS2X_DECOMP(0x2F01F8, ApplyInverseTransform, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0) + 8, m = arg(ctx, 1) + 8;
    const float a = g.ldf(m), b = g.ldf(m + 4), c = g.ldf(m + 8), d = g.ldf(m + 0xC);
    const float det = sub_s(mul_s(a, d), mul_s(b, c));
    if (!eq_s(det, 0.0f))
    {
        const float inv = div_s(fbits(0x3F800000u), det);
        const float o2 = g.ldf(dst + 8), o0 = g.ldf(dst), o1 = g.ldf(dst + 4), o3 = g.ldf(dst + 0xC);
        const float i0 = mul_s(d, inv), i1 = mul_s(neg_s(b), inv), i2 = mul_s(neg_s(c), inv);
        g.stf(dst, add_s(mul_s(i0, o0), mul_s(i1, o2)));
        g.stf(dst + 4, add_s(mul_s(i0, o1), mul_s(i1, o3)));
        g.stf(dst + 8, add_s(mul_s(i2, o0), mul_s(i2, o2)));
        g.stf(dst + 0xC, add_s(mul_s(i2, o1), mul_s(i2, o3)));
    }
    const float tx = g.ldf(m + 0x10), ox = g.ldf(dst + 0x10), oy = g.ldf(dst + 0x14);
    ctx->f[0] = sub_s(ox, tx);
    g.stf(dst + 0x10, ctx->f[0]);
    g.stf(dst + 0x14, sub_s(oy, g.ldf(m + 0x14)));
    ret(ctx, dst);
}
} // namespace fn_002f01f8

// ===== 0x2F02F0 MakeMatrixFromRows (was 002f02f0_MakeMatrixFromRows.cpp) =====
// 0x2F02F0 MakeMatrixFromRows (m, src): builds a 4x4 matrix from the three 2-float rows and the 2-float position at src + 8 (z column and
// the third row cleared), then returns 0x24B650(m, src)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002f02f0 {
PS2X_DECOMP(0x2F02F0, MakeMatrixFromRows, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t rows = src + 8;
    g.st32(m + 0x00, g.ld32(rows + 0x0));
    const uint32_t r01 = g.ld32(rows + 0x4);
    g.st32(m + 0x08, 0);
    g.st32(m + 0x04, r01);
    g.st32(m + 0x10, g.ld32(rows + 0x8));
    const uint32_t r11 = g.ld32(rows + 0xC);
    g.st32(m + 0x18, 0);
    g.st32(m + 0x14, r11);
    g.st32(m + 0x20, 0);
    g.st32(m + 0x24, 0);
    g.st32(m + 0x28, 0);
    const uint32_t px = g.ld32(rows + 0x10);
    g.st32(m + 0x30, px);
    const uint32_t py = g.ld32(rows + 0x14);
    g.st32(m + 0x38, 0);
    g.st32(m + 0x34, py);
    ctx->f[0] = fbits(px);
    ctx->f[1] = fbits(py);
    jal(rdram, ctx, runtime, 0x24B650u, {m, src});
    retVoid(ctx);
}
} // namespace fn_002f02f0

// ===== 0x2F0358 LerpTransform (was 002f0358_LerpTransform.cpp) =====
// 0x2F0358 LerpTransform (out, a, b; f12 = t): out = a + t * (b - a) for all six values
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002f0358 {
PS2X_DECOMP(0x2F0358, LerpTransform, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0) + 8, a = arg(ctx, 1) + 8, b = arg(ctx, 2) + 8;
    const float t = ctx->f[12];
    for (uint32_t k = 0; k < 6; k++)
    {
        const float from = g.ldf(a + k * 4), to = g.ldf(b + k * 4);
        const float d = sub_s(to, from);
        g.stf(out + k * 4, add_s(from, mul_s(t, d)));
        ctx->f[0] = d;
    }
    ctx->f[12] = mul_s(t, ctx->f[0]);
    ret(ctx, a);
}
} // namespace fn_002f0358

// ===== 0x2F03F8 LerpTransformKeys (was 002f03f8_LerpTransformKeys.cpp) =====
// 0x2F03F8 LerpTransformKeys (out, ka, kb; f12 = time): blends two keys (time at +4, transform at +8) at the given time:
// t = (time - ka.time) / (kb.time - ka.time), out = a + t * (b - a)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002f03f8 {
PS2X_DECOMP(0x2F03F8, LerpTransformKeys, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ka = arg(ctx, 1), kb = arg(ctx, 2);
    const uint32_t out = arg(ctx, 0) + 8, a = ka + 8, b = kb + 8;
    const float t0 = g.ldf(ka + 4);
    const float t = div_s(sub_s(ctx->f[12], t0), sub_s(g.ldf(kb + 4), t0));
    for (uint32_t k = 0; k < 6; k++)
    {
        const float from = g.ldf(a + k * 4), to = g.ldf(b + k * 4);
        const float d = sub_s(to, from);
        g.stf(out + k * 4, add_s(from, mul_s(t, d)));
        ctx->f[0] = d;
    }
    ctx->f[12] = mul_s(t, ctx->f[0]);
    ret(ctx, b);
}
} // namespace fn_002f03f8

// ===== 0x2F04B0 CombineTransforms (was 002f04b0_CombineTransforms.cpp) =====
// 0x2F04B0 CombineTransforms (out, a, b): out's 2x2 part = a * b, its translation = a's + b's (as in the game, b does not move a's
// translation)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002f04b0 {
PS2X_DECOMP(0x2F04B0, CombineTransforms, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0) + 8, a = arg(ctx, 1) + 8, b = arg(ctx, 2) + 8;
    g.stf(out, add_s(mul_s(g.ldf(a), g.ldf(b)), mul_s(g.ldf(a + 4), g.ldf(b + 8))));
    g.stf(out + 4, add_s(mul_s(g.ldf(a), g.ldf(b + 4)), mul_s(g.ldf(a + 4), g.ldf(b + 0xC))));
    g.stf(out + 8, add_s(mul_s(g.ldf(a + 8), g.ldf(b)), mul_s(g.ldf(a + 0xC), g.ldf(b + 8))));
    g.stf(out + 0xC, add_s(mul_s(g.ldf(a + 8), g.ldf(b + 4)), mul_s(g.ldf(a + 0xC), g.ldf(b + 0xC))));
    g.stf(out + 0x10, add_s(g.ldf(a + 0x10), g.ldf(b + 0x10)));
    const float a5 = g.ldf(a + 0x14);
    ctx->f[0] = g.ldf(b + 0x14);
    g.stf(out + 0x14, add_s(a5, ctx->f[0]));
    ret(ctx, a);
}
} // namespace fn_002f04b0

// ===== 0x2F0560 CopyRows2x2Of4x4 (was 002f0560_CopyRows2x2Of4x4.cpp) =====
// 0x2F0560 CopyRows2x2Of4x4 (out, m): out = {m[0][0], m[0][1], m[1][0], m[1][1], m[3][0], m[3][1]} (floats, 16-byte rows), each read
// just before its store; returns out, f0 = the last value
#include "decomp_d.h"
namespace fn_002f0560 {
PS2X_DECOMP(0x2F0560, CopyRows2x2Of4x4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), m = arg(ctx, 1);
    static const uint32_t kFrom[6] = {0x0, 0x4, 0x10, 0x14, 0x30, 0x34};
    for (uint32_t i = 0; i < 6; ++i)
    {
        ctx->f[0] = g.ldf(m + kFrom[i]);
        g.stf(out + i * 4, ctx->f[0]);
    }
    ret(ctx, out);
}
} // namespace fn_002f0560

// ===== 0x2F0598 AngleTransformToMatrix (was 002f0598_AngleTransformToMatrix.cpp) =====
// 0x2F0598 AngleTransformToMatrix (m, src): builds a 4x4 matrix from the transform at src+8 (angle, scale x, scale y, tx, ty): the scales on the
// diagonal and the translation in row 3 (0x24B650(m, ...) finishes the identity part), then 0x24BCD0(m, 0x6AFFB8, 2),
// the rotation 0x24B8C8(m, axis = the vector at 0x6AFFE8, 2; f12 = angle * gp-0x7CF8) and 0x24BCD0(m, 0x6AFFC8, 2)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002f0598 {
PS2X_DECOMP(0x2F0598, AngleTransformToMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t m64 = reg64(ctx, 4);
    const uint32_t m = static_cast<uint32_t>(m64), src = arg(ctx, 1) + 8;
    const uint32_t axis = frame.at(0);
    const float sx = g.ldf(src + 4);
    const uint64_t axy = g.ldu64(0x6AFFE8u);
    const uint32_t az = g.ld32(0x6AFFF0u);
    g.stu64(axis, axy);
    g.st32(axis + 8, az);
    g.stf(m, sx);
    g.st32(m + 8, 0);
    g.stf(m + 4, g.ldf(src + 0xC));
    g.st32(m + 0x10, 0);
    g.stf(m + 0x14, g.ldf(src + 8));
    g.st32(m + 0x18, 0);
    g.st32(m + 0x20, 0);
    g.st32(m + 0x24, 0);
    g.st32(m + 0x28, 0);
    g.stf(m + 0x30, g.ldf(src + 0x10));
    const float ty = g.ldf(src + 0x14);
    g.st32(m + 0x38, 0);
    g.stf(m + 0x34, ty);
    setReg64(ctx, 4, m64);
    setReg64(ctx, 5, axy);
    setReg(ctx, 6, az);
    jal(rdram, ctx, runtime, 0x24B650u);
    setReg64(ctx, 4, m64);
    setReg(ctx, 5, 0x6AFFB8u);
    setReg(ctx, 6, 2);
    jal(rdram, ctx, runtime, 0x24BCD0u);
    ctx->f[0] = g.ldf(src);
    ctx->f[12] = mul_s(ctx->f[0], g.ldf(0x6BB070u - 0x7CF8u));
    setReg64(ctx, 4, m64);
    setReg(ctx, 5, axis);
    setReg(ctx, 6, 2);
    jal(rdram, ctx, runtime, 0x24B8C8u);
    setReg64(ctx, 4, m64);
    setReg(ctx, 5, 0x6AFFC8u);
    setReg(ctx, 6, 2);
    jal(rdram, ctx, runtime, 0x24BCD0u);
    retVoid(ctx);
}
} // namespace fn_002f0598

// ===== 0x2F0678 LerpAngleTransform (was 002f0678_LerpAngleTransform.cpp) =====
// 0x2F0678 LerpAngleTransform (out, a, b; f12 = t): out = a + t * (b - a) for the five values of the angle-form transform at +8, the angle
// (first) taking the short way round (the difference is wrapped by the constants at gp-0x7CF4 .. gp-0x7CE8)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002f0678 {
PS2X_DECOMP(0x2F0678, LerpAngleTransform, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0) + 8, a = arg(ctx, 1) + 8, b = arg(ctx, 2) + 8;
    const float t = ctx->f[12];
    float d = sub_s(g.ldf(b), g.ldf(a));
    if (lt_s(d, g.ldf(0x6BB070u - 0x7CF4u)))
        d = add_s(d, g.ldf(0x6BB070u - 0x7CF0u)); // the angle goes the short way round
    else if (lt_s(g.ldf(0x6BB070u - 0x7CECu), d))
        d = sub_s(d, g.ldf(0x6BB070u - 0x7CE8u));
    g.stf(out, add_s(g.ldf(a), mul_s(t, d)));
    for (uint32_t k = 1; k < 6; k++)
    {
        const float from = g.ldf(a + k * 4);
        ctx->f[0] = mul_s(t, sub_s(g.ldf(b + k * 4), from));
        g.stf(out + k * 4, add_s(from, ctx->f[0]));
    }
    ret(ctx, a);
}
} // namespace fn_002f0678

// ===== 0x2F0758 LerpAngleTransformKeys (was 002f0758_LerpAngleTransformKeys.cpp) =====
// 0x2F0758 LerpAngleTransformKeys (out, ka, kb; f12 = time): blends two angle-form keys (time at +4) at the given time as LerpAngleTransform
// does (wrap constants at gp-0x7CE4 .. gp-0x7CD8)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002f0758 {
PS2X_DECOMP(0x2F0758, LerpAngleTransformKeys, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ka = arg(ctx, 1), kb = arg(ctx, 2);
    const uint32_t out = arg(ctx, 0) + 8, a = ka + 8, b = kb + 8;
    const float t0 = g.ldf(ka + 4);
    const float t = div_s(sub_s(ctx->f[12], t0), sub_s(g.ldf(kb + 4), t0));
    ctx->f[12] = t;
    float d = sub_s(g.ldf(b), g.ldf(a));
    if (lt_s(d, g.ldf(0x6BB070u - 0x7CE4u)))
        d = add_s(d, g.ldf(0x6BB070u - 0x7CE0u)); // the angle goes the short way round
    else if (lt_s(g.ldf(0x6BB070u - 0x7CDCu), d))
        d = sub_s(d, g.ldf(0x6BB070u - 0x7CD8u));
    g.stf(out, add_s(g.ldf(a), mul_s(t, d)));
    for (uint32_t k = 1; k < 6; k++)
    {
        const float from = g.ldf(a + k * 4);
        ctx->f[0] = mul_s(t, sub_s(g.ldf(b + k * 4), from));
        g.stf(out + k * 4, add_s(from, ctx->f[0]));
    }
    ret(ctx, a);
}
} // namespace fn_002f0758

// ===== 0x2F0848 DoNothing2F0848 (was 002f0848_DoNothing2F0848.cpp) =====
// 0x2F0848 DoNothing2F0848 (): an empty function: returns at once, v0 untouched
#include "decomp_d.h"
namespace fn_002f0848 {
PS2X_DECOMP(0x2F0848, DoNothing2F0848, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    retVoid(ctx);
}
} // namespace fn_002f0848

// ===== 0x2F0850 DoNothing2F0850 (was 002f0850_DoNothing2F0850.cpp) =====
// 0x2F0850 DoNothing2F0850 (): an empty function: returns at once, v0 untouched
#include "decomp_d.h"
namespace fn_002f0850 {
PS2X_DECOMP(0x2F0850, DoNothing2F0850, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    retVoid(ctx);
}
} // namespace fn_002f0850

// ===== 0x2F0858 MatrixToEulerY (was 002f0858_MatrixToEulerY.cpp) =====
// 0x2F0858 MatrixToEulerY (out, matrix): out[0] = 0x26CE80 (atan2) of -m[4] and m[0] (the rotation about the view axis); then on a stack
// copy of the 4x4 matrix: 0x24BCD0 (copy, 0x6AFFB8, 2), the rotation by -out[0] * [gp-0x7CD4] through 0x24B8C8 (with the axis
// copied from 0x6AFFE8), 0x24BCD0 (0x6AFFC8, 2); out[1..5] = m'[0], m'[5], m'[1], m'[12], m'[13]. Returns out
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002f0858 {
PS2X_DECOMP(0x2F0858, MatrixToEulerY, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t sp = frame.at(0);
    const uint32_t out = arg(ctx, 0), src = arg(ctx, 1) & ~15u;
    const uint32_t m = sp, axis = sp + 0x40;
    for (uint32_t i = 0; i < 0x40; i += 8)
        g.st64(m + i, g.ld64(src + i));
    g.st64(axis, g.ld64(0x6AFFE8u));
    g.st32(axis + 8, g.ld32(0x6AFFF0u));
    ctx->f[12] = neg_s(fbits(g.ld32(m + 0x10)));
    ctx->f[13] = fbits(g.ld32(m));
    jal(rdram, ctx, runtime, 0x26CE80u); // atan2f
    uint32_t angle;
    std::memcpy(&angle, &ctx->f[0], 4);
    g.st32(out, angle);
    jal(rdram, ctx, runtime, 0x24BCD0u, {m, 0x6AFFB8u, 2});
    ctx->f[0] = fbits(g.ld32(reg(ctx, 28) - 0x7CD4));
    ctx->f[12] = mul_s(neg_s(fbits(g.ld32(out))), ctx->f[0]);
    jal(rdram, ctx, runtime, 0x24B8C8u, {m, axis, 2});
    jal(rdram, ctx, runtime, 0x24BCD0u, {m, 0x6AFFC8u, 2});
    const uint32_t picks[5][2] = {{4, 0}, {0xC, 4}, {8, 0x14}, {0x10, 0x30}, {0x14, 0x34}};
    for (const auto &p : picks)
        g.st32(out + p[0], g.ld32(m + p[1]));
    ctx->f[4] = fbits(g.ld32(m));
    ctx->f[0] = fbits(g.ld32(m + 4));
    ctx->f[1] = fbits(g.ld32(m + 0x14));
    ctx->f[2] = fbits(g.ld32(m + 0x30));
    ctx->f[3] = fbits(g.ld32(m + 0x34));
    ret(ctx, out);
}
} // namespace fn_002f0858

// ===== 0x2F0950 AsciiToFullWidth (was 002f0950_AsciiToFullWidth.cpp) =====
// 0x2F0950 AsciiToFullWidth (out, text): clears 64 bytes at out, then writes each character of text as a two-byte
// (big-endian) full-width code. Punctuation ranges use the halfword table at 0x6B0008; digits, capitals and small
// letters use the (base, sub) pairs at 0x6AFFF8: code = base + c - sub. Any other character reuses the pair of the
// last digit / letter class seen (digits at the start). Returns 0 (the final terminator byte)
#include "decomp_d.h"
namespace fn_002f0950 {
PS2X_DECOMP(0x2F0950, AsciiToFullWidth, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kPunct = 0x6B0008, kClass = 0x6AFFF8;
    uint32_t out = arg(ctx, 0), text = arg(ctx, 1);
    for (uint32_t i = 0; i < 64; ++i)
        g.st8(out + i, 0);
    uint32_t cls = 0x30; // as in the game: an odd start value, so a leading symbol reads past the table
    while (g.ld8(text) != 0)
    {
        const int32_t c = static_cast<int8_t>(g.ld8(text));
        ++text;
        uint32_t punct = 0; // 0 means "not punctuation"; otherwise table index = c - (punct + 0x1F)
        const uint32_t u = static_cast<uint32_t>(c);
        if (u - 0x20 < 0x10)      punct = 0x01; // space .. '/'
        else if (u - 0x30 < 10)   cls = 0;      // digits
        else if (u - 0x3A < 7)    punct = 0x0B; // ':' .. '@'
        else if (u - 0x41 < 26)   cls = 1;      // capitals
        else if (u - 0x5B < 6)    punct = 0x25; // '[' .. '`'
        else if (u - 0x61 < 26)   cls = 2;      // small letters
        else if (u - 0x7B < 4)    punct = 0x3F; // '{' .. '~'
        uint32_t code;
        if (punct != 0)
            code = g.ld16(kPunct + (u - (punct + 0x1F)) * 2);
        else
            code = g.ld16(kClass + cls * 4) + u - g.ld16(kClass + cls * 4 + 2);
        g.st8(out, static_cast<uint8_t>(code >> 8));
        g.st8(out + 1, static_cast<uint8_t>(code));
        out += 2;
    }
    ret(ctx, 0);
}
} // namespace fn_002f0950

// ===== 0x2F0AA8 Mc2StartThread (was 002f0aa8_Mc2StartThread.cpp) =====
// 0x2F0AA8 Mc2StartThread () (sceMc2 init, 0x100-byte stack frame): stops a running system first (0x2F0C50 when 0x686338 is 1); creates the
// semaphores sceMc2_sema_main (count 1, max 0x7F), _start and _end (count 0) into 0x70F62C / 0x70F624 / 0x70F628 (0x321320)
// and the thread sceMc2_basic_thread (0x321120: entry 0x2F1888, stack 0x70F640 of 0xC000, gp 0x6BB070, priority 1) into
// 0x70F620 (all -1 first); then 0x2F7118 must work, 0x2F64E0, 0x2F21E0 and StartThread 0x322228(thread, 0); 0x686338 = 1
// and 0 is returned; a failure sets 0x686338 = 1, stops again (0x2F0C50) and returns 0x81018003 (0x81018004 for the
// thread)
#include "decomp_d.h"
namespace fn_002f0aa8 {
PS2X_DECOMP(0x2F0AA8, Mc2StartThread, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x100);
    if (g.ld32(0x686338u) == 1)
        jal(rdram, ctx, runtime, 0x2F0C50u);
    const uint32_t sema = frame.at(0x60);
    g.st32(frame.at(0x74), 0x6B0060u);
    g.st32(0x70F62Cu, 0xFFFFFFFFu);
    g.st32(0x70F620u, 0xFFFFFFFFu);
    g.st32(0x70F624u, 0xFFFFFFFFu);
    g.st32(0x70F628u, 0xFFFFFFFFu);
    g.st32(frame.at(0x68), 1);
    g.st32(frame.at(0x64), 0x7F);
    auto fail = [&](uint32_t code) {
        g.st32(0x686338u, 1);
        jal(rdram, ctx, runtime, 0x2F0C50u);
        ret(ctx, code);
    };
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    const uint32_t mainSema = jal(rdram, ctx, runtime, 0x321320u, {sema});
    g.st32(0x70F62Cu, mainSema);
    if (static_cast<int32_t>(mainSema) < 0)
    {
        fail(0x81018003u);
        return;
    }
    g.st32(frame.at(0x68), 0);
    g.st32(frame.at(0x64), 0x7F);
    g.st32(frame.at(0x74), 0x6B0078u);
    const uint32_t startSema = jal(rdram, ctx, runtime, 0x321320u, {sema});
    g.st32(0x70F624u, startSema);
    if (static_cast<int32_t>(startSema) < 0)
    {
        fail(0x81018003u);
        return;
    }
    g.st32(frame.at(0x64), 0x7F);
    g.st32(frame.at(0x74), 0x6B0090u);
    g.st32(frame.at(0x68), 0);
    const uint32_t endSema = jal(rdram, ctx, runtime, 0x321320u, {sema});
    g.st32(0x70F628u, endSema);
    if (static_cast<int32_t>(endSema) < 0)
    {
        fail(0x81018003u);
        return;
    }
    g.st32(0x70F104u, 0);
    g.st32(frame.at(4), 0x2F1888u);
    g.st32(frame.at(8), 0x70F640u);
    g.st32(frame.at(0xC), 0xC000);
    g.st32(frame.at(0x10), 0x6BB070u);
    g.st32(frame.at(0x20), 0x6B00A0u);
    g.st32(frame.at(0x14), 1);
    setReg(ctx, 8, 0xC000);
    const uint32_t thread = jal(rdram, ctx, runtime, 0x321120u, {frame.at(0), 0x70F640u, 0x6BB070u, 0x6B00A0u});
    g.st32(0x70F620u, thread);
    if (static_cast<int32_t>(thread) < 0)
    {
        fail(0x81018004u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7118u);
    if (reg64(ctx, 2) == 0)
    {
        fail(0x81018003u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F64E0u);
    jal(rdram, ctx, runtime, 0x2F21E0u);
    jal(rdram, ctx, runtime, 0x322228u, {g.ld32(0x70F620u), 0});
    g.st32(0x686338u, 1);
    ret(ctx, 0);
}
} // namespace fn_002f0aa8

// ===== 0x2F0C50 ShutdownStreamSystem (was 002f0c50_ShutdownStreamSystem.cpp) =====
// 0x2F0C50 ShutdownStreamSystem (): 0x81018001 when not running (0x686338); else stops a pending request (0x2F1B70(0, 0) when 0x70F104 is set), ends
// the stream thread (0x70F620: TerminateThread 0x321170, the message 0x6B00B8 when that fails, DeleteThread 0x321130),
// deletes the semaphores at 0x70F624, 0x70F628, 0x70F62C (0x321330; those not negative), closes the slots (0x2F71A8),
// clears 0x686338 and returns 0
#include "decomp_d.h"
namespace fn_002f0c50 {
PS2X_DECOMP(0x2F0C50, ShutdownStreamSystem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ids = 0x70F620u;
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    if (g.ld32(0x70F104u) != 0)
        jal(rdram, ctx, runtime, 0x2F1B70u, {0u, 0u});
    const uint32_t thread = g.ld32(ids);
    if (static_cast<int32_t>(thread) >= 0)
    {
        jal(rdram, ctx, runtime, 0x321170u, {thread});
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(reg(ctx, 2)) < 0)
            jal(rdram, ctx, runtime, 0x323AF0u, {0x6B00B8u});
        jal(rdram, ctx, runtime, 0x321130u, {g.ld32(ids)});
    }
    for (uint32_t off : {4u, 8u, 0xCu})
    {
        const uint32_t sema = g.ld32(ids + off);
        if (static_cast<int32_t>(sema) >= 0)
            jal(rdram, ctx, runtime, 0x321330u, {sema});
    }
    jal(rdram, ctx, runtime, 0x2F71A8u);
    g.st32(0x686338u, 0);
    ret(ctx, 0);
}
} // namespace fn_002f0c50

// ===== 0x2F0D28 OpenStreamChecked (was 002f0d28_OpenStreamChecked.cpp) =====
// 0x2F0D28 OpenStreamChecked (desc): 0x81018001 when not initialised (the word at 0x686338 is 0); 0x81010016 unless desc->+4 is 2 or 3 and desc->+8
// is 0; h = 0x2F7E58(desc), 0x81010017 when it is negative; else 0x2F2240(h) and returns 0x2F7FC0(h)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002f0d28 {
PS2X_DECOMP(0x2F0D28, OpenStreamChecked, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0);
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    if (g.ld32(desc + 4) - 2 >= 2 || g.ld32(desc + 8) != 0)
    {
        ret(ctx, 0x81010016u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7E58u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bgez on h tests only its low 32 bits here; the real EE tests the whole 64-bit register
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81010017u);
        return;
    }
    const uint64_t h64 = reg64(ctx, 2);
    setReg64(ctx, 4, h64);
    jal(rdram, ctx, runtime, 0x2F2240u);
    setReg64(ctx, 4, h64);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2F7FC0u)), retVoid(ctx));
}
} // namespace fn_002f0d28

// ===== 0x2F0DC8 SetThreadPriorityChecked (was 002f0dc8_SetThreadPriorityChecked.cpp) =====
// 0x2F0DC8 SetThreadPriorityChecked (n): returns 0x81010016 (an error code) for n <= 0; else 0x3211B0(the word at 0x70F620, n) and 0
#include "decomp_d.h"
namespace fn_002f0dc8 {
PS2X_DECOMP(0x2F0DC8, SetThreadPriorityChecked, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const int32_t n = static_cast<int32_t>(arg(ctx, 0));
    if (n <= 0)
    {
        ret(ctx, 0x81010016u);
        return;
    }
    jal(rdram, ctx, runtime, 0x3211B0u, {g.ld32(0x70F620u), static_cast<uint32_t>(n)});
    ret(ctx, 0);
}
} // namespace fn_002f0dc8

// ===== 0x2F0E00 PostRequest3 (was 002f0e00_PostRequest3.cpp) =====
// 0x2F0E00 PostRequest3 (file): posts request 3 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002 when the
// handle h = 0x2F7F78(file) is negative; under the semaphore 0x70F62C (0x321360 / 0x321340), 0x81010010 when one is
// pending already (0x70F104); else 0x70F100 = h, +4 = 3, signals 0x70F624 (the thread) and returns 0
#include "decomp_d.h"
namespace fn_002f0e00 {
PS2X_DECOMP(0x2F0E00, PostRequest3, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7F78u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81018002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F62Cu)});
    if (g.ld32(0x70F104u) != 0)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
        ret(ctx, 0x81010010u);
        return;
    }
    const uint32_t thread = g.ld32(0x70F624u);
    g.st32(0x70F100u, h);

    g.st32(0x70F104u, 3);
    jal(rdram, ctx, runtime, 0x321340u, {thread});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
    ret(ctx, 0);
}
} // namespace fn_002f0e00

// ===== 0x2F0EB0 PostRequest4 (was 002f0eb0_PostRequest4.cpp) =====
// 0x2F0EB0 PostRequest4 (file): posts request 4 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002 when the
// handle h = 0x2F7F78(file) is negative; under the semaphore 0x70F62C (0x321360 / 0x321340), 0x81010010 when one is
// pending already (0x70F104); else 0x70F100 = h, +4 = 4, signals 0x70F624 (the thread) and returns 0
#include "decomp_d.h"
namespace fn_002f0eb0 {
PS2X_DECOMP(0x2F0EB0, PostRequest4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7F78u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81018002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F62Cu)});
    if (g.ld32(0x70F104u) != 0)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
        ret(ctx, 0x81010010u);
        return;
    }
    const uint32_t thread = g.ld32(0x70F624u);
    g.st32(0x70F100u, h);

    g.st32(0x70F104u, 4);
    jal(rdram, ctx, runtime, 0x321340u, {thread});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
    ret(ctx, 0);
}
} // namespace fn_002f0eb0

// ===== 0x2F0F60 PostRequest2 (was 002f0f60_PostRequest2.cpp) =====
// 0x2F0F60 PostRequest2 (file, x): posts request 2 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002 when the
// handle h = 0x2F7F78(file) is negative; under the semaphore 0x70F62C (0x321360 / 0x321340), 0x81010010 when one is
// pending already (0x70F104); else 0x70F100 = h, +0xC = x, +4 = 2, signals 0x70F624 (the thread) and returns 0
#include "decomp_d.h"
namespace fn_002f0f60 {
PS2X_DECOMP(0x2F0F60, PostRequest2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 1);
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7F78u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81018002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F62Cu)});
    if (g.ld32(0x70F104u) != 0)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
        ret(ctx, 0x81010010u);
        return;
    }
    const uint32_t thread = g.ld32(0x70F624u);
    g.st32(0x70F100u, h);
    g.st32(0x70F10Cu, x);
    g.st32(0x70F104u, 2);
    jal(rdram, ctx, runtime, 0x321340u, {thread});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
    ret(ctx, 0);
}
} // namespace fn_002f0f60

// ===== 0x2F1020 PostRequest5Named (was 002f1020_PostRequest5Named.cpp) =====
// 0x2F1020 PostRequest5Named (file, name, x, y, z): posts request 5 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002
// when the handle h = 0x2F7F78(file) is negative, 0x8101005B when strlen (0x312AE0) of the name is 0x80 or more;
// under the semaphore 0x70F62C (0x321360 / 0x321340), 0x81010010 when one is pending already (0x70F104); else 0x70F100 = h,
// +4 = 5, the name is copied to 0x70F51C (strcpy 0x3129C8), +0x14 = z, +0xC = x, +0x10 = y, signals
// 0x70F624 (the thread) and returns 0
#include "decomp_d.h"
namespace fn_002f1020 {
PS2X_DECOMP(0x2F1020, PostRequest5Named, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1);
    const uint32_t x = arg(ctx, 2);
    const uint32_t y = arg(ctx, 3);
    const uint32_t z = arg(ctx, 4);
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7F78u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81018002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x312AE0u, {name});
    if (!(reg64(ctx, 2) < 0x80))
    {
        ret(ctx, 0x8101005Bu);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F62Cu)});
    if (g.ld32(0x70F104u) != 0)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
        ret(ctx, 0x81010010u);
        return;
    }
    g.st32(0x70F100u, h);
    g.st32(0x70F104u, 5);
    jal(rdram, ctx, runtime, 0x3129C8u, {0x70F100u + 0x41C, name});
    g.st32(0x70F100u + 0x14, z);
    g.st32(0x70F100u + 0xC, x);
    g.st32(0x70F100u + 0x10, y);
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F624u)});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
    ret(ctx, 0);
}
} // namespace fn_002f1020

// ===== 0x2F1140 PostRequest6Named (was 002f1140_PostRequest6Named.cpp) =====
// 0x2F1140 PostRequest6Named (file, name, x, y, z): posts request 6 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002
// when the handle h = 0x2F7F78(file) is negative, 0x8101005B when strlen (0x312AE0) of the name is 0x80 or more;
// under the semaphore 0x70F62C (0x321360 / 0x321340), 0x81010010 when one is pending already (0x70F104); else 0x70F100 = h,
// +4 = 6, the name is copied to 0x70F51C (strcpy 0x3129C8), +0x14 = z, +0xC = x, +0x10 = y, signals
// 0x70F624 (the thread) and returns 0
#include "decomp_d.h"
namespace fn_002f1140 {
PS2X_DECOMP(0x2F1140, PostRequest6Named, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1);
    const uint32_t x = arg(ctx, 2);
    const uint32_t y = arg(ctx, 3);
    const uint32_t z = arg(ctx, 4);
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7F78u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81018002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x312AE0u, {name});
    if (!(reg64(ctx, 2) < 0x80))
    {
        ret(ctx, 0x8101005Bu);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F62Cu)});
    if (g.ld32(0x70F104u) != 0)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
        ret(ctx, 0x81010010u);
        return;
    }
    g.st32(0x70F100u, h);
    g.st32(0x70F104u, 6);
    jal(rdram, ctx, runtime, 0x3129C8u, {0x70F100u + 0x41C, name});
    g.st32(0x70F100u + 0x14, z);
    g.st32(0x70F100u + 0xC, x);
    g.st32(0x70F100u + 0x10, y);
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F624u)});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
    ret(ctx, 0);
}
} // namespace fn_002f1140

// ===== 0x2F1260 PostRequest7Named (was 002f1260_PostRequest7Named.cpp) =====
// 0x2F1260 PostRequest7Named (file, name): posts request 7 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002
// when the handle h = 0x2F7F78(file) is negative, 0x8101005B when strlen (0x312AE0) of the name is 0x80 or more;
// under the semaphore 0x70F62C (0x321360 / 0x321340), 0x81010010 when one is pending already (0x70F104); else 0x70F100 = h,
// +4 = 7, the name is copied to 0x70F51C (strcpy 0x3129C8), +0xC = 0x8417u, signals
// 0x70F624 (the thread) and returns 0
#include "decomp_d.h"
namespace fn_002f1260 {
PS2X_DECOMP(0x2F1260, PostRequest7Named, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1);
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7F78u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81018002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x312AE0u, {name});
    if (!(reg64(ctx, 2) < 0x80))
    {
        ret(ctx, 0x8101005Bu);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F62Cu)});
    if (g.ld32(0x70F104u) != 0)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
        ret(ctx, 0x81010010u);
        return;
    }
    g.st32(0x70F100u, h);
    g.st32(0x70F104u, 7);
    jal(rdram, ctx, runtime, 0x3129C8u, {0x70F100u + 0x41C, name});
    g.st32(0x70F100u + 0xC, 0x8417u);
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F624u)});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
    ret(ctx, 0);
}
} // namespace fn_002f1260

// ===== 0x2F1358 PostRequest8Named (was 002f1358_PostRequest8Named.cpp) =====
// 0x2F1358 PostRequest8Named (file, name): as PostRequest3 with request 8, after checking strlen(name) (0x312AE0) is below 0x80 (else 0x8101005B);
// the name is copied to 0x70F51C (strcpy 0x3129C8) before the thread is signalled
#include "decomp_d.h"
namespace fn_002f1358 {
PS2X_DECOMP(0x2F1358, PostRequest8Named, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1);
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7F78u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81018002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x312AE0u, {name});
    if (!(reg64(ctx, 2) < 0x80))
    {
        ret(ctx, 0x8101005Bu);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F62Cu)});
    if (g.ld32(0x70F104u) != 0)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
        ret(ctx, 0x81010010u);
        return;
    }
    g.st32(0x70F100u, h);
    g.st32(0x70F104u, 8);
    jal(rdram, ctx, runtime, 0x3129C8u, {0x70F100u + 0x41C, name});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F624u)});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
    ret(ctx, 0);
}
} // namespace fn_002f1358

// ===== 0x2F1440 PostRequestANamed (was 002f1440_PostRequestANamed.cpp) =====
// 0x2F1440 PostRequestANamed (file, name, x, y, z, w): posts request 10 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002
// when the handle h = 0x2F7F78(file) is negative, 0x8101005B when strlen (0x312AE0) of the name is 0x80 or more;
// under the semaphore 0x70F62C (0x321360 / 0x321340), 0x81010010 when one is pending already (0x70F104); else 0x70F100 = h,
// +4 = 10, the name is copied to 0x70F51C (strcpy 0x3129C8), +0x18 = w, +0xC = x, +0x10 = y, +0x14 = z, signals
// 0x70F624 (the thread) and returns 0
#include "decomp_d.h"
namespace fn_002f1440 {
PS2X_DECOMP(0x2F1440, PostRequestANamed, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1);
    const uint32_t x = arg(ctx, 2);
    const uint32_t y = arg(ctx, 3);
    const uint32_t z = arg(ctx, 4);
    const uint32_t w = arg(ctx, 5);
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7F78u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81018002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x312AE0u, {name});
    if (!(reg64(ctx, 2) < 0x80))
    {
        ret(ctx, 0x8101005Bu);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F62Cu)});
    if (g.ld32(0x70F104u) != 0)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
        ret(ctx, 0x81010010u);
        return;
    }
    g.st32(0x70F100u, h);
    g.st32(0x70F104u, 10);
    jal(rdram, ctx, runtime, 0x3129C8u, {0x70F100u + 0x41C, name});
    g.st32(0x70F100u + 0x18, w);
    g.st32(0x70F100u + 0xC, x);
    g.st32(0x70F100u + 0x10, y);
    g.st32(0x70F100u + 0x14, z);
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F624u)});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
    ret(ctx, 0);
}
} // namespace fn_002f1440

// ===== 0x2F1570 PostRequestBNamed (was 002f1570_PostRequestBNamed.cpp) =====
// 0x2F1570 PostRequestBNamed (file, name): posts request 11 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002
// when the handle h = 0x2F7F78(file) is negative, 0x8101005B when strlen (0x312AE0) of the name is 0x80 or more;
// under the semaphore 0x70F62C (0x321360 / 0x321340), 0x81010010 when one is pending already (0x70F104); else 0x70F100 = h,
// +4 = 11, the name is copied to 0x70F51C (strcpy 0x3129C8), +0xC = 0x8427u, signals
// 0x70F624 (the thread) and returns 0
#include "decomp_d.h"
namespace fn_002f1570 {
PS2X_DECOMP(0x2F1570, PostRequestBNamed, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1);
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7F78u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81018002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x312AE0u, {name});
    if (!(reg64(ctx, 2) < 0x80))
    {
        ret(ctx, 0x8101005Bu);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F62Cu)});
    if (g.ld32(0x70F104u) != 0)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
        ret(ctx, 0x81010010u);
        return;
    }
    g.st32(0x70F100u, h);
    g.st32(0x70F104u, 11);
    jal(rdram, ctx, runtime, 0x3129C8u, {0x70F100u + 0x41C, name});
    g.st32(0x70F100u + 0xC, 0x8427u);
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F624u)});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
    ret(ctx, 0);
}
} // namespace fn_002f1570

// ===== 0x2F1668 PostRequestCNamed (was 002f1668_PostRequestCNamed.cpp) =====
// 0x2F1668 PostRequestCNamed (file, name, mode): posts request 12 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002
// when the handle h = 0x2F7F78(file) is negative, 0x8101005B when strlen (0x312AE0) of the name is 0x80 or more;
// under the semaphore 0x70F62C (0x321360 / 0x321340), 0x81010010 when one is pending already (0x70F104); else 0x70F100 = h,
// +4 = 12, the name is copied to 0x70F51C (strcpy 0x3129C8), +0xC = mode, signals
// 0x70F624 (the thread) and returns 0
#include "decomp_d.h"
namespace fn_002f1668 {
PS2X_DECOMP(0x2F1668, PostRequestCNamed, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1);
    const uint32_t mode = arg(ctx, 2);
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7F78u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81018002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x312AE0u, {name});
    if (!(reg64(ctx, 2) < 0x80))
    {
        ret(ctx, 0x8101005Bu);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F62Cu)});
    if (g.ld32(0x70F104u) != 0)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
        ret(ctx, 0x81010010u);
        return;
    }
    g.st32(0x70F100u, h);
    g.st32(0x70F104u, 12);
    jal(rdram, ctx, runtime, 0x3129C8u, {0x70F100u + 0x41C, name});
    g.st32(0x70F100u + 0xC, mode);
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F624u)});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
    ret(ctx, 0);
}
} // namespace fn_002f1668

// ===== 0x2F1768 PostRequest9TwoNames (was 002f1768_PostRequest9TwoNames.cpp) =====
// 0x2F1768 PostRequest9TwoNames (file, name, name2): posts request 9 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002
// when the handle h = 0x2F7F78(file) is negative, 0x8101005B when strlen (0x312AE0) of either name is 0x80 or more;
// under the semaphore 0x70F62C (0x321360 / 0x321340), 0x81010010 when one is pending already (0x70F104); else 0x70F100 = h,
// +4 = 9, the name is copied to 0x70F51C and name2 to 0x70F59C (strcpy 0x3129C8), signals
// 0x70F624 (the thread) and returns 0
#include "decomp_d.h"
namespace fn_002f1768 {
PS2X_DECOMP(0x2F1768, PostRequest9TwoNames, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1);
    const uint32_t name2 = arg(ctx, 2);
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7F78u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81018002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x312AE0u, {name});
    bool tooLong = !(reg64(ctx, 2) < 0x80);
    if (!tooLong)
    {
        jal(rdram, ctx, runtime, 0x312AE0u, {name2});
        tooLong = !(reg64(ctx, 2) < 0x80);
    }
    if (tooLong)
    {
        ret(ctx, 0x8101005Bu);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F62Cu)});
    if (g.ld32(0x70F104u) != 0)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
        ret(ctx, 0x81010010u);
        return;
    }
    g.st32(0x70F100u, h);
    g.st32(0x70F104u, 9);
    jal(rdram, ctx, runtime, 0x3129C8u, {0x70F100u + 0x41C, name});
    jal(rdram, ctx, runtime, 0x3129C8u, {0x70F100u + 0x49C, name2});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F624u)});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
    ret(ctx, 0);
}
} // namespace fn_002f1768

// ===== 0x2F1888 MemoryCardServer_2F1888 (was 002f1888_MemoryCardServer_2F1888.cpp) =====
// 0x2F1888 MemoryCardServer_2F1888(): the memory card server thread; never returns. Waits on the request
// semaphore (0x70F620 +4), runs the request at 0x70F100 (+0 the port, +4 the command, +8 the result, +0xC.. +0x18
// arguments, +0x41C and +0x49C names): 2 CheckMemoryCard_2F2BC0, 3 FormatMemoryCard_2F2F58, 4
// InitPortRecord_2F3888, 5 ReadFileAt_2F50B0, 6 WriteMemoryCardFile_2F52B8, 7 and 11 CreateEntry_2F4B20, 8
// RemoveEntry_2F5898, 9 RenameFile_2F6298, 10 ListDirectory_2F5BF0, 12 ChangeDirectory_2F5AC8, 13
// SetFileMode_2F6110 (the argument as a u16), 14 StatFileInChannel_2F4A30, 15 OpenFileInChannel_2F6418 (the game's
// table, 0x6B00E0); other commands do nothing. The answer goes to +8, 0x81019FFF turned into 0x81010002, then
// signals the reply semaphore (+8).
#include "ps2x_decomp.h"
namespace fn_002f1888 {
PS2X_DECOMP(0x2F1888, MemoryCardServer_2F1888, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sema = 0x70F620u, req = 0x70F100u, name = req + 0x41C;
    auto port = [&]() { return g.ld32(req); };
    auto argw = [&](uint32_t o) { return g.ld32(req + o); };
    for (;;)
    {
        call(rdram, ctx, runtime, 0x321360u, {g.ld32(sema + 4)}); // WaitSema
        switch (g.ld32(req + 4))
        {
        case 2: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F2BC0u, {port(), argw(0xC)})); break;
        case 3: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F2F58u, {port()})); break;
        case 4: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F3888u, {port()})); break;
        case 5:
            g.st32(req + 8, call(rdram, ctx, runtime, 0x2F50B0u, {port(), name, argw(0xC), argw(0x10), argw(0x14)}));
            break;
        case 6:
            g.st32(req + 8, call(rdram, ctx, runtime, 0x2F52B8u, {port(), name, argw(0xC), argw(0x10), argw(0x14)}));
            break;
        case 7:
        case 11: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F4B20u, {port(), name, argw(0xC)})); break;
        case 8: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F5898u, {port(), name})); break;
        case 9: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F6298u, {port(), name, req + 0x49C})); break;
        case 10:
            g.st32(req + 8,
                   call(rdram, ctx, runtime, 0x2F5BF0u, {port(), name, argw(0xC), argw(0x10), argw(0x14), argw(0x18)}));
            break;
        case 12: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F5AC8u, {port(), name, argw(0xC)})); break;
        case 13: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F6110u, {port(), name, g.ld16(req + 0xC)})); break;
        case 14: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F4A30u, {port(), name, argw(0xC)})); break;
        case 15: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F6418u, {port(), name})); break;
        default: break;
        }
        if (g.ld32(req + 8) == 0x81019FFFu)
            g.st32(req + 8, 0x81010002u);
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(sema + 8)}); // SignalSema
    }
}
} // namespace fn_002f1888

// ===== 0x2F1AA0 TakeResult70F100 (was 002f1aa0_TakeResult70F100.cpp) =====
// 0x2F1AA0 TakeResult70F100 (wait, &value, &extra): -1 when nothing is pending (0x70F100->+4 is 0); value = it; then waits on the semaphore at
// 0x70F628 (0x321360) or, without wait, polls it (0x321370; 0 when that fails); extra = +8, value = +4 again, +4 cleared; 1
#include "decomp_d.h"
namespace fn_002f1aa0 {
PS2X_DECOMP(0x2F1AA0, TakeResult70F100, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 1), extra = arg(ctx, 2);
    const uint32_t res = 0x70F100u;
    const uint32_t pending = g.ld32(res + 4);
    if (pending == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (value != 0)
        g.st32(value, pending);
    if (reg64(ctx, 4) == 0)
        jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F628u)});
    else
    {
        const uint32_t r = jal(rdram, ctx, runtime, 0x321370u, {g.ld32(0x70F628u)});
        // PS2RECOMP-QUIRK: bltz on the result tests only its low 32 bits here; the real EE tests the whole 64-bit register
        if (static_cast<int32_t>(r) < 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (extra != 0)
        g.st32(extra, g.ld32(res + 8));
    if (value != 0)
        g.st32(value, g.ld32(res + 4));
    g.st32(res + 4, 0);
    ret(ctx, 1);
}
} // namespace fn_002f1aa0

// ===== 0x2F1B48 Call2F1AA0On (was 002f1b48_Call2F1AA0On.cpp) =====
// 0x2F1B48 Call2F1AA0On (a, b): returns 0x2F1AA0(1, a, b)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002f1b48 {
PS2X_DECOMP(0x2F1B48, Call2F1AA0On, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2F1AA0u, {1u, arg(ctx, 0), arg(ctx, 1)})), retVoid(ctx));
}
} // namespace fn_002f1b48

// ===== 0x2F1B70 Call2F1AA0Off (was 002f1b70_Call2F1AA0Off.cpp) =====
// 0x2F1B70 Call2F1AA0Off (a, b): returns 0x2F1AA0(0, a, b)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002f1b70 {
PS2X_DECOMP(0x2F1B70, Call2F1AA0Off, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2F1AA0u, {0u, arg(ctx, 0), arg(ctx, 1)})), retVoid(ctx));
}
} // namespace fn_002f1b70

// ===== 0x2F1B98 GetOrCreate2F0F60 (was 002f1b98_GetOrCreate2F0F60.cpp) =====
// 0x2F1B98 GetOrCreate2F0F60 (...): r = 0x2F0F60 (same arguments), kept in the 0x20-byte stack frame; when it is 0 calls 0x2F1AA0(0, 0,
// &r) to make one; returns r
#include "decomp_d.h"
namespace fn_002f1b98 {
PS2X_DECOMP(0x2F1B98, GetOrCreate2F0F60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t r = jal(rdram, ctx, runtime, 0x2F0F60u);
    g.st32(frame.at(0), r);
    if (r == 0)
        jal(rdram, ctx, runtime, 0x2F1AA0u, {0u, 0u, frame.at(0)});
    ret(ctx, g.ld32(frame.at(0)));
}
} // namespace fn_002f1b98

// ===== 0x2F1C40 StrIndexOf (was 002f1c40_StrIndexOf.cpp) =====
// 0x2F1C40 StrIndexOf(s, c): the index of the first c (a char) in the string s, or -1. c = 0 finds the end.
#include "ps2x_decomp.h"
namespace fn_002f1c40 {
PS2X_DECOMP(0x2F1C40, StrIndexOf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const int8_t c = static_cast<int8_t>(arg(ctx, 1));
    uint32_t p = s;
    while (g.ld8(p) != 0 && static_cast<int8_t>(g.ld8(p)) != c)
        ++p;
    ret(ctx, static_cast<int8_t>(g.ld8(p)) == c ? p - s : 0xFFFFFFFFu);
}
} // namespace fn_002f1c40

// ===== 0x2F1CA0 NameFits2F1CA0 (was 002f1ca0_NameFits2F1CA0.cpp) =====
// 0x2F1CA0 NameFits2F1CA0 (path): 1 when the file name part of path (after the last '/', found with strchr 0x3126DC and strrchr
// 0x317420) is shorter than 32 characters (strlen 0x312AE0), else 0
#include "decomp_d.h"
namespace fn_002f1ca0 {
PS2X_DECOMP(0x2F1CA0, NameFits2F1CA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t path = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x3126DCu, {path, 0x2Fu});
    if (reg64(ctx, 2) != 0)
    {
        const uint32_t slash = jal(rdram, ctx, runtime, 0x317420u, {path, 0x2Fu});
        jal(rdram, ctx, runtime, 0x312AE0u, {slash + 1});
    }
    else
        jal(rdram, ctx, runtime, 0x312AE0u, {path});
    ret(ctx, reg64(ctx, 2) < 0x20 ? 1u : 0u);
}
} // namespace fn_002f1ca0
