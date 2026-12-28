// Hand-written game functions 0x2E0D08 to 0x2E2D38 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2E0D08 RemoveValue
//   0x2E0D88 IndexInRingByKey8
//   0x2E0DC0 ClearValueList
//   0x2E0E48 InitListNodePool
//   0x2E0E98 Release7080E0
//   0x2E0EC0 FastLength
//   0x2E0F68 ReverseBytes
//   0x2E0FB0 SwapByteOrder
//   0x2E1070 WriteSwapped
//   0x2E1120 LowestSetBit
//   0x2E1160 CreateBlockPool
//   0x2E1268 DestroyGroup
//   0x2E12F0 AllocFromChunks
//   0x2E13C0 FreeToChunks
//   0x2E1498 IsAtEnd
//   0x2E14B0 ArenaAlloc
//   0x2E1578 RingUnlink2E1578
//   0x2E15D0 NewBlockList
//   0x2E1630 Forward2E1630To2DC200
//   0x2E1650 InitPool1C
//   0x2E16B0 FreeAllInRing6FB8
//   0x2E1700 PushNewNode
//   0x2E1758 Register708108Unless0
//   0x2E1798 ReadSoundHeader
//   0x2E1850 FindFileChunk
//   0x2E19A0 RegisterType708130
//   0x2E1A10 Init708130With2DB230
//   0x2E1A30 RegisterType708158
//   0x2E1AA0 Init708158With2DB230
//   0x2E1AC0 RegisterType708180
//   0x2E1B30 Init708180With2DB230
//   0x2E1B50 RegisterType7081A8
//   0x2E1BC0 InitDecoder2E1BC0
//   0x2E1D30 Send7081D0
//   0x2E1D68 Process7081D0
//   0x2E1DA8 CreateSoundTypeE
//   0x2E1E70 SetActiveNow
//   0x2E1EC0 SetSoundSource
//   0x2E1F48 InitSoundListener
//   0x2E2000 Unlink40
//   0x2E2050 StopPlayback
//   0x2E20D0 ClearOutArg1
//   0x2E20E0 SetFloatProp90_2E20E0
//   0x2E20F0 GetFloatProp90_2E20F0
//   0x2E2100 SetFloatProp94_2E2100
//   0x2E2110 GetFloatProp94_2E2110
//   0x2E2120 SetVector70
//   0x2E2178 GetVector70
//   0x2E21A0 SetVector7C
//   0x2E21F8 GetVectorProp7C_2E21F8
//   0x2E2220 SetInstanceMinDistance
//   0x2E2268 GetFloatProp88_2E2268
//   0x2E2278 SetInstanceMaxDistance
//   0x2E22C0 GetFloatProp8C_2E22C0
//   0x2E22D0 SetInstanceVolume
//   0x2E2318 GetFloatProp54_2E2318
//   0x2E2328 SetInstancePitch
//   0x2E2370 GetFloatProp58_2E2370
//   0x2E2380 SetActiveNowFromFlag
//   0x2E23D0 GetFlag4CBit1
//   0x2E23E8 SetInstancePosition
//   0x2E2430 GetValue60
//   0x2E24A0 SetFlag4C4
//   0x2E2508 GetFlag4CBit2
//   0x2E2520 SetSoundSourceB
//   0x2E25B8 GetProp68_2E25B8
//   0x2E25C8 SetInstanceParam10
//   0x2E2610 GetFloatProp5C_2E2610
//   0x2E2620 ClearOutArg2_2E2620
//   0x2E2630 SetInstanceParam11
//   0x2E2678 GetFloatPropA0_2E2678
//   0x2E2688 InitSoundGroupHeader
//   0x2E27D8 Compute3dSoundMix
//   0x2E2D00 Send708248
//   0x2E2D38 Process708248

// ===== 0x2E0D08 RemoveValue (was 002e0d08_RemoveValue.cpp) =====
// 0x2E0D08 RemoveValue (list, value): looks backwards from list->prev for the node holding value (+8; the head's own +8 is checked too
// once the walk gets back to it); unlinks it, gives it back to the pool 0x7080E0 (0x2E07A8, a2 = its next, a3 = it) and
// returns list; 0 when not found
#include "decomp_d.h"
namespace fn_002e0d08 {
PS2X_DECOMP(0x2E0D08, RemoveValue, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t list64 = reg64(ctx, 4), value = reg64(ctx, 5);
    uint32_t node = g.ld32(list + 4);
    while (sext(g.ld32(node + 8)) != value)
    {
        if (sext(node) == list64)
        {
            ret(ctx, 0);
            return;
        }
        node = g.ld32(node + 4);
    }
    const uint32_t prev = g.ld32(node + 4);
    const uint32_t next = g.ld32(node);
    g.st32(next + 4, prev);
    const uint32_t prevAgain = g.ld32(node + 4);
    g.st32(prevAgain, g.ld32(node));
    jal(rdram, ctx, runtime, 0x2E07A8u, {0x7080E0u, node, next, node});
    setReg64(ctx, 2, list64);
    retVoid(ctx);
}
} // namespace fn_002e0d08

// ===== 0x2E0D88 IndexInRingByKey8 (was 002e0d88_IndexInRingByKey8.cpp) =====
// 0x2E0D88 IndexInRingByKey8(head, key): the position (0 = first) in the ring at head (next at +4) of the first node
// whose +8 is key, or -1.
#include "ps2x_decomp.h"
namespace fn_002e0d88 {
PS2X_DECOMP(0x2E0D88, IndexInRingByKey8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = arg(ctx, 0), key = arg(ctx, 1);
    uint32_t i = 0;
    for (uint32_t n = g.ld32(head + 4); n != head; n = g.ld32(n + 4), ++i)
        if (g.ld32(n + 8) == key)
            return ret(ctx, i);
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_002e0d88

// ===== 0x2E0DC0 ClearValueList (was 002e0dc0_ClearValueList.cpp) =====
// 0x2E0DC0 ClearValueList (list): takes the nodes off the ring list (+0 next, +4 prev) from the back, giving each back to the pool
// 0x7080E0 (0x2E07A8, a2 = its next, a3 = it), until the list is empty
#include "decomp_d.h"
namespace fn_002e0dc0 {
PS2X_DECOMP(0x2E0DC0, ClearValueList, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t list64 = reg64(ctx, 4);
    for (uint32_t node = g.ld32(list + 4); sext(node) != list64; node = g.ld32(list + 4))
    {
        const uint32_t prev = g.ld32(node + 4);
        const uint32_t next = g.ld32(node);
        g.st32(next + 4, prev);
        const uint32_t prevAgain = g.ld32(node + 4);
        g.st32(prevAgain, g.ld32(node));
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x7080E0u, node, next, node});
    }
    retVoid(ctx);
}
} // namespace fn_002e0dc0

// ===== 0x2E0E48 InitListNodePool (was 002e0e48_InitListNodePool.cpp) =====
// 0x2E0E48 InitListNodePool(): makes the pool 0x7080E0 of 0xC-byte list nodes (0x2E09C0(0xC, 0x20, 0x0, 0, pool,
// 0x40804)) and marks it made (gp-0x73CC = 1, only when it works). Returns 1, or 0 when the pool could not be
// made. 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x2E0E40 starts with 2 dead
// instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_002e0e48 {
PS2X_DECOMP(0x2E0E48, InitListNodePool, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    setReg(ctx, 4, 0xC);
    setReg(ctx, 5, 0x20);
    setReg(ctx, 6, 0x0);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0x7080E0u);
    setReg(ctx, 9, 0x40804u);
    call(rdram, ctx, runtime, 0x2E09C0u);
    const bool made = reg64(ctx, 2) != 0;
    if (made)
        g.st32(reg(ctx, 28) - 0x73CCu, 1);
    setReg(ctx, 2, made ? 1u : 0u);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002e0e48

// ===== 0x2E0E98 Release7080E0 (was 002e0e98_Release7080E0.cpp) =====
// 0x2E0E98 Release7080E0 (...): calls 0x2E0B40(0x7080E0) (a static object), then clears the word at gp-0x73CC; returns its v0
#include "decomp_d.h"
namespace fn_002e0e98 {
PS2X_DECOMP(0x2E0E98, Release7080E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = jal(rdram, ctx, runtime, 0x2E0B40u, {0x7080E0u});
    g.st32(reg(ctx, 28) - 0x73CC, 0);
    ret(ctx, r);
}
} // namespace fn_002e0e98

// ===== 0x2E0EC0 FastLength (was 002e0ec0_FastLength.cpp) =====
// 0x2E0EC0 FastLength (out, v): out = |v| by a table: len2 = x*x + y*y + z*z is stored at out; unless it is 0, its exponent is
// halved and the top 8 mantissa bits (plus the exponent's low bit) index the 16-bit table at 0x684400, which gives
// the result's mantissa bits. v0 = the result's bits (left as it was for 0), f0 = 0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002e0ec0 {
PS2X_DECOMP(0x2E0EC0, FastLength, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1);
    const float x = g.ldf(v), y = g.ldf(v + 4), z = g.ldf(v + 8);
    const float len2 = add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z));
    g.stf(out, len2);
    ctx->f[0] = fbits(0);
    if (eq_s(len2, fbits(0)))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t bits = g.ld32(out);
    const uint32_t exponent = (bits >> 23) - 0x7F;
    g.st32(out, bits & 0x7FFFFFu);
    if ((exponent & 1u) != 0)
        g.st32(out, (bits & 0x7FFFFFu) | 0x800000u);
    const uint32_t index = g.ld16(out + 2);
    const uint32_t halfExp = static_cast<uint32_t>((static_cast<int32_t>(exponent << 16) >> 17) + 0x7F) << 23;
    const uint32_t mantissa = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16((index << 1) + 0x684400u)))) << 16;
    const uint32_t result = mantissa | halfExp;
    g.st32(out, result);
    ret(ctx, result);
}
} // namespace fn_002e0ec0

