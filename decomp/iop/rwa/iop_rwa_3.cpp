// IOP module rwa, part 3 of 7 (75 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0897C_DataTypeFind
//   08A04_FormatBlockSamples
//   08BC4_HeapsOpen
//   08C3C_HeapsClose
//   08C9C_HeapCreate
//   08DB8_HeapAddChunk
//   08E14_HeapDestroy
//   08E90_HeapFreeRecord
//   08EC8_HeapAlloc
//   08FA8_HeapFree
//   09084_ChunkCreate
//   090F0_ChunkFree
//   090F8_ChunkAlloc
//   091D0_ChunkRelease
//   09248_ChunkIsEmpty
//   09264_ReaderCallback
//   092F0_ReaderOnOpen
//   09338_StreamOpen
//   093C4_ReaderClose
//   0941C_ReaderCancel
//   09468_ReaderRead
//   094C8_ReaderSeek
//   0951C_ReaderOnSearch
//   096F0_ReaderStart
//   09768_ReaderNextChunk
//   097C8_ReaderTell
//   097E8_StreamAlloc
//   097F4_StreamFree
//   097FC_PlayerInit
//   098BC_PlayerFinished
//   09968_PlayerStop
//   099F4_PlayerDefaults
//   09A20_PlayerReleaseBinding
//   09A30_Return0
//   09A38_PlayerGetState
//   09A60_PlayerStateGetter
//   09A74_PlayerSetMode
//   09B54_PlayerFinishGetter
//   09B84_PlayerBufferGetter
//   09B94_BindingExchange
//   09BF0_CallbackCall
//   09C0C_BindingCallInput
//   09C30_BindingCallOutput
//   09C54_BindingGetOutput
//   09C90_BindingSetInput
//   09CCC_BindingSetInput2
//   09D08_BindingGetOutput2
//   09D44_RingInit
//   09D5C_RingPush
//   09DC4_RingPop
//   09DF8_StreamPortCreate
//   09E74_StrICmp
//   09F24_SysAllocEntry
//   09F2C_SysReallocEntry
//   09F34_SysCallocEntry
//   09F3C_PlatformInit
//   0A06C_Return1_A06C
//   0A074_Return1_A074
//   0A07C_Return1_A07C
//   0A084_Return1_A084
//   0A08C_Return1_A08C
//   0A094_SysAlloc
//   0A0DC_SysFree
//   0A118_SysRealloc
//   0A204_SysCalloc
//   0A278_StrUpr
//   0A2B8_OutputSubmitHalf
//   0A348_VoiceThread
//   0A3F0_SpuOpen
//   0A728_SpuClose
//   0A7CC_SpuSetKeys
//   0A8EC_SpuUpdate
//   0AE70_SpuSetMasterVolume
//   0AEAC_TransferFillBlocks
//   0AF60_TransferStart

// ===== 0897C_DataTypeFind (was 0897C_DataTypeFind.cpp) =====
// rwa 0x897C const Guid *DataTypeFind(const Guid *guid): the known data type GUID equal to guid, or 0.
#include "rwa.h"
namespace fn_rwa_0897C_DataTypeFind {
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x897C, DataTypeFind)
{
    const uint32_t guid = arg(c, 0);
    frame(c, 0x20);
    for (uint32_t i = 0; i < 9; ++i)
        if (call(c, mod(c, GuidCompare), ld32(c, mod(c, g_dataTypes) + 4 * i), guid) == 0)
        {
            ret(c, ld32(c, mod(c, g_dataTypes) + 4 * i));
            return;
        }
    ret(c, 0);
}
} // namespace fn_rwa_0897C_DataTypeFind

// ===== 08A04_FormatBlockSamples (was 08A04_FormatBlockSamples.cpp) =====
// rwa 0x8A04 uint32_t FormatBlockSamples(const WaveFormat *f): the samples in one block of the format's data
// type: PCM 1, then 0x1C, 1, 0x600, 0xE for four fixed types; the ADPCM-like types 0x40 in mono, else the mono
// count over the number of mono blocks in one block; the MPEG-like types 0x480. Quirk kept: the last test is
// inverted, so the third MPEG-like type gives 0 and every unknown type 0x180.
#include "rwa.h"
namespace fn_rwa_08A04_FormatBlockSamples {
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C, FormatBlockSize = 0x836C;

IOP_DECOMP(rwa, 0x8A04, FormatBlockSamples)
{
    const uint32_t f = arg(c, 0);
    const uint32_t fr = frame(c, 0x38);
    auto is = [&](uint32_t guid) { return call(c, mod(c, GuidCompare), ld32(c, f + wfmt::dataType), mod(c, guid)) == 0; };
    if (is(s_guidPcm))
        ret(c, 1);
    else if (is(s_guid16))
        ret(c, 0x1C);
    else if (is(s_guid4))
        ret(c, 1);
    else if (is(s_guid600))
        ret(c, 0x600);
    else if (is(s_guid8))
        ret(c, 0xE);
    else if (is(s_guidAdpcmA) || is(s_guidAdpcmB))
    {
        if (ld8(c, f + wfmt::channels) == 1)
        {
            ret(c, 0x40);
            return;
        }
        const uint32_t mono = fr + 0x1C;
        call(c, mod(c, stub::memcpy), mono, f, 0x1C);
        st8(c, mono + wfmt::channels, 1);
        const uint32_t monoBlock = call(c, mod(c, FormatBlockSize), mono);
        const uint32_t blocks = divu(monoBlock, call(c, mod(c, FormatBlockSize), f));
        ret(c, divu(call(c, mod(c, 0x8A04), mono), blocks));
    }
    else if (is(s_guidMpeg) || is(s_guidMpeg2))
        ret(c, 0x480);
    else if (is(s_guidMpeg3))
        ret(c, 0);
    else
        ret(c, 0x180);
}
} // namespace fn_rwa_08A04_FormatBlockSamples

// ===== 08BC4_HeapsOpen (was 08BC4_HeapsOpen.cpp) =====
// rwa 0x8BC4 int HeapsOpen(): empties g_heaps and makes the FreeList of Heap records (8 per block, 64-aligned).
// Returns 1, or 0.
#include "rwa.h"
namespace fn_rwa_08BC4_HeapsOpen {
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650;

IOP_DECOMP(rwa, 0x8BC4, HeapsOpen)
{
    frame(c, 0x20);
    st32(c, mod(c, g_heaps), mod(c, g_heaps));
    st32(c, mod(c, g_heaps) + 4, mod(c, g_heaps));
    if (call(c, mod(c, FreeListCreate), 0x1C, 8, 0x40, 0, mod(c, g_heapPool), 0x40800) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, mod(c, g_heapsOpen), 1);
    ret(c, 1);
}
} // namespace fn_rwa_08BC4_HeapsOpen

// ===== 08C3C_HeapsClose (was 08C3C_HeapsClose.cpp) =====
// rwa 0x8C3C HeapsClose(): destroys every Heap and the record FreeList.
#include "rwa.h"
namespace fn_rwa_08C3C_HeapsClose {
using namespace rwa;

static constexpr uint32_t HeapDestroy = 0x8E14, FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x8C3C, HeapsClose)
{
    frame(c, 0x18);
    const uint32_t head = mod(c, g_heaps);
    for (uint32_t lk = ld32(c, head); lk != head; lk = ld32(c, head))
        call(c, mod(c, HeapDestroy), lk - heap::link);
    c.v0 = head;
    call(c, mod(c, FreeListDestroy), mod(c, g_heapPool));
    st32(c, mod(c, g_heapsOpen), 0);
}
} // namespace fn_rwa_08C3C_HeapsClose

// ===== 08C9C_HeapCreate (was 08C9C_HeapCreate.cpp) =====
// rwa 0x8C9C Heap *HeapCreate(entrySize, count, alignment, chunks, Heap *space): a Heap whose chunks hold count
// entries of entrySize (each with its 12-byte header) plus the alignment and the chunk header, linked at the head
// of g_heaps, with chunks chunks made up front. The record is space (flag 1) or from g_heapPool. Returns it, or 0
// (a chunk that can't be made destroys the Heap again).
#include "rwa.h"
namespace fn_rwa_08C9C_HeapCreate {
using namespace rwa;

static constexpr uint32_t FreeListAlloc = 0x3970, HeapAddChunk = 0x8DB8, HeapDestroy = 0x8E14;

IOP_DECOMP(rwa, 0x8C9C, HeapCreate)
{
    const uint32_t entrySize = arg(c, 0), count = arg(c, 1), alignment = arg(c, 2);
    uint32_t chunks = arg(c, 3), h = arg(c, 4);
    frame(c, 0x28);
    if (h == 0)
    {
        h = call(c, mod(c, FreeListAlloc), mod(c, g_heapPool), 0x30800);
        if (h == 0)
        {
            ret(c, 0);
            return;
        }
        st32(c, h + heap::flags, 0);
    }
    else
        st32(c, h + heap::flags, 1);
    st32(c, h + heap::alignment, alignment);
    st32(c, h + heap::chunkSize, alignment + (entrySize + 0xC) * count + 0x1C);
    st32(c, h + heap::chunks, h + heap::chunks);
    st32(c, h + heap::chunks + 4, h + heap::chunks);
    const uint32_t head = mod(c, g_heaps), lk = h + heap::link;
    st32(c, lk + link::next, ld32(c, head));
    st32(c, lk + link::prev, head);
    st32(c, ld32(c, head) + link::prev, lk);
    st32(c, head, lk);
    while (chunks-- != 0)
        if (call(c, mod(c, HeapAddChunk), h) == 0)
        {
            call(c, mod(c, HeapDestroy), h);
            ret(c, 0);
            return;
        }
    ret(c, h);
}
} // namespace fn_rwa_08C9C_HeapCreate

// ===== 08DB8_HeapAddChunk (was 08DB8_HeapAddChunk.cpp) =====
// rwa 0x8DB8 Chunk *HeapAddChunk(Heap *h): a new chunk at the head of the heap's chunk list, or 0.
#include "rwa.h"
namespace fn_rwa_08DB8_HeapAddChunk {
using namespace rwa;

static constexpr uint32_t ChunkCreate = 0x9084;

IOP_DECOMP(rwa, 0x8DB8, HeapAddChunk)
{
    const uint32_t h = arg(c, 0);
    frame(c, 0x18);
    const uint32_t ch = call(c, mod(c, ChunkCreate), ld32(c, h + heap::chunkSize));
    if (ch == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t head = h + heap::chunks;
    st32(c, ch + link::next, ld32(c, head));
    st32(c, ch + link::prev, head);
    st32(c, ld32(c, head) + link::prev, ch);
    st32(c, head, ch);
    ret(c, ch);
}
} // namespace fn_rwa_08DB8_HeapAddChunk

// ===== 08E14_HeapDestroy (was 08E14_HeapDestroy.cpp) =====
// rwa 0x8E14 HeapDestroy(Heap *h): frees every chunk, takes the heap out of g_heaps and frees its record.
#include "rwa.h"
namespace fn_rwa_08E14_HeapDestroy {
using namespace rwa;

static constexpr uint32_t ChunkFree = 0x90F0, HeapFreeRecord = 0x8E90;

IOP_DECOMP(rwa, 0x8E14, HeapDestroy)
{
    const uint32_t h = arg(c, 0);
    frame(c, 0x18);
    const uint32_t head = h + heap::chunks;
    for (uint32_t ch = ld32(c, head); ch != head; ch = ld32(c, head))
    {
        st32(c, ld32(c, ch + link::prev) + link::next, ld32(c, ch + link::next));
        st32(c, ld32(c, ch + link::next) + link::prev, ld32(c, ch + link::prev));
        call(c, mod(c, ChunkFree), ch);
    }
    const uint32_t lk = h + heap::link;
    st32(c, ld32(c, lk + link::prev) + link::next, ld32(c, lk + link::next));
    st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
    call(c, mod(c, HeapFreeRecord), h);
}
} // namespace fn_rwa_08E14_HeapDestroy

// ===== 08E90_HeapFreeRecord (was 08E90_HeapFreeRecord.cpp) =====
// rwa 0x8E90 HeapFreeRecord(Heap *h): gives the record back to g_heapPool (unless it is the caller's, flag 1).
#include "rwa.h"
namespace fn_rwa_08E90_HeapFreeRecord {
using namespace rwa;

static constexpr uint32_t FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x8E90, HeapFreeRecord)
{
    const uint32_t h = arg(c, 0);
    frame(c, 0x18);
    if ((ld32(c, h + heap::flags) & 1) == 0)
        call(c, mod(c, FreeListFree), mod(c, g_heapPool), h);
}
} // namespace fn_rwa_08E90_HeapFreeRecord

