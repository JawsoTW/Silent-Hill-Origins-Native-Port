// IOP module rwa, part 2 of 7 (75 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   05224_CoreSuspend
//   05258_CoreResume
//   052A4_SetMinWorkSize
//   052D4_FormatAlignment
//   053FC_FileExtension
//   05450_HandlesOpen
//   054C8_HandlesClose
//   0552C_HandleCreate
//   05744_HandleAlloc
//   05790_HandleFree
//   057C8_HandleRelease
//   05930_PutSwapped
//   059F4_MulTo64
//   05AC0_LowestSetBit
//   05AFC_MemAlloc
//   05B10_MemAllocAligned
//   05B64_MemFreeAligned
//   05B74_MemFree
//   05B88_SchedulerOpen
//   05C54_SchedulerSpace
//   05C60_SchedulerClose
//   05CB4_ObjectCreate
//   06044_ObjectAllocate
//   060A8_ObjectSize
//   0615C_ObjectInit
//   06318_ObjectDestroy
//   06428_ObjectSuspend
//   064E8_ObjectResume
//   065A8_ObjectDisconnectPort
//   0675C_ObjectDisconnectAll
//   067FC_MainScheduler
//   0680C_PortFree
//   06850_PortsOpen
//   068C8_PortsClose
//   06940_PortConnect
//   06C60_PortRelease
//   06CD8_PortAccepts
//   06E80_PortSetEntries
//   07044_IdentitySetGuidName
//   07084_PortCreate
//   07148_PortDestroy
//   07264_PortFind
//   072F0_TypeCreate
//   07534_TypeFreeRecord
//   0756C_TypeFreeValues
//   07674_TypeCreateDerived
//   0772C_TypeDestroy
//   078B0_TypesOpen
//   07A10_TypesClose
//   07AB0_TypeRefResolve
//   07B08_TypesRegister
//   07D84_RegisterBuiltinTypes
//   07DAC_ListInit
//   07DC0_ListInit2
//   07DD4_ListAddHead
//   07E18_ListRemove
//   07E70_ListFindByGuid
//   07EEC_ListFindById
//   07F30_ListGetAt
//   07F9C_GuidCompare
//   07FC8_GuidPoolOpen
//   08028_GuidPoolClose
//   08054_IdentitySetName
//   0809C_IdentitySetGuid
//   080E4_IdentityRelease
//   08114_IdentityFreeName
//   08174_IdentityFreeGuid
//   081D4_IdentityInit
//   081E8_GuidCopy
//   0828C_NameCompare
//   0836C_FormatBlockSize
//   084E0_FormatFromDesc
//   08584_FormatMatchesDesc
//   08650_FormatSize
//   08688_FormatSerialise

// ===== 05224_CoreSuspend (was 05224_CoreSuspend.cpp) =====
// rwa 0x5224 CoreSuspend(): marks the core suspended and suspends the main scheduler (0x6428 on 0x67FC's object).
// Returns that call's result.
#include "rwa.h"
namespace fn_rwa_05224_CoreSuspend {
using namespace rwa;

static constexpr uint32_t MainScheduler = 0x67FC, SchedulerSuspend = 0x6428;

IOP_DECOMP(rwa, 0x5224, CoreSuspend)
{
    frame(c, 0x18);
    st32(c, mod(c, g_coreSuspended), 1);
    ret(c, call(c, mod(c, SchedulerSuspend), call(c, mod(c, MainScheduler)), 0));
}
} // namespace fn_rwa_05224_CoreSuspend

// ===== 05258_CoreResume (was 05258_CoreResume.cpp) =====
// rwa 0x5258 CoreResume(): resumes the main scheduler (0x64E8 on 0x67FC's object), clears the suspended mark and
// counts the resume. Returns nothing.
#include "rwa.h"
namespace fn_rwa_05258_CoreResume {
using namespace rwa;

static constexpr uint32_t MainScheduler = 0x67FC, SchedulerResume = 0x64E8;

IOP_DECOMP(rwa, 0x5258, CoreResume)
{
    frame(c, 0x18);
    call(c, mod(c, SchedulerResume), call(c, mod(c, MainScheduler)), 0);
    st32(c, mod(c, g_coreSuspended), 0);
    st32(c, mod(c, g_coreSuspends), ld32(c, mod(c, g_coreSuspends)) + 1);
}
} // namespace fn_rwa_05258_CoreResume

// ===== 052A4_SetMinWorkSize (was 052A4_SetMinWorkSize.cpp) =====
// rwa 0x52A4 SetMinWorkSize(size): g_minWorkSize = size, at least 16. Returns the value stored.
#include "rwa.h"
namespace fn_rwa_052A4_SetMinWorkSize {
using namespace rwa;

IOP_DECOMP(rwa, 0x52A4, SetMinWorkSize)
{
    const uint32_t size = arg(c, 0) < 16 ? 16 : arg(c, 0);
    st32(c, mod(c, g_minWorkSize), size);
    ret(c, size);
}
} // namespace fn_rwa_052A4_SetMinWorkSize

// ===== 052D4_FormatAlignment (was 052D4_FormatAlignment.cpp) =====
// rwa 0x52D4 FormatAlignment(format): the alignment that goes with a single format bit (low 16 bits of format):
// 1,2 -> 1; 4,8 -> 2; 0x10,0x20 -> 4; 0x40,0x80 -> 8; 0x100,0x200 -> 16; 0x400-0x2000 -> 4; anything else 0.
#include "rwa.h"
namespace fn_rwa_052D4_FormatAlignment {
using namespace rwa;

IOP_DECOMP(rwa, 0x52D4, FormatAlignment)
{
    switch (arg(c, 0) & 0xFFFF)
    {
    case 0x1: case 0x2: ret(c, 1); break;
    case 0x4: case 0x8: ret(c, 2); break;
    case 0x10: case 0x20: ret(c, 4); break;
    case 0x40: case 0x80: ret(c, 8); break;
    case 0x100: case 0x200: ret(c, 16); break;
    case 0x400: case 0x800: case 0x1000: case 0x2000: ret(c, 4); break;
    default: ret(c, 0); break;
    }
}
} // namespace fn_rwa_052D4_FormatAlignment

// ===== 053FC_FileExtension (was 053FC_FileExtension.cpp) =====
// rwa 0x53FC FileExtension(path): the text after the last '.' of path, or path itself when the only place a '.'
// could be is its first character. Quirk kept: for an empty path the search starts at the terminating zero and
// goes on backwards past the start of the string until it meets a '.'.
#include "rwa.h"
namespace fn_rwa_053FC_FileExtension {
using namespace rwa;

IOP_DECOMP(rwa, 0x53FC, FileExtension)
{
    const uint32_t path = arg(c, 0);
    uint32_t p = path;
    while (lds8(c, p) != 0)
        ++p;
    while (lds8(c, p) != '.')
    {
        --p;
        if (p == path)
        {
            ret(c, path);
            return;
        }
    }
    ret(c, p + 1);
}
} // namespace fn_rwa_053FC_FileExtension

// ===== 05450_HandlesOpen (was 05450_HandlesOpen.cpp) =====
// rwa 0x5450 HandlesOpen(): an empty g_allHandles and g_handles, the FreeList of 0x18-byte Handles (64 per block,
// 64-byte aligned). Returns 1, or 0 on failure (also left in g_handlesOpen).
#include "rwa.h"
namespace fn_rwa_05450_HandlesOpen {
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650;

IOP_DECOMP(rwa, 0x5450, HandlesOpen)
{
    frame(c, 0x20);
    st32(c, mod(c, g_allHandles + link::next), mod(c, g_allHandles));
    st32(c, mod(c, g_allHandles + link::prev), mod(c, g_allHandles));
    const uint32_t ok = call(c, mod(c, FreeListCreate), handle::size, 0x40, 0x40, 0, mod(c, g_handles), 0x4080B) != 0;
    st32(c, mod(c, g_handlesOpen), ok);
    ret(c, ok);
}
} // namespace fn_rwa_05450_HandlesOpen

// ===== 054C8_HandlesClose (was 054C8_HandlesClose.cpp) =====
// rwa 0x54C8 HandlesClose(): releases every live Handle (HandleRelease) and destroys g_handles. Returns nothing.
#include "rwa.h"
namespace fn_rwa_054C8_HandlesClose {
using namespace rwa;

static constexpr uint32_t HandleRelease = 0x57C8, FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x54C8, HandlesClose)
{
    frame(c, 0x18);
    const uint32_t head = mod(c, g_allHandles);
    for (uint32_t lk = ld32(c, head); lk != head; lk = ld32(c, head))
        call(c, mod(c, HandleRelease), lk - handle::link, 0);
    c.v0 = head; // the loop's compare leaves the list head in v0, and FreeListDestroy hands it back
    call(c, mod(c, FreeListDestroy), mod(c, g_handles));
    st32(c, mod(c, g_handlesOpen), 0);
}
} // namespace fn_rwa_054C8_HandlesClose

// ===== 0552C_HandleCreate (was 0552C_HandleCreate.cpp) =====
// rwa 0x552C Handle *HandleCreate(Class *cls, Handle *parent, void *settings, Port *port, HandleDesc *desc):
// makes an object of cls under parent's object (ObjectCreate), wraps it in a Handle and links the Handle at the
// head of g_allHandles. desc: { flags, allocFn, allocParam, port args x2, Handle space }.
// When port is 0 the class's default port (cls->ports[0], class +0x4C) is used; with a port a connection is
// made too (PortConnect) and kept in handle->extra. Returns the Handle, or 0 if any step fails (undoing the earlier
// ones). Without a desc a local one is used: { flags 2, everything else 0 }; a given desc gets flags |= 2, & 7.
#include "rwa.h"
namespace fn_rwa_0552C_HandleCreate {
using namespace rwa;

static constexpr uint32_t HandleAlloc = 0x5744, HandleFree = 0x5790, ObjectCreate = 0x5CB4, ObjectDestroy = 0x6318,
                          PortConnect = 0x6940;

IOP_DECOMP(rwa, 0x552C, HandleCreate)
{
    const uint32_t cls = arg(c, 0), parentHandle = arg(c, 1), settings = arg(c, 2), descArg = arg(c, 4);
    uint32_t port = arg(c, 3);
    const uint32_t f = frame(c, 0x50);

    uint32_t desc = descArg;
    if (desc != 0)
    {
        st32(c, desc, ld32(c, desc) | 2);
        st32(c, desc, ld32(c, desc) & 7);
    }
    else
    {
        desc = f + 0x38;
        st32(c, desc + 0x10, 0);
        st32(c, desc + 0x0C, 0);
        st32(c, desc + 0x08, 0);
        st32(c, desc + 0x04, 0);
        st32(c, desc + 0x14, 0);
        st32(c, desc + 0x00, 2);
    }
    const uint32_t parent = parentHandle != 0 ? ld32(c, parentHandle + handle::object) : 0;

    const uint32_t h = call(c, mod(c, HandleAlloc), desc);
    if (h == 0)
    {
        ret(c, 0);
        return;
    }

    const uint32_t obj = call(c, mod(c, ObjectCreate), cls, parent, ld32(c, desc), settings, ld32(c, desc + 4), ld32(c, desc + 8));
    st32(c, h + handle::object, obj);
    if (obj == 0)
    {
        call(c, mod(c, HandleFree), h);
        ret(c, 0);
        return;
    }

    st32(c, h + handle::extra, 0);
    st32(c, h + handle::refs, 0);
    if (port == 0)
        port = ld32(c, ld32(c, ld32(c, obj) + rwclass::ports));
    if (port != 0)
    {
        const uint32_t conn =
            call(c, mod(c, PortConnect), port, ld32(c, obj), ld32(c, desc + 0xC), ld32(c, desc + 0x10));
        st32(c, h + handle::extra, conn);
        if (conn == 0)
        {
            call(c, mod(c, ObjectDestroy), ld32(c, h + handle::object), 0, 0);
            call(c, mod(c, HandleFree), h);
            ret(c, 0);
            return;
        }
    }

    const uint32_t refs = ObjectRefs(c, ld32(c, h + handle::object));
    st32(c, refs, ld32(c, refs) + 1);

    // link at the head of g_allHandles
    const uint32_t head = mod(c, g_allHandles), lk = h + handle::link;
    st32(c, lk + link::prev, 0);
    st32(c, lk + link::next, 0);
    st32(c, lk + link::next, ld32(c, head));
    st32(c, lk + link::prev, head);
    st32(c, ld32(c, head) + link::prev, lk);
    st32(c, head, lk);
    ret(c, h);
}
} // namespace fn_rwa_0552C_HandleCreate

// ===== 05744_HandleAlloc (was 05744_HandleAlloc.cpp) =====
// rwa 0x5744 HandleAlloc(const HandleDesc *desc): desc's own Handle space when it gives one (flags = 1: not to be
// freed), else a Handle from g_handles (flags = 0). Quirk kept: a failed FreeListAlloc still writes the flags, at
// address 0x10.
#include "rwa.h"
namespace fn_rwa_05744_HandleAlloc {
using namespace rwa;

static constexpr uint32_t FreeListAlloc = 0x3970;

IOP_DECOMP(rwa, 0x5744, HandleAlloc)
{
    const uint32_t desc = arg(c, 0);
    frame(c, 0x18);
    const uint32_t space = ld32(c, desc + 0x14);
    if (space != 0)
    {
        st32(c, space + handle::flags, 1);
        ret(c, space);
        return;
    }
    const uint32_t h = call(c, mod(c, FreeListAlloc), mod(c, g_handles), 0x3080B);
    st32(c, h + handle::flags, 0);
    ret(c, h);
}
} // namespace fn_rwa_05744_HandleAlloc