// ===== 0x2E0F68 ReverseBytes (was 002e0f68_ReverseBytes.cpp) =====
// 0x2E0F68 ReverseBytes (buf, n): reverses the n bytes in place (n / 2 swaps); v0 = the last byte taken from the back (left as it
// was when n < 2)
#include "decomp_d.h"
namespace fn_002e0f68 {
PS2X_DECOMP(0x2E0F68, ReverseBytes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buf = arg(ctx, 0), n = arg(ctx, 1);
    const uint32_t half = n >> 1;
    if (half == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t front = buf, back = n + (buf - 1), last = 0;
    for (uint32_t i = 0; i < half; ++i)
    {
        last = g.ld8(back);
        const uint32_t b = g.ld8(front);
        g.st8(front, static_cast<uint8_t>(last));
        g.st8(back, static_cast<uint8_t>(b));
        ++front;
        --back;
    }
    ret(ctx, last);
}
} // namespace fn_002e0f68

// ===== 0x2E0FB0 SwapByteOrder (was 002e0fb0_SwapByteOrder.cpp) =====
// 0x2E0FB0 SwapByteOrder (buf, bytes, width): swaps the byte order of every 2-byte (width 2) or 4-byte (width 4) value in the
// buffer; any other width does nothing. v0 = 4 when nothing was done, else the last value's original high byte
// (width 2) or the last swapped word (width 4)
#include "decomp_d.h"
namespace fn_002e0fb0 {
PS2X_DECOMP(0x2E0FB0, SwapByteOrder, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 0);
    const uint32_t bytes = arg(ctx, 1);
    const uint64_t width = reg64(ctx, 6);
    uint32_t v0 = 4;
    if (width == 2)
    {
        for (uint32_t n = bytes >> 1, i = 0; i < n; ++i, p += 2)
        {
            const uint32_t h = g.ld16(p);
            v0 = h >> 8;
            g.st16(p, static_cast<uint16_t>(((h & 0xFFu) << 8) | v0));
        }
    }
    else if (width == 4)
    {
        for (uint32_t n = bytes >> 2, i = 0; i < n; ++i, p += 4)
        {
            const uint32_t w = g.ld32(p);
            v0 = (w << 24) | ((w & 0xFF00u) << 8) | ((w & 0xFF0000u) >> 8) | (w >> 24);
            g.st32(p, v0);
        }
    }
    ret(ctx, v0);
}
} // namespace fn_002e0fb0

// ===== 0x2E1070 WriteSwapped (was 002e1070_WriteSwapped.cpp) =====
// 0x2E1070 WriteSwapped(cursor, src, size): writes the 1-, 2- or 4-byte value at src big-endian (bytes swapped) at
// *cursor and moves *cursor on by size; any other size does nothing. (Used to write big-endian file data.)
#include "ps2x_decomp.h"
namespace fn_002e1070 {
PS2X_DECOMP(0x2E1070, WriteSwapped, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cursor = arg(ctx, 0), src = arg(ctx, 1), size = arg(ctx, 2);
    if (size == 1)
    {
        const uint32_t out = g.ld32(cursor);
        g.st8(out, g.ld8(src));
        g.st32(cursor, out + 1);
        return ret(ctx, out + 1);
    }
    if (size == 2)
    {
        const uint32_t h = g.ld16(src);
        const uint32_t out = g.ld32(cursor);
        g.st16(out, static_cast<uint16_t>((h << 8) | (h >> 8)));
        g.st32(cursor, out + 2);
        return ret(ctx, h >> 8);
    }
    if (size == 4)
    {
        const uint32_t w = g.ld32(src);
        const uint32_t out = g.ld32(cursor);
        const uint32_t swapped = (w << 24) | ((w & 0xFF00u) << 8) | ((w >> 8) & 0xFF00u) | (w >> 24);
        g.st32(out, swapped);
        g.st32(cursor, out + 4);
        return ret(ctx, swapped);
    }
    ret(ctx, size < 3 ? 1u : 4u); // what the compare left in v0
}
} // namespace fn_002e1070

// ===== 0x2E1120 LowestSetBit (was 002e1120_LowestSetBit.cpp) =====
// 0x2E1120 LowestSetBit(bits): the number (0-31) of the lowest bit that is set, 32 when none is.
#include "ps2x_decomp.h"
namespace fn_002e1120 {
PS2X_DECOMP(0x2E1120, LowestSetBit, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t bits = arg(ctx, 0);
    uint32_t i = 0;
    while (i < 32 && !(bits & (1u << i)))
        ++i;
    ret(ctx, i);
}
} // namespace fn_002e1120

// ===== 0x2E1160 CreateBlockPool (was 002e1160_CreateBlockPool.cpp) =====
// 0x2E1160 CreateBlockPool (owner, n, size, count, pool): a new pool header from 0x708108 (0x2E0600(it, 0x30800); 0 gives 0, flag +0 = 0) or
// the given one (flag 1); +8 = size, +4 = (owner + 0xC) * n + size + 0x1C (the chunk size), an empty chunk ring at +0xC, and it
// goes on the pool list at gp-0x6FB8 (+0x14 next, +0x18 prev); then count chunks are added with 0x2E1700 (a failure destroys
// the pool with 0x2E1268 and gives 0); returns the pool
#include "decomp_d.h"
namespace fn_002e1160 {
PS2X_DECOMP(0x2E1160, CreateBlockPool, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t owner = reg64(ctx, 4), n = reg64(ctx, 5), size = reg64(ctx, 6), count = reg64(ctx, 7);
    uint64_t pool64 = reg64(ctx, 8);
    uint32_t own = 1;
    if (pool64 == 0)
    {
        jal(rdram, ctx, runtime, 0x2E0600u, {0x708108u, 0x30800u});
        pool64 = reg64(ctx, 2);
        if (pool64 == 0)
        {
            ret(ctx, 0);
            return;
        }
        own = 0;
    }
    const uint32_t pool = static_cast<uint32_t>(pool64), list = 0x6BB070u - 0x6FB8u;
    g.st32(pool, own);
    const uint32_t chunkSize = (static_cast<uint32_t>(owner) + 0xC) * static_cast<uint32_t>(n) + (static_cast<uint32_t>(size) + 0x1C);
    g.st32(pool + 0x10, pool + 0xC);
    g.st32(pool + 8, static_cast<uint32_t>(size));
    g.st32(pool + 0xC, pool + 0xC);
    g.st32(pool + 4, chunkSize);
    const uint32_t first = g.ld32(list);
    g.st32(pool + 0x18, list);
    g.st32(pool + 0x14, first);
    g.st32(g.ld32(list) + 4, pool + 0x14);
    g.st32(list, pool + 0x14);
    if (count != 0)
    {
        setReg(ctx, 5, static_cast<uint32_t>(size) + 0x1C);
        setReg(ctx, 6, list);
        setReg64(ctx, 7, count);
        for (uint32_t left = static_cast<uint32_t>(count) - 1;; --left)
        {
            setReg64(ctx, 4, pool64);
            jal(rdram, ctx, runtime, 0x2E1700u);
            if (reg64(ctx, 2) == 0)
            {
                setReg64(ctx, 4, pool64);
                jal(rdram, ctx, runtime, 0x2E1268u);
                ret(ctx, 0);
                return;
            }
            if (left == 0)
                break;
        }
    }
    setReg64(ctx, 2, pool64);
    retVoid(ctx);
}
} // namespace fn_002e1160

// ===== 0x2E1268 DestroyGroup (was 002e1268_DestroyGroup.cpp) =====
// 0x2E1268 DestroyGroup (group): takes every node off the ring at group + 0xC (+0 next, +4 prev) and frees it with 0x2E1630(node, prev,
// node); then unlinks group from its own list (+0x14 next, +0x18 prev) and 0x2E1758(group, its old prev, group + 0xC)
#include "decomp_d.h"
namespace fn_002e1268 {
PS2X_DECOMP(0x2E1268, DestroyGroup, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t group = arg(ctx, 0), head = group + 0xC;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
    {
        const uint32_t prev = g.ld32(node + 4);
        g.st32(prev, g.ld32(node));
        g.st32(g.ld32(node) + 4, g.ld32(node + 4));
        jal(rdram, ctx, runtime, 0x2E1630u, {node, prev, node});
    }
    const uint32_t prev = g.ld32(group + 0x18);
    g.st32(prev, g.ld32(group + 0x14));
    g.st32(g.ld32(group + 0x14) + 4, g.ld32(group + 0x18));
    jal(rdram, ctx, runtime, 0x2E1758u, {group, prev, head});
    retVoid(ctx);
}
} // namespace fn_002e1268

// ===== 0x2E12F0 AllocFromChunks (was 002e12f0_AllocFromChunks.cpp) =====
// 0x2E12F0 AllocFromChunks (pool, n): tries 0x2E14B0(chunk, n, pool->+8) on each chunk of the ring at pool + 0xC until one gives memory;
// else gets a new chunk with 0x2E15D0(pool->+4) (0 gives 0), puts it at the front of the ring and allocates from it
#include "decomp_d.h"
namespace fn_002e12f0 {
PS2X_DECOMP(0x2E12F0, AllocFromChunks, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t n = reg64(ctx, 5);
    const uint32_t pool = arg(ctx, 0), head = pool + 0xC;
    for (uint32_t chunk = g.ld32(head); chunk != head; chunk = g.ld32(chunk))
    {
        setReg64(ctx, 5, n);
        setReg(ctx, 6, g.ld32(pool + 8));
        jal(rdram, ctx, runtime, 0x2E14B0u, {chunk});
        if (reg64(ctx, 2) != 0)
        {
            retVoid(ctx);
            return;
        }
    }
    const uint32_t chunk = jal(rdram, ctx, runtime, 0x2E15D0u, {g.ld32(pool + 4)});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t first = g.ld32(head);
    g.st32(chunk + 4, head);
    g.st32(chunk, first);
    g.st32(g.ld32(head) + 4, chunk);
    g.st32(head, chunk);
    setReg64(ctx, 5, n);
    setReg(ctx, 6, g.ld32(pool + 8));
    jal(rdram, ctx, runtime, 0x2E14B0u, {chunk});
    retVoid(ctx);
}
} // namespace fn_002e12f0

// ===== 0x2E13C0 FreeToChunks (was 002e13c0_FreeToChunks.cpp) =====
// 0x2E13C0 FreeToChunks (pool, p): finds the chunk of the ring at pool + 0xC whose range [chunk, chunk + pool->+4) holds p, gives p back
// (0x2E1578(chunk, p)); when that leaves the chunk empty (0x2E1498) it is unlinked and freed (0x2E1630), unless it was the
// last one, which is kept
#include "decomp_d.h"
namespace fn_002e13c0 {
PS2X_DECOMP(0x2E13C0, FreeToChunks, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), head = pool + 0xC;
    const uint64_t p = reg64(ctx, 5);
    uint32_t chunk = g.ld32(head);
    if (chunk == head)
    {
        retVoid(ctx);
        return;
    }
    for (; chunk != head; chunk = g.ld32(chunk))
    {
        if (!(sext(chunk) < p) || !(p < sext(chunk + g.ld32(pool + 4))))
            continue;
        jal(rdram, ctx, runtime, 0x2E1578u, {chunk});
        jal(rdram, ctx, runtime, 0x2E1498u, {chunk});
        if (reg64(ctx, 2) == 0)
        {
            retVoid(ctx);
            return;
        }
        g.st32(g.ld32(chunk + 4), g.ld32(chunk));
        g.st32(g.ld32(chunk) + 4, g.ld32(chunk + 4));
        const uint32_t first = g.ld32(head);
        if (first != head)
        {
            jal(rdram, ctx, runtime, 0x2E1630u, {chunk});
            retVoid(ctx);
            return;
        }
        // it was the only chunk: keep it on the ring
        g.st32(chunk + 4, first);
        g.st32(chunk, first);
        g.st32(g.ld32(head) + 4, chunk);
        g.st32(head, chunk);
        ret(ctx, first);
        return;
    }
    ret(ctx, sext(head) < p ? 1u : 0u);
}
} // namespace fn_002e13c0