// ===== 08EC8_HeapAlloc (was 08EC8_HeapAlloc.cpp) =====
// rwa 0x8EC8 void *HeapAlloc(Heap *h, uint32_t size): size bytes from the first chunk with room (ChunkAlloc), or
// from a new chunk put at the head of the list. Returns 0 when no chunk can be made.
#include "rwa.h"
namespace fn_rwa_08EC8_HeapAlloc {
using namespace rwa;

static constexpr uint32_t ChunkAlloc = 0x90F8, ChunkCreate = 0x9084;

IOP_DECOMP(rwa, 0x8EC8, HeapAlloc)
{
    const uint32_t h = arg(c, 0), size = arg(c, 1);
    frame(c, 0x28);
    const uint32_t head = h + heap::chunks;
    uint32_t p = 0;
    for (uint32_t ch = ld32(c, head); ch != head;)
    {
        p = call(c, mod(c, ChunkAlloc), ch, size, ld32(c, h + heap::alignment));
        ch = ld32(c, ch);
        if (p != 0)
            break;
    }
    if (p == 0)
    {
        const uint32_t ch = call(c, mod(c, ChunkCreate), ld32(c, h + heap::chunkSize));
        if (ch == 0)
        {
            ret(c, 0);
            return;
        }
        st32(c, ch + link::next, ld32(c, head));
        st32(c, ch + link::prev, head);
        st32(c, ld32(c, head) + link::prev, ch);
        st32(c, head, ch);
        p = call(c, mod(c, ChunkAlloc), ch, size, ld32(c, h + heap::alignment));
    }
    ret(c, p);
}
} // namespace fn_rwa_08EC8_HeapAlloc

// ===== 08FA8_HeapFree (was 08FA8_HeapFree.cpp) =====
// rwa 0x8FA8 HeapFree(Heap *h, void *p): returns p to the chunk it lies in (strictly inside the chunk's span).
// A chunk left empty is freed, except that the last chunk is kept (put back at the head). Returns nothing.
#include "rwa.h"
namespace fn_rwa_08FA8_HeapFree {
using namespace rwa;

static constexpr uint32_t ChunkRelease = 0x91D0, ChunkIsEmpty = 0x9248, ChunkFree = 0x90F0;

IOP_DECOMP(rwa, 0x8FA8, HeapFree)
{
    const uint32_t h = arg(c, 0), p = arg(c, 1);
    frame(c, 0x20);
    const uint32_t head = h + heap::chunks;
    for (uint32_t ch = ld32(c, head); ch != head; ch = ld32(c, ch))
    {
        if (!(ch < p && p < ch + ld32(c, h + heap::chunkSize)))
            continue;
        call(c, mod(c, ChunkRelease), ch, p);
        if (call(c, mod(c, ChunkIsEmpty), ch) == 0)
            return;
        st32(c, ld32(c, ch + link::prev) + link::next, ld32(c, ch + link::next));
        st32(c, ld32(c, ch + link::next) + link::prev, ld32(c, ch + link::prev));
        if (ld32(c, head) == head)
        {
            st32(c, ch + link::next, ld32(c, head));
            st32(c, ch + link::prev, head);
            st32(c, ld32(c, head) + link::prev, ch);
            st32(c, head, ch);
        }
        else
            call(c, mod(c, ChunkFree), ch);
        return;
    }
}
} // namespace fn_rwa_08FA8_HeapFree

// ===== 09084_ChunkCreate (was 09084_ChunkCreate.cpp) =====
// rwa 0x9084 Chunk *ChunkCreate(uint32_t size): a MemAlloc'd chunk of size bytes holding one empty block
// header right after the chunk header (its next is the chunk's end). Returns it, or 0.
#include "rwa.h"
namespace fn_rwa_09084_ChunkCreate {
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC;

IOP_DECOMP(rwa, 0x9084, ChunkCreate)
{
    const uint32_t size = arg(c, 0);
    frame(c, 0x18);
    saveRa(c, 0x14); // the allocator hook reads this slot as a stack argument
    const uint32_t ch = call(c, mod(c, MemAlloc), size, 0x30800);
    if (ch == 0)
        return;
    st32(c, ch + 8, ch + 0x10);
    st32(c, ch + 0xC, ch + size);
    st32(c, ld32(c, ch + 8) + 8, 0);
    st32(c, ld32(c, ch + 8) + 4, 0);
    st32(c, ld32(c, ch + 8), ld32(c, ch + 0xC));
}
} // namespace fn_rwa_09084_ChunkCreate

// ===== 090F0_ChunkFree (was 090F0_ChunkFree.cpp) =====
// rwa 0x90F0 ChunkFree(Chunk *ch): a tail call of MemFree (a1-a3 pass through as they came).
#include "rwa.h"
namespace fn_rwa_090F0_ChunkFree {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x90F0, ChunkFree) { call(c, mod(c, MemFree), c.a[0], c.a[1], c.a[2], c.a[3]); }
} // namespace fn_rwa_090F0_ChunkFree

// ===== 090F8_ChunkAlloc (was 090F8_ChunkAlloc.cpp) =====
// rwa 0x90F8 void *ChunkAlloc(Chunk *ch, uint32_t size, uint32_t alignment): first fit: walks the chunk's
// blocks for a gap after a block big enough for a header and size bytes with the data aligned, links a new block
// header there and returns its data, or 0.
#include "rwa.h"
namespace fn_rwa_090F8_ChunkAlloc {
using namespace rwa;

IOP_DECOMP(rwa, 0x90F8, ChunkAlloc)
{
    const uint32_t ch = arg(c, 0), size = arg(c, 1), mask = arg(c, 2) - 1;
    const uint32_t need = size + 0xC;
    uint32_t block = ld32(c, ch + 8), found = 0;
    for (;;)
    {
        const uint32_t next = ld32(c, block), used = ld32(c, block + 8);
        if ((next - block) - (used + 0xC) >= need)
        {
            const uint32_t end = block + used + 0xC;
            found = ((end + 0xC + mask) & ~mask) - 0xC;
            if (!(next < found + need) && !(found < end))
                break;
            found = 0;
        }
        block = next;
        if (next == ld32(c, ch + 0xC))
            break;
    }
    if (found == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, found, ld32(c, block));
    st32(c, found + 4, block);
    if (ld32(c, found) != ld32(c, ch + 0xC))
        st32(c, ld32(c, found) + 4, found);
    if (ld32(c, found + 4) != ld32(c, ch + 0xC))
        st32(c, ld32(c, found + 4), found);
    st32(c, found + 8, size);
    ret(c, found + 0xC);
}
} // namespace fn_rwa_090F8_ChunkAlloc

// ===== 091D0_ChunkRelease (was 091D0_ChunkRelease.cpp) =====
// rwa 0x91D0 ChunkRelease(Chunk *ch, void *p): unlinks the block whose data is p (the chunk's end stands in for
// a missing neighbour). Returns nothing.
#include "rwa.h"
namespace fn_rwa_091D0_ChunkRelease {
using namespace rwa;

IOP_DECOMP(rwa, 0x91D0, ChunkRelease)
{
    const uint32_t ch = arg(c, 0), p = arg(c, 1);
    uint32_t block = ld32(c, ch + 8);
    do
    {
        if (block + 0xC == p)
        {
            const uint32_t prev = ld32(c, block + 4);
            if (prev != ld32(c, ch + 0xC))
                st32(c, prev, ld32(c, block));
            const uint32_t next = ld32(c, block);
            if (next != ld32(c, ch + 0xC))
                st32(c, next + 4, ld32(c, block + 4));
            return;
        }
        block = ld32(c, block);
    } while (block != ld32(c, ch + 0xC));
}
} // namespace fn_rwa_091D0_ChunkRelease

// ===== 09248_ChunkIsEmpty (was 09248_ChunkIsEmpty.cpp) =====
// rwa 0x9248 int ChunkIsEmpty(const Chunk *ch): 1 when the first block is the only one (its next is the end).
#include "rwa.h"
namespace fn_rwa_09248_ChunkIsEmpty {
using namespace rwa;

IOP_DECOMP(rwa, 0x9248, ChunkIsEmpty) { ret(c, ld32(c, ld32(c, arg(c, 0) + 8)) == ld32(c, arg(c, 0) + 0xC)); }
} // namespace fn_rwa_09248_ChunkIsEmpty

// ===== 09264_ReaderCallback (was 09264_ReaderCallback.cpp) =====
// rwa 0x9264 ReaderCallback(a0, a1, a2, a3, Reader *r): where the file I/O reports back: by the reader's state,
// straight to the reader's callback with its param (3: a plain read or seek), to the chunk search (2,
// ReaderOnSearch) or to ReaderOnOpen (1). Other states: nothing. Returns what the handler returns.
#include "rwa.h"
namespace fn_rwa_09264_ReaderCallback {
using namespace rwa;

static constexpr uint32_t ReaderOnOpen = 0x92F0, ReaderOnSearch = 0x951C;

IOP_DECOMP(rwa, 0x9264, ReaderCallback)
{
    const uint32_t r = arg(c, 4);
    frame(c, 0x20);
    switch (ld32(c, r + reader::state))
    {
    case 3: call(c, ld32(c, r + reader::callback), c.a[0], c.a[1], c.a[2], c.a[3], ld32(c, r + reader::param)); break;
    case 2: call(c, mod(c, ReaderOnSearch), c.a[0], c.a[1], c.a[2], c.a[3], r); break;
    case 1: call(c, mod(c, ReaderOnOpen), c.a[0], c.a[1], c.a[2], c.a[3], r); break;
    default: break;
    }
}
} // namespace fn_rwa_09264_ReaderCallback

// ===== 092F0_ReaderOnOpen (was 092F0_ReaderOnOpen.cpp) =====
// rwa 0x92F0 ReaderOnOpen(handle, a1, a2, a3, Reader *r): keeps the opened file's handle in the stream, then
// passes everything on to the reader's callback (with its param). Returns what that returns.
#include "rwa.h"
namespace fn_rwa_092F0_ReaderOnOpen {
using namespace rwa;

IOP_DECOMP(rwa, 0x92F0, ReaderOnOpen)
{
    const uint32_t r = arg(c, 4);
    frame(c, 0x20);
    st32(c, ld32(c, r + reader::stream) + 0xC, c.a[0]);
    c.v0 = ld32(c, r + reader::callback); // jalr v0
    call(c, c.v0, c.a[0], c.a[1], c.a[2], c.a[3], ld32(c, r + reader::param));
}
} // namespace fn_rwa_092F0_ReaderOnOpen