// ===== 05790_HandleFree (was 05790_HandleFree.cpp) =====
// rwa 0x5790 HandleFree(Handle *h): gives h back to g_handles unless it lives in the caller's space (flags bit 0).
// Returns nothing.
#include "rwa.h"
namespace fn_rwa_05790_HandleFree {
using namespace rwa;

static constexpr uint32_t FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x5790, HandleFree)
{
    const uint32_t h = arg(c, 0);
    frame(c, 0x18);
    if ((ld32(c, h + handle::flags) & 1) == 0)
        call(c, mod(c, FreeListFree), mod(c, g_handles), h);
}
} // namespace fn_rwa_05790_HandleFree

// ===== 057C8_HandleRelease (was 057C8_HandleRelease.cpp) =====
// rwa 0x57C8 HandleRelease(Handle *h, ReleaseInfo *out): drops one reference. A Handle with extra references
// (h->refs) just loses one. Otherwise: the port connection is released (PortRelease; when it returns 1 the
// connection goes in out->conn), the object's reference count is decremented and the object destroyed at zero
// (unless the Handle has flag 2) with out's first two words, the Handle is unlinked from g_allHandles and freed
// (unless flag 1: the caller's own space), and out->handle = h. out may be 0 (a zeroed local is used).
#include "rwa.h"
namespace fn_rwa_057C8_HandleRelease {
using namespace rwa;

static constexpr uint32_t PortRelease = 0x6C60, ObjectDestroy = 0x6318, FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x57C8, HandleRelease)
{
    const uint32_t h = arg(c, 0);
    uint32_t out = arg(c, 1);
    const uint32_t f = frame(c, 0x30);
    for (uint32_t i = 0; i < 16; ++i)
        st8(c, f + 0x20 + i, 0);
    if (out == 0)
        out = f + 0x20;

    const uint32_t refs = ld32(c, h + handle::refs);
    if (refs != 0)
    {
        st32(c, h + handle::refs, refs - 1);
        return;
    }

    const uint32_t conn = ld32(c, h + handle::extra);
    if (conn != 0 && call(c, mod(c, PortRelease), conn) == 1)
        st32(c, out + 0xC, ld32(c, h + handle::extra));

    const uint32_t obj = ld32(c, h + handle::object);
    const uint32_t count = ObjectRefs(c, obj);
    st32(c, count, ld32(c, count) - 1);
    if (ld32(c, count) == 0 && (ld32(c, h + handle::flags) & 2) == 0)
        call(c, mod(c, ObjectDestroy), obj, ld32(c, out), ld32(c, out + 4));

    const uint32_t next = ld32(c, h + handle::link + link::next), prev = ld32(c, h + handle::link + link::prev);
    st32(c, prev + link::next, next);
    st32(c, next + link::prev, prev);
    if ((ld32(c, h + handle::flags) & 1) == 0)
        call(c, mod(c, FreeListFree), mod(c, g_handles), h);
    st32(c, out + 8, h);
}
} // namespace fn_rwa_057C8_HandleRelease

// ===== 05930_PutSwapped (was 05930_PutSwapped.cpp) =====
// rwa 0x5930 PutSwapped(uint8_t **cursor, const void *src, size): writes the 1, 2 or 4 byte value at src to
// *cursor byte-swapped and moves *cursor past it. Other sizes do nothing. Returns nothing.
#include "rwa.h"
namespace fn_rwa_05930_PutSwapped {
using namespace rwa;

IOP_DECOMP(rwa, 0x5930, PutSwapped)
{
    const uint32_t cursor = arg(c, 0), src = arg(c, 1), size = arg(c, 2);
    const uint32_t out = ld32(c, cursor);
    if (size == 1)
    {
        st8(c, out, ld8(c, src));
        st32(c, cursor, out + 1);
    }
    else if (size == 2)
    {
        const uint32_t v = ld16(c, src);
        st16(c, out, ((v & 0xFF) << 8) | ((v & 0xFF00) >> 8));
        st32(c, cursor, out + 2);
    }
    else if (size == 4)
    {
        const uint32_t v = ld32(c, src);
        st32(c, out, (v >> 24) | ((v & 0xFF0000) >> 8) | ((v & 0xFF00) << 8) | (v << 24));
        st32(c, cursor, out + 4);
    }
}
} // namespace fn_rwa_05930_PutSwapped

// ===== 059F4_MulTo64 (was 059F4_MulTo64.cpp) =====
// rwa 0x59F4 MulTo64(uint32_t a, uint32_t b, uint32_t *hi, uint32_t *lo): the 64-bit product a * b by shift and
// add, keeping 31-bit halves (the R3000 has no add-with-carry): b and the running sum are each held as
// high * 2^31 + low.
#include "rwa.h"
namespace fn_rwa_059F4_MulTo64 {
using namespace rwa;

IOP_DECOMP(rwa, 0x59F4, MulTo64)
{
    uint32_t a = arg(c, 0), b = arg(c, 1);
    uint32_t sumLow = 0, sumHigh = 0, bHigh = 0;
    // one bit of a: b moves its top bit into bHigh, then is added in when the bit is set
    auto step = [&]() {
        bHigh <<= 1;
        if (b & 0x80000000u)
        {
            bHigh |= 1;
            b &= 0x7FFFFFFFu;
        }
        if (a & 1)
        {
            sumLow += b;
            sumHigh += bHigh;
            if (sumLow & 0x80000000u)
            {
                sumLow &= 0x7FFFFFFFu;
                sumHigh += 1;
            }
        }
    };
    while (a & ~1u)
    {
        step();
        a >>= 1;
        b <<= 1;
    }
    step();
    sumLow |= sumHigh << 31;
    st32(c, arg(c, 2), sumHigh >> 1);
    st32(c, arg(c, 3), sumLow);
}
} // namespace fn_rwa_059F4_MulTo64

// ===== 05AC0_LowestSetBit (was 05AC0_LowestSetBit.cpp) =====
// rwa 0x5AC0 LowestSetBit(mask): index of the lowest set bit of mask, 32 when none is set.
#include "rwa.h"
namespace fn_rwa_05AC0_LowestSetBit {
using namespace rwa;

IOP_DECOMP(rwa, 0x5AC0, LowestSetBit)
{
    const uint32_t mask = arg(c, 0);
    uint32_t bit = 0;
    while (bit < 32 && (mask & (1u << bit)) == 0)
        ++bit;
    ret(c, bit);
}
} // namespace fn_rwa_05AC0_LowestSetBit