// ===== 0x2E1498 IsAtEnd (was 002e1498_IsAtEnd.cpp) =====
// 0x2E1498 IsAtEnd(obj): 1 when the word that obj+8 points to equals obj+0xC, else 0.
#include "ps2x_decomp.h"
namespace fn_002e1498 {
PS2X_DECOMP(0x2E1498, IsAtEnd, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(g.ld32(obj + 8)) ^ g.ld32(obj + 0xC)) == 0 ? 1u : 0u);
}
} // namespace fn_002e1498

// ===== 0x2E14B0 ArenaAlloc (was 002e14b0_ArenaAlloc.cpp) =====
// 0x2E14B0 ArenaAlloc(arena, size, align): finds room for size bytes (+ a 12-byte header {next, prev, size}) aligned to
// align (a power of two) in a gap between the arena's blocks (list from arena->+8, next at +0, used size +8, ending at
// arena->+0xC) and links the new block in after the block before the gap. Returns the address after the header, or 0.
#include "ps2x_decomp.h"
namespace fn_002e14b0 {
PS2X_DECOMP(0x2E14B0, ArenaAlloc, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arena = arg(ctx, 0), size = arg(ctx, 1), align = arg(ctx, 2);
    const uint32_t need = size + 0xC;
    uint32_t blk = g.ld32(arena + 8), next = g.ld32(blk), at = 0;
    for (;;)
    {
        uint32_t used = g.ld32(blk + 8);
        if (!(next - blk - 0xC - used < need))
        {
            used += 0xC;
            at = ((blk + used + 0xB + align) & (0u - align)) - 0xC;
            if (next < at + need || at < blk + used)
                at = 0;
            else
                break;
        }
        if (next == g.ld32(arena + 0xC))
            break;
        blk = next;
        next = g.ld32(blk);
    }
    if (at == 0)
        return ret(ctx, 0);
    const uint32_t after = g.ld32(blk);
    g.st32(at + 4, blk);
    g.st32(at, after);
    if (after != g.ld32(arena + 0xC))
        g.st32(after + 4, at);
    const uint32_t before = g.ld32(at + 4);
    if (before != g.ld32(arena + 0xC))
        g.st32(before, at);
    g.st32(at + 8, size);
    ret(ctx, at + 0xC);
}
} // namespace fn_002e14b0

// ===== 0x2E1578 RingUnlink2E1578 (was 002e1578_RingUnlink2E1578.cpp) =====
// 0x2E1578 RingUnlink2E1578 (owner, link): finds the node whose +0xC is link in owner's chain (first owner->+8, next at +0, the
// end marker owner->+0xC) and unlinks it: prev->+0 = next unless prev is the end marker, next->+4 = prev unless
// next is. Returns prev (or the marker when next is the marker); not found: the marker + 0xC
#include "decomp_d.h"
namespace fn_002e1578 {
PS2X_DECOMP(0x2E1578, RingUnlink2E1578, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), link = arg(ctx, 1);
    uint32_t n = g.ld32(owner + 8);
    while (n + 0xC != link)
    {
        n = g.ld32(n);
        if (n == g.ld32(owner + 0xC))
        {
            ret(ctx, n + 0xC);
            return;
        }
    }
    const uint32_t prev = g.ld32(n + 4);
    if (prev != g.ld32(owner + 0xC))
        g.st32(prev, g.ld32(n));
    const uint32_t end = g.ld32(owner + 0xC), next = g.ld32(n);
    if (next == end)
    {
        ret(ctx, end);
        return;
    }
    const uint32_t p = g.ld32(n + 4);
    g.st32(next + 4, p);
    ret(ctx, p);
}
} // namespace fn_002e1578

// ===== 0x2E15D0 NewBlockList (was 002e15d0_NewBlockList.cpp) =====
// 0x2E15D0 NewBlockList (size): b = 0x2DC1D8(size, 0x30800); when it worked: b->end (+0xC) = b + size, b->first (+8) = b + 0x10,
// an empty first entry (+8 and +4 cleared) whose +0 = the end; returns b
#include "decomp_d.h"
namespace fn_002e15d0 {
PS2X_DECOMP(0x2E15D0, NewBlockList, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 0);
    const uint32_t b = jal(rdram, ctx, runtime, 0x2DC1D8u, {size, 0x30800u});
    const uint64_t b64 = reg64(ctx, 2);
    if (b64 != 0)
    {
        const uint32_t first = b + 0x10;
        g.st32(b + 0xC, b + size);
        g.st32(b + 8, first);
        g.st32(first + 8, 0);
        g.st32(g.ld32(b + 8) + 4, 0);
        const uint32_t entry = g.ld32(b + 8);
        g.st32(entry, g.ld32(b + 0xC));
    }
    setReg64(ctx, 2, b64);
    retVoid(ctx);
}
} // namespace fn_002e15d0

// ===== 0x2E1630 Forward2E1630To2DC200 (was 002e1630_Forward2E1630To2DC200.cpp) =====
// 0x2E1630 Forward2E1630To2DC200 (...): calls 0x2DC200 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e1630 {
PS2X_DECOMP(0x2E1630, Forward2E1630To2DC200, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DC200u)), retVoid(ctx));
}
} // namespace fn_002e1630

// ===== 0x2E1650 InitPool1C (was 002e1650_InitPool1C.cpp) =====
// 0x2E1650 InitPool1C (): makes the ring at gp-0x6FB8 empty, then r = 0x2E09C0(0x1C, 8, 0x40, 0, t0 = 0x708108, t1 = 0x40800) (a
// pool); on success sets the flag at gp-0x73C8 and returns 1, else 0
#include "decomp_d.h"
namespace fn_002e1650 {
PS2X_DECOMP(0x2E1650, InitPool1C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t head = gp - 0x6FB8;
    g.st32(head + 4, head);
    g.st32(head, head);
    setReg(ctx, 8, 0x708108u);
    setReg(ctx, 9, 0x40800u);
    jal(rdram, ctx, runtime, 0x2E09C0u, {0x1Cu, 8u, 0x40u, 0u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(gp - 0x73C8, 1);
    ret(ctx, 1);
}
} // namespace fn_002e1650

// ===== 0x2E16B0 FreeAllInRing6FB8 (was 002e16b0_FreeAllInRing6FB8.cpp) =====
// 0x2E16B0 FreeAllInRing6FB8 (): 0x2E1268(node - 0x14) for every node of the ring at gp-0x6FB8 until it is empty, then
// 0x2E0B40(0x708108) and clears gp-0x73C8
#include "decomp_d.h"
namespace fn_002e16b0 {
PS2X_DECOMP(0x2E16B0, FreeAllInRing6FB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t head = gp - 0x6FB8;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
        jal(rdram, ctx, runtime, 0x2E1268u, {node - 0x14});
    jal(rdram, ctx, runtime, 0x2E0B40u, {0x708108u});
    g.st32(gp - 0x73C8, 0);
    retVoid(ctx);
}
} // namespace fn_002e16b0

// ===== 0x2E1700 PushNewNode (was 002e1700_PushNewNode.cpp) =====
// 0x2E1700 PushNewNode (obj): n = 0x2E15D0(obj->+4); when it worked, puts n first in the ring at obj + 0xC (n->next = the old
// first, n->prev = obj + 0xC) and returns n; else 0
#include "decomp_d.h"
namespace fn_002e1700 {
PS2X_DECOMP(0x2E1700, PushNewNode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t node = jal(rdram, ctx, runtime, 0x2E15D0u, {g.ld32(obj + 4)});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t first = g.ld32(obj + 0xC);
    g.st32(node + 4, obj + 0xC);
    g.st32(node, first);
    g.st32(g.ld32(obj + 0xC) + 4, node);
    g.st32(obj + 0xC, node);
    ret(ctx, node);
}
} // namespace fn_002e1700

// ===== 0x2E1758 Register708108Unless0 (was 002e1758_Register708108Unless0.cpp) =====
// 0x2E1758 Register708108Unless0 (item): returns 1 when bit 0 of item->+0x0 is set; otherwise returns 0x2E07A8(0x708108, item)
// (a static list)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e1758 {
PS2X_DECOMP(0x2E1758, Register708108Unless0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    if (g.ld32(item + 0x0) & 1)
    {
        ret(ctx, 1);
        return;
    }
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2E07A8u, {0x708108u, item})), retVoid(ctx));
}
} // namespace fn_002e1758

// ===== 0x2E1798 ReadSoundHeader (was 002e1798_ReadSoundHeader.cpp) =====
// 0x2E1798 ReadSoundHeader (file, hdr): reads 12 bytes with 0x24D518(file, buf, 12) (0 unless all came); hdr->+0/+4 = the first two
// words; with w the third: when its top half is 0, hdr->+8 = w << 8 and +0xC = 0, else +8 = 0x30000 + ((w >> 14) & 0x3FF00)
// | ((w >> 16) & 0x3F) and +0xC = w & 0xFFFF; +0x10 = 0; returns file
#include "decomp_d.h"
namespace fn_002e1798 {
PS2X_DECOMP(0x2E1798, ReadSoundHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t file64 = reg64(ctx, 4);
    const uint32_t hdr = arg(ctx, 1);
    Frame frame(ctx, 0x40);
    const uint32_t buf = frame.at(0);
    jal(rdram, ctx, runtime, 0x24D518u, {static_cast<uint32_t>(file64), buf, 0xCu});
    if (reg64(ctx, 2) != 0xC)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t w = g.ld32(buf + 8);
    g.st32(hdr, g.ld32(buf));
    g.st32(hdr + 4, g.ld32(buf + 4));
    if ((w & 0xFFFF0000u) == 0)
    {
        g.st32(hdr + 0xC, 0);
        g.st32(hdr + 8, w << 8);
    }
    else
    {
        g.st32(hdr + 8, (((w >> 14) & 0x3FF00u) + 0x30000u) | ((w >> 16) & 0x3Fu));
        g.st32(hdr + 0xC, w & 0xFFFFu);
    }
    g.st32(hdr + 0x10, 0);
    setReg64(ctx, 2, file64);
    retVoid(ctx);
}
} // namespace fn_002e1798