// ===== 09338_StreamOpen (was 09338_StreamOpen.cpp) =====
// rwa 0x9338 Stream *StreamOpen(Stream *s, Reader *r, mode, a3, name, callback, param): sets up the stream; a
// file stream (mode 2) also binds the reader to it (state 1: opening) and asks the file I/O to open name with
// s_openMode, reporting to ReaderCallback. Returns s.
#include "rwa.h"
namespace fn_rwa_09338_StreamOpen {
using namespace rwa;

IOP_DECOMP(rwa, 0x9338, StreamOpen)
{
    const uint32_t s = arg(c, 0), r = arg(c, 1), mode = arg(c, 2);
    frame(c, 0x18);
    st32(c, s + 8, 0);
    st32(c, s + 0, mode);
    st32(c, s + 4, arg(c, 3));
    if (mode == 2)
    {
        st32(c, r + reader::stream, s);
        st32(c, r + reader::callback, arg(c, 5));
        st32(c, r + reader::param, arg(c, 6));
        st32(c, r + reader::state, 1);
        c.v0 = FileIo(c, fileio::open); // jalr v0
        call(c, c.v0, arg(c, 4), mod(c, s_openMode), mod(c, kReaderCallback), r);
    }
    ret(c, s);
}
} // namespace fn_rwa_09338_StreamOpen

// ===== 093C4_ReaderClose (was 093C4_ReaderClose.cpp) =====
// rwa 0x93C4 ReaderClose(Reader *r): cancels what the reader has pending (ReaderCancel) and closes a file
// stream's handle.
#include "rwa.h"
namespace fn_rwa_093C4_ReaderClose {
using namespace rwa;

static constexpr uint32_t ReaderCancel = 0x941C;

IOP_DECOMP(rwa, 0x93C4, ReaderClose)
{
    const uint32_t r = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, ReaderCancel), r);
    const uint32_t s = ld32(c, r + reader::stream);
    if (ld32(c, s) == 2)
    {
        c.v0 = FileIo(c, fileio::close); // jalr v0
        call(c, c.v0, ld32(c, s + 0xC), s);
    }
}
} // namespace fn_rwa_093C4_ReaderClose

// ===== 0941C_ReaderCancel (was 0941C_ReaderCancel.cpp) =====
// rwa 0x941C ReaderCancel(Reader *r): cancels the file I/O pending on a file stream's handle.
#include "rwa.h"
namespace fn_rwa_0941C_ReaderCancel {
using namespace rwa;

IOP_DECOMP(rwa, 0x941C, ReaderCancel)
{
    const uint32_t r = arg(c, 0);
    frame(c, 0x18);
    const uint32_t s = ld32(c, r + reader::stream);
    if (ld32(c, s) == 2)
    {
        c.v0 = FileIo(c, fileio::cancel); // jalr v0
        call(c, c.v0, ld32(c, s + 0xC), s);
    }
}
} // namespace fn_rwa_0941C_ReaderCancel

// ===== 09468_ReaderRead (was 09468_ReaderRead.cpp) =====
// rwa 0x9468 ReaderRead(Reader *r, void *buf, uint32_t size, callback, param): reads size bytes into buf
// (state 3), reporting to callback(param) through ReaderCallback.
#include "rwa.h"
namespace fn_rwa_09468_ReaderRead {
using namespace rwa;

IOP_DECOMP(rwa, 0x9468, ReaderRead)
{
    const uint32_t r = arg(c, 0);
    frame(c, 0x20);
    st32(c, r + reader::callback, arg(c, 3));
    st32(c, r + reader::param, arg(c, 4));
    st32(c, r + reader::state, 3);
    c.v0 = FileIo(c, fileio::read); // jalr v0
    call(c, c.v0, arg(c, 1), arg(c, 2), 1, ReaderHandle(c, r), mod(c, kReaderCallback), r);
}
} // namespace fn_rwa_09468_ReaderRead

// ===== 094C8_ReaderSeek (was 094C8_ReaderSeek.cpp) =====
// rwa 0x94C8 ReaderSeek(Reader *r, uint32_t pos, callback, param): seeks to pos from the start (state 3),
// reporting to callback(param) through ReaderCallback.
#include "rwa.h"
namespace fn_rwa_094C8_ReaderSeek {
using namespace rwa;

IOP_DECOMP(rwa, 0x94C8, ReaderSeek)
{
    const uint32_t r = arg(c, 0);
    frame(c, 0x20);
    st32(c, r + reader::callback, arg(c, 2));
    st32(c, r + reader::param, arg(c, 3));
    st32(c, r + reader::state, 3);
    c.v0 = FileIo(c, fileio::seek); // jalr v0
    call(c, c.v0, ReaderHandle(c, r), arg(c, 1), 0, mod(c, kReaderCallback), r);
}
} // namespace fn_rwa_094C8_ReaderSeek

// ===== 0951C_ReaderOnSearch (was 0951C_ReaderOnSearch.cpp) =====
// rwa 0x951C ReaderOnSearch(a0, a1, int status, a3, Reader *r): a step of the chunk search finished (state 2).
// Status 4 (end/error):
// the header is cleared and the callback told. Otherwise the reader looks for the 12-byte chunk header with its
// magic: after a seek (searching) it reads the next header; a header with the magic ends the search (callback
// gets 0xC); another one means: note the position (tell) and seek past that chunk (its size, header word 1), or
// on a failed tell clear the header and report status 4.
#include "rwa.h"
namespace fn_rwa_0951C_ReaderOnSearch {
using namespace rwa;

IOP_DECOMP(rwa, 0x951C, ReaderOnSearch)
{
    const uint32_t status = arg(c, 2), a3 = arg(c, 3), r = arg(c, 4);
    frame(c, 0x28);
    auto clearHeader = [&]() {
        st32(c, ld32(c, r + reader::header) + 0, 0);
        st32(c, ld32(c, r + reader::header) + 4, 0);
        st32(c, ld32(c, r + reader::header) + 8, 0);
    };
    if (status == 4)
    {
        st32(c, r + reader::state, 0);
        clearHeader();
        c.v0 = ld32(c, r + reader::callback); // jalr v0
        call(c, c.v0, ReaderHandle(c, r), 0, status, a3, ld32(c, r + reader::param));
        return;
    }
    if (ld32(c, r + reader::searching) != 0)
    {
        st32(c, r + reader::searching, 0);
        c.v0 = FileIo(c, fileio::read); // jalr v0
        call(c, c.v0, ld32(c, r + reader::header), 0xC, 1, ReaderHandle(c, r), mod(c, kReaderCallback), r);
        return;
    }
    if (ld32(c, ld32(c, r + reader::header)) == ld32(c, r + reader::magic))
    {
        st32(c, r + reader::state, 0);
        c.v0 = ld32(c, r + reader::callback); // jalr v0
        call(c, c.v0, ReaderHandle(c, r), 0xC, status, a3, ld32(c, r + reader::param));
        return;
    }
    st32(c, r + reader::searching, 1);
    c.v0 = FileIo(c, fileio::tell); // jalr v0
    const uint32_t pos = call(c, c.v0, ReaderHandle(c, r));
    if (static_cast<int32_t>(pos) < 0)
    {
        clearHeader();
        c.v0 = ld32(c, r + reader::callback); // jalr v0
        call(c, c.v0, ReaderHandle(c, r), 0, 4, a3, ld32(c, r + reader::param));
        return;
    }
    call(c, FileIo(c, fileio::seek) /* jalr v1: v0 stays the tell result */, ReaderHandle(c, r), pos + ld32(c, ld32(c, r + reader::header) + 4), 0,
         mod(c, kReaderCallback), r);
}
} // namespace fn_rwa_0951C_ReaderOnSearch

// ===== 096F0_ReaderStart (was 096F0_ReaderStart.cpp) =====
// rwa 0x96F0 ReaderStart(Stream *s, Reader *r, magic, header, callback, param): binds the reader to the stream
// and starts looking for the chunk with that magic by reading the first 12-byte header (state 2).
#include "rwa.h"
namespace fn_rwa_096F0_ReaderStart {
using namespace rwa;

IOP_DECOMP(rwa, 0x96F0, ReaderStart)
{
    const uint32_t s = arg(c, 0), r = arg(c, 1), header = arg(c, 3);
    frame(c, 0x20);
    st32(c, r + reader::stream, s);
    st32(c, r + reader::magic, arg(c, 2));
    st32(c, r + reader::header, header);
    st32(c, r + reader::searching, 0);
    st32(c, r + reader::callback, arg(c, 4));
    st32(c, r + reader::param, arg(c, 5));
    st32(c, r + reader::state, 2);
    c.v0 = FileIo(c, fileio::read); // jalr v0
    call(c, c.v0, header, 0xC, 1, ReaderHandle(c, r), mod(c, kReaderCallback), r);
}
} // namespace fn_rwa_096F0_ReaderStart

// ===== 09768_ReaderNextChunk (was 09768_ReaderNextChunk.cpp) =====
// rwa 0x9768 ReaderNextChunk(Reader *r, void *header, callback, param): reads the next 12-byte chunk header
// into header (state 3).
#include "rwa.h"
namespace fn_rwa_09768_ReaderNextChunk {
using namespace rwa;

IOP_DECOMP(rwa, 0x9768, ReaderNextChunk)
{
    const uint32_t r = arg(c, 0);
    frame(c, 0x20);
    st32(c, r + reader::callback, arg(c, 2));
    st32(c, r + reader::param, arg(c, 3));
    st32(c, r + reader::state, 3);
    c.v0 = FileIo(c, fileio::read); // jalr v0
    call(c, c.v0, arg(c, 1), 0xC, 1, ReaderHandle(c, r), mod(c, kReaderCallback), r);
}
} // namespace fn_rwa_09768_ReaderNextChunk

// ===== 097C8_ReaderTell (was 097C8_ReaderTell.cpp) =====
// rwa 0x97C8 ReaderTell(Reader *r): a tail call of the file I/O's tell on the reader's handle (a1-a3 pass
// through; the function pointer is left in v0).
#include "rwa.h"
namespace fn_rwa_097C8_ReaderTell {
using namespace rwa;

IOP_DECOMP(rwa, 0x97C8, ReaderTell)
{
    const uint32_t r = arg(c, 0);
    c.v0 = FileIo(c, fileio::tell); // jr v0
    call(c, c.v0, ReaderHandle(c, r), c.a[1], c.a[2], c.a[3]);
}
} // namespace fn_rwa_097C8_ReaderTell

// ===== 097E8_StreamAlloc (was 097E8_StreamAlloc.cpp) =====
// rwa 0x97E8 void *StreamAlloc(uint32_t size): a tail call of MemAlloc(size, 0x3080F).
#include "rwa.h"
namespace fn_rwa_097E8_StreamAlloc {
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC;

IOP_DECOMP(rwa, 0x97E8, StreamAlloc) { call(c, mod(c, MemAlloc), c.a[0], 0x3080F, c.a[2], c.a[3]); }
} // namespace fn_rwa_097E8_StreamAlloc

// ===== 097F4_StreamFree (was 097F4_StreamFree.cpp) =====
// rwa 0x97F4 StreamFree(void *p): a tail call of MemFree (a1-a3 pass through).
#include "rwa.h"
namespace fn_rwa_097F4_StreamFree {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x97F4, StreamFree) { call(c, mod(c, MemFree), c.a[0], c.a[1], c.a[2], c.a[3]); }
} // namespace fn_rwa_097F4_StreamFree