// ===== 05AFC_MemAlloc (was 05AFC_MemAlloc.cpp) =====
// rwa 0x5AFC MemAlloc(size, hint): allocates through g_allocHook (a tail call: whatever the hook returns).
#include "rwa.h"
namespace fn_rwa_05AFC_MemAlloc {
using namespace rwa;

IOP_DECOMP(rwa, 0x5AFC, MemAlloc)
{
    const uint32_t hook = ld32(c, mod(c, g_allocHook));
    c.v0 = hook; // jr v0
    ret(c, call(c, hook, arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_05AFC_MemAlloc

// ===== 05B10_MemAllocAligned (was 05B10_MemAllocAligned.cpp) =====
// rwa 0x5B10 MemAllocAligned(size, hint): allocates size + 64 bytes through g_allocHook and returns the first
// 64-byte aligned address inside it at least 1 byte in, with the real block pointer stored just before it (for
// MemFreeAligned). 0 when the allocation failed.
#include "rwa.h"
namespace fn_rwa_05B10_MemAllocAligned {
using namespace rwa;

IOP_DECOMP(rwa, 0x5B10, MemAllocAligned)
{
    frame(c, 0x18);
    const uint32_t hook = ld32(c, mod(c, g_allocHook));
    c.v0 = hook; // jalr v0
    const uint32_t block = call(c, hook, arg(c, 0) + 0x40, arg(c, 1), arg(c, 2), arg(c, 3));
    if (block == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t aligned = (block + 0x40) & ~0x3Fu;
    st32(c, aligned - 4, block);
    ret(c, aligned);
}
} // namespace fn_rwa_05B10_MemAllocAligned

// ===== 05B64_MemFreeAligned (was 05B64_MemFreeAligned.cpp) =====
// rwa 0x5B64 MemFreeAligned(block): frees a MemAllocAligned block through the real pointer stored before it (a
// tail call to MemFree).
#include "rwa.h"
namespace fn_rwa_05B64_MemFreeAligned {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x5B64, MemFreeAligned)
{
    ret(c, call(c, mod(c, MemFree), ld32(c, arg(c, 0) - 4), arg(c, 1), arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_05B64_MemFreeAligned

// ===== 05B74_MemFree (was 05B74_MemFree.cpp) =====
// rwa 0x5B74 MemFree(block): frees through g_freeHook (a tail call).
#include "rwa.h"
namespace fn_rwa_05B74_MemFree {
using namespace rwa;

IOP_DECOMP(rwa, 0x5B74, MemFree)
{
    const uint32_t hook = ld32(c, mod(c, g_freeHook));
    c.v0 = hook; // jr v0
    ret(c, call(c, hook, arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_05B74_MemFree

// ===== 05B88_SchedulerOpen (was 05B88_SchedulerOpen.cpp) =====
// rwa 0x5B88 int SchedulerOpen(): empties g_objects, makes the scheduler's node FreeList (0x1C-byte nodes, 16
// per block, 64-aligned) and the main scheduler object (class g_rootClass, made in g_schedulerSpace through
// SchedulerSpace). Returns 1, or 0 with nothing left open.
#include "rwa.h"
namespace fn_rwa_05B88_SchedulerOpen {
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650, FreeListDestroy = 0x38B0, ObjectCreate = 0x5CB4,
                          SchedulerSpace = 0x5C54;

IOP_DECOMP(rwa, 0x5B88, SchedulerOpen)
{
    frame(c, 0x20);
    st32(c, mod(c, g_schedulerClosing), 0);
    st32(c, mod(c, g_objects), mod(c, g_objects));
    st32(c, mod(c, g_objects) + 4, mod(c, g_objects));
    if (call(c, mod(c, FreeListCreate), 0x1C, 0x10, 0x40, 0, mod(c, g_schedulerNodes), 0x4080B) != 0)
    {
        st32(c, mod(c, g_schedulerOpen), 1);
        const uint32_t s = call(c, mod(c, ObjectCreate), ld32(c, mod(c, g_rootClass)), 0, 0, 0, mod(c, SchedulerSpace), 0);
        st32(c, mod(c, g_mainScheduler), s);
        if (s != 0)
        {
            ret(c, 1);
            return;
        }
        call(c, mod(c, FreeListDestroy), mod(c, g_schedulerNodes));
    }
    st32(c, mod(c, g_schedulerOpen), 0);
    ret(c, 0);
}
} // namespace fn_rwa_05B88_SchedulerOpen

// ===== 05C54_SchedulerSpace (was 05C54_SchedulerSpace.cpp) =====
// rwa 0x5C54 void *SchedulerSpace(): the object allocator SchedulerOpen gives ObjectCreate: always the static
// g_schedulerSpace.
#include "rwa.h"
namespace fn_rwa_05C54_SchedulerSpace {
using namespace rwa;

IOP_DECOMP(rwa, 0x5C54, SchedulerSpace) { ret(c, mod(c, g_schedulerSpace)); }
} // namespace fn_rwa_05C54_SchedulerSpace

// ===== 05C60_SchedulerClose (was 05C60_SchedulerClose.cpp) =====
// rwa 0x5C60 SchedulerClose(): destroys the main scheduler object and the node FreeList.
#include "rwa.h"
namespace fn_rwa_05C60_SchedulerClose {
using namespace rwa;

static constexpr uint32_t ObjectDestroy = 0x6318, FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x5C60, SchedulerClose)
{
    frame(c, 0x18);
    st32(c, mod(c, g_schedulerClosing), 1);
    call(c, mod(c, ObjectDestroy), ld32(c, mod(c, g_mainScheduler)), 0, 0);
    st32(c, mod(c, g_mainScheduler), 0);
    call(c, mod(c, FreeListDestroy), mod(c, g_schedulerNodes));
    st32(c, mod(c, g_schedulerOpen), 0);
}
} // namespace fn_rwa_05C60_SchedulerClose

// ===== 05CB4_ObjectCreate (was 05CB4_ObjectCreate.cpp) =====
// rwa 0x5CB4 Object *ObjectCreate(Class *cls, Object *parent, flags, void *settings, allocFn, allocParam):
// makes an object of cls under parent (the main scheduler when 0) and returns it, or 0.
//  - Once the main scheduler exists, cls must be one of the classes allowed under the parent's class.
//  - Without settings the class's defaults are used: filled into a 0x200-byte local (or a MemAlloc'd buffer when
//    the class's settings are bigger), or none when the class has no defaults function.
//  - The memory comes from allocFn(cls, allocParam, settings, size) when given (flag 0x20), else from the
//    class (ObjectAllocate). Classes with the special GUID s_objectGuid get room to align the object to the
//    class's data alignment; the allocation address is then kept just before the object (flag 8) or, when there
//    are fewer than 4 bytes of room, just after it (flag 0x10).
//  - The class's init(obj, parent, settings, allocFn, allocParam) may refuse; the object is then freed again.
// The flags are kept in the caller's a2 home slot (sp+8 at entry), as the original does.
#include "rwa.h"
namespace fn_rwa_05CB4_ObjectCreate {
using namespace rwa;

static constexpr uint32_t MainScheduler = 0x67FC, ClassAllowsChild = 0x4830, MemAlloc = 0x5AFC, MemFree = 0x5B74,
                          ObjectSize = 0x60A8, ObjectAllocate = 0x6044, ObjectInit = 0x615C, ObjectFree = 0x46C8,
                          GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x5CB4, ObjectCreate)
{
    const uint32_t klass = arg(c, 0), allocFn = arg(c, 4), allocParam = arg(c, 5);
    uint32_t parent = arg(c, 1), settings = arg(c, 3);
    const uint32_t flagsAt = c.sp + 8;
    st32(c, flagsAt, arg(c, 2) & 7);
    const uint32_t f = frame(c, 0x250);
    const uint32_t localSettings = f + 0x4C, guid = f + 0x3C, dataOffset = f + 0x24C;

    if (ld32(c, mod(c, g_mainScheduler)) != 0)
    {
        if (parent == 0)
            parent = call(c, mod(c, MainScheduler));
        if (call(c, mod(c, ClassAllowsChild), ld32(c, parent + rwobj::cls), klass) == 0)
        {
            ret(c, 0);
            return;
        }
    }

    uint32_t heapSettings = 0;
    if (settings == 0)
    {
        const uint32_t size = ld16(c, klass + rwclass::settingsSize);
        settings = localSettings;
        if (size > 0x200)
        {
            heapSettings = call(c, mod(c, MemAlloc), size, 0x1080B);
            if (heapSettings == 0)
            {
                ret(c, 0);
                return;
            }
            settings = heapSettings;
        }
        const uint32_t defaults = ld32(c, klass + rwclass::defaults);
        if (defaults != 0)
            call(c, defaults, 0, settings);
        else
            settings = 0;
    }

    uint32_t size = call(c, mod(c, ObjectSize), klass, ld32(c, flagsAt), dataOffset);
    for (uint32_t i = 0; i < 16; i += 4)
        st32(c, guid + i, ld32(c, mod(c, s_objectGuid) + i));
    uint32_t align = 0;
    if (call(c, mod(c, GuidCompare), guid, ld32(c, klass + rwclass::guid)) == 0)
    {
        align = rwclass::dataAlign(ld32(c, klass + rwclass::layout));
        size += align;
    }

    uint32_t o = 0;
    if (allocFn != 0)
    {
        o = call(c, allocFn, klass, allocParam, settings, size);
        if (o != 0)
            st32(c, flagsAt, ld32(c, flagsAt) | 0x20);
    }
    if (o == 0)
        o = call(c, mod(c, ObjectAllocate), klass, flagsAt, settings, size);

    if (align != 0 && (o & (align - 1)) != 0)
    {
        const uint32_t aligned = (o + align - 1) & ~(align - 1);
        if (aligned - o >= 4)
        {
            st32(c, aligned - 4, o);
            st32(c, flagsAt, ld32(c, flagsAt) | 8);
        }
        else
        {
            st32(c, aligned + size, o);
            st32(c, flagsAt, ld32(c, flagsAt) | 0x10);
        }
        o = aligned;
    }
    if (o == 0)
    {
        if (heapSettings != 0)
            call(c, mod(c, MemFree), heapSettings);
        ret(c, 0);
        return;
    }

    st32(c, o + rwobj::parent, parent);
    call(c, mod(c, ObjectInit), o, klass, ld32(c, flagsAt), ld32(c, dataOffset));
    if (ld32(c, mod(c, g_mainScheduler)) != 0)
    {
        // at the head of the parent's children
        const uint32_t head = parent + rwobj::children, lk = o + rwobj::childLink;
        st32(c, lk + link::next, ld32(c, head));
        st32(c, lk + link::prev, head);
        st32(c, ld32(c, head) + link::prev, lk);
        st32(c, head, lk);
    }

    const uint32_t init = ld32(c, ld32(c, o + rwobj::cls) + rwclass::init);
    if (init != 0 && call(c, init, o, parent, settings, allocFn, allocParam) == 0)
    {
        if (heapSettings != 0)
            call(c, mod(c, MemFree), heapSettings);
        if (ld32(c, mod(c, g_mainScheduler)) != 0)
        {
            const uint32_t next = ld32(c, o + rwobj::childLink + link::next);
            const uint32_t prev = ld32(c, o + rwobj::childLink + link::prev);
            st32(c, prev + link::next, next);
            st32(c, next + link::prev, prev);
        }
        call(c, mod(c, ObjectFree), o, 0, 0);
        ret(c, 0);
        return;
    }

    if (heapSettings != 0)
        call(c, mod(c, MemFree), heapSettings);
    // at the head of g_objects
    const uint32_t head = mod(c, g_objects), lk = o + rwobj::link;
    st32(c, lk + link::next, ld32(c, head));
    st32(c, lk + link::prev, head);
    st32(c, ld32(c, head) + link::prev, lk);
    st32(c, head, lk);
    ret(c, o);
}
} // namespace fn_rwa_05CB4_ObjectCreate

// ===== 06044_ObjectAllocate (was 06044_ObjectAllocate.cpp) =====
// rwa 0x6044 void *ObjectAllocate(Class *cls, const uint32_t *flags, void *settings, uint32_t size): memory for
// an object from its class (ClassAlloc), making the class's pool first when it has none yet (ClassPoolOpen; a
// FreeList when the object is pooled, flag 4). Returns 0 when the pool can't be made.
#include "rwa.h"
namespace fn_rwa_06044_ObjectAllocate {
using namespace rwa;

static constexpr uint32_t ClassPoolOpen = 0x4550, ClassAlloc = 0x4654;

IOP_DECOMP(rwa, 0x6044, ObjectAllocate)
{
    const uint32_t klass = arg(c, 0), flags = ld32(c, arg(c, 1)), size = arg(c, 3);
    frame(c, 0x20);
    if (ld32(c, klass + rwclass::pool) == 0 && call(c, mod(c, ClassPoolOpen), klass, size, (flags & 4) != 0) == 0)
    {
        ret(c, 0);
        return;
    }
    ret(c, call(c, mod(c, ClassAlloc), klass, size));
}
} // namespace fn_rwa_06044_ObjectAllocate

// ===== 060A8_ObjectSize (was 060A8_ObjectSize.cpp) =====
// rwa 0x60A8 uint32_t ObjectSize(const Class *cls, flags, uint32_t *dataOffset): the bytes an object of cls
// takes: the 0x28-byte header, the class's data block (aligned to its alignment; *dataOffset = where it starts,
// or 0 without data), 4 for its own reference count (flag 2), and with ports (flag 1) 8 plus 12 per input and 8
// per output. dataOffset may be 0 (a local is used).
#include "rwa.h"
namespace fn_rwa_060A8_ObjectSize {
using namespace rwa;

IOP_DECOMP(rwa, 0x60A8, ObjectSize)
{
    const uint32_t klass = arg(c, 0), flags = arg(c, 1);
    uint32_t out = arg(c, 2);
    const uint32_t f = frame(c, 0x8);
    if (out == 0)
        out = f + 4;

    const uint32_t layout = ld32(c, klass + rwclass::layout);
    uint32_t size;
    if (rwclass::dataSize(layout) != 0)
    {
        const uint32_t mask = rwclass::dataAlign(layout) - 1;
        st32(c, out, (0x28 + mask) & ~mask);
        size = ld32(c, out) + rwclass::dataSize(ld32(c, klass + rwclass::layout));
    }
    else
    {
        st32(c, out, 0);
        size = 0x28;
    }
    if (flags & 2)
        size += 4;
    if (flags & 1)
    {
        const uint32_t ports = ld32(c, klass + rwclass::ports);
        size += 8 + 12 * ld16(c, ports + 0xC) + 8 * ld16(c, ports + 0xE);
    }
    ret(c, size);
}
} // namespace fn_rwa_060A8_ObjectSize

// ===== 0615C_ObjectInit (was 0615C_ObjectInit.cpp) =====
// rwa 0x615C ObjectInit(Object *o, Class *cls, flags, uint32_t dataOffset): fills in a new object's header:
// class, flags, data block (o + dataOffset: never 0, even for a class without data), empty child list. With
// ports (flag 1) the port tables after the data (and after the own reference count, flag 2) are set up: two
// pointers, then each input an empty list plus a self pointer (12 bytes), each output an empty list (8 bytes).
// With flag 2 the reference count is zeroed.
#include "rwa.h"
namespace fn_rwa_0615C_ObjectInit {
using namespace rwa;

IOP_DECOMP(rwa, 0x615C, ObjectInit)
{
    const uint32_t o = arg(c, 0), klass = arg(c, 1);
    st32(c, o + rwobj::cls, klass);
    st32(c, o + rwobj::flags, arg(c, 2));
    st32(c, o + rwobj::data, o + arg(c, 3));

    const uint32_t flags = ld32(c, o + rwobj::flags);
    if (flags & 1)
    {
        const uint32_t data = ld32(c, o + rwobj::data);
        uint32_t tables;
        if (data != 0)
            tables = data + rwclass::dataSize(ld32(c, ld32(c, o + rwobj::cls) + rwclass::layout)) + ((flags & 2) ? 4 : 0);
        else
            tables = (flags & 2) ? o + 0x2C : o + 0x28;
        st32(c, tables, tables + 8);
        st32(c, tables + 4, ld32(c, tables) + 12 * ld16(c, ld32(c, klass + rwclass::ports) + 0xC));

        const uint32_t inputs = ld32(c, tables), inCount = ld16(c, ld32(c, klass + rwclass::ports) + 0xC);
        for (uint32_t i = 0; i < inCount; i = (i + 1) & 0xFFFF)
        {
            const uint32_t e = inputs + 12 * i;
            st32(c, e, e);
            st32(c, e + 4, e);
            st32(c, e + 8, ld32(c, e));
        }
        const uint32_t outputs = ld32(c, tables + 4), outCount = ld16(c, ld32(c, klass + rwclass::ports) + 0xE);
        for (uint32_t i = 0; i < outCount; i = (i + 1) & 0xFFFF)
        {
            const uint32_t e = outputs + 8 * i;
            st32(c, e, e);
            st32(c, e + 4, e);
        }
    }
    if (ld32(c, o + rwobj::flags) & 2)
        st32(c, ObjectRefs(c, o), 0);
    st32(c, o + rwobj::children, o + rwobj::children);
    st32(c, o + rwobj::children + 4, o + rwobj::children);
    st32(c, o + rwobj::childLink + 4, 0);
    st32(c, o + rwobj::childLink, 0);
}
} // namespace fn_rwa_0615C_ObjectInit

// ===== 06318_ObjectDestroy (was 06318_ObjectDestroy.cpp) =====
// rwa 0x6318 ObjectDestroy(Object *o, freeFn, param): the class's destroy(o, freeFn, param) first, then the
// object is taken out of its parent's children, its own children are cut loose (unlinked, not destroyed), its
// port connections are dropped (inputs, then outputs), it leaves g_objects and its memory is freed
// (ObjectFree(o, freeFn, param)).
#include "rwa.h"
namespace fn_rwa_06318_ObjectDestroy {
using namespace rwa;

static constexpr uint32_t ObjectDisconnectAll = 0x675C, ObjectFree = 0x46C8;

IOP_DECOMP(rwa, 0x6318, ObjectDestroy)
{
    const uint32_t o = arg(c, 0), freeFn = arg(c, 1), param = arg(c, 2);
    frame(c, 0x20);
    const uint32_t destroy = ld32(c, ld32(c, o + rwobj::cls) + rwclass::destroy);
    if (destroy != 0)
        call(c, destroy, o, freeFn, param);

    const uint32_t lk = o + rwobj::childLink;
    if (ld32(c, lk + link::next) != 0)
    {
        st32(c, ld32(c, lk + link::prev) + link::next, ld32(c, lk + link::next));
        st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
        st32(c, lk + link::prev, 0);
        st32(c, lk + link::next, 0);
    }
    const uint32_t head = o + rwobj::children;
    for (uint32_t child = ld32(c, head); child != head;)
    {
        const uint32_t next = ld32(c, child + link::next);
        st32(c, ld32(c, child + link::prev) + link::next, next);
        st32(c, ld32(c, child + link::next) + link::prev, ld32(c, child + link::prev));
        child = next;
    }
    if (ld32(c, o + rwobj::flags) & 1)
    {
        call(c, mod(c, ObjectDisconnectAll), o, 1);
        call(c, mod(c, ObjectDisconnectAll), o, 2);
    }
    const uint32_t ol = o + rwobj::link;
    st32(c, ld32(c, ol + link::prev) + link::next, ld32(c, ol + link::next));
    st32(c, ld32(c, ol + link::next) + link::prev, ld32(c, ol + link::prev));
    call(c, mod(c, ObjectFree), o, freeFn, param);
}
} // namespace fn_rwa_06318_ObjectDestroy

// ===== 06428_ObjectSuspend (was 06428_ObjectSuspend.cpp) =====
// rwa 0x6428 int ObjectSuspend(Object *o, int childrenOnly): calls the class's suspend method of o (unless
// childrenOnly) and of each of its direct children, passing childrenOnly on. Returns o, or 0 when any of them
// returned 0.
#include "rwa.h"
namespace fn_rwa_06428_ObjectSuspend {
using namespace rwa;

IOP_DECOMP(rwa, 0x6428, ObjectSuspend)
{
    const uint32_t o = arg(c, 0), childrenOnly = arg(c, 1);
    frame(c, 0x20);
    uint32_t result = o;
    if (childrenOnly == 0)
    {
        const uint32_t m = ld32(c, ld32(c, o + rwobj::cls) + rwclass::suspend);
        if (m != 0 && call(c, m, o, childrenOnly) == 0)
            result = 0;
    }
    const uint32_t head = o + rwobj::children;
    for (uint32_t lk = ld32(c, head); lk != head;)
    {
        const uint32_t child = lk - rwobj::childLink;
        lk = ld32(c, lk);
        const uint32_t m = ld32(c, ld32(c, child + rwobj::cls) + rwclass::suspend);
        if (m != 0 && call(c, m, child, childrenOnly) == 0)
            result = 0;
    }
    ret(c, result);
}
} // namespace fn_rwa_06428_ObjectSuspend

// ===== 064E8_ObjectResume (was 064E8_ObjectResume.cpp) =====
// rwa 0x64E8 int ObjectResume(Object *o, int childrenOnly): calls the class's resume method of o (unless
// childrenOnly) and of each of its direct children, passing childrenOnly on. Returns o, or 0 when any of them
// returned 0.
#include "rwa.h"
namespace fn_rwa_064E8_ObjectResume {
using namespace rwa;

IOP_DECOMP(rwa, 0x64E8, ObjectResume)
{
    const uint32_t o = arg(c, 0), childrenOnly = arg(c, 1);
    frame(c, 0x20);
    uint32_t result = o;
    if (childrenOnly == 0)
    {
        const uint32_t m = ld32(c, ld32(c, o + rwobj::cls) + rwclass::resume);
        if (m != 0 && call(c, m, o, childrenOnly) == 0)
            result = 0;
    }
    const uint32_t head = o + rwobj::children;
    for (uint32_t lk = ld32(c, head); lk != head;)
    {
        const uint32_t child = lk - rwobj::childLink;
        lk = ld32(c, lk);
        const uint32_t m = ld32(c, ld32(c, child + rwobj::cls) + rwclass::resume);
        if (m != 0 && call(c, m, child, childrenOnly) == 0)
            result = 0;
    }
    ret(c, result);
}
} // namespace fn_rwa_064E8_ObjectResume

// ===== 065A8_ObjectDisconnectPort (was 065A8_ObjectDisconnectPort.cpp) =====
// rwa 0x65A8 Object *ObjectDisconnectPort(Object *o, uint32_t index, int kind): drops the connections of one
// of o's ports (kind 1: input index, else output index): each connection node is unlinked from both lists it is
// on and given back to g_schedulerNodes. Quirk kept: the walk stops at the list's last node instead of its head,
// so the last connection (or a lone one) stays. Returns o.
#include "rwa.h"
namespace fn_rwa_065A8_ObjectDisconnectPort {
using namespace rwa;

static constexpr uint32_t FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x65A8, ObjectDisconnectPort)
{
    const uint32_t o = arg(c, 0), index = arg(c, 1), kind = arg(c, 2);
    frame(c, 0x20);
    const uint32_t data = ld32(c, o + rwobj::data);
    const uint32_t own = (ld32(c, o + rwobj::flags) & 2) ? 4 : 0;
    const uint32_t tables = data != 0 ? data + rwclass::dataSize(ld32(c, ld32(c, o + rwobj::cls) + rwclass::layout)) + own
                                      : o + 0x28 + own;
    // a node is on an input's list by its +0x14 link and on an output's by its +0xC link
    const uint32_t port = kind == 1 ? ld32(c, tables) + 12 * index : ld32(c, tables + 4) + 8 * index;
    const uint32_t onList = kind == 1 ? 0x14 : 0xC;
    uint32_t lk = ld32(c, port + link::next);
    const uint32_t last = ld32(c, port + link::prev);
    while (lk != last)
    {
        const uint32_t node = lk - onList;
        lk = ld32(c, lk);
        st32(c, ld32(c, node + 0x10) + link::next, ld32(c, node + 0xC));
        st32(c, ld32(c, node + 0xC) + link::prev, ld32(c, node + 0x10));
        st32(c, ld32(c, node + 0x18) + link::next, ld32(c, node + 0x14));
        st32(c, ld32(c, node + 0x14) + link::prev, ld32(c, node + 0x18));
        call(c, mod(c, FreeListFree), mod(c, g_schedulerNodes), node);
    }
    ret(c, o);
}
} // namespace fn_rwa_065A8_ObjectDisconnectPort

// ===== 0675C_ObjectDisconnectAll (was 0675C_ObjectDisconnectAll.cpp) =====
// rwa 0x675C ObjectDisconnectAll(Object *o, int kind): ObjectDisconnectPort on every input (kind 1) or every
// output of o.
#include "rwa.h"
namespace fn_rwa_0675C_ObjectDisconnectAll {
using namespace rwa;

static constexpr uint32_t ObjectDisconnectPort = 0x65A8;

IOP_DECOMP(rwa, 0x675C, ObjectDisconnectAll)
{
    const uint32_t o = arg(c, 0), kind = arg(c, 1);
    frame(c, 0x28);
    const uint32_t ports = ld32(c, ld32(c, o + rwobj::cls) + rwclass::ports);
    const uint32_t count = kind == 1 ? ld16(c, ports + 0xC) : ld16(c, ports + 0xE);
    for (uint32_t i = 0; i < count; ++i)
        call(c, mod(c, ObjectDisconnectPort), o, i, kind);
}
} // namespace fn_rwa_0675C_ObjectDisconnectAll

// ===== 067FC_MainScheduler (was 067FC_MainScheduler.cpp) =====
// rwa 0x67FC Object *MainScheduler(): the root object everything is made under.
#include "rwa.h"
namespace fn_rwa_067FC_MainScheduler {
using namespace rwa;

IOP_DECOMP(rwa, 0x67FC, MainScheduler) { ret(c, ld32(c, mod(c, g_mainScheduler))); }
} // namespace fn_rwa_067FC_MainScheduler

// ===== 0680C_PortFree (was 0680C_PortFree.cpp) =====
// rwa 0x680C PortFree(Port *p): takes the port out of g_ports, releases its Identity and frees it.
#include "rwa.h"
namespace fn_rwa_0680C_PortFree {
using namespace rwa;

static constexpr uint32_t IdentityRelease = 0x80E4, MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x680C, PortFree)
{
    const uint32_t p = arg(c, 0);
    frame(c, 0x18);
    const uint32_t lk = p + port::link;
    st32(c, ld32(c, lk + link::prev) + link::next, ld32(c, lk + link::next));
    st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
    call(c, mod(c, IdentityRelease), p);
    call(c, mod(c, MemFree), p);
}
} // namespace fn_rwa_0680C_PortFree

// ===== 06850_PortsOpen (was 06850_PortsOpen.cpp) =====
// rwa 0x6850 int PortsOpen(): empties g_ports and makes the FreeList of 0x28-byte Ports (16 per block,
// 64-aligned). Returns 1, or 0.
#include "rwa.h"
namespace fn_rwa_06850_PortsOpen {
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650;

IOP_DECOMP(rwa, 0x6850, PortsOpen)
{
    frame(c, 0x20);
    st32(c, mod(c, g_ports), mod(c, g_ports));
    st32(c, mod(c, g_ports) + 4, mod(c, g_ports));
    if (call(c, mod(c, FreeListCreate), 0x28, 0x10, 0x40, 0, mod(c, g_portPool), 0x4080A) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, mod(c, g_portsOpen), 1);
    ret(c, 1);
}
} // namespace fn_rwa_06850_PortsOpen

// ===== 068C8_PortsClose (was 068C8_PortsClose.cpp) =====
// rwa 0x68C8 PortsClose(): destroys every port (PortDestroy), empties g_ports and destroys the Port FreeList.
#include "rwa.h"
namespace fn_rwa_068C8_PortsClose {
using namespace rwa;

static constexpr uint32_t PortDestroy = 0x7148, FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x68C8, PortsClose)
{
    frame(c, 0x18);
    const uint32_t head = mod(c, g_ports);
    for (uint32_t lk = ld32(c, head); lk != head; lk = ld32(c, head))
        call(c, mod(c, PortDestroy), lk - port::link);
    st32(c, head, head);
    st32(c, head + 4, head);
    c.v0 = head;
    call(c, mod(c, FreeListDestroy), mod(c, g_portPool));
    st32(c, mod(c, g_portsOpen), 0);
}
} // namespace fn_rwa_068C8_PortsClose

// ===== 06940_PortConnect (was 06940_PortConnect.cpp) =====
// rwa 0x6940 Binding *PortConnect(Port *port, Class *cls, allocFn, allocParam): the binding of port to cls: an
// existing one (on the class's port table list) gets one more reference; else, when the port accepts the
// class, a new one is made (from allocFn(size, allocParam) when given, flag 1 = not to be freed, else MemAlloc)
// and put at the head of that list. A binding maps each of the port's inputs and outputs to the class's
// input/output with the same GUID: { class index (u16 at +4), the class entry's word +0x14 }. Returns the
// binding, or 0.
#include "rwa.h"
namespace fn_rwa_06940_PortConnect {
using namespace rwa;

static constexpr uint32_t PortAccepts = 0x6CD8, MemAlloc = 0x5AFC, GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x6940, PortConnect)
{
    const uint32_t port = arg(c, 0), klass = arg(c, 1), allocFn = arg(c, 2), allocParam = arg(c, 3);
    frame(c, 0x48);
    const uint32_t table = ld32(c, klass + rwclass::ports);
    const uint32_t bindings = table + 4;
    for (uint32_t lk = ld32(c, bindings); lk != bindings; lk = ld32(c, lk))
    {
        const uint32_t b = lk - 0x14;
        if (ld32(c, b) == port)
        {
            st32(c, b + 0xC, ld32(c, b + 0xC) + 1);
            ret(c, b);
            return;
        }
    }
    if (call(c, mod(c, PortAccepts), port, klass, 1) == 0)
    {
        ret(c, 0);
        return;
    }

    const uint32_t size = 0x1C + 8 * ld16(c, port + 0x14) + 8 * ld16(c, port + 0x16);
    uint32_t b;
    if (allocFn != 0)
    {
        b = call(c, allocFn, size, allocParam);
        if (b != 0)
            st32(c, b + 0x10, 1);
    }
    else
    {
        b = call(c, mod(c, MemAlloc), size, 0x3080A);
        if (b != 0)
            st32(c, b + 0x10, 0);
    }
    if (b == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, b + 4, b + 0x1C);
    st32(c, b + 8, ld32(c, b + 4) + 8 * ld16(c, port + 0x14));
    st32(c, b + 0, port);
    st32(c, b + 0xC, 0);

    // inputs: port entries are 20 bytes at port+0x10, class entries 24 bytes at table+0x10
    const uint32_t portInputs = ld16(c, port + 0x14), classInputs = ld16(c, table + 0xC);
    for (uint32_t i = 0; i < portInputs; i = (i + 1) & 0xFFFF)
        for (uint32_t j = 0; j < classInputs; j = (j + 1) & 0xFFFF)
            if (call(c, mod(c, GuidCompare), ld32(c, ld32(c, table + 0x10) + 24 * j),
                     ld32(c, ld32(c, port + 0x10) + 20 * i)) == 0)
            {
                st16(c, ld32(c, b + 4) + 8 * i + 4, j);
                st32(c, ld32(c, b + 4) + 8 * i, ld32(c, ld32(c, table + 0x10) + 24 * j + 0x14));
            }
    // outputs: port entries at port+0xC, class entries at table+0x14
    const uint32_t portOutputs = ld16(c, port + 0x16), classOutputs = ld16(c, ld32(c, klass + rwclass::ports) + 0xE);
    for (uint32_t i = 0; i < portOutputs; i = (i + 1) & 0xFFFF)
        for (uint32_t j = 0; j < classOutputs; j = (j + 1) & 0xFFFF)
            if (call(c, mod(c, GuidCompare), ld32(c, ld32(c, table + 0x14) + 24 * j),
                     ld32(c, ld32(c, port + 0xC) + 20 * i)) == 0)
            {
                st16(c, ld32(c, b + 8) + 8 * i + 4, j);
                st32(c, ld32(c, b + 8) + 8 * i, ld32(c, ld32(c, table + 0x14) + 24 * j + 0x14));
            }

    const uint32_t lk = b + 0x14;
    st32(c, lk + link::next, ld32(c, bindings));
    st32(c, lk + link::prev, bindings);
    st32(c, ld32(c, bindings) + link::prev, lk);
    st32(c, bindings, lk);
    ret(c, b);
}
} // namespace fn_rwa_06940_PortConnect

// ===== 06C60_PortRelease (was 06C60_PortRelease.cpp) =====
// rwa 0x6C60 int PortRelease(Binding *b): drops one reference; the last one unlinks the binding and frees it
// (unless flag 1: the caller's memory). Returns 1 when the binding went away, else 0.
#include "rwa.h"
namespace fn_rwa_06C60_PortRelease {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x6C60, PortRelease)
{
    const uint32_t b = arg(c, 0);
    frame(c, 0x18);
    const uint32_t refs = ld32(c, b + 0xC);
    if (refs != 0)
    {
        st32(c, b + 0xC, refs - 1);
        ret(c, 0);
        return;
    }
    const uint32_t lk = b + 0x14;
    st32(c, ld32(c, lk + link::prev) + link::next, ld32(c, lk + link::next));
    st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
    if ((ld32(c, b + 0x10) & 1) == 0)
        call(c, mod(c, MemFree), b);
    ret(c, 1);
}
} // namespace fn_rwa_06C60_PortRelease

// ===== 06CD8_PortAccepts (was 06CD8_PortAccepts.cpp) =====
// rwa 0x6CD8 Port *PortAccepts(Port *p, Class *cls, int unused): p when cls has, for every one of p's inputs
// and outputs, an entry with the same GUID; else 0. The third argument is not read.
#include "rwa.h"
namespace fn_rwa_06CD8_PortAccepts {
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x6CD8, PortAccepts)
{
    const uint32_t p = arg(c, 0), klass = arg(c, 1);
    frame(c, 0x40);
    const uint32_t table = ld32(c, klass + rwclass::ports);
    bool all = true;

    const uint32_t inputs = ld16(c, p + port::inCount), classInputs = ld16(c, table + 0xC);
    for (uint32_t i = 0; i < inputs; ++i)
    {
        bool found = false;
        for (uint32_t j = 0; j < classInputs; ++j)
            if (call(c, mod(c, GuidCompare), ld32(c, ld32(c, table + 0x10) + 24 * j),
                     ld32(c, ld32(c, p + port::inputs) + port::entrySize * i)) == 0)
            {
                found = true;
                break;
            }
        if (!found)
            all = false;
    }
    const uint32_t outputs = ld16(c, p + port::outCount), classOutputs = ld16(c, ld32(c, klass + rwclass::ports) + 0xE);
    for (uint32_t i = 0; i < outputs; ++i)
    {
        bool found = false;
        for (uint32_t j = 0; j < classOutputs; ++j)
            if (call(c, mod(c, GuidCompare), ld32(c, ld32(c, table + 0x14) + 24 * j),
                     ld32(c, ld32(c, p + port::outputs) + port::entrySize * i)) == 0)
            {
                found = true;
                break;
            }
        if (!found)
            all = false;
    }
    ret(c, all ? p : 0);
}
} // namespace fn_rwa_06CD8_PortAccepts

// ===== 06E80_PortSetEntries (was 06E80_PortSetEntries.cpp) =====
// rwa 0x6E80 Port *PortSetEntries(Port *p, Entry *inputs, nIn, Entry *outputs, nOut): gives the port its input
// and output entries. Entries it owned before are freed. With both arrays given they are used in place (flag 1)
// after each entry's +8 is zeroed and its +0xC list set up (0x7AB0); without them one zeroed MemAlloc block holds
// nIn + nOut entries. Quirk kept: the counts are only stored in the first case. Returns p, or 0.
#include "rwa.h"
namespace fn_rwa_06E80_PortSetEntries {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74, MemAlloc = 0x5AFC, EntryListInit = 0x7AB0;

IOP_DECOMP(rwa, 0x6E80, PortSetEntries)
{
    const uint32_t p = arg(c, 0), inputs = arg(c, 1), nIn = arg(c, 2), outputs = arg(c, 3), nOut = arg(c, 4);
    frame(c, 0x30);
    const uint32_t oldInputs = ld32(c, p + port::inputs);
    if (oldInputs != 0 && ld32(c, p + port::outputs) != 0)
    {
        if ((ld32(c, p + port::flags) & 1) == 0)
            call(c, mod(c, MemFree), oldInputs);
        st32(c, p + port::inputs, 0);
        st32(c, p + port::outputs, 0);
    }

    if (inputs != 0 && outputs != 0)
    {
        for (uint32_t i = 0; i < nIn; ++i)
        {
            const uint32_t e = inputs + port::entrySize * i;
            st32(c, e + 8, 0);
            if (call(c, mod(c, EntryListInit), e + 0xC) == 0)
            {
                ret(c, 0);
                return;
            }
        }
        for (uint32_t i = 0; i < nOut; ++i)
        {
            const uint32_t e = outputs + port::entrySize * i;
            st32(c, e + 8, 0);
            if (call(c, mod(c, EntryListInit), e + 0xC) == 0)
            {
                ret(c, 0);
                return;
            }
        }
        st32(c, p + port::inputs, inputs);
        st32(c, p + port::outputs, outputs);
        st16(c, p + port::inCount, nIn);
        st16(c, p + port::outCount, nOut);
        st32(c, p + port::flags, ld32(c, p + port::flags) | 1);
        ret(c, p);
        return;
    }

    const uint32_t size = port::entrySize * (nIn + nOut);
    st32(c, p + port::inputs, call(c, mod(c, MemAlloc), size, 0x3080A));
    const uint32_t block = ld32(c, p + port::inputs);
    if (block == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, p + port::outputs, block + port::entrySize * nIn);
    call(c, mod(c, stub::memset), ld32(c, p + port::inputs), 0, size);
    st32(c, p + port::flags, ld32(c, p + port::flags) & ~1u);
    ret(c, p);
}
} // namespace fn_rwa_06E80_PortSetEntries

// ===== 07044_IdentitySetGuidName (was 07044_IdentitySetGuidName.cpp) =====
// rwa 0x7044 Identity *IdentitySetGuidName(Identity *id, const Guid *guid, const char *name): sets the GUID,
// then the name. Returns id.
#include "rwa.h"
namespace fn_rwa_07044_IdentitySetGuidName {
using namespace rwa;

static constexpr uint32_t IdentitySetGuid = 0x809C, IdentitySetName = 0x8054;

IOP_DECOMP(rwa, 0x7044, IdentitySetGuidName)
{
    const uint32_t id = arg(c, 0), guid = arg(c, 1), name = arg(c, 2);
    frame(c, 0x20);
    call(c, mod(c, IdentitySetGuid), id, guid);
    call(c, mod(c, IdentitySetName), id, name);
    ret(c, id);
}
} // namespace fn_rwa_07044_IdentitySetGuidName

// ===== 07084_PortCreate (was 07084_PortCreate.cpp) =====
// rwa 0x7084 Port *PortCreate(Port *space): a new empty Port in space (flag 2) or from g_portPool, with a fresh
// Identity, at the head of g_ports. Returns it, or 0.
#include "rwa.h"
namespace fn_rwa_07084_PortCreate {
using namespace rwa;

static constexpr uint32_t FreeListAlloc = 0x3970, IdentityInit = 0x81D4;

IOP_DECOMP(rwa, 0x7084, PortCreate)
{
    uint32_t p = arg(c, 0);
    frame(c, 0x18);
    if (p != 0)
        st32(c, p + port::flags, 2);
    else
    {
        p = call(c, mod(c, FreeListAlloc), mod(c, g_portPool), 0x3080A);
        if (p != 0)
            st32(c, p + port::flags, 0);
    }
    if (p == 0)
    {
        ret(c, 0);
        return;
    }
    st16(c, p + port::inCount, 0);
    st16(c, p + port::outCount, 0);
    st32(c, p + port::inputs, 0);
    st32(c, p + port::outputs, 0);
    st32(c, p + 0x1C, 0);
    call(c, mod(c, IdentityInit), p);
    st32(c, p + port::link + link::prev, 0);
    st32(c, p + port::link + link::next, 0);
    const uint32_t head = mod(c, g_ports), lk = p + port::link;
    st32(c, lk + link::next, ld32(c, head));
    st32(c, lk + link::prev, head);
    st32(c, ld32(c, head) + link::prev, lk);
    st32(c, head, lk);
    ret(c, p);
}
} // namespace fn_rwa_07084_PortCreate

// ===== 07148_PortDestroy (was 07148_PortDestroy.cpp) =====
// rwa 0x7148 int PortDestroy(Port *p): runs the port's own destroy callback (+0x1C) when it has one, releases
// the Identities of the port and of each of its inputs and outputs, frees the entries (unless they are the
// caller's, flag 1), takes the port out of g_ports and frees it (unless it is the caller's, flag 2). Returns 1.
#include "rwa.h"
namespace fn_rwa_07148_PortDestroy {
using namespace rwa;

static constexpr uint32_t IdentityRelease = 0x80E4, MemFree = 0x5B74, FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x7148, PortDestroy)
{
    const uint32_t p = arg(c, 0);
    frame(c, 0x20);
    const uint32_t destroy = ld32(c, p + 0x1C);
    if (destroy != 0)
        call(c, destroy, p);
    call(c, mod(c, IdentityRelease), p);
    for (uint32_t i = 0, n = ld16(c, p + port::inCount); i < n; ++i)
        call(c, mod(c, IdentityRelease), ld32(c, p + port::inputs) + port::entrySize * i);
    for (uint32_t i = 0, n = ld16(c, p + port::outCount); i < n; ++i)
        call(c, mod(c, IdentityRelease), ld32(c, p + port::outputs) + port::entrySize * i);
    if ((ld32(c, p + port::flags) & 1) == 0)
        call(c, mod(c, MemFree), ld32(c, p + port::inputs));
    const uint32_t lk = p + port::link;
    st32(c, ld32(c, lk + link::prev) + link::next, ld32(c, lk + link::next));
    st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
    if ((ld32(c, p + port::flags) & 2) == 0)
        call(c, mod(c, FreeListFree), mod(c, g_portPool), p);
    ret(c, 1);
}
} // namespace fn_rwa_07148_PortDestroy

// ===== 07264_PortFind (was 07264_PortFind.cpp) =====
// rwa 0x7264 Port *PortFind(const Guid *guid): the port in g_ports with that GUID, or 0 (also for no guid).
#include "rwa.h"
namespace fn_rwa_07264_PortFind {
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x7264, PortFind)
{
    const uint32_t guid = arg(c, 0);
    frame(c, 0x28);
    if (guid == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t head = mod(c, g_ports);
    for (uint32_t lk = ld32(c, head); lk != head; lk = ld32(c, lk))
        if (call(c, mod(c, GuidCompare), ld32(c, lk - port::link), guid) == 0)
        {
            ret(c, lk - port::link);
            return;
        }
    ret(c, 0);
}
} // namespace fn_rwa_07264_PortFind

// ===== 072F0_TypeCreate (was 072F0_TypeCreate.cpp) =====
// rwa 0x72F0 Type *TypeCreate(format, const void *a, const void *b, Type *space, void *buffers): a new Type of
// that format at the head of g_types, its two values copied from a and b (FormatAlignment(format) bytes each,
// when given). The record is space (flag 1) or from g_typePool; the value buffers are in the caller's buffers
// (flag 2: a first, b right after it) or from the value pool of that size.
// Quirks kept: a failed FreeListAlloc of the record still writes its flags (at address 0x1C); a failed value
// allocation frees the values (and for b the record too) but goes on as if it had worked.
#include "rwa.h"
namespace fn_rwa_072F0_TypeCreate {
using namespace rwa;

static constexpr uint32_t FormatAlignment = 0x52D4, FreeListAlloc = 0x3970, TypeFreeRecord = 0x7534,
                          TypeFreeValues = 0x756C, IdentityInit = 0x81D4, ListAddHead = 0x7DD4;

// a value buffer from the value pool whose size is FormatAlignment(format), or 0
static uint32_t valueAlloc(Ctx &c, uint32_t format)
{
    const uint32_t size = call(c, mod(c, FormatAlignment), format);
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t pool = mod(c, g_typeValuePools) + 8 * i;
        if (size == ld32(c, pool + 4))
            return call(c, mod(c, FreeListAlloc), ld32(c, pool), 0x30803);
    }
    return 0;
}

IOP_DECOMP(rwa, 0x72F0, TypeCreate)
{
    const uint32_t format = arg(c, 0), a = arg(c, 1), b = arg(c, 2), buffers = arg(c, 4);
    uint32_t t = arg(c, 3);
    frame(c, 0x30);
    const uint32_t size = call(c, mod(c, FormatAlignment), format);
    if (t == 0)
    {
        t = call(c, mod(c, FreeListAlloc), mod(c, g_typePool), 0x30803);
        st32(c, t + type::flags, 0);
    }
    else
        st32(c, t + type::flags, 1);
    if (t == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, t + type::valueA, 0);
    st32(c, t + type::valueB, 0);

    if (buffers != 0)
    {
        st32(c, t + type::flags, ld32(c, t + type::flags) | 2);
        if (a != 0)
        {
            st32(c, t + type::valueA, buffers);
            if (b != 0)
                st32(c, t + type::valueB, buffers + call(c, mod(c, FormatAlignment), format));
        }
        else if (b != 0)
            st32(c, t + type::valueB, buffers);
    }
    else
    {
        if (a != 0)
        {
            st32(c, t + type::valueA, valueAlloc(c, format));
            if (ld32(c, t + type::valueA) == 0)
                call(c, mod(c, TypeFreeValues), t);
        }
        if (b != 0)
        {
            st32(c, t + type::valueB, valueAlloc(c, format));
            if (ld32(c, t + type::valueB) == 0)
            {
                call(c, mod(c, TypeFreeRecord), t);
                call(c, mod(c, TypeFreeValues), t);
            }
        }
    }

    if (a != 0)
        call(c, mod(c, stub::memcpy), ld32(c, t + type::valueA), a, size);
    if (b != 0)
        call(c, mod(c, stub::memcpy), ld32(c, t + type::valueB), b, size);
    call(c, mod(c, IdentityInit), t);
    st16(c, t + type::format, format);
    st32(c, t + type::parent, 0);
    call(c, mod(c, ListAddHead), mod(c, g_types), t);
    ret(c, t);
}
} // namespace fn_rwa_072F0_TypeCreate

// ===== 07534_TypeFreeRecord (was 07534_TypeFreeRecord.cpp) =====
// rwa 0x7534 TypeFreeRecord(Type *t): gives the record back to g_typePool (unless it is the caller's, flag 1).
#include "rwa.h"
namespace fn_rwa_07534_TypeFreeRecord {
using namespace rwa;

static constexpr uint32_t FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x7534, TypeFreeRecord)
{
    const uint32_t t = arg(c, 0);
    frame(c, 0x18);
    if ((ld32(c, t + type::flags) & 1) == 0)
        call(c, mod(c, FreeListFree), mod(c, g_typePool), t);
}
} // namespace fn_rwa_07534_TypeFreeRecord

// ===== 0756C_TypeFreeValues (was 0756C_TypeFreeValues.cpp) =====
// rwa 0x756C TypeFreeValues(Type *t): gives both value buffers back to the value pool of their size (unless
// they are the caller's, flag 2).
#include "rwa.h"
namespace fn_rwa_0756C_TypeFreeValues {
using namespace rwa;

static constexpr uint32_t FormatAlignment = 0x52D4, FreeListFree = 0x3B40;

static void valueFree(Ctx &c, uint32_t t, uint32_t value)
{
    const uint32_t size = call(c, mod(c, FormatAlignment), static_cast<uint32_t>(lds16(c, t + type::format)));
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t pool = mod(c, g_typeValuePools) + 8 * i;
        if (size == ld32(c, pool + 4))
        {
            call(c, mod(c, FreeListFree), ld32(c, pool), value);
            return;
        }
    }
}

IOP_DECOMP(rwa, 0x756C, TypeFreeValues)
{
    const uint32_t t = arg(c, 0);
    frame(c, 0x20);
    if (ld32(c, t + type::flags) & 2)
        return;
    if (const uint32_t a = ld32(c, t + type::valueA); a != 0)
        valueFree(c, t, a);
    if (const uint32_t b = ld32(c, t + type::valueB); b != 0)
        valueFree(c, t, b);
}
} // namespace fn_rwa_0756C_TypeFreeValues