// ===== 0x2E1850 FindFileChunk (was 002e1850_FindFileChunk.cpp) =====
// 0x2E1850 FindFileChunk (file, id, &size, &version): reads 12-byte chunk headers (id, size, version word) with 0x24D518, skipping chunks
// that are not id with 0x24D880(file, size); a version word with high bits holds (major << 14, minor) and is turned into
// 0x30000 + ... with the minor kept apart; the chunk counts only when its version is 0x35000..0x37002; gives its size and
// version and 1, or 0 when the file ends
#include "decomp_d.h"
namespace fn_002e1850 {
PS2X_DECOMP(0x2E1850, FindFileChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint64_t file64 = reg64(ctx, 4), id64 = reg64(ctx, 5);
    const uint32_t sizeOut = arg(ctx, 2), verOut = arg(ctx, 3);
    const uint32_t rec = frame.at(0), raw = frame.at(0x20);
    for (;;)
    {
        setReg64(ctx, 4, file64);
        setReg(ctx, 5, raw);
        setReg(ctx, 6, 12);
        jal(rdram, ctx, runtime, 0x24D518u);
        if (reg64(ctx, 2) != 12)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t w0 = g.ld32(raw), w1 = g.ld32(raw + 4), w2 = g.ld32(raw + 8);
        g.st32(rec, w0);
        g.st32(rec + 4, w1);
        if ((w2 & 0xFFFF0000u) == 0)
        {
            g.st32(rec + 0xC, 0);
            g.st32(rec + 8, w2 << 8);
        }
        else
        {
            g.st32(rec + 8, (((w2 >> 14) & 0x3FF00u) + 0x30000u) | ((w2 >> 16) & 0x3F));
            g.st32(rec + 0xC, w2 & 0xFFFF);
        }
        g.st32(rec + 0x10, 0);
        if (file64 == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint64_t chunkId = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(rec))));
        if (chunkId == id64)
        {
            const uint32_t version = g.ld32(rec + 8);
            if (!(0x34FFFu < version) || 0x37002u < version)
            {
                ret(ctx, 0);
                return;
            }
            if (sizeOut != 0)
                g.st32(sizeOut, g.ld32(rec + 4));
            if (verOut != 0)
                g.st32(verOut, g.ld32(rec + 8));
            ret(ctx, 1);
            return;
        }
        setReg64(ctx, 4, file64);
        setReg(ctx, 5, g.ld32(rec + 4));
        setReg(ctx, 6, w2);
        jal(rdram, ctx, runtime, 0x24D880u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
}
} // namespace fn_002e1850

// ===== 0x2E19A0 RegisterType708130 (was 002e19a0_RegisterType708130.cpp) =====
// 0x2E19A0 RegisterType708130 (): sets up the type record at 0x708130 once: 0 when 0x2DB188(it) says it is done already; else
// 0x2DB148(it, 0x6AF220, 0) and 0x2DB3F0(it, 0x684A00, 12, 0x684AF0, t0 = 13) (its method tables) and returns it
#include "decomp_d.h"
namespace fn_002e19a0 {
PS2X_DECOMP(0x2E19A0, RegisterType708130, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t type = 0x708130u;
    jal(rdram, ctx, runtime, 0x2DB188u, {type});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DB148u, {type, 0x6AF220u, 0u});
    setReg(ctx, 8, 13u);
    jal(rdram, ctx, runtime, 0x2DB3F0u, {type, 0x684A00u, 12u, 0x684AF0u});
    ret(ctx, type);
}
} // namespace fn_002e19a0

// ===== 0x2E1A10 Init708130With2DB230 (was 002e1a10_Init708130With2DB230.cpp) =====
// 0x2E1A10 Init708130With2DB230 (...): returns 0x2DB230(0x708130) (a static object), the other arguments unchanged
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e1a10 {
PS2X_DECOMP(0x2E1A10, Init708130With2DB230, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DB230u, {0x708130u})), retVoid(ctx));
}
} // namespace fn_002e1a10

// ===== 0x2E1A30 RegisterType708158 (was 002e1a30_RegisterType708158.cpp) =====
// 0x2E1A30 RegisterType708158 (): sets up the type record at 0x708158 once: 0 when 0x2DB188(it) says it is done already; else
// 0x2DB148(it, 0x6AF2B0, 0) and 0x2DB3F0(it, 0x684BF8, 8, 0x684C98, t0 = 9) (its method tables) and returns it
#include "decomp_d.h"
namespace fn_002e1a30 {
PS2X_DECOMP(0x2E1A30, RegisterType708158, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t type = 0x708158u;
    jal(rdram, ctx, runtime, 0x2DB188u, {type});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DB148u, {type, 0x6AF2B0u, 0u});
    setReg(ctx, 8, 9u);
    jal(rdram, ctx, runtime, 0x2DB3F0u, {type, 0x684BF8u, 8u, 0x684C98u});
    ret(ctx, type);
}
} // namespace fn_002e1a30

// ===== 0x2E1AA0 Init708158With2DB230 (was 002e1aa0_Init708158With2DB230.cpp) =====
// 0x2E1AA0 Init708158With2DB230 (...): returns 0x2DB230(0x708158) (a static object), the other arguments unchanged
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e1aa0 {
PS2X_DECOMP(0x2E1AA0, Init708158With2DB230, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DB230u, {0x708158u})), retVoid(ctx));
}
} // namespace fn_002e1aa0

// ===== 0x2E1AC0 RegisterType708180 (was 002e1ac0_RegisterType708180.cpp) =====
// 0x2E1AC0 RegisterType708180 (): sets up the type record at 0x708180 once: 0 when 0x2DB188(it) says it is done already; else
// 0x2DB148(it, 0x6AF3D0, 0) and 0x2DB3F0(it, 0x684D50, 6, 0x684DC8, t0 = 5) (its method tables) and returns it
#include "decomp_d.h"
namespace fn_002e1ac0 {
PS2X_DECOMP(0x2E1AC0, RegisterType708180, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t type = 0x708180u;
    jal(rdram, ctx, runtime, 0x2DB188u, {type});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DB148u, {type, 0x6AF3D0u, 0u});
    setReg(ctx, 8, 5u);
    jal(rdram, ctx, runtime, 0x2DB3F0u, {type, 0x684D50u, 6u, 0x684DC8u});
    ret(ctx, type);
}
} // namespace fn_002e1ac0

// ===== 0x2E1B30 Init708180With2DB230 (was 002e1b30_Init708180With2DB230.cpp) =====
// 0x2E1B30 Init708180With2DB230 (...): returns 0x2DB230(0x708180) (a static object), the other arguments unchanged
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e1b30 {
PS2X_DECOMP(0x2E1B30, Init708180With2DB230, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DB230u, {0x708180u})), retVoid(ctx));
}
} // namespace fn_002e1b30

// ===== 0x2E1B50 RegisterType7081A8 (was 002e1b50_RegisterType7081A8.cpp) =====
// 0x2E1B50 RegisterType7081A8 (): sets up the type record at 0x7081A8 once: 0 when 0x2DB188(it) says it is done already; else
// 0x2DB148(it, 0x6AF490, 0) and 0x2DB3F0(it, 0x684E30, 6, 0x684EA8, t0 = 9) (its method tables) and returns it
#include "decomp_d.h"
namespace fn_002e1b50 {
PS2X_DECOMP(0x2E1B50, RegisterType7081A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t type = 0x7081A8u;
    jal(rdram, ctx, runtime, 0x2DB188u, {type});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DB148u, {type, 0x6AF490u, 0u});
    setReg(ctx, 8, 9u);
    jal(rdram, ctx, runtime, 0x2DB3F0u, {type, 0x684E30u, 6u, 0x684EA8u});
    ret(ctx, type);
}
} // namespace fn_002e1b50

// ===== 0x2E1BC0 InitDecoder2E1BC0 (was 002e1bc0_InitDecoder2E1BC0.cpp) =====
// 0x2E1BC0 InitDecoder2E1BC0 (obj): 0x2E3E48(obj, 0x6AF590, 0), then reads a few codes through 0x2E1120(0x40) (each answer n stands for the bit
// 1 << n of a 16-bit mask) to pick an entry of the signed byte table at 0x5C0300 (+7 on the long path, -1 on the short
// one), which goes into the top nibble of obj +0x40 = 0x80 | (value << 28). Then fills in the handlers (+0x28 0x2E1F48,
// +0x34 0x2E2000, +0x2C 0x2E2050, +0x3C 0x2E20D0) and +0x44 = 4, which it returns
#include "decomp_d.h"
namespace fn_002e1bc0 {
PS2X_DECOMP(0x2E1BC0, InitDecoder2E1BC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t table = 0x5C0300u;
    auto bit = [&]() { return (1u << (jal(rdram, ctx, runtime, 0x2E1120u, {0x40}) & 31)) & 0xFFFF; };
    jal(rdram, ctx, runtime, 0x2E3E48u, {obj, 0x6AF590u, 0});
    g.st32(obj + 0x40, 0x80);
    if (bit() != 0)
        jal(rdram, ctx, runtime, 0x2E1120u, {0x40}); // skipped
    int32_t value;
    bool longPath = bit() != 0;
    if (longPath)
        longPath = (1u << (jal(rdram, ctx, runtime, 0x2E1120u, {0x40}) & 31) & 0xFF00) != 0;
    if (longPath)
    {
        uint32_t index = 0;
        if (bit() != 0)
            index = bit() >> 8;
        value = static_cast<int8_t>(g.ld8(table + index)) + 7;
    }
    else
    {
        uint32_t index = 1;
        if (bit() != 0)
            index = bit();
        value = static_cast<int8_t>(g.ld8(table + index)) - 1;
    }
    g.st32(obj + 0x40, 0x80u | (static_cast<uint32_t>(value) << 28));
    g.st32(obj + 0x28, 0x2E1F48u);
    g.st32(obj + 0x34, 0x2E2000u);
    g.st32(obj + 0x2C, 0x2E2050u);
    g.st32(obj + 0x3C, 0x2E20D0u);
    g.st16(obj + 0x44, 4);
    ret(ctx, 4);
}
} // namespace fn_002e1bc0

// ===== 0x2E1D30 Send7081D0 (was 002e1d30_Send7081D0.cpp) =====
// 0x2E1D30 Send7081D0 (a, b, c, d, e): returns 0x2D9FD0(0x7081D0, a, c, b, d, e) (t0 = d, t1 = e; t2 = d as the game leaves it)
// for the static object at 0x7081D0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e1d30 {
PS2X_DECOMP(0x2E1D30, Send7081D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3), e = reg(ctx, 8);
    setReg(ctx, 10, d);
    setReg(ctx, 9, e);
    setReg(ctx, 8, d);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D9FD0u, {0x7081D0u, a, c, b})), retVoid(ctx));
}
} // namespace fn_002e1d30