// ===== 097FC_PlayerInit (was 097FC_PlayerInit.cpp) =====
// rwa 0x97FC Object *PlayerInit(Object *o, parent, const PlayerSettings *s): sets up the play state shared by
// the stream players (in o's data block): loop counts from s (+4 and +0, negative meaning 1), counters zeroed,
// mode 1, state 2, the finish callback (s+0x10), and a binding (PortConnect with s's allocator, +0x14/+0x18) of
// the player port (GUID at 0x1D9C0) to o's class. Returns o. (Names here are ours: what the callers do with it.)
#include "rwa.h"
namespace fn_rwa_097FC_PlayerInit {
using namespace rwa;

static constexpr uint32_t PortFind = 0x7264, PortConnect = 0x6940;
static constexpr uint32_t s_playerPortGuid = 0x1D9C0;

IOP_DECOMP(rwa, 0x97FC, PlayerInit)
{
    const uint32_t o = arg(c, 0), s = arg(c, 2);
    frame(c, 0x20);
    const uint32_t d = ld32(c, o + rwobj::data);
    st32(c, d + 0x1C, static_cast<int32_t>(ld32(c, s + 4)) < 0 ? 1 : ld32(c, s + 4));
    st32(c, d + 0x0C, static_cast<int32_t>(ld32(c, s + 0)) < 0 ? 1 : ld32(c, s + 0));
    st32(c, d + 0x10, 0);
    st32(c, d + 0x14, 0);
    st32(c, d + 0x18, 0);
    st32(c, d + 0x24, 0);
    st32(c, d + 0x2C, ld32(c, s + 0x10));
    st32(c, d + 0x20, 1);
    st32(c, d + 0x28, 2);
    const uint32_t port = call(c, mod(c, PortFind), mod(c, s_playerPortGuid));
    st32(c, d, call(c, mod(c, PortConnect), port, ld32(c, o + rwobj::cls), ld32(c, s + 0x14), ld32(c, s + 0x18)));
    ret(c, o);
}
} // namespace fn_rwa_097FC_PlayerInit

// ===== 098BC_PlayerFinished (was 098BC_PlayerFinished.cpp) =====
// rwa 0x98BC PlayerFinished(Object *o): a play pass ended. Unless the state is 1, the state follows the mode
// (mode 1 -> 3, 2 -> 6, 3 -> 4, others unchanged) and the pass count goes up; then the finish callback
// { fn, arg } is called as fn(o, arg) when there is one.
#include "rwa.h"
namespace fn_rwa_098BC_PlayerFinished {
using namespace rwa;

IOP_DECOMP(rwa, 0x98BC, PlayerFinished)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x18);
    const uint32_t d = ld32(c, o + rwobj::data);
    if (ld32(c, d + 0x28) != 1)
    {
        switch (ld32(c, d + 0x20))
        {
        case 3: st32(c, d + 0x28, 4); break;
        case 2: st32(c, d + 0x28, 6); break;
        case 1: st32(c, d + 0x28, 3); break;
        default: break;
        }
        st32(c, d + 0x24, ld32(c, d + 0x24) + 1);
    }
    const uint32_t cb = ld32(c, d + 0x2C);
    if (cb != 0)
    {
        c.v0 = ld32(c, cb); // jalr v0
        call(c, c.v0, o, ld32(c, cb + 4));
    }
}
} // namespace fn_rwa_098BC_PlayerFinished

// ===== 09968_PlayerStop (was 09968_PlayerStop.cpp) =====
// rwa 0x9968 PlayerStop(Player *p): by the mode at +0x60: 1 takes p off the list it is on (link at +0x14) and
// sets the state (+0x68) to 3; 2 sets it to 6; 3 to 5; other modes do nothing.
#include "rwa.h"
namespace fn_rwa_09968_PlayerStop {
using namespace rwa;

IOP_DECOMP(rwa, 0x9968, PlayerStop)
{
    const uint32_t p = arg(c, 0);
    switch (ld32(c, p + 0x60))
    {
    case 3: st32(c, p + 0x68, 5); break;
    case 2: st32(c, p + 0x68, 6); break;
    case 1:
        if (const uint32_t next = ld32(c, p + 0x14); next != 0)
        {
            st32(c, ld32(c, p + 0x18), next);
            st32(c, ld32(c, p + 0x14) + 4, ld32(c, p + 0x18));
            st32(c, p + 0x18, 0);
            st32(c, p + 0x14, 0);
        }
        st32(c, p + 0x68, 3);
        break;
    default: break;
    }
}
} // namespace fn_rwa_09968_PlayerStop

// ===== 099F4_PlayerDefaults (was 099F4_PlayerDefaults.cpp) =====
// rwa 0x99F4 void *PlayerDefaults(a0, PlayerSettings *s): the default settings: both loop counts -1, ?, 1, no
// finish callback, no allocator. Returns a0.
#include "rwa.h"
namespace fn_rwa_099F4_PlayerDefaults {
using namespace rwa;

IOP_DECOMP(rwa, 0x99F4, PlayerDefaults)
{
    const uint32_t s = arg(c, 1);
    st32(c, s + 0x00, 0xFFFFFFFFu);
    st32(c, s + 0x04, 0xFFFFFFFFu);
    st32(c, s + 0x10, 0);
    st32(c, s + 0x08, 0);
    st32(c, s + 0x0C, 1);
    st32(c, s + 0x14, 0);
    st32(c, s + 0x18, 0);
    ret(c, arg(c, 0));
}
} // namespace fn_rwa_099F4_PlayerDefaults

// ===== 09A20_PlayerReleaseBinding (was 09A20_PlayerReleaseBinding.cpp) =====
// rwa 0x9A20 int PlayerReleaseBinding(Player *p): a tail call of PortRelease(p->binding at +0x40).
#include "rwa.h"
namespace fn_rwa_09A20_PlayerReleaseBinding {
using namespace rwa;

static constexpr uint32_t PortRelease = 0x6C60;

IOP_DECOMP(rwa, 0x9A20, PlayerReleaseBinding)
{
    call(c, mod(c, PortRelease), ld32(c, arg(c, 0) + 0x40), c.a[1], c.a[2], c.a[3]);
}
} // namespace fn_rwa_09A20_PlayerReleaseBinding

// ===== 09A30_Return0 (was 09A30_Return0.cpp) =====
// rwa 0x9A30 int Return0(): returns 0 (a do-nothing callback).
#include "rwa.h"
namespace fn_rwa_09A30_Return0 {
using namespace rwa;

IOP_DECOMP(rwa, 0x9A30, Return0) { ret(c, 0); }
} // namespace fn_rwa_09A30_Return0

// ===== 09A38_PlayerGetState (was 09A38_PlayerGetState.cpp) =====
// rwa 0x9A38 int PlayerGetState(Object *o): the play state, read through PlayerStateGetter.
#include "rwa.h"
namespace fn_rwa_09A38_PlayerGetState {
using namespace rwa;

static constexpr uint32_t PlayerStateGetter = 0x9A60;

IOP_DECOMP(rwa, 0x9A38, PlayerGetState)
{
    const uint32_t f = frame(c, 0x20);
    call(c, mod(c, PlayerStateGetter), arg(c, 0), 0, f + 0x1C);
    ret(c, ld32(c, f + 0x1C));
}
} // namespace fn_rwa_09A38_PlayerGetState

// ===== 09A60_PlayerStateGetter (was 09A60_PlayerStateGetter.cpp) =====
// rwa 0x9A60 Object *PlayerStateGetter(Object *o, index, int *out): the "state" output of a player:
// *out = the play state (data +0x28). Returns o.
#include "rwa.h"
namespace fn_rwa_09A60_PlayerStateGetter {
using namespace rwa;

IOP_DECOMP(rwa, 0x9A60, PlayerStateGetter)
{
    const uint32_t o = arg(c, 0);
    st32(c, arg(c, 2), ld32(c, ld32(c, o + rwobj::data) + 0x28));
    ret(c, o);
}
} // namespace fn_rwa_09A60_PlayerStateGetter

// ===== 09A74_PlayerSetMode (was 09A74_PlayerSetMode.cpp) =====
// rwa 0x9A74 Object *PlayerSetMode(Object *o, index, const int *mode): the "mode" input of a player: mode 1 sets
// the state to 8 (unless it is 3), mode 3 to 4 (unless it is 5), mode 2 leaves it; the mode is stored and the
// object moved to the head of its parent's children. Returns o.
#include "rwa.h"
namespace fn_rwa_09A74_PlayerSetMode {
using namespace rwa;

IOP_DECOMP(rwa, 0x9A74, PlayerSetMode)
{
    const uint32_t o = arg(c, 0), mode = ld32(c, arg(c, 2));
    const uint32_t d = ld32(c, o + rwobj::data);
    if (mode == 3)
    {
        if (ld32(c, d + 0x28) != 5)
            st32(c, d + 0x28, 4);
    }
    else if (mode == 1)
    {
        if (ld32(c, d + 0x28) != 3)
            st32(c, d + 0x28, 8);
    }
    st32(c, d + 0x20, mode);

    const uint32_t lk = o + rwobj::childLink;
    if (const uint32_t next = ld32(c, lk + link::next); next != 0)
    {
        st32(c, ld32(c, lk + link::prev) + link::next, next);
        st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
    }
    st32(c, lk + link::next, ld32(c, ld32(c, o + rwobj::parent) + rwobj::children));
    st32(c, lk + link::prev, ld32(c, o + rwobj::parent) + rwobj::children);
    st32(c, ld32(c, ld32(c, o + rwobj::parent) + rwobj::children) + link::prev, lk);
    st32(c, ld32(c, o + rwobj::parent) + rwobj::children, lk);
    ret(c, o);
}
} // namespace fn_rwa_09A74_PlayerSetMode

// ===== 09B54_PlayerFinishGetter (was 09B54_PlayerFinishGetter.cpp) =====
// rwa 0x9B54 Object *PlayerFinishGetter(Object *o, index, Request *r): fills the callback record r->out
// (r+4) with { o, Return0, r->arg }. Returns o.
#include "rwa.h"
namespace fn_rwa_09B54_PlayerFinishGetter {
using namespace rwa;

static constexpr uint32_t Return0 = 0x9A30;

IOP_DECOMP(rwa, 0x9B54, PlayerFinishGetter)
{
    const uint32_t o = arg(c, 0), r = arg(c, 2);
    st32(c, ld32(c, r + 4), o);
    st32(c, ld32(c, r + 4) + 4, mod(c, Return0));
    st32(c, ld32(c, r + 4) + 8, ld32(c, r));
    ret(c, o);
}
} // namespace fn_rwa_09B54_PlayerFinishGetter

// ===== 09B84_PlayerBufferGetter (was 09B84_PlayerBufferGetter.cpp) =====
// rwa 0x9B84 Object *PlayerBufferGetter(Object *o, index, Request *r): r->out (r+4) = o + 0x50. Returns o.
#include "rwa.h"
namespace fn_rwa_09B84_PlayerBufferGetter {
using namespace rwa;

IOP_DECOMP(rwa, 0x9B84, PlayerBufferGetter)
{
    const uint32_t o = arg(c, 0);
    st32(c, arg(c, 2) + 4, o + 0x50);
    ret(c, o);
}
} // namespace fn_rwa_09B84_PlayerBufferGetter

// ===== 09B94_BindingExchange (was 09B94_BindingExchange.cpp) =====
// rwa 0x9B94 BindingExchange(Object *a, value, Object *b, value2): passes value2 to b's output 1 (through b's
// binding at +0x40), then value to a's input 1 (through a's binding), using one stack word for both.
#include "rwa.h"
namespace fn_rwa_09B94_BindingExchange {
using namespace rwa;

static constexpr uint32_t BindingCallOutput = 0x9C30, BindingCallInput = 0x9C0C;

IOP_DECOMP(rwa, 0x9B94, BindingExchange)
{
    const uint32_t a = arg(c, 0), value = arg(c, 1), b = arg(c, 2);
    const uint32_t f = frame(c, 0x28);
    st32(c, f + 0x20, arg(c, 3));
    call(c, mod(c, BindingCallOutput), b, ld32(c, b + 0x40), 1, f + 0x20);
    st32(c, f + 0x20, value);
    call(c, mod(c, BindingCallInput), a, ld32(c, a + 0x40), 1, f + 0x20);
}
} // namespace fn_rwa_09B94_BindingExchange