// ===== 07674_TypeCreateDerived (was 07674_TypeCreateDerived.cpp) =====
// rwa 0x7674 Type *TypeCreateDerived(const void *a, const void *b, Type *parent, Type *space, void *buffers):
// a Type of the parent's format marked derived (0x4000) with parent at +0x18. A missing a or b takes the
// parent's value. Quirks kept: the lookup was meant to walk up the parent chain but never moves, so it spins
// for ever when the parent has no such value but has a parent of its own; and once it has looked, the space
// argument is replaced by the parent's parent.
#include "rwa.h"
namespace fn_rwa_07674_TypeCreateDerived {
using namespace rwa;

static constexpr uint32_t TypeCreate = 0x72F0;

IOP_DECOMP(rwa, 0x7674, TypeCreateDerived)
{
    uint32_t a = arg(c, 0), b = arg(c, 1), space = arg(c, 3);
    const uint32_t parent = arg(c, 2), buffers = arg(c, 4);
    frame(c, 0x20);
    const uint32_t format = static_cast<uint32_t>(lds16(c, parent + type::format));
    if (a == 0)
        while (space != 0)
        {
            a = ld32(c, parent + type::valueA);
            space = ld32(c, parent + type::parent);
            if (a != 0)
                break;
        }
    if (b == 0)
        while (space != 0)
        {
            b = ld32(c, parent + type::valueB);
            space = ld32(c, parent + type::parent);
            if (b != 0)
                break;
        }
    const uint32_t t = call(c, mod(c, TypeCreate), format, a, b, space, buffers);
    if (t == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, t + type::parent, parent);
    st16(c, t + type::format, ld16(c, t + type::format) | 0x4000);
    ret(c, t);
}
} // namespace fn_rwa_07674_TypeCreateDerived