// ===== 0x2E1D68 Process7081D0 (was 002e1d68_Process7081D0.cpp) =====
// 0x2E1D68 Process7081D0 (): when the word at gp-0x73C4 is set it first calls 0x2E8938 (an init); if that returns 0 this returns 0,
// else the word is cleared. Then returns 0x2E37C0(0x7081D0)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e1d68 {
PS2X_DECOMP(0x2E1D68, Process7081D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t flag = reg(ctx, 28) - 0x73C4;
    if (g.ld32(flag) != 0)
    {
        if (jal(rdram, ctx, runtime, 0x2E8938u) == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(flag, 0);
    }
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2E37C0u, {0x7081D0u})), retVoid(ctx));
}
} // namespace fn_002e1d68

// ===== 0x2E1DA8 CreateSoundTypeE (was 002e1da8_CreateSoundTypeE.cpp) =====
// 0x2E1DA8 CreateSoundTypeE (): t = 0x2E3C58(gp-0x6F98, 0xC, 0x7081D0, 0x708230, t0 = gp-0x6FB0, t1 = 0x30810) (0 gives 0); 0x2E1BC0(t);
// 0x2E39A0(t, 0x684F60, 14, 0x6850B0, t0 = 15) and h = 0x2E88C8() must work (else 0x2E37C0(t) and 0); then 0x2E3DF0(t, h),
// gp-0x73C4 = 1 and returns t
#include "decomp_d.h"
namespace fn_002e1da8 {
PS2X_DECOMP(0x2E1DA8, CreateSoundTypeE, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 8, 0x6BB070u - 0x6FB0u);
    setReg(ctx, 9, 0x30810u);
    jal(rdram, ctx, runtime, 0x2E3C58u, {g.ld32(0x6BB070u - 0x6F98u), 0xCu, 0x7081D0u, 0x708230u});
    const uint64_t t = reg64(ctx, 2);
    if (t == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, t);
    jal(rdram, ctx, runtime, 0x2E1BC0u);
    setReg64(ctx, 4, t);
    setReg(ctx, 5, 0x684F60u);
    setReg(ctx, 6, 14);
    setReg(ctx, 7, 0x6850B0u);
    setReg(ctx, 8, 15);
    jal(rdram, ctx, runtime, 0x2E39A0u);
    bool ok = reg64(ctx, 2) != 0;
    if (ok)
    {
        jal(rdram, ctx, runtime, 0x2E88C8u);
        const uint64_t h = reg64(ctx, 2);
        ok = h != 0;
        setReg64(ctx, 5, h);
        if (ok)
        {
            setReg64(ctx, 4, t);
            jal(rdram, ctx, runtime, 0x2E3DF0u);
            g.st32(0x6BB070u - 0x73C4u, 1);
            setReg64(ctx, 2, t);
            retVoid(ctx);
            return;
        }
    }
    setReg64(ctx, 4, t);
    jal(rdram, ctx, runtime, 0x2E37C0u);
    ret(ctx, 0);
}
} // namespace fn_002e1da8

// ===== 0x2E1E70 SetActiveNow (was 002e1e70_SetActiveNow.cpp) =====
// 0x2E1E70 SetActiveNow (obj, on): on != 0: 0x2E01F0(obj + 0x40, 0) and obj->+0x6C = the time word at gp-0x73DC (v0 = that time);
// on == 0: 0x2E01F0(obj + 0x40, 1) (v0 = its v0)
#include "decomp_d.h"
namespace fn_002e1e70 {
PS2X_DECOMP(0x2E1E70, SetActiveNow, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 5) != 0)
    {
        jal(rdram, ctx, runtime, 0x2E01F0u, {obj + 0x40, 0u});
        const uint32_t now = g.ld32(reg(ctx, 28) - 0x73DC);
        g.st32(obj + 0x6C, now);
        ret(ctx, now);
        return;
    }
    jal(rdram, ctx, runtime, 0x2E01F0u, {obj + 0x40, 1u});
    retVoid(ctx);
}
} // namespace fn_002e1e70

// ===== 0x2E1EC0 SetSoundSource (was 002e1ec0_SetSoundSource.cpp) =====
// 0x2E1EC0 SetSoundSource (obj, src): obj->+0x68 = src (cleared first); when src != 0 and obj->+0x9C is 0, obj->+0x54 = src->+0x2C as an
// unsigned int converted to float; then, when obj->+0x48 is set, 0x2D9CF0(it, 9, 1, obj->+0x68)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002e1ec0 {
PS2X_DECOMP(0x2E1EC0, SetSoundSource, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    if (g.ld32(obj + 0x68) != 0)
        g.st32(obj + 0x68, 0);
    if (reg64(ctx, 5) != 0)
    {
        g.st32(obj + 0x68, src);
        if (g.ld32(obj + 0x9C) == 0)
        {
            const uint32_t n = g.ld32(src + 0x2C);
            if (static_cast<int32_t>(n) >= 0)
                ctx->f[0] = cvtsw(static_cast<int32_t>(n));
            else
            {
                const float half = cvtsw(static_cast<int32_t>((n >> 1) | (n & 1u)));
                ctx->f[0] = add_s(half, half);
            }
            g.stf(obj + 0x54, ctx->f[0]);
        }
    }
    const uint32_t target = g.ld32(obj + 0x48);
    if (target == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2D9CF0u, {target, 9u, 1u, g.ld32(obj + 0x68)});
    retVoid(ctx);
}
} // namespace fn_002e1ec0

// ===== 0x2E1F48 InitSoundListener (was 002e1f48_InitSoundListener.cpp) =====
// 0x2E1F48 InitSoundListener (obj, unused, src): clears the 0x80-byte block at +0x40 (0x3124F4), 0x2E01A8(obj), then sets its defaults: kind
// src->+0 & 0x18, the two constants at gp-0x7D5C / -0x7D58, scales 1.0 and 0.5, the rest 0; returns obj
#include "decomp_d.h"
namespace fn_002e1f48 {
PS2X_DECOMP(0x2E1F48, InitSoundListener, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64), src = arg(ctx, 2), b = obj + 0x40;
    jal(rdram, ctx, runtime, 0x3124F4u, {b, 0u, 0x80u});
    g.st32(b + 4, 0);
    g.st32(obj + 0x40, 0);
    setReg64(ctx, 4, obj64);
    jal(rdram, ctx, runtime, 0x2E01A8u);
    const uint32_t kind = g.ld32(src) & 0x18u;
    ctx->f[0] = g.ldf(0x6BB070u - 0x7D5Cu);
    const float k = g.ldf(0x6BB070u - 0x7D58u);
    g.st32(b + 0xC, kind);
    g.stf(b + 0x14, ctx->f[0]);
    g.stf(b + 0x48, 1.0f);
    g.stf(b + 0x4C, k);
    g.stf(b + 0x54, 0.5f);
    g.st32(b + 0x5C, 0);
    g.stf(b + 0x18, 1.0f);
    g.st32(b + 0x1C, 0);
    g.st32(b + 0x2C, 0);
    g.st32(b + 0x20, 0);
    g.st32(b + 0x24, 0);
    g.stf(b + 0x50, 0.5f);
    g.st32(b + 0x58, 0);
    g.st32(b + 8, 0);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_002e1f48

// ===== 0x2E2000 Unlink40 (was 002e2000_Unlink40.cpp) =====
// 0x2E2000 Unlink40 (obj): 0x2E01F0(obj + 0x40, 1); then, when obj->+0x40 (next) is set, takes obj out of its list:
// prev->next = next and next->prev = prev (prev = obj->+0x44); v0 = next
#include "decomp_d.h"
namespace fn_002e2000 {
PS2X_DECOMP(0x2E2000, Unlink40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2E01F0u, {obj + 0x40, 1u});
    const uint32_t next = g.ld32(obj + 0x40);
    if (next == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(g.ld32(obj + 0x44), next);
    const uint32_t prev = g.ld32(obj + 0x44);
    const uint32_t again = g.ld32(obj + 0x40);
    g.st32(again + 4, prev);
    ret(ctx, again);
}
} // namespace fn_002e2000

// ===== 0x2E2050 StopPlayback (was 002e2050_StopPlayback.cpp) =====
// 0x2E2050 StopPlayback (obj): with s = obj + 0x40: when bit 1 of s->+0xC is set, 0x2E01F0(s, mode) with mode 2, or 1 when s->+8 is set
// and 0x2D9DC0(it, 6, 2, 0) returns 0; then clears s->+0x5C; returns obj
#include "decomp_d.h"
namespace fn_002e2050 {
PS2X_DECOMP(0x2E2050, StopPlayback, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), s = obj + 0x40;
    if (g.ld32(s + 0xC) & 2u)
    {
        uint32_t mode = 2;
        const uint32_t target = g.ld32(s + 8);
        if (target != 0)
        {
            jal(rdram, ctx, runtime, 0x2D9DC0u, {target, 6u, 2u, 0u});
            if (reg64(ctx, 2) == 0)
                mode = 1;
        }
        jal(rdram, ctx, runtime, 0x2E01F0u, {s, mode});
    }
    g.st32(s + 0x5C, 0);
    ret(ctx, obj);
}
} // namespace fn_002e2050

// ===== 0x2E20D0 ClearOutArg1 (was 002e20d0_ClearOutArg1.cpp) =====
// 0x2E20D0 ClearOutArg1 (obj, &out): *out = 0; returns obj
#include "decomp_d.h"
namespace fn_002e20d0 {
PS2X_DECOMP(0x2E20D0, ClearOutArg1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 1), 0);
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_002e20d0