// ===== 09BF0_CallbackCall (was 09BF0_CallbackCall.cpp) =====
// rwa 0x9BF0 CallbackCall(const Callback *cb { arg0, fn, arg1 }): a tail call of cb->fn(cb->arg0, cb->arg1) (a2, a3
// pass through).
#include "rwa.h"
namespace fn_rwa_09BF0_CallbackCall {
using namespace rwa;

IOP_DECOMP(rwa, 0x9BF0, CallbackCall)
{
    const uint32_t cb = arg(c, 0);
    c.v0 = ld32(c, cb + 4); // jr v0
    call(c, ld32(c, cb + 4), ld32(c, cb), ld32(c, cb + 8), c.a[2], c.a[3]);
}
} // namespace fn_rwa_09BF0_CallbackCall

// ===== 09C0C_BindingCallInput (was 09C0C_BindingCallInput.cpp) =====
// rwa 0x9C0C BindingCallInput(Object *o, const Binding *b, index, void *value): a tail call of the binding's input
// handler index: entry = b's inputs (b+4) + 8 * index; entry.fn(o, entry.classIndex (u16 at +4), value).
#include "rwa.h"
namespace fn_rwa_09C0C_BindingCallInput {
using namespace rwa;

IOP_DECOMP(rwa, 0x9C0C, BindingCallInput)
{
    const uint32_t e = ld32(c, arg(c, 1) + 4) + 8 * arg(c, 2);
    c.v0 = ld32(c, e); // jr v0
    call(c, ld32(c, e), arg(c, 0), ld16(c, e + 4), arg(c, 3), arg(c, 3));
}
} // namespace fn_rwa_09C0C_BindingCallInput

// ===== 09C30_BindingCallOutput (was 09C30_BindingCallOutput.cpp) =====
// rwa 0x9C30 BindingCallOutput(Object *o, const Binding *b, index, void *value): a tail call of the binding's output
// handler index: entry = b's outputs (b+8) + 8 * index; entry.fn(o, entry.classIndex (u16 at +4), value).
#include "rwa.h"
namespace fn_rwa_09C30_BindingCallOutput {
using namespace rwa;

IOP_DECOMP(rwa, 0x9C30, BindingCallOutput)
{
    const uint32_t e = ld32(c, arg(c, 1) + 8) + 8 * arg(c, 2);
    c.v0 = ld32(c, e); // jr v0
    call(c, ld32(c, e), arg(c, 0), ld16(c, e + 4), arg(c, 3), arg(c, 3));
}
} // namespace fn_rwa_09C30_BindingCallOutput

// ===== 09C54_BindingGetOutput (was 09C54_BindingGetOutput.cpp) =====
// rwa 0x9C54 uint32_t BindingGetOutput(Object *o, const Binding *b, index): asks the binding's output handler index
// for its value (into a stack word) and returns it.
#include "rwa.h"
namespace fn_rwa_09C54_BindingGetOutput {
using namespace rwa;

IOP_DECOMP(rwa, 0x9C54, BindingGetOutput)
{
    const uint32_t f = frame(c, 0x20);
    const uint32_t e = ld32(c, arg(c, 1) + 8) + 8 * arg(c, 2);
    c.v0 = ld32(c, e); // jalr v0
    call(c, ld32(c, e), arg(c, 0), ld16(c, e + 4), f + 0x1C);
    ret(c, ld32(c, f + 0x1C));
}
} // namespace fn_rwa_09C54_BindingGetOutput

// ===== 09C90_BindingSetInput (was 09C90_BindingSetInput.cpp) =====
// rwa 0x9C90 BindingSetInput(Object *o, const Binding *b, index, value): gives value to the binding's input handler
// index (by address: value is stored in the caller's a3 home slot, sp+0xC at entry). Returns what the handler
// returns.
#include "rwa.h"
namespace fn_rwa_09C90_BindingSetInput {
using namespace rwa;

IOP_DECOMP(rwa, 0x9C90, BindingSetInput)
{
    const uint32_t home = c.sp + 0xC;
    st32(c, home, arg(c, 3));
    frame(c, 0x18);
    const uint32_t e = ld32(c, arg(c, 1) + 4) + 8 * arg(c, 2);
    c.v0 = ld32(c, e); // jalr v0
    call(c, ld32(c, e), arg(c, 0), ld16(c, e + 4), home);
}
} // namespace fn_rwa_09C90_BindingSetInput

// ===== 09CCC_BindingSetInput2 (was 09CCC_BindingSetInput2.cpp) =====
// rwa 0x9CCC BindingSetInput2(Object *o, const Binding *b, index, value): gives value to the binding's input handler
// index (by address: value is stored in the caller's a3 home slot, sp+0xC at entry). Returns what the handler
// returns. The same code as BindingSetInput.
#include "rwa.h"
namespace fn_rwa_09CCC_BindingSetInput2 {
using namespace rwa;

IOP_DECOMP(rwa, 0x9CCC, BindingSetInput2)
{
    const uint32_t home = c.sp + 0xC;
    st32(c, home, arg(c, 3));
    frame(c, 0x18);
    const uint32_t e = ld32(c, arg(c, 1) + 4) + 8 * arg(c, 2);
    c.v0 = ld32(c, e); // jalr v0
    call(c, ld32(c, e), arg(c, 0), ld16(c, e + 4), home);
}
} // namespace fn_rwa_09CCC_BindingSetInput2

// ===== 09D08_BindingGetOutput2 (was 09D08_BindingGetOutput2.cpp) =====
// rwa 0x9D08 uint32_t BindingGetOutput2(Object *o, const Binding *b, index): asks the binding's output handler index
// for its value (into a stack word) and returns it. The same code as BindingGetOutput.
#include "rwa.h"
namespace fn_rwa_09D08_BindingGetOutput2 {
using namespace rwa;

IOP_DECOMP(rwa, 0x9D08, BindingGetOutput2)
{
    const uint32_t f = frame(c, 0x20);
    const uint32_t e = ld32(c, arg(c, 1) + 8) + 8 * arg(c, 2);
    c.v0 = ld32(c, e); // jalr v0
    call(c, ld32(c, e), arg(c, 0), ld16(c, e + 4), f + 0x1C);
    ret(c, ld32(c, f + 0x1C));
}
} // namespace fn_rwa_09D08_BindingGetOutput2

// ===== 09D44_RingInit (was 09D44_RingInit.cpp) =====
// rwa 0x9D44 RingInit(Ring *r, entries, uint8_t size): an empty ring over size entries of 20 bytes.
#include "rwa.h"
namespace fn_rwa_09D44_RingInit {
using namespace rwa;

IOP_DECOMP(rwa, 0x9D44, RingInit)
{
    const uint32_t r = arg(c, 0);
    st8(c, r + ring::used, 0);
    st8(c, r + ring::spare, 0);
    st8(c, r + ring::head, 0);
    st8(c, r + ring::size, arg(c, 2));
    st32(c, r + ring::entries, arg(c, 1));
}
} // namespace fn_rwa_09D44_RingInit

// ===== 09D5C_RingPush (was 09D5C_RingPush.cpp) =====
// rwa 0x9D5C RingPush(Ring *r): takes the entry after the last used one, clears its flag 8 and returns it, or 0 when
// the ring is full.
#include "rwa.h"
namespace fn_rwa_09D5C_RingPush {
using namespace rwa;

IOP_DECOMP(rwa, 0x9D5C, RingPush)
{
    const uint32_t r = arg(c, 0);
    const uint32_t size = ld8(c, r + ring::size);
    const uint32_t used = ld8(c, r + ring::used);
    if (used == size)
    {
        ret(c, 0);
        return;
    }
    uint32_t index = ld8(c, r + ring::head) + used;
    if (index >= size)
        index -= size;
    st8(c, r + ring::used, ld8(c, r + ring::used) + 1);
    const uint32_t e = ld32(c, r + ring::entries) + index * ring::entrySize;
    st32(c, e, ld32(c, e) & ~8u);
    ret(c, e);
}
} // namespace fn_rwa_09D5C_RingPush

// ===== 09DC4_RingPop (was 09DC4_RingPop.cpp) =====
// rwa 0x9DC4 RingPop(Ring *r): drops the first entry (head moves on, wrapping; used goes down). No check for an
// empty ring. Returns nothing.
#include "rwa.h"
namespace fn_rwa_09DC4_RingPop {
using namespace rwa;

IOP_DECOMP(rwa, 0x9DC4, RingPop)
{
    const uint32_t r = arg(c, 0);
    uint32_t head = ld8(c, r + ring::head) + 1;
    const uint32_t size = ld8(c, r + ring::size);
    if (head >= size)
        head -= size;
    st8(c, r + ring::used, ld8(c, r + ring::used) - 1);
    st8(c, r + ring::head, head);
}
} // namespace fn_rwa_09DC4_RingPop

// ===== 09DF8_StreamPortCreate (was 09DF8_StreamPortCreate.cpp) =====
// rwa 0x9DF8 Port *StreamPortCreate(): creates the stream port g_streamPort with its GUID, 3 outputs and 2 inputs.
// Returns it, or 0 when PortCreate fails.
#include "rwa.h"
namespace fn_rwa_09DF8_StreamPortCreate {
using namespace rwa;

static constexpr uint32_t PortCreate = 0x7084, IdentitySetGuidName = 0x7044, PortSetEntries = 0x6E80;

IOP_DECOMP(rwa, 0x9DF8, StreamPortCreate)
{
    frame(c, 0x20);
    const uint32_t port = mod(c, g_streamPort);
    if (call(c, mod(c, PortCreate), port) == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, IdentitySetGuidName), port, mod(c, s_streamGuid), 0);
    call(c, mod(c, PortSetEntries), port, mod(c, s_streamOutputs), 3, mod(c, s_streamInputs), 2);
    ret(c, port);
}
} // namespace fn_rwa_09DF8_StreamPortCreate

// ===== 09E74_StrICmp (was 09E74_StrICmp.cpp) =====
// rwa 0x9E74 int StrICmp(const char *a, const char *b): compares without case (sysclib _tolower on each char). On
// the first difference it lowers both chars again and returns their difference; returns 0 when either string ends.
#include "rwa.h"
namespace fn_rwa_09E74_StrICmp {
using namespace rwa;

IOP_DECOMP(rwa, 0x9E74, StrICmp)
{
    uint32_t a = arg(c, 0), b = arg(c, 1);
    frame(c, 0x20);
    for (;;)
    {
        const int8_t la = static_cast<int8_t>(call(c, mod(c, stub::_tolower), lds8(c, a)));
        const int8_t lb = static_cast<int8_t>(call(c, mod(c, stub::_tolower), lds8(c, b)));
        if (la != lb)
        {
            const int8_t xa = static_cast<int8_t>(call(c, mod(c, stub::_tolower), lds8(c, a)));
            const int8_t xb = static_cast<int8_t>(call(c, mod(c, stub::_tolower), lds8(c, b)));
            ret(c, static_cast<uint32_t>(xa - xb));
            return;
        }
        const bool aEnd = lds8(c, a) == 0;
        ++a;
        if (aEnd)
            break;
        const bool bEnd = lds8(c, b) == 0;
        ++b;
        if (bEnd)
            break;
    }
    ret(c, 0);
}
} // namespace fn_rwa_09E74_StrICmp

// ===== 09F24_SysAllocEntry (was 09F24_SysAllocEntry.cpp) =====
// rwa 0x9F24 SysAllocEntry: the alloc hook RW is given; a tail jump to SysAlloc (0xA094), a0-a3 passed through.
#include "rwa.h"
namespace fn_rwa_09F24_SysAllocEntry {
using namespace rwa;

IOP_DECOMP(rwa, 0x9F24, SysAllocEntry)
{
    call(c, mod(c, 0xA094), c.a[0], c.a[1], c.a[2], c.a[3]);
}
} // namespace fn_rwa_09F24_SysAllocEntry