// ===== 0772C_TypeDestroy (was 0772C_TypeDestroy.cpp) =====
// rwa 0x772C TypeDestroy(Type *t, int recursive): with recursive 1, first destroys every Type derived from t
// (ListFindById finds them by their parent at +0x18). Then the record is freed (unless the caller's), taken out of
// g_types, its Identity released and its values freed (unless the caller's). Quirks kept: with recursive not 1
// and a derived Type present it spins for ever; the record goes back to the pool before it is unlinked.
#include "rwa.h"
namespace fn_rwa_0772C_TypeDestroy {
using namespace rwa;

static constexpr uint32_t ListFindById = 0x7EEC, FreeListFree = 0x3B40, ListRemove = 0x7E18,
                          IdentityRelease = 0x80E4, FormatAlignment = 0x52D4;

static void valueFree(Ctx &c, uint32_t t, uint32_t value)
{
    const uint32_t size = call(c, mod(c, FormatAlignment), static_cast<uint32_t>(lds16(c, t + type::format)));
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t pool = mod(c, g_typeValuePools) + 8 * i;
        if (size == ld32(c, pool + 4))
        {
            call(c, mod(c, FreeListFree), ld32(c, pool), value);
            return;
        }
    }
}

IOP_DECOMP(rwa, 0x772C, TypeDestroy)
{
    const uint32_t t = arg(c, 0), recursive = arg(c, 1);
    frame(c, 0x20);
    for (;;)
    {
        const uint32_t derived = call(c, mod(c, ListFindById), mod(c, g_types), t);
        if (derived == 0)
            break;
        if (recursive == 1)
            call(c, mod(c, 0x772C), derived, recursive);
    }
    if ((ld32(c, t + type::flags) & 1) == 0)
        call(c, mod(c, FreeListFree), mod(c, g_typePool), t);
    call(c, mod(c, ListRemove), mod(c, g_types), t);
    call(c, mod(c, IdentityRelease), t);
    if (ld32(c, t + type::flags) & 2)
        return;
    if (const uint32_t a = ld32(c, t + type::valueA); a != 0)
        valueFree(c, t, a);
    if (const uint32_t b = ld32(c, t + type::valueB); b != 0)
        valueFree(c, t, b);
}
} // namespace fn_rwa_0772C_TypeDestroy