// ===== 0x2E20E0 SetFloatProp90_2E20E0 (was 002e20e0_SetFloatProp90_2E20E0.cpp) =====
// 0x2E20E0 SetFloatProp90_2E20E0 (obj, unused, &in): obj->+0x90 = *in (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e20e0 {
PS2X_DECOMP(0x2E20E0, SetFloatProp90_2E20E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(arg(ctx, 2));
    g.stf(obj + 0x90, ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002e20e0

// ===== 0x2E20F0 GetFloatProp90_2E20F0 (was 002e20f0_GetFloatProp90_2E20F0.cpp) =====
// 0x2E20F0 GetFloatProp90_2E20F0 (obj, unused, &out): *out = obj->+0x90 (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e20f0 {
PS2X_DECOMP(0x2E20F0, GetFloatProp90_2E20F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x90);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002e20f0

// ===== 0x2E2100 SetFloatProp94_2E2100 (was 002e2100_SetFloatProp94_2E2100.cpp) =====
// 0x2E2100 SetFloatProp94_2E2100 (obj, unused, &in): obj->+0x94 = *in (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e2100 {
PS2X_DECOMP(0x2E2100, SetFloatProp94_2E2100, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(arg(ctx, 2));
    g.stf(obj + 0x94, ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002e2100

// ===== 0x2E2110 GetFloatProp94_2E2110 (was 002e2110_GetFloatProp94_2E2110.cpp) =====
// 0x2E2110 GetFloatProp94_2E2110 (obj, unused, &out): *out = obj->+0x94 (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e2110 {
PS2X_DECOMP(0x2E2110, GetFloatProp94_2E2110, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x94);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002e2110

// ===== 0x2E2120 SetVector70 (was 002e2120_SetVector70.cpp) =====
// 0x2E2120 SetVector70 (obj, unused, v): copies the 12-byte vector v to obj + 0x70; when obj->+0x48 is set, 0x2D9BE8(it, 0, 1, v);
// returns obj
#include "decomp_d.h"
namespace fn_002e2120 {
PS2X_DECOMP(0x2E2120, SetVector70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 2);
    const uint64_t xy = g.ldu64(v);
    const uint32_t z = g.ld32(v + 8);
    g.stu64(obj + 0x70, xy);
    g.st32(obj + 0x78, z);
    const uint32_t target = g.ld32(obj + 0x48);
    if (target != 0)
        jal(rdram, ctx, runtime, 0x2D9BE8u, {target, 0u, 1u, v});
    ret(ctx, obj);
}
} // namespace fn_002e2120

// ===== 0x2E2178 GetVector70 (was 002e2178_GetVector70.cpp) =====
// 0x2E2178 GetVector70 (obj, unused, out): copies 12 bytes from obj + 0x70 to out (8 unaligned, then a word); returns obj
#include "decomp_d.h"
namespace fn_002e2178 {
PS2X_DECOMP(0x2E2178, GetVector70, ps2x_decomp::Leaf)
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
} // namespace fn_002e2178

// ===== 0x2E21A0 SetVector7C (was 002e21a0_SetVector7C.cpp) =====
// 0x2E21A0 SetVector7C (obj, unused, v): copies the 12-byte vector v to obj + 0x7C; when obj->+0x48 is set, 0x2D9BE8(it, 1, 1, v);
// returns obj
#include "decomp_d.h"
namespace fn_002e21a0 {
PS2X_DECOMP(0x2E21A0, SetVector7C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 2);
    const uint64_t xy = g.ldu64(v);
    const uint32_t z = g.ld32(v + 8);
    g.stu64(obj + 0x7C, xy);
    g.st32(obj + 0x84, z);
    const uint32_t target = g.ld32(obj + 0x48);
    if (target != 0)
        jal(rdram, ctx, runtime, 0x2D9BE8u, {target, 1u, 1u, v});
    ret(ctx, obj);
}
} // namespace fn_002e21a0

// ===== 0x2E21F8 GetVectorProp7C_2E21F8 (was 002e21f8_GetVectorProp7C_2E21F8.cpp) =====
// 0x2E21F8 GetVectorProp7C_2E21F8 (obj, unused, out): copies the 12-byte vector at obj + 0x7C to out (8 unaligned, then a word); returns obj
#include "decomp_d.h"
namespace fn_002e21f8 {
PS2X_DECOMP(0x2E21F8, GetVectorProp7C_2E21F8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t head = g.ldu64(obj + 0x7C);
    const uint32_t tail = g.ld32(obj + 0x84);
    g.stu64(out, head);
    g.st32(out + 8, tail);
    ret(ctx, obj);
}
} // namespace fn_002e21f8

// ===== 0x2E2220 SetInstanceMinDistance (was 002e2220_SetInstanceMinDistance.cpp) =====
// 0x2E2220 SetInstanceMinDistance(instance, unused, value): stores the float *value as its minimum distance (+0x88) and, when the
// instance has a channel (+0x48), passes it on (SetChannelFloat 0x2D9D48(channel, 2, 1) with the value in f12).
// Returns the instance; f0 = the value (when nothing is called after it).
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer (a setter table).
#include "ps2x_decomp.h"
namespace fn_002e2220 {
PS2X_DECOMP(0x2E2220, SetInstanceMinDistance, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance64 = reg64(ctx, 4);
    const uint32_t instance = reg(ctx, 4), value = reg(ctx, 6);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2]; // the game's sq of s0: all 16 bytes
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    ctx->f[0] = g.ldf(value);
    g.stf(instance + 0x88u, ctx->f[0]);
    if (const uint32_t channel = g.ld32(instance + 0x48u); channel != 0)
    {
        ctx->f[12] = g.ldf(value);
        setReg(ctx, 4, channel);
        setReg(ctx, 5, 2);
        setReg(ctx, 6, 1);
        call(rdram, ctx, runtime, 0x2D9D48u);
    }
    setReg64(ctx, 2, instance64);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002e2220

// ===== 0x2E2268 GetFloatProp88_2E2268 (was 002e2268_GetFloatProp88_2E2268.cpp) =====
// 0x2E2268 GetFloatProp88_2E2268 (obj, unused, &out): *out = obj->+0x88 (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e2268 {
PS2X_DECOMP(0x2E2268, GetFloatProp88_2E2268, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x88);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002e2268

// ===== 0x2E2278 SetInstanceMaxDistance (was 002e2278_SetInstanceMaxDistance.cpp) =====
// 0x2E2278 SetInstanceMaxDistance(instance, unused, value): stores the float *value as its maximum distance (+0x8C) and, when the
// instance has a channel (+0x48), passes it on (SetChannelFloat 0x2D9D48(channel, 3, 1) with the value in f12).
// Returns the instance; f0 = the value (when nothing is called after it).
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer (a setter table).
#include "ps2x_decomp.h"
namespace fn_002e2278 {
PS2X_DECOMP(0x2E2278, SetInstanceMaxDistance, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance64 = reg64(ctx, 4);
    const uint32_t instance = reg(ctx, 4), value = reg(ctx, 6);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2]; // the game's sq of s0: all 16 bytes
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    ctx->f[0] = g.ldf(value);
    g.stf(instance + 0x8Cu, ctx->f[0]);
    if (const uint32_t channel = g.ld32(instance + 0x48u); channel != 0)
    {
        ctx->f[12] = g.ldf(value);
        setReg(ctx, 4, channel);
        setReg(ctx, 5, 3);
        setReg(ctx, 6, 1);
        call(rdram, ctx, runtime, 0x2D9D48u);
    }
    setReg64(ctx, 2, instance64);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002e2278

// ===== 0x2E22C0 GetFloatProp8C_2E22C0 (was 002e22c0_GetFloatProp8C_2E22C0.cpp) =====
// 0x2E22C0 GetFloatProp8C_2E22C0 (obj, unused, &out): *out = obj->+0x8C (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e22c0 {
PS2X_DECOMP(0x2E22C0, GetFloatProp8C_2E22C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x8C);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002e22c0

// ===== 0x2E22D0 SetInstanceVolume (was 002e22d0_SetInstanceVolume.cpp) =====
// 0x2E22D0 SetInstanceVolume(instance, unused, value): stores the float *value as its volume (+0x54) and, when the
// instance has a channel (+0x48), passes it on (SetChannelFloat 0x2D9D48(channel, 4, 1) with the value in f12).
// Returns the instance; f0 = the value (when nothing is called after it).
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer (a setter table).
#include "ps2x_decomp.h"
namespace fn_002e22d0 {
PS2X_DECOMP(0x2E22D0, SetInstanceVolume, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance64 = reg64(ctx, 4);
    const uint32_t instance = reg(ctx, 4), value = reg(ctx, 6);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2]; // the game's sq of s0: all 16 bytes
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    ctx->f[0] = g.ldf(value);
    g.stf(instance + 0x54u, ctx->f[0]);
    if (const uint32_t channel = g.ld32(instance + 0x48u); channel != 0)
    {
        ctx->f[12] = g.ldf(value);
        setReg(ctx, 4, channel);
        setReg(ctx, 5, 4);
        setReg(ctx, 6, 1);
        call(rdram, ctx, runtime, 0x2D9D48u);
    }
    setReg64(ctx, 2, instance64);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002e22d0

// ===== 0x2E2318 GetFloatProp54_2E2318 (was 002e2318_GetFloatProp54_2E2318.cpp) =====
// 0x2E2318 GetFloatProp54_2E2318 (obj, unused, &out): *out = obj->+0x54 (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e2318 {
PS2X_DECOMP(0x2E2318, GetFloatProp54_2E2318, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x54);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002e2318

// ===== 0x2E2328 SetInstancePitch (was 002e2328_SetInstancePitch.cpp) =====
// 0x2E2328 SetInstancePitch(instance, unused, value): stores the float *value as its pitch (+0x58) and, when the
// instance has a channel (+0x48), passes it on (SetChannelFloat 0x2D9D48(channel, 5, 1) with the value in f12).
// Returns the instance; f0 = the value (when nothing is called after it).
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer (a setter table).
#include "ps2x_decomp.h"
namespace fn_002e2328 {
PS2X_DECOMP(0x2E2328, SetInstancePitch, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance64 = reg64(ctx, 4);
    const uint32_t instance = reg(ctx, 4), value = reg(ctx, 6);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2]; // the game's sq of s0: all 16 bytes
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    ctx->f[0] = g.ldf(value);
    g.stf(instance + 0x58u, ctx->f[0]);
    if (const uint32_t channel = g.ld32(instance + 0x48u); channel != 0)
    {
        ctx->f[12] = g.ldf(value);
        setReg(ctx, 4, channel);
        setReg(ctx, 5, 5);
        setReg(ctx, 6, 1);
        call(rdram, ctx, runtime, 0x2D9D48u);
    }
    setReg64(ctx, 2, instance64);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002e2328

// ===== 0x2E2370 GetFloatProp58_2E2370 (was 002e2370_GetFloatProp58_2E2370.cpp) =====
// 0x2E2370 GetFloatProp58_2E2370 (obj, unused, &out): *out = obj->+0x58 (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e2370 {
PS2X_DECOMP(0x2E2370, GetFloatProp58_2E2370, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x58);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002e2370

// ===== 0x2E2380 SetActiveNowFromFlag (was 002e2380_SetActiveNowFromFlag.cpp) =====
// 0x2E2380 SetActiveNowFromFlag (obj, unused, &on): as SetActiveNow (0x2E1E70) with on read from memory; returns obj
#include "decomp_d.h"
namespace fn_002e2380 {
PS2X_DECOMP(0x2E2380, SetActiveNowFromFlag, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(arg(ctx, 2)) != 0)
    {
        jal(rdram, ctx, runtime, 0x2E01F0u, {obj + 0x40, 0u});
        g.st32(obj + 0x6C, g.ld32(reg(ctx, 28) - 0x73DC));
    }
    else
        jal(rdram, ctx, runtime, 0x2E01F0u, {obj + 0x40, 1u});
    ret(ctx, obj);
}
} // namespace fn_002e2380

// ===== 0x2E23D0 GetFlag4CBit1 (was 002e23d0_GetFlag4CBit1.cpp) =====
// 0x2E23D0 GetFlag4CBit1 (obj, unused, &out): *out = bit 1 of obj->+0x4C; returns obj
#include "decomp_d.h"
namespace fn_002e23d0 {
PS2X_DECOMP(0x2E23D0, GetFlag4CBit1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), (static_cast<int32_t>(g.ld32(obj + 0x4C)) >> 1) & 1);
    ret(ctx, obj);
}
} // namespace fn_002e23d0

// ===== 0x2E23E8 SetInstancePosition (was 002e23e8_SetInstancePosition.cpp) =====
// 0x2E23E8 SetInstancePosition(instance, unused, value): stores the word *value as the play position (+0x60) and,
// when the instance has a channel (+0x48), passes it on (SetChannelWord 0x2D9C98(channel, 7, 1, position)).
// Returns the instance.
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer (a setter table).
#include "ps2x_decomp.h"
namespace fn_002e23e8 {
PS2X_DECOMP(0x2E23E8, SetInstancePosition, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance64 = reg64(ctx, 4);
    const uint32_t instance = reg(ctx, 4), value = reg(ctx, 6);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2]; // the game's sq of s0: all 16 bytes
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    g.st32(instance + 0x60u, g.ld32(value));
    if (const uint32_t channel = g.ld32(instance + 0x48u); channel != 0)
    {
        setReg(ctx, 4, channel);
        setReg(ctx, 5, 7);
        setReg(ctx, 6, 1);
        setReg(ctx, 7, g.ld32(value));
        call(rdram, ctx, runtime, 0x2D9C98u);
    }
    setReg64(ctx, 2, instance64);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002e23e8

// ===== 0x2E2430 GetValue60 (was 002e2430_GetValue60.cpp) =====
// 0x2E2430 GetValue60 (obj, unused, &out): when obj->+0x48 is set and bit 1 of obj->+0x4C, obj->+0x60 = 0x2D9E38(that, 7, 2, 0);
// then out = obj->+0x60; returns obj
#include "decomp_d.h"
namespace fn_002e2430 {
PS2X_DECOMP(0x2E2430, GetValue60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint32_t target = g.ld32(obj + 0x48);
    uint32_t value;
    if (target != 0 && (g.ld32(obj + 0x4C) & 2u) != 0)
        value = jal(rdram, ctx, runtime, 0x2D9E38u, {target, 7u, 2u, 0u});
    else
        value = g.ld32(obj + 0x60);
    g.st32(obj + 0x60, value);
    g.st32(out, value);
    ret(ctx, obj);
}
} // namespace fn_002e2430

// ===== 0x2E24A0 SetFlag4C4 (was 002e24a0_SetFlag4C4.cpp) =====
// 0x2E24A0 SetFlag4C4 (obj, unused, &on): sets or clears bit 2 of obj->+0x4C; when obj->+0x48 is set, 0x2D9C40(it, 8, 1, on);
// returns obj
#include "decomp_d.h"
namespace fn_002e24a0 {
PS2X_DECOMP(0x2E24A0, SetFlag4C4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), on = arg(ctx, 2);
    if (g.ld32(on) != 0)
        g.st32(obj + 0x4C, g.ld32(obj + 0x4C) | 4u);
    else
        g.st32(obj + 0x4C, g.ld32(obj + 0x4C) & ~4u);
    const uint32_t target = g.ld32(obj + 0x48);
    if (target != 0)
        jal(rdram, ctx, runtime, 0x2D9C40u, {target, 8u, 1u, g.ld32(on)});
    ret(ctx, obj);
}
} // namespace fn_002e24a0

// ===== 0x2E2508 GetFlag4CBit2 (was 002e2508_GetFlag4CBit2.cpp) =====
// 0x2E2508 GetFlag4CBit2 (obj, unused, &out): *out = bit 2 of obj->+0x4C; returns obj
#include "decomp_d.h"
namespace fn_002e2508 {
PS2X_DECOMP(0x2E2508, GetFlag4CBit2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), (static_cast<int32_t>(g.ld32(obj + 0x4C)) >> 2) & 1);
    ret(ctx, obj);
}
} // namespace fn_002e2508

// ===== 0x2E2520 SetSoundSourceB (was 002e2520_SetSoundSourceB.cpp) =====
// 0x2E2520 SetSoundSourceB (obj, unused, src): as SetSoundSource: obj->+0x68 = src (cleared first); when src != 0 and obj->+0x9C is 0,
// obj->+0x54 = src->+0x2C as an unsigned int converted to float; then, when obj->+0x48 is set, 0x2D9CF0(it, 9, 1, obj->+0x68);
// returns obj
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002e2520 {
PS2X_DECOMP(0x2E2520, SetSoundSourceB, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64), src = arg(ctx, 2);
    if (g.ld32(obj + 0x68) != 0)
        g.st32(obj + 0x68, 0);
    if (reg64(ctx, 6) != 0)
    {
        const uint32_t busy = g.ld32(obj + 0x9C);
        g.st32(obj + 0x68, src);
        if (busy == 0)
        {
            const uint32_t n = g.ld32(src + 0x2C);
            if (static_cast<int32_t>(n) >= 0)
                ctx->f[0] = cvtsw(static_cast<int32_t>(n));
            else
            {
                const float half = cvtsw(static_cast<int32_t>((n >> 1) | (n & 1u)));
                ctx->f[0] = add_s(half, half);
            }
            g.stf(obj + 0x54, ctx->f[0]);
        }
    }
    const uint32_t target = g.ld32(obj + 0x48);
    if (target != 0)
        jal(rdram, ctx, runtime, 0x2D9CF0u, {target, 9u, 1u, g.ld32(obj + 0x68)});
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_002e2520

// ===== 0x2E25B8 GetProp68_2E25B8 (was 002e25b8_GetProp68_2E25B8.cpp) =====
// 0x2E25B8 GetProp68_2E25B8 (obj, unused, &out): *out = obj->+0x68; returns obj
#include "decomp_d.h"
namespace fn_002e25b8 {
PS2X_DECOMP(0x2E25B8, GetProp68_2E25B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), g.ld32(obj + 0x68));
    ret(ctx, obj);
}
} // namespace fn_002e25b8