// ===== 09F2C_SysReallocEntry (was 09F2C_SysReallocEntry.cpp) =====
// rwa 0x9F2C SysReallocEntry: the realloc hook RW is given; a tail jump to SysRealloc (0xA118), a0-a3 passed through.
#include "rwa.h"
namespace fn_rwa_09F2C_SysReallocEntry {
using namespace rwa;

IOP_DECOMP(rwa, 0x9F2C, SysReallocEntry)
{
    call(c, mod(c, 0xA118), c.a[0], c.a[1], c.a[2], c.a[3]);
}
} // namespace fn_rwa_09F2C_SysReallocEntry

// ===== 09F34_SysCallocEntry (was 09F34_SysCallocEntry.cpp) =====
// rwa 0x9F34 SysCallocEntry: the calloc hook RW is given; a tail jump to SysCalloc (0xA204), a0-a3 passed through.
#include "rwa.h"
namespace fn_rwa_09F34_SysCallocEntry {
using namespace rwa;

IOP_DECOMP(rwa, 0x9F34, SysCallocEntry)
{
    call(c, mod(c, 0xA204), c.a[0], c.a[1], c.a[2], c.a[3]);
}
} // namespace fn_rwa_09F34_SysCallocEntry

// ===== 09F3C_PlatformInit (was 09F3C_PlatformInit.cpp) =====
// rwa 0x9F3C int PlatformInit(memoryFunctions): fills RW's string function table with sysclib (and its own
// StrICmp/StrUpr; strncpy and strncmp left as they are, strlwr and sscanf none). Unless the caller brings its own
// memory functions (a0 != 0), the alloc/free/realloc/calloc hooks become the sysmem ones. Returns 1.
#include "rwa.h"
namespace fn_rwa_09F3C_PlatformInit {
using namespace rwa;

static constexpr uint32_t SysAllocEntry = 0x9F24, SysReallocEntry = 0x9F2C, SysCallocEntry = 0x9F34;
static constexpr uint32_t SysFree = 0xA0DC, StrICmp = 0x9E74, StrUpr = 0xA278;

IOP_DECOMP(rwa, 0x9F3C, PlatformInit)
{
    if (arg(c, 0) == 0)
    {
        st32(c, mod(c, g_allocHook), mod(c, SysAllocEntry));
        st32(c, mod(c, g_reallocHook), mod(c, SysReallocEntry));
        st32(c, mod(c, g_freeHook), mod(c, SysFree));
        st32(c, mod(c, g_callocHook), mod(c, SysCallocEntry));
    }
    const uint32_t t = mod(c, g_stringFns);
    st32(c, t + 0x38, 0); // strlwr
    st32(c, t + 0x40, 0); // sscanf
    st32(c, t + 0x00, mod(c, stub::sprintf));
    st32(c, t + 0x04, mod(c, stub::vsprintf));
    st32(c, t + 0x08, mod(c, stub::strcpy));
    st32(c, t + 0x10, mod(c, stub::strcat));
    st32(c, t + 0x14, mod(c, stub::strncat));
    st32(c, t + 0x18, mod(c, stub::strrchr));
    st32(c, t + 0x1C, mod(c, stub::strchr));
    st32(c, t + 0x20, mod(c, stub::strstr));
    st32(c, t + 0x24, mod(c, stub::strcmp));
    st32(c, t + 0x2C, mod(c, StrICmp));
    st32(c, t + 0x30, mod(c, stub::strlen));
    st32(c, t + 0x34, mod(c, StrUpr));
    st32(c, t + 0x3C, mod(c, stub::strtok));
    ret(c, 1);
}
} // namespace fn_rwa_09F3C_PlatformInit

// ===== 0A06C_Return1_A06C (was 0A06C_Return1_A06C.cpp) =====
// rwa 0xA06C: returns 1 (one of five identical one-line functions here).
#include "rwa.h"
namespace fn_rwa_0A06C_Return1_A06C {
using namespace rwa;

IOP_DECOMP(rwa, 0xA06C, Return1_A06C)
{
    ret(c, 1);
}
} // namespace fn_rwa_0A06C_Return1_A06C

// ===== 0A074_Return1_A074 (was 0A074_Return1_A074.cpp) =====
// rwa 0xA074: returns 1 (one of five identical one-line functions here).
#include "rwa.h"
namespace fn_rwa_0A074_Return1_A074 {
using namespace rwa;

IOP_DECOMP(rwa, 0xA074, Return1_A074)
{
    ret(c, 1);
}
} // namespace fn_rwa_0A074_Return1_A074

// ===== 0A07C_Return1_A07C (was 0A07C_Return1_A07C.cpp) =====
// rwa 0xA07C: returns 1 (one of five identical one-line functions here).
#include "rwa.h"
namespace fn_rwa_0A07C_Return1_A07C {
using namespace rwa;

IOP_DECOMP(rwa, 0xA07C, Return1_A07C)
{
    ret(c, 1);
}
} // namespace fn_rwa_0A07C_Return1_A07C

// ===== 0A084_Return1_A084 (was 0A084_Return1_A084.cpp) =====
// rwa 0xA084: returns 1 (one of five identical one-line functions here).
#include "rwa.h"
namespace fn_rwa_0A084_Return1_A084 {
using namespace rwa;

IOP_DECOMP(rwa, 0xA084, Return1_A084)
{
    ret(c, 1);
}
} // namespace fn_rwa_0A084_Return1_A084

// ===== 0A08C_Return1_A08C (was 0A08C_Return1_A08C.cpp) =====
// rwa 0xA08C: returns 1 (one of five identical one-line functions here).
#include "rwa.h"
namespace fn_rwa_0A08C_Return1_A08C {
using namespace rwa;

IOP_DECOMP(rwa, 0xA08C, Return1_A08C)
{
    ret(c, 1);
}
} // namespace fn_rwa_0A08C_Return1_A08C

// ===== 0A094_SysAlloc (was 0A094_SysAlloc.cpp) =====
// rwa 0xA094 void *SysAlloc(uint32_t size): AllocSysMemory(0, size, 0) with interrupts off.
#include "rwa.h"
namespace fn_rwa_0A094_SysAlloc {
using namespace rwa;

IOP_DECOMP(rwa, 0xA094, SysAlloc)
{
    const uint32_t size = arg(c, 0);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t p = call(c, mod(c, stub::AllocSysMemory), 0, size, 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    ret(c, p);
}
} // namespace fn_rwa_0A094_SysAlloc

// ===== 0A0DC_SysFree (was 0A0DC_SysFree.cpp) =====
// rwa 0xA0DC SysFree(void *p): FreeSysMemory(p) with interrupts off. v0 is CpuResumeIntr's.
#include "rwa.h"
namespace fn_rwa_0A0DC_SysFree {
using namespace rwa;

IOP_DECOMP(rwa, 0xA0DC, SysFree)
{
    const uint32_t p = arg(c, 0);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::FreeSysMemory), p);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
} // namespace fn_rwa_0A0DC_SysFree

// ===== 0A118_SysRealloc (was 0A118_SysRealloc.cpp) =====
// rwa 0xA118 void *SysRealloc(void *old, uint32_t size): no old block: a plain allocation. Otherwise a new block of
// size bytes gets size bytes copied from the old one (not the old size), and the old one is freed. Quirk kept: size
// 0 frees the old block first and then still allocates 0 bytes, copies and frees the old block a second time when
// that allocation succeeds.
#include "rwa.h"
namespace fn_rwa_0A118_SysRealloc {
using namespace rwa;

IOP_DECOMP(rwa, 0xA118, SysRealloc)
{
    const uint32_t old = arg(c, 0), size = arg(c, 1);
    const uint32_t f = frame(c, 0x30);
    if (old == 0)
    {
        call(c, mod(c, stub::CpuSuspendIntr), f + 0x2C);
        const uint32_t p = call(c, mod(c, stub::AllocSysMemory), 0, size, 0);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x2C));
        ret(c, p);
        return;
    }
    if (size == 0)
    {
        call(c, mod(c, stub::CpuSuspendIntr), f + 0x28);
        call(c, mod(c, stub::FreeSysMemory), old);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x28));
    }
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x24);
    const uint32_t p = call(c, mod(c, stub::AllocSysMemory), 0, size, 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x24));
    if (p != 0)
    {
        call(c, mod(c, stub::memcpy), p, old, size);
        call(c, mod(c, stub::CpuSuspendIntr), f + 0x20);
        call(c, mod(c, stub::FreeSysMemory), old);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x20));
    }
    ret(c, p);
}
} // namespace fn_rwa_0A118_SysRealloc

// ===== 0A204_SysCalloc (was 0A204_SysCalloc.cpp) =====
// rwa 0xA204 void *SysCalloc(uint32_t count, uint32_t size): count*size bytes from AllocSysMemory (interrupts
// off), zeroed. Returns it, or 0.
#include "rwa.h"
namespace fn_rwa_0A204_SysCalloc {
using namespace rwa;

IOP_DECOMP(rwa, 0xA204, SysCalloc)
{
    const uint32_t count = arg(c, 0), size = arg(c, 1);
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t bytes = count * size;
    const uint32_t p = call(c, mod(c, stub::AllocSysMemory), 0, bytes, 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    if (p != 0)
        call(c, mod(c, stub::memset), p, 0, bytes);
    ret(c, p);
}
} // namespace fn_rwa_0A204_SysCalloc

// ===== 0A278_StrUpr (was 0A278_StrUpr.cpp) =====
// rwa 0xA278 char *StrUpr(char *s): meant to turn a-z into A-Z in place and return s. Quirk kept: the pointer never
// moves on, so only the first char is changed and any non-empty string loops for ever.
#include "rwa.h"
namespace fn_rwa_0A278_StrUpr {
using namespace rwa;

IOP_DECOMP(rwa, 0xA278, StrUpr)
{
    const uint32_t s = arg(c, 0);
    for (int8_t ch = lds8(c, s); ch != 0; ch = lds8(c, s))
        if (ch >= 'a' && ch <= 'z')
            st8(c, s, ch - 0x20);
    ret(c, s);
}
} // namespace fn_rwa_0A278_StrUpr

// ===== 0A2B8_OutputSubmitHalf (was 0A2B8_OutputSubmitHalf.cpp) =====
// rwa 0xA2B8 OutputSubmitHalf(): hands the next half of the output buffer to 0x10EA0 (args 0, 0, 0, 0x19, 0, 0,
// buffer + half * (bytes / 2), bytes / 2) and flips g_outputHalf. v0 is left 1 (the constant of the flip).
#include "rwa.h"
namespace fn_rwa_0A2B8_OutputSubmitHalf {
using namespace rwa;

static constexpr uint32_t OutputTransfer = 0x10EA0;

IOP_DECOMP(rwa, 0xA2B8, OutputSubmitHalf)
{
    frame(c, 0x28);
    const uint32_t half = ld32(c, mod(c, g_outputHalf));
    const uint32_t start = ld32(c, mod(c, g_outputBuffer)) +
                           half * static_cast<uint32_t>(static_cast<int32_t>(ld32(c, mod(c, g_outputBytes))) >> 1);
    const uint32_t halfBytes = static_cast<uint32_t>(static_cast<int32_t>(ld32(c, mod(c, g_outputBytes))) >> 1);
    call(c, mod(c, OutputTransfer), 0, 0, 0, 0x19, 0, 0, start, halfBytes);
    st32(c, mod(c, g_outputHalf), 1 - ld32(c, mod(c, g_outputHalf)));
    ret(c, 1);
}
} // namespace fn_rwa_0A2B8_OutputSubmitHalf

// ===== 0A348_VoiceThread (was 0A348_VoiceThread.cpp) =====
// rwa 0xA348 int VoiceThread(): sets g_voiceThreadRun and, while it stays set, waits on g_voiceSema and updates
// each of the 48 voices whose active byte is set (0xBFB4). Returns 1 once something clears the flag.
#include "rwa.h"
namespace fn_rwa_0A348_VoiceThread {
using namespace rwa;

static constexpr uint32_t VoiceUpdate = 0xBFB4;

IOP_DECOMP(rwa, 0xA348, VoiceThread)
{
    frame(c, 0x18);
    st32(c, mod(c, g_voiceThreadRun), 1);
    while (ld32(c, mod(c, g_voiceThreadRun)) != 0)
    {
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_voiceSema)));
        for (uint32_t i = 0; i < kVoiceCount; ++i)
            if (ld8(c, mod(c, g_voiceActive) + i) != 0)
                call(c, mod(c, VoiceUpdate), mod(c, g_voices) + i * kVoiceSize);
    }
    ret(c, 1);
}
} // namespace fn_rwa_0A348_VoiceThread