// ===== 078B0_TypesOpen (was 078B0_TypesOpen.cpp) =====
// rwa 0x78B0 int TypesOpen(): empties g_types, makes the five value pools (in place, 8 values per block),
// the Type record pool, and registers the 14 built-in types. Returns 1, or 0 with everything destroyed again.
// Quirk kept: when a value pool can't be made, the ones before it are destroyed and the loop starts over at the
// second pool, so the first is never made again.
#include "rwa.h"
namespace fn_rwa_078B0_TypesOpen {
using namespace rwa;

static constexpr uint32_t ListInit = 0x7DAC, FreeListCreate = 0x3650, FreeListDestroy = 0x38B0,
                          RegisterBuiltinTypes = 0x7D84;

IOP_DECOMP(rwa, 0x78B0, TypesOpen)
{
    frame(c, 0x28);
    call(c, mod(c, ListInit), mod(c, g_types));
    const uint32_t pools = mod(c, g_typeValuePools);
    uint32_t i;
    for (i = 0; i < 5; ++i)
    {
        const uint32_t pool = pools + 8 * i;
        if (call(c, mod(c, FreeListCreate), ld32(c, pool + 4), 8, 0x40, 0, ld32(c, pool), 0x40803) == 0)
        {
            for (; i != 0; --i)
                call(c, mod(c, FreeListDestroy), ld32(c, pools + 8 * (i - 1)));
        }
    }
    st32(c, mod(c, g_typesClosing), 0);
    st32(c, mod(c, g_typesOpen), 1);
    if (call(c, mod(c, FreeListCreate), 0x28, 0x10, 0x40, 0, mod(c, g_typePool), 0x40803) != 0)
    {
        if (call(c, mod(c, RegisterBuiltinTypes)) == 1)
        {
            ret(c, 1);
            return;
        }
        call(c, mod(c, FreeListDestroy), mod(c, g_typePool));
    }
    for (; i != 0; --i)
        call(c, mod(c, FreeListDestroy), ld32(c, pools + 8 * (i - 1)));
    st32(c, mod(c, g_typesOpen), 0);
    ret(c, 0);
}
} // namespace fn_rwa_078B0_TypesOpen

// ===== 07A10_TypesClose (was 07A10_TypesClose.cpp) =====
// rwa 0x7A10 TypesClose(): destroys every Type (with what derives from it), resets g_types and destroys the record
// pool and the five value pools.
#include "rwa.h"
namespace fn_rwa_07A10_TypesClose {
using namespace rwa;

static constexpr uint32_t ListGetAt = 0x7F30, TypeDestroy = 0x772C, ListInit2 = 0x7DC0, FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x7A10, TypesClose)
{
    frame(c, 0x18);
    st32(c, mod(c, g_typesClosing), 1);
    for (uint32_t t; (t = call(c, mod(c, ListGetAt), mod(c, g_types), 0)) != 0;)
        call(c, mod(c, TypeDestroy), t, 1);
    call(c, mod(c, ListInit2), mod(c, g_types));
    call(c, mod(c, FreeListDestroy), mod(c, g_typePool));
    for (uint32_t i = 5; i != 0; --i)
    {
        c.v0 = mod(c, g_typeValuePools) + 8 * i; // the address the original indexes from (-8) stays in v0
        call(c, mod(c, FreeListDestroy), ld32(c, mod(c, g_typeValuePools) + 8 * (i - 1)));
    }
    st32(c, mod(c, g_typesOpen), 0);
}
} // namespace fn_rwa_07A10_TypesClose

// ===== 07AB0_TypeRefResolve (was 07AB0_TypeRefResolve.cpp) =====
// rwa 0x7AB0 TypeRef *TypeRefResolve(TypeRef *r { void *typeOrGuid; int isGuid; }): turns a GUID reference into
// the registered Type. Returns r, or 0 when no Type has that GUID.
#include "rwa.h"
namespace fn_rwa_07AB0_TypeRefResolve {
using namespace rwa;

static constexpr uint32_t ListFindByGuid = 0x7E70;

IOP_DECOMP(rwa, 0x7AB0, TypeRefResolve)
{
    const uint32_t r = arg(c, 0);
    frame(c, 0x18);
    if (ld32(c, r + 4) == 1)
    {
        const uint32_t t = call(c, mod(c, ListFindByGuid), mod(c, g_types), ld32(c, r));
        if (t == 0)
        {
            ret(c, 0);
            return;
        }
        st32(c, r, t);
        st32(c, r + 4, 0);
    }
    ret(c, r);
}
} // namespace fn_rwa_07AB0_TypeRefResolve

// ===== 07B08_TypesRegister (was 07B08_TypesRegister.cpp) =====
// rwa 0x7B08 TypeDesc *TypesRegister(TypeDesc *descs, uint32_t count): makes a Type for each 32-byte desc
// { name, format (u16 at +4), value (+8), values (+0xC), guid (+0x10), parent guid (+0x14), space (+0x18),
// buffers (+0x1C) } and gives it the desc's GUID and name. Format 0x2000 holds one word (+8) as its second value
// under an optional parent; 0x4000 derives from the parent's format with both values from +0xC; 0x1000 copies its
// parent's values. When one fails, the Types made so far are destroyed and 0 is returned; else descs.
#include "rwa.h"
namespace fn_rwa_07B08_TypesRegister {
using namespace rwa;

static constexpr uint32_t ListFindByGuid = 0x7E70, TypeCreate = 0x72F0, TypeCreateDerived = 0x7674,
                          FormatAlignment = 0x52D4, TypeDestroy = 0x772C, IdentitySetGuid = 0x809C,
                          IdentitySetName = 0x8054;

IOP_DECOMP(rwa, 0x7B08, TypesRegister)
{
    const uint32_t descs = arg(c, 0), count = arg(c, 1);
    const uint32_t f = frame(c, 0x40);
    const uint32_t types = mod(c, g_types);
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t d = descs + 32 * i;
        const uint32_t format = ld16(c, d + 4);
        uint32_t t;
        if (format == 0x2000)
        {
            const uint32_t parent = call(c, mod(c, ListFindByGuid), types, ld32(c, d + 0x14));
            st32(c, f + 0x38, ld32(c, d + 8));
            st32(c, f + 0x3C, 0);
            t = call(c, mod(c, TypeCreate), 0x2000, f + 0x3C, f + 0x38, ld32(c, d + 0x18), ld32(c, d + 0x1C));
            if (t != 0)
            {
                uint32_t bits = 0x2000;
                if (parent != 0)
                {
                    bits = (ld16(c, parent + type::format) | 0x4000) & 0xFFFF;
                    st32(c, t + type::parent, parent);
                }
                st16(c, t + type::format, ld16(c, t + type::format) | bits);
            }
        }
        else if (format == 0x4000)
        {
            const uint32_t parent = call(c, mod(c, ListFindByGuid), types, ld32(c, d + 0x14));
            const uint32_t size = call(c, mod(c, FormatAlignment), static_cast<uint32_t>(lds16(c, parent + type::format)));
            const uint32_t values = ld32(c, d + 0xC);
            t = call(c, mod(c, TypeCreateDerived), values, values + size, parent, ld32(c, d + 0x18), ld32(c, d + 0x1C));
        }
        else if (format == 0x1000)
        {
            const uint32_t parent = ld32(c, d + 0x14) != 0 ? call(c, mod(c, ListFindByGuid), types, ld32(c, d + 0x14)) : 0;
            if (parent != 0)
            {
                t = call(c, mod(c, TypeCreate), 0x1000, ld32(c, parent + type::valueA), ld32(c, parent + type::valueB),
                         ld32(c, d + 0x18), ld32(c, d + 0x1C));
                if (t != 0)
                {
                    st16(c, t + type::format, ld16(c, t + type::format) | 0);
                    st32(c, t + type::parent, parent);
                }
            }
            else
                t = call(c, mod(c, TypeCreate), 0x1000, 0, 0, ld32(c, d + 0x18), ld32(c, d + 0x1C));
        }
        else
        {
            const uint32_t values = ld32(c, d + 0xC);
            t = call(c, mod(c, TypeCreate), static_cast<uint32_t>(lds16(c, d + 4)), values, values + ld32(c, d + 8),
                     ld32(c, d + 0x18), ld32(c, d + 0x1C));
        }

        if (t == 0)
        {
            for (; i != 0; --i)
                call(c, mod(c, TypeDestroy), call(c, mod(c, ListFindByGuid), types, ld32(c, descs + 32 * (i - 1) + 0x10)), 1);
            ret(c, 0);
            return;
        }
        call(c, mod(c, IdentitySetGuid), t, ld32(c, d + 0x10));
        call(c, mod(c, IdentitySetName), t, ld32(c, d));
    }
    ret(c, descs);
}
} // namespace fn_rwa_07B08_TypesRegister