// ===== 0x2E25C8 SetInstanceParam10 (was 002e25c8_SetInstanceParam10.cpp) =====
// 0x2E25C8 SetInstanceParam10(instance, unused, value): stores the float *value as its channel setting 10 (+0x5C) and, when the
// instance has a channel (+0x48), passes it on (SetChannelFloat 0x2D9D48(channel, 10, 1) with the value in f12).
// Returns the instance; f0 = the value (when nothing is called after it).
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer (a setter table).
#include "ps2x_decomp.h"
namespace fn_002e25c8 {
PS2X_DECOMP(0x2E25C8, SetInstanceParam10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance64 = reg64(ctx, 4);
    const uint32_t instance = reg(ctx, 4), value = reg(ctx, 6);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2]; // the game's sq of s0: all 16 bytes
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    ctx->f[0] = g.ldf(value);
    g.stf(instance + 0x5Cu, ctx->f[0]);
    if (const uint32_t channel = g.ld32(instance + 0x48u); channel != 0)
    {
        ctx->f[12] = g.ldf(value);
        setReg(ctx, 4, channel);
        setReg(ctx, 5, 10);
        setReg(ctx, 6, 1);
        call(rdram, ctx, runtime, 0x2D9D48u);
    }
    setReg64(ctx, 2, instance64);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002e25c8

// ===== 0x2E2610 GetFloatProp5C_2E2610 (was 002e2610_GetFloatProp5C_2E2610.cpp) =====
// 0x2E2610 GetFloatProp5C_2E2610 (obj, unused, &out): *out = obj->+0x5C (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e2610 {
PS2X_DECOMP(0x2E2610, GetFloatProp5C_2E2610, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x5C);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002e2610

// ===== 0x2E2620 ClearOutArg2_2E2620 (was 002e2620_ClearOutArg2_2E2620.cpp) =====
// 0x2E2620 ClearOutArg2_2E2620 (obj, unused, &out): *out = 0; returns obj
#include "decomp_d.h"
namespace fn_002e2620 {
PS2X_DECOMP(0x2E2620, ClearOutArg2_2E2620, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 2), 0);
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_002e2620

// ===== 0x2E2630 SetInstanceParam11 (was 002e2630_SetInstanceParam11.cpp) =====
// 0x2E2630 SetInstanceParam11(instance, unused, value): stores the float *value as its channel setting 11 (+0xA0) and, when the
// instance has a channel (+0x48), passes it on (SetChannelFloat 0x2D9D48(channel, 11, 1) with the value in f12).
// Returns the instance; f0 = the value (when nothing is called after it).
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer (a setter table).
#include "ps2x_decomp.h"
namespace fn_002e2630 {
PS2X_DECOMP(0x2E2630, SetInstanceParam11, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance64 = reg64(ctx, 4);
    const uint32_t instance = reg(ctx, 4), value = reg(ctx, 6);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2]; // the game's sq of s0: all 16 bytes
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    ctx->f[0] = g.ldf(value);
    g.stf(instance + 0xA0u, ctx->f[0]);
    if (const uint32_t channel = g.ld32(instance + 0x48u); channel != 0)
    {
        ctx->f[12] = g.ldf(value);
        setReg(ctx, 4, channel);
        setReg(ctx, 5, 11);
        setReg(ctx, 6, 1);
        call(rdram, ctx, runtime, 0x2D9D48u);
    }
    setReg64(ctx, 2, instance64);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002e2630

// ===== 0x2E2678 GetFloatPropA0_2E2678 (was 002e2678_GetFloatPropA0_2E2678.cpp) =====
// 0x2E2678 GetFloatPropA0_2E2678 (obj, unused, &out): *out = obj->+0xA0 (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002e2678 {
PS2X_DECOMP(0x2E2678, GetFloatPropA0_2E2678, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0xA0);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002e2678

// ===== 0x2E2688 InitSoundGroupHeader (was 002e2688_InitSoundGroupHeader.cpp) =====
// 0x2E2688 InitSoundGroupHeader (grp): names it (0x2E3E48(grp, 0x6AF5A0, 0)), sets +0x40 = 0x80 plus, in the top 4 bits, the position of the
// highest bit of the 0x40-block size from 0x2E1120 (a macro that asks 0x2E1120(0x40) again for every step, using the
// signed byte table at 0x5C0300); +0x28 = 0x2E2E48, +0x44 = 0, +0x46 = 1; returns 1
#include "decomp_d.h"
namespace fn_002e2688 {
PS2X_DECOMP(0x2E2688, InitSoundGroupHeader, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t grp64 = reg64(ctx, 4);
    const uint32_t grp = static_cast<uint32_t>(grp64);
    const uint32_t table = 0x5C0300u;
    setReg64(ctx, 4, grp64);
    setReg(ctx, 5, 0x6AF5A0u);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x2E3E48u);
    g.st32(grp + 0x40, 0x80);
    auto bits = [&]() {
        setReg(ctx, 4, 0x40);
        jal(rdram, ctx, runtime, 0x2E1120u);
        return 1u << (static_cast<uint32_t>(reg64(ctx, 2)) & 31);
    };
    if ((bits() & 0xFFFF) != 0)
        bits();
    int32_t top;
    if ((bits() & 0xFFFF) != 0 && (bits() & 0xFF00) != 0)
    {
        const uint32_t v = bits() & 0xFFFF;
        const uint32_t hi = v != 0 ? (bits() & 0xFFFF) >> 8 : 0;
        top = static_cast<int8_t>(g.ld8(table + hi)) + 7;
    }
    else
    {
        const uint32_t v = bits() & 0xFFFF;
        const uint32_t lo = v != 0 ? (bits() & 0xFFFF) : 1;
        top = static_cast<int8_t>(g.ld8(table + lo)) - 1;
    }
    g.st32(grp + 0x40, 0x80u | (static_cast<uint32_t>(top) << 28));
    g.st32(grp + 0x28, 0x2E2E48u);
    g.st16(grp + 0x44, 0);
    g.st16(grp + 0x46, 1);
    ret(ctx, 1);
}
} // namespace fn_002e2688

// ===== 0x2E27D8 Compute3dSoundMix (was 002e27d8_Compute3dSoundMix.cpp) =====
// 0x2E27D8 Compute3dSoundMix(listenerRef, unused, source, out, speakers): works out how a 3D sound is heard, from
// the listener (*listenerRef: position +0x40, last position +0x4C, right +0x64, front +0x70, distance factor +0x7C,
// doppler factor +0x80, speed-of-sound scale +0x84) and the source (position +0, last position +0xC, minimum
// distance +0x18, maximum distance +0x1C), with FastLength 0x2E0EC0 and Vec3Normalize 0x24EA20:
//   out +4 (pitch): (s * 340 - v * doppler) / (s * 340), v = distance now - relative movement (clamped to +-150);
//   out +0 (volume): 0 past the maximum, 1 inside the minimum, else (max - min - d) / (d * factor + max - min) with
//     d = distance - minimum (kept in the frame);
//   out +8 / +0xC / +0x10 / +0x14: 0.5 - 0.5 * (direction . front / right), clamped to 0..1, for the direction to
//     the source and the relative movement (a zero vector takes the right vector instead);
//   speakers 2: out +8 / +0x10 become 0.5 (as (x - 0.5) * 0 + 0.5); 3: they move half way to 0.5.
// Returns v0 as the game leaves it (the jump table's address for speakers 1-6, else 0); f0 as the game leaves it.
// 0xF0-byte frame: movement +0, direction +0x10, source movement +0x20, listener movement +0x30, lengths +0x40 /
// +0x44, ra +0x50, s6..s0 +0x60..+0xC0, f20 +0xD0, f21 +0xD8, f22 +0xE0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002e27d8 {
PS2X_DECOMP(0x2E27D8, Compute3dSoundMix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t source = reg(ctx, 6), out = reg(ctx, 7), speakers = reg(ctx, 8); // s2, s3, s6
    const uint32_t listener = g.ld32(reg(ctx, 4));                                   // s1
    Frame f(ctx, 0xF0);
    const uint32_t sp = f.at(0);
    uint64_t saved[14]; // s0-s6
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const int slotOf[7] = {0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60}; // s0..s6
    for (int i = 0; i < 7; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x50u, ra);
    g.stf(sp + 0xE0u, ctx->f[22]);
    g.stf(sp + 0xD8u, ctx->f[21]);
    g.stf(sp + 0xD0u, ctx->f[20]);
    const uint32_t right = listener + 0x64u, front = listener + 0x70u; // s4, s5
    const float soundScale = g.ldf(listener + 0x84u), distanceFactor = g.ldf(listener + 0x7Cu),
                doppler = g.ldf(listener + 0x80u); // f21, f22, f20
    ctx->f[21] = soundScale;
    ctx->f[22] = distanceFactor;
    ctx->f[20] = doppler;
    const uint32_t movement = sp, direction = sp + 0x10u;
    const auto ldf = [&](uint32_t a) { return g.ldf(a); };

    // the movements
    float listenerMove[3];
    for (uint32_t i = 0; i < 3; ++i)
    {
        listenerMove[i] = sub_s(ldf(listener + 0x40u + i * 4u), ldf(listener + 0x4Cu + i * 4u));
        g.stf(sp + 0x30u + i * 4u, listenerMove[i]);
    }
    float sourceMove[3];
    for (uint32_t i = 0; i < 3; ++i)
        sourceMove[i] = sub_s(ldf(source + i * 4u), ldf(source + 0xCu + i * 4u));
    for (uint32_t i = 0; i < 3; ++i)
        g.stf(sp + 0x20u + i * 4u, sourceMove[i]);
    for (uint32_t i = 0; i < 3; ++i)
        g.stf(movement + i * 4u, sub_s(sourceMove[i], listenerMove[i]));
    setReg(ctx, 4, sp + 0x40u);
    setReg(ctx, 5, movement);
    call(rdram, ctx, runtime, 0x2E0EC0u);
    for (uint32_t i = 0; i < 3; ++i)
        g.stf(direction + i * 4u, sub_s(ldf(source + i * 4u), ldf(listener + 0x40u + i * 4u)));
    setReg(ctx, 4, sp + 0x44u);
    setReg(ctx, 5, direction);
    call(rdram, ctx, runtime, 0x2E0EC0u);

    // pitch
    float speed = sub_s(ldf(sp + 0x44u), ldf(sp + 0x40u));
    const float kLimit = fbits(0x43160000u); // 150
    if (lt_s(kLimit, speed))
        speed = kLimit;
    else if (lt_s(speed, fbits(0xC3160000u)))
        speed = fbits(0xC3160000u);
    setReg(ctx, 4, direction);
    const float distance = ldf(sp + 0x44u);
    const float sound = mul_s(ctx->f[21], fbits(0x43AA0000u)); // * 340
    g.stf(out + 4u, div_s(sub_s(sound, mul_s(speed, ctx->f[20])), sound));
    // volume
    const float maximum = ldf(source + 0x1Cu);
    if (lt_s(maximum, distance))
        g.st32(out, 0);
    else
    {
        const float minimum = ldf(source + 0x18u);
        if (lt_s(distance, minimum))
            g.stf(out, 1.0f);
        else
        {
            const float past = sub_s(distance, minimum), range = sub_s(maximum, minimum);
            const float scaled = mul_s(past, ctx->f[22]);
            g.stf(sp + 0x44u, past);
            g.stf(out, div_s(sub_s(range, past), add_s(scaled, range)));
        }
    }
    // the two directions, normalized (a zero one takes the right vector)
    const auto normalize = [&](uint32_t v) {
        if (eq_s(ldf(v), 0.0f) && eq_s(ldf(v + 4u), 0.0f) && eq_s(ldf(v + 8u), 0.0f))
        {
            uint8_t bytes[8];
            for (uint32_t b = 0; b < 8; ++b)
                bytes[b] = static_cast<uint8_t>(g.ld8(right + b));
            const uint32_t z = g.ld32(right + 8u);
            for (uint32_t b = 0; b < 8; ++b)
                g.st8(v + b, bytes[b]);
            g.st32(v + 8u, z);
        }
        else
        {
            setReg(ctx, 4, v);
            setReg(ctx, 5, v);
            call(rdram, ctx, runtime, 0x24EA20u);
        }
    };
    normalize(direction);
    normalize(movement);
    // the pans
    const float half = fbits(0x3F000000u);
    const auto pan = [&](uint32_t v, uint32_t axis, uint32_t at) {
        const float dot = add_s(add_s(mul_s(ldf(v), ldf(axis)), mul_s(ldf(v + 4u), ldf(axis + 4u))),
                                mul_s(ldf(v + 8u), ldf(axis + 8u)));
        const float side = sub_s(half, mul_s(dot, half));
        g.stf(at, side);
        float clamped;
        if (lt_s(side, 0.0f))
            clamped = 0.0f;
        else
            clamped = lt_s(1.0f, side) ? 1.0f : side;
        g.stf(at, clamped);
        ctx->f[0] = clamped;
    };
    pan(direction, front, out + 8u);
    pan(direction, right, out + 0xCu);
    pan(movement, front, out + 0x10u);
    pan(movement, right, out + 0x14u);
    uint32_t result = 0;
    if (speakers - 1u < 6u)
    {
        result = 0x6AF5B0u; // (the jump table)
        if (speakers == 3)
        {
            const float a = add_s(mul_s(sub_s(ldf(out + 8u), half), half), half);
            const float b = add_s(mul_s(sub_s(ldf(out + 0x10u), half), half), half);
            g.stf(out + 8u, a);
            g.stf(out + 0x10u, b);
            ctx->f[0] = half;
        }
        else if (speakers == 2)
        {
            const float a = sub_s(ldf(out + 8u), half), b = sub_s(ldf(out + 0x10u), half);
            const float b2 = add_s(mul_s(b, 0.0f), half), a2 = add_s(mul_s(a, 0.0f), half);
            g.stf(out + 0x10u, b2);
            g.stf(out + 8u, a2);
            ctx->f[0] = b2;
        }
    }
    ctx->f[22] = ldf(sp + 0xE0u);
    ctx->f[21] = ldf(sp + 0xD8u);
    ctx->f[20] = ldf(sp + 0xD0u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_002e27d8

// ===== 0x2E2D00 Send708248 (was 002e2d00_Send708248.cpp) =====
// 0x2E2D00 Send708248 (a, b, c): returns 0x2D9FD0(0x708248, 0, a, 0, b, c) (t0 = b, t1 = c)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e2d00 {
PS2X_DECOMP(0x2E2D00, Send708248, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    setReg(ctx, 9, c);
    setReg(ctx, 8, b);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D9FD0u, {0x708248u, 0u, a, 0u})), retVoid(ctx));
}
} // namespace fn_002e2d00

// ===== 0x2E2D38 Process708248 (was 002e2d38_Process708248.cpp) =====
// 0x2E2D38 Process708248 (): when the word at gp-0x73C0 is set it first calls 0x2E89C8 (an init); if that returns 0 this returns 0,
// else the word is cleared. Then returns 0x2E37C0(0x708248)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e2d38 {
PS2X_DECOMP(0x2E2D38, Process708248, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t flag = reg(ctx, 28) - 0x73C0;
    if (g.ld32(flag) != 0)
    {
        if (jal(rdram, ctx, runtime, 0x2E89C8u) == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(flag, 0);
    }
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2E37C0u, {0x708248u})), retVoid(ctx));
}
} // namespace fn_002e2d38