// ===== 0A3F0_SpuOpen (was 0A3F0_SpuOpen.cpp) =====
// rwa 0xA3F0 int SpuOpen(SpuDevice *d, const uint32_t *config): sets up the SPU2 device: clears the device state,
// sets master volumes, uploads silence and the default block to SPU2 RAM, gives all 48 voices pitch 0, start/loop
// address 0x5000 and ADSR 0xF/5, starts the voice thread (VoiceThread on g_voiceSema), registers the tick
// (0xF33C), sets the effect areas and sets effect mode 1, output mode 1 and master volume 0xFFFF. Returns 1, or 0 when 0x1A8B0
// fails.
#include "rwa.h"
namespace fn_rwa_0A3F0_SpuOpen {
using namespace rwa;

static constexpr uint32_t SpuSetMasterVolume = 0xAE70, SpuBufferInit = 0x1A8B0, SpuRamAddress = 0xDF04, TickAdd = 0xF33C,
                          SpuSetEffect = 0xB1F4, SpuSetOutputMode = 0xB4F4, VoiceThread = 0xA348;
static constexpr uint32_t s_silence = 0x1FFC0, s_defaultBlock = 0x1E240, s_voiceSemaParams = 0x1FF54,
                          s_tick = 0x1FF8C;

IOP_DECOMP(rwa, 0xA3F0, SpuOpen)
{
    const uint32_t d = arg(c, 0), config = arg(c, 1);
    const uint32_t f = frame(c, 0x40);
    st32(c, d + 0x680, 0);
    st32(c, d + 0x684, 0);
    st32(c, d + 0x688, 0x100000);
    st32(c, d + 0x68C, ld32(c, config));
    st32(c, d + 0x690, ld32(c, config + 4));
    st32(c, d + 0x694, 0);
    for (uint32_t o = 0x698; o < 0x6D0; o += 8) // 0x698-0x6CC, each pair high word first
    {
        st32(c, d + o + 4, 0);
        st32(c, d + o, 0);
    }
    call(c, mod(c, stub::sceSdSetParam), 0x980, 0x3FFF); // core 0/1 master volume
    call(c, mod(c, stub::sceSdSetParam), 0xA80, 0x3FFF);
    call(c, mod(c, SpuSetMasterVolume), d, 0);
    if (call(c, mod(c, SpuBufferInit), d + 0xB64, 1, 1) == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, stub::memset), mod(c, s_silence), 0, 0x800);
    call(c, mod(c, stub::sceSdVoiceTrans), 0, 8, mod(c, s_silence), call(c, mod(c, SpuRamAddress), 3), 0x800);
    call(c, mod(c, stub::sceSdVoiceTrans), 1, 8, mod(c, s_silence), call(c, mod(c, SpuRamAddress), 5), 0x800);
    call(c, mod(c, stub::sceSdVoiceTrans), 0, 8, mod(c, s_defaultBlock), 0x5010, 0x40);
    call(c, mod(c, stub::sceSdSetParam), 0xF80, 0x7FFF);
    call(c, mod(c, stub::sceSdSetParam), 0x1080, 0x7FFF);
    call(c, mod(c, stub::sceSdSetParam), 0xF81, 0x7FFF);
    call(c, mod(c, stub::sceSdSetParam), 0x1081, 0x7FFF);
    for (uint32_t i = 0; i < kVoiceCount; ++i)
    {
        const uint32_t v = (i >= 24 ? 1 : 0) | (i % 24) << 1; // core | voice << 1
        call(c, mod(c, stub::sceSdSetParam), (v | 0x200) & 0xFFFF, 0);    // pitch
        call(c, mod(c, stub::sceSdSetAddr), (v | 0x2040) & 0xFFFF, 0x5000); // start address
        call(c, mod(c, stub::sceSdSetAddr), (v | 0x2140) & 0xFFFF, 0x5000); // loop address
        call(c, mod(c, stub::sceSdSetParam), (v | 0x300) & 0xFFFF, 0xF);  // ADSR1
        call(c, mod(c, stub::sceSdSetParam), (v | 0x400) & 0xFFFF, 5);    // ADSR2
    }
    st32(c, mod(c, s_voiceSemaParams) + 8, 0);  // initial
    st32(c, mod(c, s_voiceSemaParams) + 12, 1); // max
    st32(c, mod(c, g_voiceSema), call(c, mod(c, stub::CreateSema), mod(c, s_voiceSemaParams)));
    const uint32_t thread = f + 0x2C;
    st32(c, thread + 0, 0x2000000);           // attr
    st32(c, thread + 8, mod(c, VoiceThread)); // entry
    st32(c, thread + 0x10, 0xA);              // priority
    st32(c, thread + 0xC, 0x800);             // stack size
    st32(c, thread + 4, 0);                   // option
    call(c, mod(c, stub::StartThread), call(c, mod(c, stub::CreateThread), thread), 0);
    st32(c, mod(c, s_tick) + 8, 0xAA);
    st32(c, mod(c, s_tick) + 0xC, 3);
    st32(c, mod(c, s_tick) + 0x14, ld32(c, mod(c, g_voiceSema)));
    call(c, mod(c, TickAdd), 0, mod(c, s_tick));
    call(c, mod(c, stub::sceSdSetAddr), 0x1C00, 0x1C0000); // effect areas: start/end per core
    call(c, mod(c, stub::sceSdSetAddr), 0x1D00, 0x1DFFFF);
    call(c, mod(c, stub::sceSdSetAddr), 0x1C01, 0x1E0000);
    call(c, mod(c, stub::sceSdSetAddr), 0x1D01, 0x1FFFFF);
    call(c, mod(c, stub::sceSdSetParam), 0xB80, 0); // effect volumes
    call(c, mod(c, stub::sceSdSetParam), 0xC80, 0);
    call(c, mod(c, stub::sceSdSetParam), 0xB81, 0);
    call(c, mod(c, stub::sceSdSetParam), 0xC81, 0);
    call(c, mod(c, SpuSetEffect), d, 1);
    call(c, mod(c, SpuSetOutputMode), d, 1);
    call(c, mod(c, SpuSetMasterVolume), d, 0xFFFF);
    ret(c, 1);
}
} // namespace fn_rwa_0A3F0_SpuOpen

// ===== 0A728_SpuClose (was 0A728_SpuClose.cpp) =====
// rwa 0xA728 SpuClose(SpuDevice *d): stops the voice thread (its run flag) and the tick, deletes the voice
// semaphore, waits for a pending transfer (its semaphore at zero while the transfer state is 2), deletes the device
// semaphore and frees the device's buffer.
#include "rwa.h"
namespace fn_rwa_0A728_SpuClose {
using namespace rwa;

static constexpr uint32_t TickRemove = 0xF2E8, MemFree = 0x5B74;
static constexpr uint32_t s_tick = 0x1FF8C;

IOP_DECOMP(rwa, 0xA728, SpuClose)
{
    const uint32_t d = arg(c, 0);
    frame(c, 0x18);
    st32(c, mod(c, g_voiceThreadRun), 0);
    call(c, mod(c, TickRemove), mod(c, s_tick));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_voiceSema)));
    if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, d + 0xB64))) == KE_SEMA_ZERO &&
        ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::WaitSema), ld32(c, d + 0xB64));
    call(c, mod(c, stub::DeleteSema), ld32(c, d + 0xB64));
    if (ld32(c, d + 0x684) != 0)
        call(c, mod(c, MemFree), ld32(c, d + 0x684));
    st32(c, d + 0x684, 0);
}
} // namespace fn_rwa_0A728_SpuClose

// ===== 0A7CC_SpuSetKeys (was 0A7CC_SpuSetKeys.cpp) =====
// rwa 0xA7CC SpuSetKeys(uint16_t reg, uint32_t *core0, uint32_t *core1): writes a key-on/key-off switch
// (reg = SD_S_KON 0x1500 or SD_S_KOFF 0x1600) for both cores from *core0/*core1 and clears them. Writes of the
// same kind are kept at least 0x2A system clocks apart: when the last one (its time in s_lastKeyOff/s_lastKeyOn)
// was sooner, the thread first sleeps for (0x2A - that time in microseconds) + 200 us.
#include "rwa.h"
namespace fn_rwa_0A7CC_SpuSetKeys {
using namespace rwa;

static constexpr uint32_t s_lastKeyOff = 0x1FF64, s_lastKeyOn = 0x1FF68;

IOP_DECOMP(rwa, 0xA7CC, SpuSetKeys)
{
    const uint32_t reg = arg(c, 0) & 0xFFFF, core0 = arg(c, 1), core1 = arg(c, 2);
    const uint32_t f = frame(c, 0x40);
    const uint32_t last = mod(c, reg == 0x1600 ? s_lastKeyOff : s_lastKeyOn);
    const uint32_t then = ld32(c, last);
    const uint32_t now = call(c, mod(c, stub::GetSystemTimeLow));
    const uint32_t elapsed = now >= then ? now - then : (0xFFFFFFFFu - then) + now;
    if (elapsed < 0x2A)
    {
        const uint32_t clock = f + 0x34, usec = f + 0x3C; // iop_sys_clock_t {lo, hi}, then the microseconds
        for (uint32_t i = 0; i < 8; ++i)
            st8(c, clock + i, 0);
        st32(c, clock, elapsed);
        call(c, mod(c, stub::SysClock2USec), clock, 0, usec);
        st32(c, usec, 0x2A - ld32(c, usec));
        call(c, mod(c, stub::DelayThread), ld32(c, usec) + 0xC8);
    }
    call(c, mod(c, stub::sceSdSetSwitch), arg(c, 0) & 0xFFFF, ld32(c, core0));
    call(c, mod(c, stub::sceSdSetSwitch), (reg | 1) & 0xFFFF, ld32(c, core1));
    st32(c, last, call(c, mod(c, stub::GetSystemTimeLow)));
    st32(c, core0, 0);
    st32(c, core1, 0);
}
} // namespace fn_rwa_0A7CC_SpuSetKeys