// ===== 07D84_RegisterBuiltinTypes (was 07D84_RegisterBuiltinTypes.cpp) =====
// rwa 0x7D84 int RegisterBuiltinTypes(): TypesRegister(s_builtinTypes, 14) != 0.
#include "rwa.h"
namespace fn_rwa_07D84_RegisterBuiltinTypes {
using namespace rwa;

static constexpr uint32_t TypesRegister = 0x7B08;

IOP_DECOMP(rwa, 0x7D84, RegisterBuiltinTypes)
{
    frame(c, 0x18);
    ret(c, call(c, mod(c, TypesRegister), mod(c, s_builtinTypes), 14) != 0);
}
} // namespace fn_rwa_07D84_RegisterBuiltinTypes

// ===== 07DAC_ListInit (was 07DAC_ListInit.cpp) =====
// rwa 0x7DAC ListInit(LinkList *list): an empty list (count 0, head linked to itself). Returns nothing.
#include "rwa.h"
namespace fn_rwa_07DAC_ListInit {
using namespace rwa;

IOP_DECOMP(rwa, 0x7DAC, ListInit)
{
    const uint32_t l = arg(c, 0);
    st32(c, l + list::count, 0);
    st32(c, l + list::first, l + list::head);
    st32(c, l + list::last, l + list::head);
}
} // namespace fn_rwa_07DAC_ListInit

// ===== 07DC0_ListInit2 (was 07DC0_ListInit2.cpp) =====
// rwa 0x7DC0 ListInit2(LinkList *list): an empty list (count 0, head linked to itself). Returns nothing. A second copy of ListInit.
#include "rwa.h"
namespace fn_rwa_07DC0_ListInit2 {
using namespace rwa;

IOP_DECOMP(rwa, 0x7DC0, ListInit2)
{
    const uint32_t l = arg(c, 0);
    st32(c, l + list::count, 0);
    st32(c, l + list::first, l + list::head);
    st32(c, l + list::last, l + list::head);
}
} // namespace fn_rwa_07DC0_ListInit2

// ===== 07DD4_ListAddHead (was 07DD4_ListAddHead.cpp) =====
// rwa 0x7DD4 ListAddHead(LinkList *list, entry): links entry (its Link at +0x20) in at the front. Returns list.
#include "rwa.h"
namespace fn_rwa_07DD4_ListAddHead {
using namespace rwa;

IOP_DECOMP(rwa, 0x7DD4, ListAddHead)
{
    const uint32_t l = arg(c, 0), entry = arg(c, 1);
    const uint32_t lk = entry + kListLink;
    st32(c, lk + link::prev, 0);
    st32(c, lk + link::next, 0);
    st32(c, lk + link::next, ld32(c, l + list::first));
    st32(c, lk + link::prev, l + list::head);
    st32(c, ld32(c, l + list::first) + link::prev, lk);
    st32(c, l + list::first, lk);
    st32(c, l + list::count, ld32(c, l + list::count) + 1);
    ret(c, l);
}
} // namespace fn_rwa_07DD4_ListAddHead

// ===== 07E18_ListRemove (was 07E18_ListRemove.cpp) =====
// rwa 0x7E18 ListRemove(LinkList *list, entry): unlinks entry and counts it out. Returns list.
// Quirk kept: it first walks the list looking for entry, but unlinks it whether it was found or not.
#include "rwa.h"
namespace fn_rwa_07E18_ListRemove {
using namespace rwa;

IOP_DECOMP(rwa, 0x7E18, ListRemove)
{
    const uint32_t l = arg(c, 0), entry = arg(c, 1);
    const uint32_t head = l + list::head;
    for (uint32_t lk = ld32(c, l + list::first); lk != head; lk = ld32(c, lk + link::next))
        if (lk - kListLink == entry)
            break;
    st32(c, l + list::count, ld32(c, l + list::count) - 1);
    const uint32_t lk = entry + kListLink;
    st32(c, ld32(c, lk + link::prev) + link::next, ld32(c, lk + link::next));
    st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
    ret(c, l);
}
} // namespace fn_rwa_07E18_ListRemove

// ===== 07E70_ListFindByGuid (was 07E70_ListFindByGuid.cpp) =====
// rwa 0x7E70 ListFindByGuid(LinkList *list, const GUID *guid): the first entry whose first word points at a GUID
// equal to guid, or 0. Quirk kept: the first entry is compared before the list is checked for being empty, so an
// empty list compares the word at head - 0x20.
#include "rwa.h"
namespace fn_rwa_07E70_ListFindByGuid {
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x7E70, ListFindByGuid)
{
    const uint32_t l = arg(c, 0), guid = arg(c, 1);
    frame(c, 0x28);
    const uint32_t head = l + list::head;
    uint32_t lk = ld32(c, l + list::first);
    for (;;)
    {
        const uint32_t entry = lk - kListLink;
        if (call(c, mod(c, GuidCompare), ld32(c, entry), guid) == 0)
        {
            ret(c, entry);
            return;
        }
        lk = ld32(c, lk + link::next);
        if (lk == head)
        {
            ret(c, 0);
            return;
        }
    }
}
} // namespace fn_rwa_07E70_ListFindByGuid

// ===== 07EEC_ListFindById (was 07EEC_ListFindById.cpp) =====
// rwa 0x7EEC ListFindById(LinkList *list, id): the first entry whose word at +0x18 is id, or 0. Quirk kept: as in
// ListFindByGuid the first entry is checked before the list is checked for being empty.
#include "rwa.h"
namespace fn_rwa_07EEC_ListFindById {
using namespace rwa;

IOP_DECOMP(rwa, 0x7EEC, ListFindById)
{
    const uint32_t l = arg(c, 0), id = arg(c, 1);
    const uint32_t head = l + list::head;
    uint32_t lk = ld32(c, l + list::first);
    for (;;)
    {
        const uint32_t entry = lk - kListLink;
        if (ld32(c, entry + 0x18) == id)
        {
            ret(c, entry);
            return;
        }
        lk = ld32(c, lk + link::next);
        if (lk == head)
        {
            ret(c, 0);
            return;
        }
    }
}
} // namespace fn_rwa_07EEC_ListFindById

// ===== 07F30_ListGetAt (was 07F30_ListGetAt.cpp) =====
// rwa 0x7F30 ListGetAt(LinkList *list, index): the entry at index (0 = first), or 0 when the list is empty, too
// short, or the walk comes back to the head first.
#include "rwa.h"
namespace fn_rwa_07F30_ListGetAt {
using namespace rwa;

IOP_DECOMP(rwa, 0x7F30, ListGetAt)
{
    const uint32_t l = arg(c, 0);
    const int32_t index = static_cast<int32_t>(arg(c, 1));
    const int32_t count = static_cast<int32_t>(ld32(c, l + list::count));
    if (count < index || count == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t head = l + list::head;
    uint32_t lk = ld32(c, l + list::first);
    for (int32_t i = 0; i < index; ++i)
    {
        lk = ld32(c, lk + link::next);
        if (lk == head)
        {
            ret(c, 0);
            return;
        }
    }
    ret(c, lk - kListLink);
}
} // namespace fn_rwa_07F30_ListGetAt

// ===== 07F9C_GuidCompare (was 07F9C_GuidCompare.cpp) =====
// rwa 0x7F9C GuidCompare(const GUID *a, const GUID *b): 0 when they are the same pointer or the 16 bytes match,
// else memcmp's result.
#include "rwa.h"
namespace fn_rwa_07F9C_GuidCompare {
using namespace rwa;

IOP_DECOMP(rwa, 0x7F9C, GuidCompare)
{
    const uint32_t a = arg(c, 0), b = arg(c, 1);
    frame(c, 0x18);
    if (a == b)
    {
        ret(c, 0);
        return;
    }
    ret(c, call(c, mod(c, stub::memcmp), a, b, 16));
}
} // namespace fn_rwa_07F9C_GuidCompare

// ===== 07FC8_GuidPoolOpen (was 07FC8_GuidPoolOpen.cpp) =====
// rwa 0x7FC8 GuidPoolOpen(): makes g_guidPool, the free list of 16-byte GUIDs (8 per block, 64-byte aligned).
// Returns 1, or 0 when it could not be made.
#include "rwa.h"
namespace fn_rwa_07FC8_GuidPoolOpen {
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650;

IOP_DECOMP(rwa, 0x7FC8, GuidPoolOpen)
{
    frame(c, 0x20);
    if (call(c, mod(c, FreeListCreate), 16, 8, 0x40, 0, mod(c, g_guidPool), 0x40802) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, mod(c, g_guidPoolOpen), 1);
    ret(c, 1);
}
} // namespace fn_rwa_07FC8_GuidPoolOpen

// ===== 08028_GuidPoolClose (was 08028_GuidPoolClose.cpp) =====
// rwa 0x8028 GuidPoolClose(): destroys g_guidPool. Returns nothing (v0 is FreeListDestroy's result).
#include "rwa.h"
namespace fn_rwa_08028_GuidPoolClose {
using namespace rwa;

static constexpr uint32_t FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x8028, GuidPoolClose)
{
    frame(c, 0x18);
    call(c, mod(c, FreeListDestroy), mod(c, g_guidPool));
    st32(c, mod(c, g_guidPoolOpen), 0);
}
} // namespace fn_rwa_08028_GuidPoolClose

// ===== 08054_IdentitySetName (was 08054_IdentitySetName.cpp) =====
// rwa 0x8054 IdentitySetName(Identity *id, const char *name): frees an owned name and points at name (not owned).
// Returns id.
#include "rwa.h"
namespace fn_rwa_08054_IdentitySetName {
using namespace rwa;

static constexpr uint32_t IdentityFreeName = 0x8114;

IOP_DECOMP(rwa, 0x8054, IdentitySetName)
{
    const uint32_t id = arg(c, 0), name = arg(c, 1);
    frame(c, 0x20);
    call(c, mod(c, IdentityFreeName), id);
    st32(c, id + identity::name, name);
    st32(c, id + identity::owns, ld32(c, id + identity::owns) & ~2u);
    ret(c, id);
}
} // namespace fn_rwa_08054_IdentitySetName

// ===== 0809C_IdentitySetGuid (was 0809C_IdentitySetGuid.cpp) =====
// rwa 0x809C IdentitySetGuid(Identity *id, const GUID *guid): frees an owned GUID and points at guid (not owned).
// Returns id.
#include "rwa.h"
namespace fn_rwa_0809C_IdentitySetGuid {
using namespace rwa;

static constexpr uint32_t IdentityFreeGuid = 0x8174;

IOP_DECOMP(rwa, 0x809C, IdentitySetGuid)
{
    const uint32_t id = arg(c, 0), guid = arg(c, 1);
    frame(c, 0x20);
    call(c, mod(c, IdentityFreeGuid), id);
    st32(c, id + identity::guid, guid);
    st32(c, id + identity::owns, ld32(c, id + identity::owns) & ~1u);
    ret(c, id);
}
} // namespace fn_rwa_0809C_IdentitySetGuid

// ===== 080E4_IdentityRelease (was 080E4_IdentityRelease.cpp) =====
// rwa 0x80E4 IdentityRelease(Identity *id): frees whatever GUID and name it owns. Returns id.
#include "rwa.h"
namespace fn_rwa_080E4_IdentityRelease {
using namespace rwa;

static constexpr uint32_t IdentityFreeName = 0x8114, IdentityFreeGuid = 0x8174;

IOP_DECOMP(rwa, 0x80E4, IdentityRelease)
{
    const uint32_t id = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, IdentityFreeGuid), id);
    call(c, mod(c, IdentityFreeName), id);
    ret(c, id);
}
} // namespace fn_rwa_080E4_IdentityRelease

// ===== 08114_IdentityFreeName (was 08114_IdentityFreeName.cpp) =====
// rwa 0x8114 IdentityFreeName(Identity *id): frees the name if it is owned (and clears the bit). Returns id.
#include "rwa.h"
namespace fn_rwa_08114_IdentityFreeName {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x8114, IdentityFreeName)
{
    const uint32_t id = arg(c, 0);
    frame(c, 0x18);
    const uint32_t name = ld32(c, id + identity::name);
    if (name != 0 && (ld32(c, id + identity::owns) & 2) != 0)
    {
        call(c, mod(c, MemFree), name);
        st32(c, id + identity::owns, ld32(c, id + identity::owns) & ~2u);
    }
    ret(c, id);
}
} // namespace fn_rwa_08114_IdentityFreeName

// ===== 08174_IdentityFreeGuid (was 08174_IdentityFreeGuid.cpp) =====
// rwa 0x8174 IdentityFreeGuid(Identity *id): gives an owned GUID back to g_guidPool (and clears the bit). Returns
// id.
#include "rwa.h"
namespace fn_rwa_08174_IdentityFreeGuid {
using namespace rwa;

static constexpr uint32_t FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x8174, IdentityFreeGuid)
{
    const uint32_t id = arg(c, 0);
    frame(c, 0x18);
    const uint32_t guid = ld32(c, id + identity::guid);
    if (guid != 0 && (ld32(c, id + identity::owns) & 1) != 0)
    {
        call(c, mod(c, FreeListFree), mod(c, g_guidPool), guid);
        st32(c, id + identity::owns, ld32(c, id + identity::owns) & ~1u);
    }
    ret(c, id);
}
} // namespace fn_rwa_08174_IdentityFreeGuid