// ===== 0A8EC_SpuUpdate (was 0A8EC_SpuUpdate.cpp) =====
// rwa 0xA8EC SpuUpdate(SpuDevice *d): sends this frame's changes to the SPU2. Master volume (core 1), effect volume, effect
// settings and output mode are sent when they differ from what was sent last. Then the voice mix switches of each core
// (VMIXL/VMIXR/VMIXEL/VMIXER: the masked voices take the new bits, the rest keep the SPU2's) and the key-offs.
// Voices keyed off and not keyed on get their loop address parked at 0x5000 (after a 6 ms wait when some voice is
// both). Keyed-on voices are set up (0xBEB4) and keyed on, every voice not in state 3 reads its position (0xBE28;
// state 2 becomes 4), the frame callback (if any) gets the device, and after 284 us the keyed-on voices get their
// loop address back (0x5010 when the voice has no loop).
#include "rwa.h"
namespace fn_rwa_0A8EC_SpuUpdate {
using namespace rwa;

static constexpr uint32_t SpuSetMasterVolume = 0xAE70, SpuSetEffectVolume = 0xB45C, SpuSetEffect = 0xB1F4,
                          SpuSetOutputMode = 0xB4F4, SpuSetKeys = 0xA7CC, VoiceKeyOn = 0xBEB4,
                          VoiceGetPosition = 0xBE28, OutputTransfer = 0x10EA0;

IOP_DECOMP(rwa, 0xA8EC, SpuUpdate)
{
    const uint32_t d = arg(c, 0);
    const uint32_t f = frame(c, 0x58);
    const uint32_t keyOn0 = ld32(c, d + spu::keyOn), keyOn1 = ld32(c, d + spu::keyOn + 4);
    const uint32_t keyOff0 = ld32(c, d + spu::keyOff), keyOff1 = ld32(c, d + spu::keyOff + 4);
    auto voice = [&](uint32_t i) { return d + i * spu::voiceSize; };
    auto state = [&](uint32_t i) { return mod(c, g_voices) + i * kVoiceSize; };

    if (ld32(c, d + spu::masterVolumeSent) != ld32(c, d + spu::masterVolume))
        call(c, mod(c, SpuSetMasterVolume), d, ld32(c, d + spu::masterVolume));
    if (lds16(c, d + spu::effectVolumeSent) != lds16(c, d + spu::effectVolume) ||
        lds16(c, d + spu::effectVolumeSent + 2) != lds16(c, d + spu::effectVolume + 2))
        call(c, mod(c, SpuSetEffectVolume), d, lds16(c, d + spu::effectVolume), lds16(c, d + spu::effectVolume + 2));
    if (ld32(c, d + spu::effectSent) != ld32(c, d + spu::effect) ||
        ld32(c, d + spu::effectDelaySent) != ld32(c, d + spu::effectDelay) ||
        ld32(c, d + spu::effectFeedbackSent) != ld32(c, d + spu::effectFeedback))
    {
        st32(c, d + spu::effectDelaySent, ld32(c, d + spu::effectDelay));
        st32(c, d + spu::effectFeedbackSent, ld32(c, d + spu::effectFeedback));
        call(c, mod(c, SpuSetEffect), d, ld32(c, d + spu::effect));
    }
    if (ld32(c, d + spu::outputModeSent) != ld32(c, d + spu::outputMode))
        call(c, mod(c, SpuSetOutputMode), d, ld32(c, d + spu::outputMode));

    // mix switches: {offset in the mix block, switch register, CpuSuspendIntr state slot}
    static constexpr uint32_t kMix[4][3] = {{0x0, 0x1800, 0x54}, {0x8, 0x1A00, 0x50}, {0x10, 0x1900, 0x4C},
                                            {0x18, 0x1B00, 0x48}};
    for (uint32_t core = 0; core < 2; ++core)
    {
        const uint32_t mask = ld32(c, d + spu::mixMask + 4 * core);
        for (const auto &m : kMix)
        {
            const uint32_t want = d + spu::mix + m[0] + 4 * core, sent = d + spu::mixSent + m[0] + 4 * core;
            if (ld32(c, sent) == ld32(c, want))
                continue;
            st32(c, sent, ld32(c, want));
            call(c, mod(c, stub::CpuSuspendIntr), f + m[2]);
            const uint32_t reg = (core | m[1]) & 0xFFFF;
            const uint32_t now = call(c, mod(c, stub::sceSdGetSwitch), reg);
            call(c, mod(c, stub::sceSdSetSwitch), reg, ld32(c, want) | (~mask & now));
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + m[2]));
        }
    }
    st32(c, d + spu::mixMaskSent, ld32(c, d + spu::mixMask));
    st32(c, d + spu::mixMaskSent + 4, ld32(c, d + spu::mixMask + 4));
    call(c, mod(c, SpuSetKeys), 0x1600, d + spu::keyOff, d + spu::keyOff + 4);

    if ((keyOff0 & keyOn0) != 0 || (keyOff1 & keyOn1) != 0)
        call(c, mod(c, stub::DelayThread), 6000);
    for (uint32_t i = 0; i < 24; ++i)
    {
        const uint32_t bit = 1u << i;
        if ((keyOff0 & bit) != 0 && (keyOn0 & bit) == 0)
        {
            st32(c, voice(i) + spu::vLoop, 0x5000);
            call(c, mod(c, stub::sceSdSetAddr), (i << 1 | 0x2140) & 0xFFFF, 0x5000);
        }
        if ((keyOff1 & bit) != 0 && (keyOn1 & bit) == 0)
        {
            st32(c, voice(i + 24) + spu::vLoop, 0x5000);
            call(c, mod(c, stub::sceSdSetAddr), (i << 1 | 0x2141) & 0xFFFF, 0x5000);
        }
    }
    if (keyOn0 != 0)
        for (uint32_t i = 0; i < 24; ++i)
            if ((keyOn0 & (1u << i)) != 0)
                call(c, mod(c, VoiceKeyOn), state(i));
    if (keyOn1 != 0)
        for (uint32_t i = 0; i < 24; ++i)
            if ((keyOn1 & (1u << i)) != 0)
                call(c, mod(c, VoiceKeyOn), state(i + 24));
    call(c, mod(c, SpuSetKeys), 0x1500, d + spu::keyOn, d + spu::keyOn + 4);

    for (uint32_t i = 0; i < ld32(c, d + spu::voiceCount); ++i)
    {
        const uint32_t v = voice(i);
        if (ld32(c, v + spu::vState) == 3)
            continue;
        st32(c, v + spu::vPosition, call(c, mod(c, VoiceGetPosition), state(i)));
        if (ld32(c, v + spu::vState) == 2)
            st32(c, v + spu::vState, 4);
    }
    if (ld32(c, d + spu::frameCallback) != 0)
        call(c, mod(c, OutputTransfer), ld32(c, d + spu::frameCallback), d, 0x680, 0x14, 0, 0, 0, 0);
    call(c, mod(c, stub::DelayThread), 0x11C);
    auto loopAddress = [&](uint32_t v) {
        return (ld32(c, v + spu::vFlags) & 1) != 0 ? ld32(c, v + spu::vLoop) : 0x5010u;
    };
    for (uint32_t i = 0; i < 24; ++i)
    {
        const uint32_t bit = 1u << i;
        if ((keyOn0 & bit) != 0)
            call(c, mod(c, stub::sceSdSetAddr), (i << 1 | 0x2140) & 0xFFFF, loopAddress(voice(i)));
        if ((keyOn1 & bit) != 0)
            call(c, mod(c, stub::sceSdSetAddr), (i << 1 | 0x2141) & 0xFFFF, loopAddress(voice(i + 24)));
    }
}
} // namespace fn_rwa_0A8EC_SpuUpdate

// ===== 0AE70_SpuSetMasterVolume (was 0AE70_SpuSetMasterVolume.cpp) =====
// rwa 0xAE70 SpuSetMasterVolume(SpuDevice *d, uint32_t volume): notes it as sent and sets core 1's master volume
// left and right to volume / 4.
#include "rwa.h"
namespace fn_rwa_0AE70_SpuSetMasterVolume {
using namespace rwa;

IOP_DECOMP(rwa, 0xAE70, SpuSetMasterVolume)
{
    const uint32_t d = arg(c, 0), volume = arg(c, 1);
    frame(c, 0x18);
    st32(c, d + spu::masterVolumeSent, volume);
    const uint32_t v = volume >> 2;
    call(c, mod(c, stub::sceSdSetParam), 0x981, v & 0xFFFF);
    call(c, mod(c, stub::sceSdSetParam), 0xA81, v & 0xFFFF);
}
} // namespace fn_rwa_0AE70_SpuSetMasterVolume

// ===== 0AEAC_TransferFillBlocks (was 0AEAC_TransferFillBlocks.cpp) =====
// rwa 0xAEAC TransferFillBlocks(Block *blocks, count, const uint32_t desc[4], sourceStep, destStep,
// const uint32_t callback[3]): fills count blocks: kind desc[0], bytes desc[3], source desc[1] and destination
// desc[2] moving on by sourceStep/destStep per block, the callback (if given) copied into each. Leaf; returns
// nothing.
#include "rwa.h"
namespace fn_rwa_0AEAC_TransferFillBlocks {
using namespace rwa;

IOP_DECOMP(rwa, 0xAEAC, TransferFillBlocks)
{
    const uint32_t blocks = arg(c, 0), count = arg(c, 1), desc = arg(c, 2), sourceStep = arg(c, 3);
    const uint32_t destStep = arg(c, 4), callback = arg(c, 5);
    uint32_t source = ld32(c, desc + 4), dest = ld32(c, desc + 8);
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t b = blocks + i * xfer::blockSize;
        for (uint32_t k = 0; k < 2; ++k)
            st32(c, b + 0x38 + 4 * k, 0);
        st32(c, b + 8, 1);
        st32(c, b + 0x34, 0);
        st32(c, b + xfer::bSource, source);
        st32(c, b + xfer::bDest, dest);
        st32(c, b + xfer::bKind, ld32(c, desc));
        st32(c, b + xfer::bBytes, ld32(c, desc + 0xC));
        st32(c, b + 0x1C, 1);
        if (callback != 0)
        {
            const uint32_t x = ld32(c, callback), y = ld32(c, callback + 4), z = ld32(c, callback + 8);
            st32(c, b + 0x28, x);
            st32(c, b + 0x2C, y);
            st32(c, b + 0x30, z);
        }
        source += sourceStep;
        dest += destStep;
    }
}
} // namespace fn_rwa_0AEAC_TransferFillBlocks

// ===== 0AF60_TransferStart (was 0AF60_TransferStart.cpp) =====
// rwa 0xAF60 TransferStart(const uint32_t desc[4], bytes, Request *r, maxBlocks, const uint32_t done[2]): splits a
// transfer of `bytes` into blocks of desc[3] bytes (the last one shorter) and queues the first min(maxBlocks, all)
// of them (0xDC74), each calling TransferBlockDone when it is through. done (callback, argument) is kept for the end.
#include "rwa.h"
namespace fn_rwa_0AF60_TransferStart {
using namespace rwa;

static constexpr uint32_t QueueBlocks = 0xDC74, TransferFillBlocks = 0xAEAC, TransferBlockDone = 0xB080;

IOP_DECOMP(rwa, 0xAF60, TransferStart)
{
    const uint32_t desc = arg(c, 0), bytes = arg(c, 1), r = arg(c, 2), maxBlocks = arg(c, 3), done = arg(c, 4);
    const uint32_t f = frame(c, 0x38);
    st32(c, r + xfer::doneCallback, ld32(c, done));
    st32(c, r + xfer::doneCallback + 4, ld32(c, done + 4));
    const uint32_t blockBytes = ld32(c, desc + 0xC);
    uint32_t blocks = divu(bytes, blockBytes);
    uint32_t lastBytes = blockBytes;
    if (blocks * blockBytes < bytes)
    {
        lastBytes = bytes - blocks * blockBytes;
        ++blocks;
    }
    const uint32_t now = maxBlocks < blocks ? maxBlocks : blocks;
    const uint32_t left = blocks - now;
    st32(c, r + xfer::blocksLeft, left);
    st32(c, r + xfer::maxBlocks, maxBlocks);
    st32(c, r + xfer::inFlight, now);
    st32(c, r + xfer::lastBytes, lastBytes);
    const uint32_t callback = f + 0x2C; // {2, TransferBlockDone, r}
    st32(c, callback, 2);
    st32(c, callback + 4, mod(c, TransferBlockDone));
    st32(c, callback + 8, r);
    call(c, mod(c, TransferFillBlocks), r, now, desc, 0, ld32(c, desc + 0xC), callback);
    if (left == 0)
        st32(c, r + (now - 1) * xfer::blockSize + xfer::bBytes, ld32(c, r + xfer::lastBytes));
    call(c, mod(c, QueueBlocks), r, now, 1);
}
} // namespace fn_rwa_0AF60_TransferStart