// ===== 081D4_IdentityInit (was 081D4_IdentityInit.cpp) =====
// rwa 0x81D4 IdentityInit(Identity *id): no GUID, no name, owns nothing. Returns id.
#include "rwa.h"
namespace fn_rwa_081D4_IdentityInit {
using namespace rwa;

IOP_DECOMP(rwa, 0x81D4, IdentityInit)
{
    const uint32_t id = arg(c, 0);
    st32(c, id + identity::owns, 0);
    st32(c, id + identity::name, 0);
    st32(c, id + identity::guid, 0);
    ret(c, id);
}
} // namespace fn_rwa_081D4_IdentityInit

// ===== 081E8_GuidCopy (was 081E8_GuidCopy.cpp) =====
// rwa 0x81E8 GuidCopy(const GUID *src, GUID *dst, swap): copies the 16 bytes; with swap the three leading fields
// (a 32-bit and two 16-bit words) are byte-swapped on the way (through a stack copy). Returns src.
#include "rwa.h"
namespace fn_rwa_081E8_GuidCopy {
using namespace rwa;

static constexpr uint32_t PutSwapped = 0x5930;

IOP_DECOMP(rwa, 0x81E8, GuidCopy)
{
    const uint32_t src = arg(c, 0), dst = arg(c, 1), swap = arg(c, 2);
    const uint32_t fp = frame(c, 0x38);
    if (swap == 0)
    {
        call(c, mod(c, stub::memcpy), dst, src, 16);
        ret(c, src);
        return;
    }
    const uint32_t cursor = fp + 0x24, temp = fp + 0x28;
    st32(c, cursor, temp);
    call(c, mod(c, PutSwapped), cursor, src, 4);
    call(c, mod(c, PutSwapped), cursor, src + 4, 2);
    call(c, mod(c, PutSwapped), cursor, src + 6, 2);
    call(c, mod(c, stub::memcpy), ld32(c, cursor), src + 8, 8);
    call(c, mod(c, stub::memcpy), dst, temp, 16);
    ret(c, src);
}
} // namespace fn_rwa_081E8_GuidCopy

// ===== 0828C_NameCompare (was 0828C_NameCompare.cpp) =====
// rwa 0x828C NameCompare(const char *a, const char *b, n): compares up to n characters ignoring case; returns the
// difference of the first characters that differ (after folding), 0 when all n match. It does not stop at a
// terminating zero.
// Quirks kept: the two sides fold differently. A character of a is folded (bit 5 cleared) when it is 'A'..'z'
// (so '`' becomes '@'); a character of b when it is 'a'..'z' or below 'B' (so digits, punctuation, spaces and
// bytes 0x80 and up lose bit 5 too, and "0" never matches "0"). n = 0 compares 2^32 characters.
#include "rwa.h"
namespace fn_rwa_0828C_NameCompare {
using namespace rwa;

IOP_DECOMP(rwa, 0x828C, NameCompare)
{
    uint32_t a = arg(c, 0), b = arg(c, 1), n = arg(c, 2);
    do
    {
        int32_t ca = lds8(c, a);
        if (ca >= 'A' && ca < '{')
            ca = static_cast<int8_t>(ca & ~0x20);
        int32_t cb = lds8(c, b);
        if (cb < 'B' || (cb >= 'a' && cb < '{'))
            cb = static_cast<int8_t>(cb & ~0x20);
        if (ca != cb)
        {
            ret(c, static_cast<uint32_t>(ca - cb));
            return;
        }
        ++a;
        ++b;
    } while (--n != 0);
    ret(c, 0);
}
} // namespace fn_rwa_0828C_NameCompare

// ===== 0836C_FormatBlockSize (was 0836C_FormatBlockSize.cpp) =====
// rwa 0x836C uint32_t FormatBlockSize(const WaveFormat *f): the bytes in one block of the format's data type:
// PCM bits/8; fixed 16, 4 or 8 for three types; for the two ADPCM-like types 0x24 in mono, else 4; for the
// MPEG-like type 144 * samples-per-frame (ext word, default 0x1F400) / rate (default 48000); 0 for anything else.
#include "rwa.h"
namespace fn_rwa_0836C_FormatBlockSize {
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x836C, FormatBlockSize)
{
    const uint32_t f = arg(c, 0);
    frame(c, 0x18);
    auto is = [&](uint32_t guid) { return call(c, mod(c, GuidCompare), ld32(c, f + wfmt::dataType), mod(c, guid)) == 0; };
    if (is(s_guidPcm))
        ret(c, ld8(c, f + wfmt::bits) >> 3);
    else if (is(s_guid16))
        ret(c, 16);
    else if (is(s_guid4))
        ret(c, 4);
    else if (is(s_guid8))
        ret(c, 8);
    else if (is(s_guidAdpcmA) || is(s_guidAdpcmB))
        ret(c, ld8(c, f + wfmt::channels) == 1 ? 0x24 : 4);
    else if (is(s_guidMpeg))
    {
        const uint32_t ext = ld32(c, f + wfmt::ext);
        const uint32_t frameSamples = ext != 0 ? ld32(c, ext) : 0x1F400;
        const uint32_t rate = ld32(c, f + wfmt::sampleRate) != 0 ? ld32(c, f + wfmt::sampleRate) : 48000;
        ret(c, divu(frameSamples * 144, rate));
    }
    else
        ret(c, 0);
}
} // namespace fn_rwa_0836C_FormatBlockSize

// ===== 084E0_FormatFromDesc (was 084E0_FormatFromDesc.cpp) =====
// rwa 0x84E0 FormatFromDesc(const FormatDesc *d, WaveFormat *f, int clear): copies a format description's data
// type, bits, channels and flag bits 1 and 4 into f (zeroing f first when clear). Returns nothing.
#include "rwa.h"
namespace fn_rwa_084E0_FormatFromDesc {
using namespace rwa;

IOP_DECOMP(rwa, 0x84E0, FormatFromDesc)
{
    const uint32_t d = arg(c, 0), f = arg(c, 1);
    if (arg(c, 2) != 0)
    {
        st32(c, f + 0x0, 0);
        st32(c, f + 0x4, 0);
        st32(c, f + 0x8, 0);
        st8(c, f + 0xC, 0);
        st8(c, f + 0xD, 0);
        st8(c, f + 0x18, 0);
        st8(c, f + 0x19, 0);
        st32(c, f + 0x10, 0);
        st32(c, f + 0x14, 0);
    }
    st8(c, f + wfmt::bits, ld8(c, d + 4));
    st32(c, f + wfmt::dataType, ld32(c, d));
    st8(c, f + wfmt::channels, ld8(c, d + 5));
    st8(c, f + wfmt::flags, 0);
    if (ld8(c, d + 0x10) & 1)
        st8(c, f + wfmt::flags, ld8(c, f + wfmt::flags) | 1);
    if (ld8(c, d + 0x10) & 4)
        st8(c, f + wfmt::flags, ld8(c, f + wfmt::flags) | 4);
}
} // namespace fn_rwa_084E0_FormatFromDesc

// ===== 08584_FormatMatchesDesc (was 08584_FormatMatchesDesc.cpp) =====
// rwa 0x8584 int FormatMatchesDesc(const FormatDesc *d, const WaveFormat *f): 1 when f has the description's
// channels and bits, a rate within [d->minRate (+8), d->maxRate (+0xC)], its data type and the same flag bit 1.
#include "rwa.h"
namespace fn_rwa_08584_FormatMatchesDesc {
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x8584, FormatMatchesDesc)
{
    const uint32_t d = arg(c, 0), f = arg(c, 1);
    frame(c, 0x20);
    uint32_t r = ld8(c, f + wfmt::channels) == ld8(c, d + 5);
    if (r)
        r = ld8(c, f + wfmt::bits) == ld8(c, d + 4);
    if (r)
        r = !(ld32(c, f + wfmt::sampleRate) < ld32(c, d + 8));
    if (r)
        r = !(ld32(c, d + 0xC) < ld32(c, f + wfmt::sampleRate));
    if (r)
        r = call(c, mod(c, GuidCompare), ld32(c, f + wfmt::dataType), ld32(c, d)) == 0;
    if (r)
        r = (ld8(c, f + wfmt::flags) & 1) == (ld8(c, d + 0x10) & 1);
    ret(c, r);
}
} // namespace fn_rwa_08584_FormatMatchesDesc

// ===== 08650_FormatSize (was 08650_FormatSize.cpp) =====
// rwa 0x8650 uint32_t FormatSize(const WaveFormat *f): the bytes a copy of f takes: 0x1C, 0x10 more with a data
// type, plus the extension.
#include "rwa.h"
namespace fn_rwa_08650_FormatSize {
using namespace rwa;

IOP_DECOMP(rwa, 0x8650, FormatSize)
{
    const uint32_t f = arg(c, 0);
    uint32_t size = ld32(c, f + wfmt::dataType) != 0 ? 0x2C : 0x1C;
    if (ld32(c, f + wfmt::ext) != 0)
        size += ld32(c, f + wfmt::extSize);
    ret(c, size);
}
} // namespace fn_rwa_08650_FormatSize

// ===== 08688_FormatSerialise (was 08688_FormatSerialise.cpp) =====
// rwa 0x8688 WaveFormat *FormatSerialise(WaveFormat *f, uint8_t *buf, int write, int swap): writes f to buf
// (write != 0) or reads it back from buf into f, in the layout FormatSize gives: the 0x1C-byte record (with swap
// each field byte-swapped, the data type pointer as a 0/1 word and two zero bytes after each byte pair), then the
// data type GUID, then the extension. Writing marks f's flag 2; reading points f's data type at the known GUID
// (0 when unknown: returns 0) and its extension into buf. Returns f.
#include "rwa.h"
namespace fn_rwa_08688_FormatSerialise {
using namespace rwa;

static constexpr uint32_t PutSwapped = 0x5930, GuidCopy = 0x81E8, DataTypeFind = 0x897C;

// the 0x1C-byte record, field by field through PutSwapped, from src to the cursor at cursorAt
static void putRecord(Ctx &c, uint32_t cursorAt, const uint32_t fields[9])
{
    static const uint32_t sizes[9] = {4, 4, 4, 1, 1, 4, 4, 1, 1};
    for (int i = 0; i < 9; ++i)
    {
        call(c, mod(c, PutSwapped), cursorAt, fields[i], sizes[i]);
        if (i == 4 || i == 8)
        {
            call(c, mod(c, stub::memset), ld32(c, cursorAt), 0, 2);
            st32(c, cursorAt, ld32(c, cursorAt) + 2);
        }
    }
}

IOP_DECOMP(rwa, 0x8688, FormatSerialise)
{
    const uint32_t f = arg(c, 0), buf = arg(c, 1), write = arg(c, 2), swap = arg(c, 3);
    const uint32_t fr = frame(c, 0x30);
    if (write != 0)
    {
        const uint32_t cursor = fr + 0x2C, hasType = fr + 0x28;
        st32(c, cursor, buf);
        if (swap != 0)
        {
            st32(c, hasType, ld32(c, f + wfmt::dataType) != 0);
            const uint32_t fields[9] = {f, hasType, f + 8, f + 0xC, f + 0xD, f + 0x10, f + 0x14, f + 0x18, f + 0x19};
            putRecord(c, cursor, fields);
        }
        else
        {
            call(c, mod(c, stub::memcpy), buf, f, 0x1C);
            st32(c, cursor, ld32(c, cursor) + 0x1C);
        }
        if (const uint32_t type = ld32(c, f + wfmt::dataType); type != 0)
        {
            call(c, mod(c, GuidCopy), type, ld32(c, cursor), swap);
            st32(c, cursor, ld32(c, cursor) + 0x10);
        }
        if (const uint32_t ext = ld32(c, f + wfmt::ext); ext != 0)
        {
            call(c, mod(c, stub::memcpy), ld32(c, cursor), ext, ld32(c, f + wfmt::extSize));
            st32(c, cursor, ld32(c, cursor) + ld32(c, f + wfmt::extSize));
            st8(c, f + wfmt::flags, ld8(c, f + wfmt::flags) | 2);
        }
        ret(c, f);
        return;
    }

    uint32_t p = buf;
    if (swap != 0)
    {
        const uint32_t cursor = fr + 0x24;
        st32(c, cursor, f);
        const uint32_t fields[9] = {p, p + 4, p + 8, p + 0xC, p + 0xD, p + 0x10, p + 0x14, p + 0x18, p + 0x19};
        putRecord(c, cursor, fields);
    }
    else
        call(c, mod(c, stub::memcpy), f, p, 0x1C);
    p += 0x1C;
    if (ld32(c, f + wfmt::dataType) != 0)
    {
        call(c, mod(c, GuidCopy), p, p, swap);
        st32(c, f + wfmt::dataType, call(c, mod(c, DataTypeFind), p));
        if (ld32(c, f + wfmt::dataType) == 0)
        {
            ret(c, 0);
            return;
        }
        p += 0x10;
    }
    if (ld32(c, f + wfmt::ext) != 0)
        st32(c, f + wfmt::ext, p);
    ret(c, f);
}
} // namespace fn_rwa_08688_FormatSerialise
