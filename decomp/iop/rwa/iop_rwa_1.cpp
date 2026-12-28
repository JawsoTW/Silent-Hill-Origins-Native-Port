// IOP module rwa, part 1 of 7 (75 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   00000_DefaultAlloc
//   0000C_DefaultFree
//   00014_StreamSettingsInit
//   0006C_RwsStreamCreate
//   003B4_RwsStreamFree
//   004B8_RwsStreamDestroy
//   004C0_RwsStreamOnRead
//   01268_RwsStreamSeekGuid
//   012A4_RwsStreamSeekName
//   012E0_RwsStreamFindGuid
//   01374_RwsStreamFindName
//   01420_RwsStreamService
//   015FC_RwsStreamRunCommand
//   016B0_RwsStreamCopy
//   01EE0_RwsStreamTakeBlock
//   021D8_RwsStreamReturnBlock
//   02378_RwsStreamRequestRead
//   027B0_RwsStreamChannelFill
//   028D4_RwsStreamSeek
//   02C54_RwsStreamFlush
//   02E4C_RwsStreamBlockOffset
//   02F10_CommandQueueInit
//   02F6C_CommandQueueDestroy
//   02F7C_CommandQueuePush
//   030D8_CommandQueuePop
//   03228_CommandQueueClear
//   032B0_RwsPortCreate
//   03328_TimerInit
//   03360_TimerTicks
//   03368_TimerReset
//   03374_TimerElapsed
//   0337C_TimerElapsedTicks
//   033D8_PtrListOpen
//   03438_PtrListClose
//   03464_PtrListAdd
//   034D8_PtrListClear
//   03534_FreeListOpen
//   035E4_FreeListClose
//   03650_FreeListCreate
//   0380C_FreeListDiscard
//   038B0_FreeListDestroy
//   03970_FreeListAlloc
//   03B40_FreeListFree
//   03CCC_ClassesOpen
//   03E3C_ClassesClose
//   03E98_ClassCreate
//   04084_ClassFree
//   04134_ClassInit
//   0426C_ClassDrop
//   04474_ClassSetDefaultPort
//   044CC_IdentityInitNamed
//   04510_ClassGetDefaults
//   04550_ClassPoolOpen
//   04654_ClassAlloc
//   046C8_ObjectFree
//   047E4_ClassCollectForPort
//   04830_ClassAllowsChild
//   04868_ClassFindByGuid
//   048D4_ClassWalk
//   04A08_ClassCollectCallback
//   04AA4_ClassMatchGuid
//   04ACC_ClassSetPorts
//   04CD4_ClassPortsRelease
//   04DDC_PortEntriesInit
//   04EF4_ReturnArg0
//   04EFC_PlatformOpen
//   04FA0_PlatformClose
//   04FE4_SubsystemsOpen
//   050DC_CoreOnOpen
//   050E4_CoreOnFail
//   050EC_CoreOpen
//   05180_CoreIsOpen
//   05190_CoreClose
//   05214_SpuSuspend
//   0521C_SpuResume

// ===== 00000_DefaultAlloc (was 00000_DefaultAlloc.cpp) =====
// rwa 0x0 DefaultAlloc(size): the default allocation callback put in a new settings block: MemAlloc(size,
// 0x3080E).
#include "rwa.h"
namespace fn_rwa_00000_DefaultAlloc {
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC;

IOP_DECOMP(rwa, 0x0, DefaultAlloc)
{
    c.v0 = 0x30000; // what the original leaves in v0 (lui v0, 3) on its way to the tail call
    ret(c, call(c, mod(c, MemAlloc), arg(c, 0), 0x3080E, arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_00000_DefaultAlloc

// ===== 0000C_DefaultFree (was 0000C_DefaultFree.cpp) =====
// rwa 0xC DefaultFree(block): the default free callback put in a new settings block: MemFree(block).
#include "rwa.h"
namespace fn_rwa_0000C_DefaultFree {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0xC, DefaultFree)
{
    ret(c, call(c, mod(c, MemFree), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_0000C_DefaultFree

// ===== 00014_StreamSettingsInit (was 00014_StreamSettingsInit.cpp) =====
// rwa 0x14 StreamSettingsInit(settings): fills in a settings block for StreamCreate (0x6C): the default
// alloc/free callbacks and every other word zero. Returns nothing (v0 as it was).
#include "rwa.h"
namespace fn_rwa_00014_StreamSettingsInit {
using namespace rwa;

static constexpr uint32_t DefaultAlloc = 0x0, DefaultFree = 0xC;

IOP_DECOMP(rwa, 0x14, StreamSettingsInit)
{
    const uint32_t settings = arg(c, 0);
    st32(c, settings + 0x00, mod(c, DefaultAlloc));
    st32(c, settings + 0x04, mod(c, DefaultFree));
    for (uint32_t offset = 0x08; offset <= 0x40; offset += 4)
        st32(c, settings + offset, 0);
}
} // namespace fn_rwa_00014_StreamSettingsInit

// ===== 0006C_RwsStreamCreate (was 0006C_RwsStreamCreate.cpp) =====
// rwa 0x6C int RwsStreamCreate(Stream *st, RwsStreamSettings *s): sets up a stream from its settings (see
// StreamSettingsInit): the allocator (s[0] alloc, s[4] free, s[8] param), the start callback s[0x3C] with its
// argument s[0x40], s[0x20] / s[0x24], a name s[0x1C] and GUID s[0x18] (Identity at st+0x130), and two buffers:
// the read buffer s[0x2C] (or made here, s[0x28] bytes, 64-byte aligned) and the second buffer s[0x38] (or made,
// s[0x34] bytes); a buffer the caller brought is marked (flags 1 / 2 at st[0x188]) so it isn't freed. An unset
// alloc or free in s is filled in with the defaults (s is written). Then a command queue (st+0x8C, 3 commands at
// st+0x9C) and a semaphore (st+0x18C). Only file streams (mode s[0x14] == 1) are opened: the file name s[0x10]
// must end in "rws" or "rws;1" (any case), and the file is opened through the reader (StreamOpen, mode 2, with
// RwsStreamOnRead as the callback). Returns 1 when the open was asked for. Otherwise returns 0; a failed buffer or
// semaphore frees what was made (RwsStreamFree), but modes 2 and 3, any other mode and a wrong extension return 0
// with everything kept.
#include "rwa.h"
#include <initializer_list>
namespace fn_rwa_0006C_RwsStreamCreate {
using namespace rwa;

static constexpr uint32_t DefaultAlloc = 0x0, DefaultFree = 0xC;
static constexpr uint32_t IdentityInit = 0x81D4, IdentitySetName = 0x8054, IdentitySetGuid = 0x809C;
static constexpr uint32_t CommandQueueInit = 0x2F10, MemAllocAligned = 0x5B10, RwsStreamFree = 0x3B4;
static constexpr uint32_t SemaphoreCreate = 0x1A8B0, FileExtension = 0x53FC, StreamOpen = 0x9338,
                          RwsStreamOnRead = 0x4C0;
static constexpr uint32_t s_rwsExt = 0x1DCE8, s_rwsExtVersion = 0x1DCEC; // "rws", "rws;1"

IOP_DECOMP(rwa, 0x6C, RwsStreamCreate)
{
    const uint32_t st = arg(c, 0), s = arg(c, 1);
    frame(c, 0x38);
    st32(c, st + 0x188, 0);
    st32(c, st + 0x0, 0);
    st32(c, st + 0xF0, 0);
    st32(c, st + 0xF4, 0);
    st32(c, st + 0xF8, 0);
    st32(c, st + 0xFC, 0);
    st32(c, st + 0x118, 0);
    st32(c, st + 0x104, ld32(c, s + 0x0));
    st32(c, st + 0x108, ld32(c, s + 0x4));
    st32(c, st + 0x10C, ld32(c, s + 0x8));
    st32(c, st + 0x110, ld32(c, s + 0x3C));
    st32(c, st + 0x114, ld32(c, s + 0x40));
    st32(c, st + 0x184, ld32(c, s + 0x20));
    st32(c, st + 0x180, ld32(c, s + 0x24));
    call(c, mod(c, IdentityInit), st + 0x130);
    call(c, mod(c, IdentitySetName), st + 0x130, ld32(c, s + 0x1C));
    call(c, mod(c, IdentitySetGuid), st + 0x130, ld32(c, s + 0x18));
    st32(c, st + 0x168, ld32(c, s + 0x38));
    st32(c, st + 0x170, ld32(c, s + 0x34));
    st32(c, st + 0x144, ld32(c, s + 0x2C));
    st32(c, st + 0x160, ld32(c, s + 0x28));
    for (uint32_t off : {0x154u, 0x158u, 0x150u, 0x14Cu, 0x15Cu, 0x148u, 0x178u, 0x174u, 0xECu})
        st32(c, st + off, 0);
    st32(c, st + 0x17C, ld32(c, s + 0x30));
    st32(c, st + 0x16C, 0);
    if (ld32(c, s + 0x0) == 0)
        st32(c, s + 0x0, mod(c, DefaultAlloc));
    if (ld32(c, s + 0x4) == 0)
        st32(c, s + 0x4, mod(c, DefaultFree));
    if (call(c, mod(c, CommandQueueInit), st + 0x8C, st + 0x9C, 3) == 0)
    {
        ret(c, 0);
        return;
    }
    // the two buffers: the caller's (marked), or made here
    static const uint32_t buffers[][3] = {{0x144, 0x160, 1}, {0x168, 0x170, 2}}; // buffer, size, flag
    for (const auto &b : buffers)
    {
        if (ld32(c, st + b[0]) != 0)
            st32(c, st + 0x188, ld32(c, st + 0x188) | b[2]);
        else if (ld32(c, st + b[1]) != 0)
        {
            st32(c, st + b[0], call(c, mod(c, MemAllocAligned), ld32(c, st + b[1]), 0x3080E));
            if (ld32(c, st + b[0]) == 0)
            {
                call(c, mod(c, RwsStreamFree), st);
                ret(c, 0);
                return;
            }
        }
    }
    if (call(c, mod(c, SemaphoreCreate), st + 0x18C, 1, 1) == 0)
    {
        call(c, mod(c, RwsStreamFree), st);
        ret(c, 0);
        return;
    }
    if (ld32(c, s + 0x14) != 1) // modes 3 and 2 are tested for first, but they return 0 as well
    {
        ret(c, 0);
        return;
    }
    const uint32_t ext = call(c, mod(c, FileExtension), ld32(c, s + 0x10));
    st32(c, st + 0x188, ld32(c, st + 0x188) | 0x10);
    st32(c, st + 0x80, 0x80D);
    const uint32_t stricmp = mod(c, g_stringFns) + 0x2C;
    c.v0 = ld32(c, stricmp); // jalr v0
    if (call(c, c.v0, ext, mod(c, s_rwsExt)) != 0)
    {
        c.v0 = ld32(c, stricmp);
        if (call(c, c.v0, ext, mod(c, s_rwsExtVersion)) != 0)
        {
            ret(c, 0);
            return;
        }
    }
    call(c, mod(c, StreamOpen), st + 0x4, st + 0x28, 2, 1, ld32(c, s + 0x10), mod(c, RwsStreamOnRead), st);
    ret(c, 1);
}
} // namespace fn_rwa_0006C_RwsStreamCreate

// ===== 003B4_RwsStreamFree (was 003B4_RwsStreamFree.cpp) =====
// rwa 0x3B4 RwsStreamFree(Stream *st): frees what the stream holds, once (flag 0x1000 at st[0x188] marks it done; a
// second call does nothing, v0 untouched): closes an open reader (flag 4), frees the two buffers unless the caller
// brought them (flags 1 / 2), gives the current block st[0x118] back to the allocator (st[0x108](block,
// st[0x10C])), deletes the semaphore (when its id is > 0) and destroys the command queue (its v0).
#include "rwa.h"
namespace fn_rwa_003B4_RwsStreamFree {
using namespace rwa;

static constexpr uint32_t ReaderClose = 0x93C4, MemFreeAligned = 0x5B64, CommandQueueDestroy = 0x2F6C;

IOP_DECOMP(rwa, 0x3B4, RwsStreamFree)
{
    const uint32_t st = arg(c, 0);
    frame(c, 0x18);
    saveRa(c, 0x14);
    if (ld32(c, st + 0x188) & 0x1000)
        return;
    if (ld32(c, st + 0x188) & 4)
        call(c, mod(c, ReaderClose), st + 0x28);
    if (ld32(c, st + 0x144) != 0 && !(ld32(c, st + 0x188) & 1))
    {
        call(c, mod(c, MemFreeAligned), ld32(c, st + 0x144));
        st32(c, st + 0x144, 0);
    }
    if (ld32(c, st + 0x168) != 0 && !(ld32(c, st + 0x188) & 2))
    {
        call(c, mod(c, MemFreeAligned), ld32(c, st + 0x168));
        st32(c, st + 0x168, 0);
    }
    if (ld32(c, st + 0x118) != 0)
    {
        c.v0 = ld32(c, st + 0x108); // jalr v0
        call(c, c.v0, ld32(c, st + 0x118), ld32(c, st + 0x10C));
        st32(c, st + 0x118, 0);
    }
    if (static_cast<int32_t>(ld32(c, st + 0x18C)) > 0)
        call(c, mod(c, stub::DeleteSema), ld32(c, st + 0x18C));
    call(c, mod(c, CommandQueueDestroy), st + 0x8C);
    st32(c, st + 0x188, ld32(c, st + 0x188) | 0x1000);
}
} // namespace fn_rwa_003B4_RwsStreamFree

// ===== 004B8_RwsStreamDestroy (was 004B8_RwsStreamDestroy.cpp) =====
// rwa 0x4B8 RwsStreamDestroy(Stream *st): a tail jump to RwsStreamFree.
#include "rwa.h"
namespace fn_rwa_004B8_RwsStreamDestroy {
using namespace rwa;

static constexpr uint32_t RwsStreamFree = 0x3B4;

IOP_DECOMP(rwa, 0x4B8, RwsStreamDestroy)
{
    ret(c, call(c, mod(c, RwsStreamFree), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_004B8_RwsStreamDestroy

// ===== 004C0_RwsStreamOnRead (was 004C0_RwsStreamOnRead.cpp) =====
// rwa 0x4C0 RwsStreamOnRead(Reader *r, uint32_t bytes, int status, a3, RwsStream *st): the reader's callback for an
// RWS stream: each step of opening the file and each finished data read lands here, and the flags at st[0x188]
// say which step it was (status 4 is a failure; then st[0] = r[0x3C], the error). A failed step calls the start
// callback st[0x110](st, status | 1, st[0x114]) (| 2 for the open itself), frees the stream (RwsStreamFree) and
// stops. The steps, in the order they are tested:
//   8      a data read finished: under the semaphore (polled; waited for when it was taken and the kernel mode is
//          2), unless the stream is stopping (0x2000), `bytes` is counted off in block-sized pieces (st[0x118]
//          +0x20), each block at the fill position st[0x150] (20-byte entries at st[0x148], wrapping at st[0x164])
//          marked filled: 2, or 0x12 when it was asked for (0x10), with 4 added when there is a second buffer and
//          st[0xEC] != -1. Then the semaphore is signalled; a stopping stream ends there
//   0x20   one callback to skip
//   0x10   the file opened: find the "0x80D" chunk (ReaderStart, flag 0x40)
//   0x40   a chunk found: 0x80D (the stream) goes on to find 0x80E inside it, 0x80E (its header) reads the 0x14-byte
//          header into st+0x11C (flag 0x80); anything else fails
//   0x80   the header read: when it names a GUID (st[0x130]) or a name (st[0x134]) a block of the GUID (+0x10 when
//          st[0x124]) and name (st[0x12C]) bytes is read to check them (0x800); else st[0x11C] bytes of class data
//          (0x100). The block comes from the stream's allocator (st[0x104](bytes, st[0x10C]))
//   0x800  the GUID / name read: a match (GuidCompare 0 / strcmp 0) seeks back over it and reads the header again
//          with the identity cleared (0x80); no match skips the rest of this stream chunk (seek, then find the
//          next 0x80D, flag 0x10). The block is given back either way
//   0x100  the class data read: relocated (ClassDescRelocate; failing that, fails) and the rest of the chunk
//          skipped (seek, 0x200)
//   0x200  then the next chunk header is read (ReaderNextChunk into st+0x80, 0x400)
//   0x400  it must be 0x80F (the data): the buffers are made when the settings didn't give them (read buffer
//          (s + 0x38) * (st[0x180] or 2) bytes, second buffer (s + 0x14) * st[0x17C], s = the block size
//          st[0x118] +0x20), cut into blocks (st[0x164] read blocks with 20-byte entries at st[0x148] and two more
//          tables at st[0x194] / st[0x198]; st[0x17C] second-buffer blocks with entries at st[0x16C]); the two
//          thresholds st[0x184] / st[0x180] default to half the blocks (at least 1, at most all); every entry is
//          emptied (state 1); the read address starts at the data (st[0x118] +0x10); st[0xEC] = fn_27B0; the
//          stream is started (0x8000, fn_28D4, fn_1420) and the start callback told (status 4 gives 1, else 0)
// After step 8 (not stopping), step 0x20 and when no step flag is set, the next command is run: with flag 0x20000
// st[0x190] = the file I/O's +0x14 function on the reader's handle; otherwise, unless the command queue is empty
// and nothing is pending (st[0xE8]), fn_15FC runs the pending command or the one popped from the queue.
// v0 is whatever the last call left (or as it came in).
#include "rwa.h"
namespace fn_rwa_004C0_RwsStreamOnRead {
using namespace rwa;

static constexpr uint32_t RwsStreamFree = 0x3B4, RwsStreamOnReadFn = 0x4C0;
static constexpr uint32_t ReaderStart = 0x96F0, ReaderRead = 0x9468, ReaderSeek = 0x94C8, ReaderTell = 0x97C8,
                          ReaderNextChunk = 0x9768, GuidCompare = 0x7F9C, IdentityInit = 0x81D4,
                          ClassDescRelocate = 0x14588, MemAllocAligned = 0x5B10, MemFree = 0x5B74;
static constexpr uint32_t StreamFirstBlock = 0x27B0, StreamRefill = 0x28D4, RwsStreamService = 0x1420,
                          CommandQueuePop = 0x30D8, RwsStreamRunCommand = 0x15FC;

IOP_DECOMP(rwa, 0x4C0, RwsStreamOnRead)
{
    const uint32_t r = arg(c, 0), status = arg(c, 2), st = arg(c, 4);
    uint32_t bytes = arg(c, 1);
    frame(c, 0x30);
    const uint32_t flagsAt = st + 0x188, cb = mod(c, RwsStreamOnReadFn);
    auto flags = [&]() { return ld32(c, flagsAt); };
    auto clear = [&](uint32_t f) { st32(c, flagsAt, flags() & ~f); };
    auto set = [&](uint32_t f) { st32(c, flagsAt, flags() | f); };
    auto fail = [&](uint32_t bit) {
        if (ld32(c, st + 0x110) != 0)
        {
            c.v0 = ld32(c, st + 0x110); // jalr v0
            call(c, c.v0, st, status | bit, ld32(c, st + 0x114));
        }
        call(c, mod(c, RwsStreamFree), st);
    };
    auto freeBlock = [&]() {
        c.v0 = ld32(c, st + 0x108); // jalr v0
        call(c, c.v0, ld32(c, st + 0x118), ld32(c, st + 0x10C));
        st32(c, st + 0x118, 0);
    };
    auto seekFromHere = [&](uint32_t skip) {
        const uint32_t here = call(c, mod(c, ReaderTell), st + 0x28);
        call(c, mod(c, ReaderSeek), st + 0x28, skip + here, cb, st);
    };

    if (status == 4)
        st32(c, st + 0, ld32(c, r + 0x3C));

    if (flags() & 8)
    {
        const uint32_t blockBytes = ld32(c, ld32(c, st + 0x118) + 0x20);
        clear(8);
        SemaphoreWait(c, st + 0x18C);
        if (flags() & 0x2000)
        {
            SemaphoreSignal(c, st + 0x18C);
            return;
        }
        while (bytes != 0)
        {
            const uint32_t table = ld32(c, st + 0x148);
            if (ld32(c, table + ld32(c, st + 0x150) * 20 + 0x10) & 0x10)
            {
                st32(c, table + ld32(c, st + 0x150) * 20 + 0x10, 0x12);
                if (ld32(c, st + 0x168) != 0 && ld32(c, st + 0xEC) != 0xFFFFFFFFu)
                {
                    const uint32_t e = ld32(c, st + 0x148) + ld32(c, st + 0x150) * 20;
                    st32(c, e + 0x10, ld32(c, e + 0x10) | 4);
                }
            }
            else
                st32(c, table + ld32(c, st + 0x150) * 20 + 0x10, 2);
            uint32_t next = ld32(c, st + 0x150) + 1;
            if (next == ld32(c, st + 0x164))
                next = 0;
            st32(c, st + 0x150, next);
            bytes -= blockBytes;
        }
        SemaphoreSignal(c, st + 0x18C);
    }
    else if (flags() & 0x20)
        clear(0x20);
    else if (flags() & 0x10)
    {
        clear(0x10);
        if (status == 4)
        {
            fail(2);
            return;
        }
        set(4);
        set(0x40);
        call(c, mod(c, ReaderStart), ld32(c, st + 0x28), st + 0x28, ld32(c, st + 0x80), st + 0x80, cb, st);
        return;
    }
    else if (flags() & 0x40)
    {
        clear(0x40);
        const uint32_t magic = ld32(c, st + 0x80);
        if (status == 4 || (magic != 0x80E && magic != 0x80D))
            fail(1);
        else if (magic == 0x80D)
        {
            set(0x40);
            call(c, mod(c, ReaderStart), ld32(c, st + 0x28), st + 0x28, 0x80E, st + 0x80, cb, st);
        }
        else
        {
            set(0x80);
            call(c, mod(c, ReaderRead), st + 0x28, st + 0x11C, 0x14, cb, st);
        }
        return;
    }
    else if (flags() & 0x80)
    {
        clear(0x80);
        if (status == 4)
        {
            fail(1);
            return;
        }
        uint32_t size = 0;
        if (ld32(c, st + 0x134) != 0 || ld32(c, st + 0x130) != 0)
        {
            if (ld32(c, st + 0x124) != 0)
                size += 0x10;
            if (ld32(c, st + 0x12C) != 0)
                size += ld32(c, st + 0x12C);
            set(0x800);
        }
        else
        {
            size = ld32(c, st + 0x11C);
            set(0x100);
        }
        c.v0 = ld32(c, st + 0x104); // jalr v0
        st32(c, st + 0x118, call(c, c.v0, size, ld32(c, st + 0x10C)));
        if (ld32(c, st + 0x118) == 0)
        {
            fail(1);
            return;
        }
        call(c, mod(c, ReaderRead), st + 0x28, ld32(c, st + 0x118), size, cb, st);
        return;
    }
    else if (flags() & 0x800)
    {
        clear(0x800);
        if (status == 4)
        {
            freeBlock();
            fail(1);
            return;
        }
        uint32_t guid = 0, name = 0;
        bool match = false;
        const uint32_t guidBytes = ld32(c, st + 0x124);
        if (guidBytes != 0)
            guid = ld32(c, st + 0x118);
        if (ld32(c, st + 0x12C) != 0)
            name = ld32(c, st + 0x118) + guidBytes;
        if (guid != 0 && ld32(c, st + 0x130) != 0 && call(c, mod(c, GuidCompare), guid, ld32(c, st + 0x130)) == 0)
            match = true;
        if (name != 0 && ld32(c, st + 0x134) != 0)
        {
            c.v0 = ld32(c, mod(c, g_stringFns) + 0x24); // strcmp, jalr v0
            if (call(c, c.v0, name, ld32(c, st + 0x134)) == 0)
                match = true;
        }
        freeBlock();
        if (match)
        {
            set(0x80);
            call(c, mod(c, IdentityInit), st + 0x130);
            const uint32_t here = call(c, mod(c, ReaderTell), st + 0x28);
            call(c, mod(c, ReaderSeek), st + 0x28, here - (ld32(c, st + 0x124) + ld32(c, st + 0x12C)), cb, st);
        }
        else
        {
            set(0x10);
            st32(c, st + 0x80, 0x80D);
            seekFromHere(ld32(c, st + 0x84) - (ld32(c, st + 0x12C) + 0x14 + ld32(c, st + 0x124)));
        }
        return;
    }
    else if (flags() & 0x100)
    {
        clear(0x100);
        if (status == 4)
        {
            fail(1);
            return;
        }
        if (call(c, mod(c, ClassDescRelocate), ld32(c, st + 0x118)) == 0)
        {
            freeBlock();
            fail(1);
            return;
        }
        set(0x200);
        seekFromHere(ld32(c, st + 0x84) - (ld32(c, st + 0x11C) + 0x14));
        return;
    }
    else if (flags() & 0x200)
    {
        clear(0x200);
        if (status == 4)
        {
            freeBlock();
            fail(1);
            return;
        }
        set(0x400);
        call(c, mod(c, ReaderNextChunk), st + 0x28, st + 0x80, cb, st);
        return;
    }
    else if (flags() & 0x400)
    {
        const uint32_t s = ld32(c, ld32(c, st + 0x118) + 0x20);
        clear(0x400);
        if (status == 4 || ld32(c, st + 0x80) != 0x80F)
        {
            freeBlock();
            fail(1);
            return;
        }
        if (ld32(c, st + 0x160) == 0)
        {
            const uint32_t count = ld32(c, st + 0x180) != 0 ? ld32(c, st + 0x180) : 2;
            const uint32_t size = (s + 0x38) * count;
            st32(c, st + 0x144, call(c, mod(c, MemAllocAligned), size, 0x3080E));
            if (ld32(c, st + 0x144) == 0)
            {
                fail(1);
                return;
            }
            st32(c, st + 0x160, size);
        }
        if (ld32(c, st + 0x170) == 0 && ld32(c, st + 0x17C) != 0)
        {
            const uint32_t size = (s + 0x14) * ld32(c, st + 0x17C);
            st32(c, st + 0x168, call(c, mod(c, MemAllocAligned), size, 0x3080E));
            if (ld32(c, st + 0x168) == 0)
            {
                fail(1);
                return;
            }
            st32(c, st + 0x170, size);
        }
        st32(c, st + 0x164, divu(ld32(c, st + 0x160), s + 0x38));
        st32(c, st + 0x17C, divu(ld32(c, st + 0x170), s + 0x14));
        st32(c, st + 0x160, ld32(c, st + 0x164) * s);
        st32(c, st + 0x148, ld32(c, st + 0x144) + ld32(c, st + 0x160));
        st32(c, st + 0x194, ld32(c, st + 0x148) + ld32(c, st + 0x164) * 20);
        st32(c, st + 0x198, ld32(c, st + 0x194) + (ld32(c, st + 0x164) << 4));
        st32(c, st + 0x170, ld32(c, st + 0x17C) * s);
        if (ld32(c, st + 0x170) == 0 && !(flags() & 2))
        {
            // quirk kept: a MemAllocAligned block given back with plain MemFree
            if (ld32(c, st + 0x168) != 0)
                call(c, mod(c, MemFree), ld32(c, st + 0x168));
            st32(c, st + 0x168, 0);
        }
        st32(c, st + 0x16C, ld32(c, st + 0x168) + ld32(c, st + 0x170));
        if (ld32(c, st + 0x184) == 0)
        {
            st32(c, st + 0x184, ld32(c, st + 0x164) >> 1);
            if (ld32(c, st + 0x184) == 0)
                st32(c, st + 0x184, 1);
        }
        if (!(ld32(c, st + 0x184) < ld32(c, st + 0x164)))
            st32(c, st + 0x184, ld32(c, st + 0x164));
        if (ld32(c, st + 0x180) == 0)
        {
            st32(c, st + 0x180, ld32(c, st + 0x164) >> 1);
            if (ld32(c, st + 0x180) == 0)
                st32(c, st + 0x180, 1);
            st32(c, st + 0x180, ld32(c, st + 0x180) != 0 ? ld32(c, st + 0x180) : 1);
        }
        if (!(ld32(c, st + 0x180) < ld32(c, st + 0x164)))
            st32(c, st + 0x180, ld32(c, st + 0x164));
        for (uint32_t i = 0, n = ld32(c, st + 0x17C); i < n; i++)
        {
            st32(c, ld32(c, st + 0x16C) + i * 20 + 0xC, 0);
            st32(c, ld32(c, st + 0x16C) + i * 20 + 0x10, 1);
        }
        for (uint32_t i = 0, n = ld32(c, st + 0x164); i < n; i++)
        {
            st32(c, ld32(c, st + 0x198) + i * 20, 0);
            st32(c, ld32(c, st + 0x148) + i * 20 + 0xC, 0);
            st32(c, ld32(c, st + 0x148) + i * 20 + 0x10, 1);
        }
        st32(c, st + 0x13C, ld32(c, ld32(c, st + 0x118) + 0x10));
        st32(c, st + 0x140, ld32(c, st + 0x13C));
        st32(c, st + 0xEC, call(c, mod(c, StreamFirstBlock), st));
        set(0x8000);
        call(c, mod(c, StreamRefill), st, 0, 0);
        call(c, mod(c, RwsStreamService), st);
        if (ld32(c, st + 0x110) != 0)
        {
            const uint32_t fn = ld32(c, st + 0x110);
            c.v0 = status ^ 4; // jalr v1; v0 holds status ^ 4 here
            call(c, fn, st, status == 4 ? 1 : 0, ld32(c, st + 0x114));
        }
        return;
    }

    // the next command
    if (flags() & 0x20000)
    {
        c.v0 = ld32(c, ld32(c, mod(c, g_fileIo)) + 0x14); // jalr v0
        st32(c, st + 0x190, call(c, c.v0, ld32(c, ld32(c, st + 0x28) + 0xC)));
        return;
    }
    const uint32_t q = st + 0x8C; // the command queue
    const bool queueEmpty = ld16(c, q + cmdq::write) == ld16(c, q + cmdq::read) && ld16(c, q + cmdq::full) == 0;
    if (queueEmpty && ld32(c, st + 0xE8) == 0)
        return;
    if (ld32(c, st + 0xE8) != 0 || call(c, mod(c, CommandQueuePop), q, st + 0xD8) != 0)
        call(c, mod(c, RwsStreamRunCommand), st);
}
} // namespace fn_rwa_004C0_RwsStreamOnRead

// ===== 01268_RwsStreamSeekGuid (was 01268_RwsStreamSeekGuid.cpp) =====
// rwa 0x1268 int RwsStreamSeekGuid(RwsStream *st, const GUID *guid): moves the read address to the data entry with
// that GUID (RwsStreamFindGuid; entries of 32 bytes from st[0x118] +0x10). Returns the index (-1 when there is
// none, which points the read address 32 bytes before the first entry).
#include "rwa.h"
namespace fn_rwa_01268_RwsStreamSeekGuid {
using namespace rwa;

static constexpr uint32_t RwsStreamFindGuid = 0x12E0;

IOP_DECOMP(rwa, 0x1268, RwsStreamSeekGuid)
{
    const uint32_t st = arg(c, 0);
    frame(c, 0x18);
    const uint32_t i = call(c, mod(c, RwsStreamFindGuid), st, arg(c, 1), arg(c, 2), arg(c, 3));
    st32(c, st + 0x140, ld32(c, ld32(c, st + 0x118) + 0x10) + (i << 5));
}
} // namespace fn_rwa_01268_RwsStreamSeekGuid

// ===== 012A4_RwsStreamSeekName (was 012A4_RwsStreamSeekName.cpp) =====
// rwa 0x12A4 int RwsStreamSeekName(RwsStream *st, const char *name): moves the read address to the data entry with
// that name (RwsStreamFindName). Returns the index (-1 when there is none, as RwsStreamSeekGuid).
#include "rwa.h"
namespace fn_rwa_012A4_RwsStreamSeekName {
using namespace rwa;

static constexpr uint32_t RwsStreamFindName = 0x1374;

IOP_DECOMP(rwa, 0x12A4, RwsStreamSeekName)
{
    const uint32_t st = arg(c, 0);
    frame(c, 0x18);
    const uint32_t i = call(c, mod(c, RwsStreamFindName), st, arg(c, 1), arg(c, 2), arg(c, 3));
    st32(c, st + 0x140, ld32(c, ld32(c, st + 0x118) + 0x10) + (i << 5));
}
} // namespace fn_rwa_012A4_RwsStreamSeekName

// ===== 012E0_RwsStreamFindGuid (was 012E0_RwsStreamFindGuid.cpp) =====
// rwa 0x12E0 int RwsStreamFindGuid(RwsStream *st, const GUID *guid): the index of the first data entry (count
// st[0x118] +0xC, 32-byte entries at st[0x118] +0x10, GUID pointer at +0) whose GUID matches (GuidCompare 0), or -1.
#include "rwa.h"
namespace fn_rwa_012E0_RwsStreamFindGuid {
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x12E0, RwsStreamFindGuid)
{
    const uint32_t st = arg(c, 0), guid = arg(c, 1);
    frame(c, 0x20);
    for (uint32_t i = 0; i < ld32(c, ld32(c, st + 0x118) + 0xC); i++)
    {
        const uint32_t g = ld32(c, ld32(c, ld32(c, st + 0x118) + 0x10) + (i << 5));
        if (g != 0 && call(c, mod(c, GuidCompare), g, guid) == 0)
        {
            ret(c, i);
            return;
        }
    }
    ret(c, 0xFFFFFFFFu);
}
} // namespace fn_rwa_012E0_RwsStreamFindGuid

// ===== 01374_RwsStreamFindName (was 01374_RwsStreamFindName.cpp) =====
// rwa 0x1374 int RwsStreamFindName(RwsStream *st, const char *name): the index of the first data entry whose name
// (+4) is the same (strcmp through g_stringFns), or -1.
#include "rwa.h"
namespace fn_rwa_01374_RwsStreamFindName {
using namespace rwa;

IOP_DECOMP(rwa, 0x1374, RwsStreamFindName)
{
    const uint32_t st = arg(c, 0), name = arg(c, 1);
    frame(c, 0x28);
    const uint32_t strcmpAt = mod(c, g_stringFns) + 0x24;
    for (uint32_t i = 0; i < ld32(c, ld32(c, st + 0x118) + 0xC); i++)
    {
        const uint32_t n = ld32(c, ld32(c, ld32(c, st + 0x118) + 0x10) + (i << 5) + 4);
        if (n == 0)
            continue;
        c.v0 = ld32(c, strcmpAt); // jalr v0
        if (call(c, c.v0, n, name) == 0)
        {
            ret(c, i);
            return;
        }
    }
    ret(c, 0xFFFFFFFFu);
}
} // namespace fn_rwa_01374_RwsStreamFindName

// ===== 01420_RwsStreamService (was 01420_RwsStreamService.cpp) =====
// rwa 0x1420 RwsStreamService(RwsStream *st): keeps an RWS stream going. When the command queue holds a command
// and no step is under way (flags 0x2FF8 and 0x20000 clear at st[0x188]), the next command is popped and run
// (RwsStreamRunCommand). Then, unless the block at the play position st[0x15C] is still being filled (flag 1) or
// there is no second buffer (st[0x168]), or its block at st[0x174] is busy (flags 6): when either the read block
// at st[0x154] or the second-buffer block holds data (+0xC), or the read block was asked for (0x10) with st[0xEC]
// != -1, the copy runs (flag 0x10000, RwsStreamCopy); otherwise, when the second-buffer block at st[0x178] is
// empty (state 1), flag 0x10000 is cleared. v0 is what the last call left, or as it came in.
#include "rwa.h"
namespace fn_rwa_01420_RwsStreamService {
using namespace rwa;

static constexpr uint32_t CommandQueuePop = 0x30D8, RwsStreamRunCommand = 0x15FC, RwsStreamCopy = 0x16B0;

IOP_DECOMP(rwa, 0x1420, RwsStreamService)
{
    const uint32_t st = arg(c, 0), q = st + 0x8C;
    frame(c, 0x18);
    if (ld16(c, q + cmdq::write) != ld16(c, q + cmdq::read) || ld16(c, q + cmdq::full) != 0)
    {
        if (!(ld32(c, st + 0x188) & 0x2FF8) && !(ld32(c, st + 0x188) & 0x20000) &&
            call(c, mod(c, CommandQueuePop), q, st + 0xD8) != 0)
            call(c, mod(c, RwsStreamRunCommand), st);
    }
    const uint32_t reads = ld32(c, st + 0x148), readFlags = reads + 0x10;
    if (ld32(c, readFlags + ld32(c, st + 0x15C) * 20) & 1)
        return;
    if (ld32(c, st + 0x168) == 0)
        return;
    const uint32_t seconds = ld32(c, st + 0x16C), secondFlags = seconds + 0x10;
    if (ld32(c, secondFlags + ld32(c, st + 0x174) * 20) & 6)
        return;
    if (ld32(c, ld32(c, st + 0x154) * 20 + reads + 0xC) != 0 ||
        ld32(c, ld32(c, st + 0x174) * 20 + seconds + 0xC) != 0 ||
        ((ld32(c, readFlags + ld32(c, st + 0x154) * 20) & 0x10) && ld32(c, st + 0xEC) != 0xFFFFFFFFu))
    {
        st32(c, st + 0x188, ld32(c, st + 0x188) | 0x10000);
        call(c, mod(c, RwsStreamCopy), st);
        return;
    }
    if (ld32(c, secondFlags + ld32(c, st + 0x178) * 20) == 1)
        st32(c, st + 0x188, ld32(c, st + 0x188) & 0xFFFEFFFFu);
}
} // namespace fn_rwa_01420_RwsStreamService

// ===== 015FC_RwsStreamRunCommand (was 015FC_RwsStreamRunCommand.cpp) =====
// rwa 0x15FC RwsStreamRunCommand(RwsStream *st): runs the command at st+0xD8 unless a step is under way (flags
// 0x2FF8). Its flags (+0x10): 4 reads +8 bytes into +4 (flag 8, ReaderRead), else 1 seeks to +0xC (flag 0x20,
// ReaderSeek); the bit is taken off. Both report to RwsStreamOnRead. v0 is the reader's, or as it came in.
#include "rwa.h"
namespace fn_rwa_015FC_RwsStreamRunCommand {
using namespace rwa;

static constexpr uint32_t ReaderRead = 0x9468, ReaderSeek = 0x94C8, RwsStreamOnRead = 0x4C0;

IOP_DECOMP(rwa, 0x15FC, RwsStreamRunCommand)
{
    const uint32_t st = arg(c, 0), cmd = st + 0xD8;
    frame(c, 0x20);
    if (ld32(c, st + 0x188) & 0x2FF8)
        return;
    const uint32_t f = ld32(c, st + 0xE8);
    if (f & 4)
    {
        st32(c, cmd + 0x10, f & ~4u);
        st32(c, st + 0x188, ld32(c, st + 0x188) | 8);
        call(c, mod(c, ReaderRead), st + 0x28, ld32(c, cmd + 4), ld32(c, cmd + 8), mod(c, RwsStreamOnRead), st);
    }
    else if (f & 1)
    {
        st32(c, cmd + 0x10, f & ~1u);
        st32(c, st + 0x188, ld32(c, st + 0x188) | 0x20);
        call(c, mod(c, ReaderSeek), st + 0x28, ld32(c, cmd + 0xC), mod(c, RwsStreamOnRead), st);
    }
}
} // namespace fn_rwa_015FC_RwsStreamRunCommand

// ===== 016B0_RwsStreamCopy (was 016B0_RwsStreamCopy.cpp) =====
// rwa 0x16B0 uint32_t RwsStreamCopy(RwsStream *st): moves read data into the second (play) buffer, one channel
// at a time, while the read block at st[0x15C] holds data (flag 2) and no second-buffer block has filled.
// Blocks are 20 bytes: +0 / +4 copied from the read block, +8 st[0xF0], +0xC how full it is as a 32-bit fraction,
// +0x10 its state. Each channel (40 bytes in the format's table at fmt[0x18]) is rows x rowSize bytes, interleaved
// with the other channels of its group (sub[0xD] channels per row), moved in units of chan[0x1A] bytes.
// When the last channel fills the second-buffer block, it is marked full (state 2) and its data address is
// returned; when it empties the read block, that block goes back to state 1 and the play position moves on.
// Quirk: the unit-size test runs from the wrong end (even sizes copy halfwords, odd ones bytes), so the word,
// double-word and quad-word loops are never reached.
#include "rwa.h"
namespace fn_rwa_016B0_RwsStreamCopy {
using namespace rwa;

static constexpr uint32_t MulTo64 = 0x59F4;

// round up to a multiple of unit (divu by 0 as the R3000 gives it)
static uint32_t RoundUp(uint32_t x, uint32_t unit) { return unit * divu(x + unit - 1, unit); }

IOP_DECOMP(rwa, 0x16B0, RwsStreamCopy)
{
    const uint32_t st = arg(c, 0);
    const uint32_t f = frame(c, 0x90);
    const uint32_t srcOffSlot = f + 0x88, dstOffSlot = f + 0x84, endSlot = f + 0x8C, lowSlot = f + 0x80;
    const uint32_t fmt = ld32(c, st + 0x118);
    uint32_t result = 0;
    const uint32_t blockSize = ld32(c, fmt + 0x20);
    const uint32_t channels = ld32(c, fmt + 0x14);
    while (result == 0 && (ld32(c, ld32(c, st + 0x148) + ld32(c, st + 0x15C) * 20 + 0x10) & 2))
    {
        const uint32_t readPos = ld32(c, st + 0x15C), playPos = ld32(c, st + 0x174);
        const uint32_t srcData = ld32(c, st + 0x144) + readPos * blockSize;
        const uint32_t dstData = ld32(c, st + 0x168) + playPos * blockSize;
        const uint32_t src = ld32(c, st + 0x148) + readPos * 20;
        const uint32_t dst = ld32(c, st + 0x16C) + playPos * 20;
        const uint32_t srcFill = ld32(c, src + 0xC);
        const uint32_t dstFill = ld32(c, dst + 0xC);
        if (dstFill == 0)
        {
            st32(c, dst + 0x0, ld32(c, src + 0x0));
            st32(c, dst + 0x4, ld32(c, src + 0x4));
            st32(c, dst + 0x8, ld32(c, st + 0xF0));
        }
        bool srcDone = false, dstDone = false;
        for (uint32_t ch = 0; ch < channels; ++ch)
        {
            const uint32_t chan = ld32(c, fmt + 0x18) + ch * 40;
            const uint16_t rows = ld16(c, chan + 0x1C);
            const uint16_t rowSize = ld16(c, chan + 0x18);
            const uint32_t group = ld32(c, chan + 0x14);
            const uint16_t unit = ld16(c, chan + 0x1A);
            const uint8_t interleave = ld8(c, group + 0xD);
            int width; // bytes per element: 1, 2 (or 4, 8, 16, never reached)
            uint32_t perUnit;
            if (!(unit & 1))
                width = 2, perUnit = unit >> 1;
            else if (!(unit & 3))
                width = 4, perUnit = unit >> 2;
            else if (!(unit & 7))
                width = 8, perUnit = unit >> 3;
            else if (!(unit & 0xF))
                width = 16, perUnit = unit >> 4;
            else
                width = 1, perUnit = unit;

            const uint32_t size = uint32_t(rows) * rowSize;
            call(c, mod(c, MulTo64), srcFill, size, srcOffSlot, lowSlot);
            call(c, mod(c, MulTo64), dstFill, size, dstOffSlot, lowSlot);
            if (ld32(c, src + 0x10) & 0x10)
            {
                call(c, mod(c, MulTo64), ld32(c, st + 0xEC), size, endSlot, lowSlot);
                st32(c, endSlot, RoundUp(ld32(c, endSlot), unit));
            }
            else
                st32(c, endSlot, size);
            const uint32_t srcOff = RoundUp(ld32(c, srcOffSlot), ld16(c, chan + 0x1A));
            st32(c, srcOffSlot, srcOff);
            const uint32_t end = ld32(c, endSlot);
            const uint32_t dstOff = RoundUp(ld32(c, dstOffSlot), ld16(c, chan + 0x1A));
            st32(c, dstOffSlot, dstOff);
            const uint32_t srcAvail = end - srcOff, dstAvail = size - dstOff;
            const uint32_t count = dstAvail < srcAvail ? dstAvail : srcAvail;
            if (ch == channels - 1)
            {
                srcDone = end == srcOff + count;
                dstDone = size == dstOff + count;
            }

            // where the copy starts: row and column on each side, rows of the group laid side by side
            const uint32_t base = ld32(c, chan + 0x24);
            const uint32_t srcRow = uint16_t(divu(srcOff, rowSize)) * uint32_t(rowSize);
            const uint16_t srcCol = uint16_t(srcOff - srcRow);
            const uint16_t srcLeft0 = uint16_t(rowSize - srcCol);
            const uint32_t dstRow = uint16_t(divu(dstOff, rowSize)) * uint32_t(rowSize);
            const uint32_t dstCol = dstOff - dstRow;
            const uint16_t dstLeft0 = uint16_t(rowSize - dstCol);
            const uint32_t skip = rowSize * (uint32_t(interleave) - 1); // past the group's other rows
            uint32_t srcLine = srcData + base + srcCol + interleave * srcRow;
            uint32_t dstLine = dstData + base + dstCol + interleave * dstRow;
            for (uint8_t i = 0; i < interleave; ++i)
            {
                uint16_t srcLeft = srcLeft0, dstLeft = dstLeft0, left = uint16_t(count);
                uint32_t s = srcLine, d = dstLine;
                while (left != 0)
                {
                    if (srcLeft == 0)
                        srcLeft = rowSize, s += skip;
                    if (dstLeft == 0)
                        dstLeft = rowSize, d += skip;
                    for (uint16_t k = 0; k < perUnit; ++k)
                    {
                        switch (width)
                        {
                        case 1:
                            st8(c, d, ld8(c, s));
                            break;
                        case 2:
                            st16(c, d, ld16(c, s));
                            break;
                        default: // 4, 8, 16: whole words, all read before any is written
                        {
                            uint32_t v[4];
                            for (int w = 0; w < width / 4; ++w)
                                v[w] = ld32(c, s + 4 * w);
                            for (int w = 0; w < width / 4; ++w)
                                st32(c, d + 4 * w, v[w]);
                            break;
                        }
                        }
                        s += width;
                        d += width;
                    }
                    srcLeft -= unit;
                    dstLeft -= unit;
                    left -= unit;
                }
                srcLine += rowSize;
                dstLine += rowSize;
            }

            if (ch != channels - 1)
                continue;
            if (dstDone)
            {
                st32(c, dst + 0xC, 0);
                st32(c, dst + 0x10, 2);
                result = dstData;
                st32(c, st + 0x174, ld32(c, st + 0x174) + 1);
                if (ld32(c, st + 0x174) == ld32(c, st + 0x17C))
                    st32(c, st + 0x174, 0);
            }
            else
            {
                call(c, mod(c, MulTo64), dstOff + count, divu(0xFFFFFFFFu, size), lowSlot, dst + 0xC);
                st32(c, dst + 0xC, ld32(c, dst + 0xC) + 1);
            }
            if (srcDone)
            {
                SemaphoreWait(c, st + 0x18C);
                st32(c, src + 0xC, 0);
                st32(c, src + 0x10, 1);
                const uint32_t pos = ld32(c, st + 0x15C);
                uint32_t next = pos + 1;
                if (next == ld32(c, st + 0x164))
                    next = 0;
                st32(c, st + 0x15C, next);
                if (ld32(c, st + 0x154) == pos)
                {
                    st32(c, st + 0x154, next);
                    st32(c, st + 0x158, next);
                }
                SemaphoreSignal(c, st + 0x18C);
            }
            else
            {
                call(c, mod(c, MulTo64), srcOff + count, divu(0xFFFFFFFFu, size), lowSlot, src + 0xC);
                st32(c, src + 0xC, ld32(c, src + 0xC) + 1);
            }
        }
    }
    ret(c, result);
}
} // namespace fn_rwa_016B0_RwsStreamCopy

// ===== 01EE0_RwsStreamTakeBlock (was 01EE0_RwsStreamTakeBlock.cpp) =====
// rwa 0x1EE0 uint32_t RwsStreamTakeBlock(RwsStream *st, Block **block): under the stream's semaphore, hands out the
// next filled block for playing: from the second buffer (position st[0x178], blocks st[0x16C], data st[0x168])
// while it is in use (flag 0x10000), else from the read buffer (position st[0x158], blocks st[0x148], data
// st[0x144]). A block is ready when it holds data (state 2) and, unless flag 0x2000 is set, is not already taken
// (state 4). The block is marked taken, the position moves on (the read buffer's carries the fill position
// st[0x15C] with it when they were equal), st[0xFC] counts one less, and the data address is returned; 0 when
// nothing is ready.
#include "rwa.h"
namespace fn_rwa_01EE0_RwsStreamTakeBlock {
using namespace rwa;

IOP_DECOMP(rwa, 0x1EE0, RwsStreamTakeBlock)
{
    const uint32_t st = arg(c, 0), out = arg(c, 1);
    frame(c, 0x20);
    SemaphoreWait(c, st + 0x18C);
    const uint32_t blockSize = ld32(c, ld32(c, st + 0x118) + 0x20);
    const bool second = ld32(c, st + 0x188) & 0x10000;
    const uint32_t posAt = second ? 0x178 : 0x158, blocksAt = second ? 0x16C : 0x148;
    const uint32_t blocks = ld32(c, st + blocksAt);
    const uint32_t state = ld32(c, blocks + ld32(c, st + posAt) * 20 + 0x10);
    const bool ready = (ld32(c, st + 0x188) & 0x2000) ? (state & 2) != 0 : (state & 2) && !(state & 4);
    if (!ready)
    {
        SemaphoreSignal(c, st + 0x18C);
        ret(c, 0);
        return;
    }
    const uint32_t data = ld32(c, st + (second ? 0x168 : 0x144)) + ld32(c, st + posAt) * blockSize;
    st32(c, out, blocks + ld32(c, st + posAt) * 20);
    st32(c, ld32(c, st + blocksAt) + ld32(c, st + posAt) * 20 + 0x10, 4);
    const uint32_t pos = ld32(c, st + posAt);
    uint32_t next = pos + 1;
    if (next == ld32(c, st + (second ? 0x17C : 0x164)))
        next = 0;
    st32(c, st + posAt, next);
    if (!second && ld32(c, st + 0x15C) == pos)
        st32(c, st + 0x15C, next);
    st32(c, st + 0xFC, ld32(c, st + 0xFC) - 1);
    SemaphoreSignal(c, st + 0x18C);
    ret(c, data);
}
} // namespace fn_rwa_01EE0_RwsStreamTakeBlock

// ===== 021D8_RwsStreamReturnBlock (was 021D8_RwsStreamReturnBlock.cpp) =====
// rwa 0x21D8 void RwsStreamReturnBlock(RwsStream *st, void *data): under the stream's semaphore, gives a played
// block back (state 1, empty). A block of the read buffer (data inside st[0x144], st[0x160] bytes) also moves the
// next-to-read position st[0x154]: when the block after it is the play position st[0x158], both reset to the
// fill position st[0x15C]; otherwise st[0x154] goes to the first block from it that is not being filled (flag 1),
// going round at most once more and stopping at block 0. Any other address is taken as a second-buffer block.
#include "rwa.h"
namespace fn_rwa_021D8_RwsStreamReturnBlock {
using namespace rwa;

IOP_DECOMP(rwa, 0x21D8, RwsStreamReturnBlock)
{
    const uint32_t st = arg(c, 0), data = arg(c, 1);
    frame(c, 0x20);
    SemaphoreWait(c, st + 0x18C);
    const uint32_t blockSize = ld32(c, ld32(c, st + 0x118) + 0x20);
    const uint32_t reads = ld32(c, st + 0x144);
    if (data >= reads && data < reads + ld32(c, st + 0x160))
    {
        const uint32_t i = divu(data - reads, blockSize);
        st32(c, ld32(c, st + 0x148) + i * 20 + 0x10, 1);
        const uint32_t count = ld32(c, st + 0x164);
        uint32_t next = i + 1;
        if (next == count)
            next = 0;
        if (next == ld32(c, st + 0x158))
        {
            st32(c, st + 0x154, ld32(c, st + 0x15C));
            st32(c, st + 0x158, ld32(c, st + 0x154));
        }
        else
        {
            uint32_t pos = ld32(c, st + 0x154);
            const uint32_t blocks = ld32(c, st + 0x148);
            bool wrapOnce = true;
            while (ld32(c, blocks + pos * 20 + 0x10) & 1)
            {
                if (++pos == count)
                {
                    pos = 0;
                    if (!wrapOnce)
                        break;
                    wrapOnce = false;
                }
            }
            st32(c, st + 0x154, pos);
        }
    }
    else
        st32(c, ld32(c, st + 0x16C) + divu(data - ld32(c, st + 0x168), blockSize) * 20 + 0x10, 1);
    SemaphoreSignal(c, st + 0x18C);
}
} // namespace fn_rwa_021D8_RwsStreamReturnBlock

// ===== 02378_RwsStreamRequestRead (was 02378_RwsStreamRequestRead.cpp) =====
// rwa 0x2378 int RwsStreamRequestRead(RwsStream *st): under the stream's semaphore, queues reads of the next
// blocks of the read buffer from the fill position st[0x14C]. Returns 3 when that block is not empty (state 1) or
// fewer than st[0x164] - st[0x184] blocks are free. With nothing left to read (st[0xF8] == 0) it returns 4, or,
// when the stream loops (flag 0x4000), seeks back to the start (RwsStreamSeek) and starts again (0 when that fails).
// Otherwise up to st[0x180] blocks (no more than are free or left) are asked for as one or two read commands (the
// second from the buffer's start when they go round its end); 2 when a command does not fit in the queue, else 1.
// Each block asked for is set up (state 8, position in the file +4, file +0, sequence +8, +0xC the new sequence
// when it changed) and the fill position moves on. When that was the last block of a looping stream with an end
// set (st[0xEC] != -1), it is marked (flag 0x10).
#include "rwa.h"
namespace fn_rwa_02378_RwsStreamRequestRead {
using namespace rwa;

static constexpr uint32_t CommandQueuePush = 0x2F7C, RwsStreamSeek = 0x28D4;

IOP_DECOMP(rwa, 0x2378, RwsStreamRequestRead)
{
    const uint32_t st = arg(c, 0);
    frame(c, 0x38);
    SemaphoreWait(c, st + 0x18C);
    const uint32_t fill = ld32(c, st + 0x14C);
    if (ld32(c, ld32(c, st + 0x148) + fill * 20 + 0x10) != 1)
    {
        SemaphoreSignal(c, st + 0x18C);
        ret(c, 3);
        return;
    }
    const uint32_t blockSize = ld32(c, ld32(c, st + 0x118) + 0x20);
    uint32_t free;
    if (ld32(c, st + 0x154) == fill)
        free = ld32(c, st + 0x164);
    else if (ld32(c, st + 0x154) < fill)
        free = ld32(c, st + 0x164) - (fill - ld32(c, st + 0x154));
    else
        free = ld32(c, st + 0x154) - fill;
    if (free < ld32(c, st + 0x164) - ld32(c, st + 0x184))
    {
        SemaphoreSignal(c, st + 0x18C);
        ret(c, 3);
        return;
    }
    if (ld32(c, st + 0xF8) == 0)
    {
        SemaphoreSignal(c, st + 0x18C);
        if (!(ld32(c, st + 0x188) & 0x4000))
        {
            ret(c, 4);
            return;
        }
        if (call(c, mod(c, RwsStreamSeek), st, 0, 0) != 0)
            call(c, mod(c, 0x2378), st); // itself
        else
            ret(c, 0);
        return;
    }
    uint32_t result = 1;
    uint32_t blocks = free;
    if (ld32(c, st + 0x180) < blocks)
        blocks = ld32(c, st + 0x180);
    if (ld32(c, st + 0xF8) < blocks)
        blocks = ld32(c, st + 0xF8);
    const uint32_t bytes = blockSize * blocks, at = fill * blockSize;
    uint32_t first = ld32(c, st + 0x160) - at; // up to the buffer's end
    if (bytes < first)
        first = bytes;
    const uint32_t rest = bytes - first;
    uint32_t queued = 0;
    if (first != 0)
    {
        if (call(c, mod(c, CommandQueuePush), st + 0x8C, ld32(c, st + 0x144) + at, first, 0, 0, 4) == 0)
        {
            SemaphoreSignal(c, st + 0x18C);
            ret(c, 2);
            return;
        }
        queued += first;
    }
    if (rest != 0)
    {
        if (call(c, mod(c, CommandQueuePush), st + 0x8C, ld32(c, st + 0x144), rest, 0, 0, 4) != 0)
            queued += rest;
        else
            result = 2;
    }
    while (queued != 0)
    {
        const uint32_t b = ld32(c, st + 0x148) + ld32(c, st + 0x14C) * 20;
        st32(c, b + 0x4, ld32(c, st + 0x100) - ld32(c, st + 0xF8));
        st32(c, b + 0x0, ld32(c, st + 0x13C));
        st32(c, b + 0x10, 8);
        if (ld32(c, st + 0xF0) != ld32(c, st + 0xF4))
        {
            st32(c, b + 0xC, ld32(c, st + 0xF4));
            st32(c, st + 0xF0, ld32(c, st + 0xF4));
        }
        else
            st32(c, b + 0xC, 0);
        st32(c, b + 0x8, ld32(c, st + 0xF0));
        st32(c, st + 0xF8, ld32(c, st + 0xF8) - 1);
        uint32_t next = ld32(c, st + 0x14C) + 1;
        if (next == ld32(c, st + 0x164))
            next = 0;
        queued -= blockSize;
        st32(c, st + 0x14C, next);
    }
    if (ld32(c, st + 0xF8) == 0 && ld32(c, st + 0xEC) != 0xFFFFFFFFu && (ld32(c, st + 0x188) & 0x4000))
    {
        const uint32_t pos = ld32(c, st + 0x14C);
        const uint32_t last = pos != 0 ? pos - 1 : ld32(c, st + 0x164) - 1;
        const uint32_t b = last * 20 + ld32(c, st + 0x148);
        st32(c, b + 0x10, ld32(c, b + 0x10) | 0x10);
    }
    SemaphoreSignal(c, st + 0x18C);
    ret(c, result);
}
} // namespace fn_rwa_02378_RwsStreamRequestRead

// ===== 027B0_RwsStreamChannelFill (was 027B0_RwsStreamChannelFill.cpp) =====
// rwa 0x27B0 uint32_t RwsStreamChannelFill(RwsStream *st): how far into its current block the stream's file has got,
// as a 32-bit fraction plus one: for each channel whose file position (st[0x13C][0xC][i]) is past the previous
// channel's, its position within the channel's block size (chan[0x20]) scaled to 2^32; the largest is returned,
// with 1 (nothing into the block) given as -1.
#include "rwa.h"
namespace fn_rwa_027B0_RwsStreamChannelFill {
using namespace rwa;

static constexpr uint32_t MulTo64 = 0x59F4;

IOP_DECOMP(rwa, 0x27B0, RwsStreamChannelFill)
{
    const uint32_t st = arg(c, 0);
    const uint32_t f = frame(c, 0x38);
    const uint32_t file = ld32(c, st + 0x13C);
    const uint32_t chans = ld32(c, ld32(c, st + 0x118) + 0x18);
    uint32_t best = 0, last = 0;
    for (uint32_t i = 0; i < ld32(c, ld32(c, st + 0x118) + 0x14); ++i)
    {
        const uint32_t pos = ld32(c, ld32(c, file + 0xC) + i * 4);
        if (!(last < pos))
            continue;
        const uint32_t chan = chans + i * 40;
        last = pos;
        const uint32_t size = ld32(c, chan + 0x20);
        st32(c, f + 0x34, size != 0 ? pos % size : pos); // divu by 0 leaves the dividend in hi
        call(c, mod(c, MulTo64), ld32(c, f + 0x34), divu(0xFFFFFFFFu, ld32(c, chan + 0x20)), f + 0x30, f + 0x34);
        const uint32_t fill = ld32(c, f + 0x34) + 1;
        st32(c, f + 0x34, fill);
        if (best < fill)
            best = fill;
    }
    ret(c, best == 1 ? 0xFFFFFFFFu : best);
}
} // namespace fn_rwa_027B0_RwsStreamChannelFill

// ===== 028D4_RwsStreamSeek (was 028D4_RwsStreamSeek.cpp) =====
// rwa 0x28D4 int RwsStreamSeek(RwsStream *st, uint32_t channel, uint32_t offset): moves the stream to byte offset of
// one channel. The block holding it (offset / chan[0x20]) gives the file position to read from next (file
// st[0x140]'s data start +0x1C, plus the format's header size fmt[0x24], plus whole blocks), queued as a seek
// command (CommandQueuePush, type 1). The place within the block, rounded up to the channel's unit (chan[0x1A]
// times its group's channels, or 1 when group flag 4), becomes the new block sequence st[0xF4] as a 2^32
// fraction (plus one when not 0 or 1). A new file (st[0x140] != st[0x13C]) becomes the current one with its fill
// st[0xEC] measured again (RwsStreamChannelFill). The block count st[0x100] (file size +0x18 over the block size)
// gives what is left to read st[0xF8] and to play st[0xFC]. Returns 1, or 0 when the command queue is full.
// Quirk: the offset is also rounded to every channel's unit, but the result is then thrown away.
#include "rwa.h"
namespace fn_rwa_028D4_RwsStreamSeek {
using namespace rwa;

static constexpr uint32_t MulTo64 = 0x59F4, CommandQueuePush = 0x2F7C, RwsStreamChannelFill = 0x27B0;

static uint32_t remu(uint32_t a, uint32_t b) { return b != 0 ? a % b : a; } // divu by 0 leaves the dividend in hi
static uint32_t RoundUp(uint32_t x, uint32_t unit) { return unit * divu(x + unit - 1, unit); }

IOP_DECOMP(rwa, 0x28D4, RwsStreamSeek)
{
    const uint32_t st = arg(c, 0), channel = arg(c, 1);
    uint32_t offset = arg(c, 2);
    const uint32_t f = frame(c, 0x40);
    const uint32_t chan = ld32(c, ld32(c, st + 0x118) + 0x18) + channel * 40;
    const uint32_t block = divu(offset, ld32(c, chan + 0x20));
    call(c, mod(c, MulTo64), block, ld32(c, chan + 0x20), f + 0x38, f + 0x34);
    offset -= ld32(c, f + 0x34); // within the block
    st32(c, f + 0x3C, offset);
    const uint32_t group = ld32(c, chan + 0x14);
    const uint32_t ways = (ld8(c, group + 0x18) & 4) ? 1 : ld8(c, group + 0xD);
    uint32_t unit = ld16(c, chan + 0x1A) * ways;
    if (remu(offset, unit) != 0)
        st32(c, f + 0x3C, RoundUp(offset, unit));
    st32(c, f + 0x3C, divu(ld32(c, f + 0x3C), ld16(c, chan + 0x1A) * ways));
    unit = ld16(c, chan + 0x1A) * ways;
    call(c, mod(c, MulTo64), ld32(c, f + 0x3C), divu(0xFFFFFFFFu, divu(ld32(c, chan + 0x20), unit)), f + 0x30,
         f + 0x3C);
    const uint32_t sequence = ld32(c, f + 0x3C);
    if (sequence & ~1u)
        st32(c, f + 0x3C, sequence + 1);

    const uint32_t fmt = ld32(c, st + 0x118), channels = ld32(c, fmt + 0x14);
    for (uint32_t i = 0; i < channels; ++i)
    {
        const uint32_t u = ld16(c, ld32(c, fmt + 0x18) + i * 40 + 0x1A) * ways;
        if (remu(offset, u) != 0)
            offset = RoundUp(offset, u);
    }
    (void)offset; // the rounded offset is never used
    const uint32_t filePos = ld32(c, ld32(c, st + 0x140) + 0x1C) + (ld32(c, fmt + 0x24) + block * ld32(c, fmt + 0x20));
    SemaphoreWait(c, st + 0x18C);
    if (call(c, mod(c, CommandQueuePush), st + 0x8C, 0, 0, filePos, 0, 1) == 0)
    {
        SemaphoreSignal(c, st + 0x18C);
        ret(c, 0);
        return;
    }
    if (ld32(c, st + 0x13C) != ld32(c, st + 0x140))
    {
        st32(c, st + 0x13C, ld32(c, st + 0x140));
        st32(c, st + 0xEC, call(c, mod(c, RwsStreamChannelFill), st));
    }
    st32(c, st + 0xF4, ld32(c, f + 0x3C));
    st32(c, st + 0x100, divu(ld32(c, ld32(c, st + 0x13C) + 0x18), ld32(c, ld32(c, st + 0x118) + 0x20)));
    st32(c, st + 0xF8, ld32(c, st + 0x100) - block);
    st32(c, st + 0xFC, ld32(c, st + 0x100) - block);
    SemaphoreSignal(c, st + 0x18C);
    ret(c, 1);
}
} // namespace fn_rwa_028D4_RwsStreamSeek

// ===== 02C54_RwsStreamFlush (was 02C54_RwsStreamFlush.cpp) =====
// rwa 0x2C54 void RwsStreamFlush(RwsStream *st): when the stream has started (flag 0x8000), drops everything in
// flight: the command queue is cleared (CommandQueueClear), the reader's pending I/O cancelled (ReaderCancel),
// flags 0x28 cleared; then, under the semaphore with flag 0x2000 set, the blocks being read (flag 8) from
// st[0x150] on are given back as empty. Every ready block is then taken and returned (RwsStreamTakeBlock,
// RwsStreamReturnBlock); with the second buffer in use (flag 0x10000) all read blocks are made empty, and the
// second buffer's current block loses its data. All positions go back to 0 and flag 0x2000 is cleared.
#include "rwa.h"
namespace fn_rwa_02C54_RwsStreamFlush {
using namespace rwa;

static constexpr uint32_t CommandQueueClear = 0x3228, ReaderCancel = 0x941C, RwsStreamTakeBlock = 0x1EE0,
                          RwsStreamReturnBlock = 0x21D8;

IOP_DECOMP(rwa, 0x2C54, RwsStreamFlush)
{
    const uint32_t st = arg(c, 0);
    const uint32_t f = frame(c, 0x28);
    if (!(ld32(c, st + 0x188) & 0x8000))
        return;
    call(c, mod(c, CommandQueueClear), st + 0x8C);
    call(c, mod(c, ReaderCancel), st + 0x28);
    st32(c, st + 0x188, ld32(c, st + 0x188) & ~0x28u);
    SemaphoreWait(c, st + 0x18C);
    st32(c, st + 0x188, ld32(c, st + 0x188) | 0x2000);
    uint32_t blocks;
    while (ld32(c, (blocks = ld32(c, st + 0x148)) + ld32(c, st + 0x150) * 20 + 0x10) & 8)
    {
        const uint32_t i = ld32(c, st + 0x150);
        st32(c, st + 0x150, i + 1);
        st32(c, blocks + i * 20 + 0x10, 1);
        if (ld32(c, st + 0x150) == ld32(c, st + 0x164))
            st32(c, st + 0x150, 0);
    }
    SemaphoreSignal(c, st + 0x18C);
    uint32_t data;
    do
    {
        data = call(c, mod(c, RwsStreamTakeBlock), st, f + 0x24);
        if (data != 0)
            call(c, mod(c, RwsStreamReturnBlock), st, data);
    } while (data != 0);
    if (ld32(c, st + 0x188) & 0x10000)
        for (uint32_t i = 0; i < ld32(c, st + 0x164); ++i)
            st32(c, ld32(c, st + 0x148) + i * 20 + 0x10, 1);
    const uint32_t seconds = ld32(c, st + 0x16C);
    if (seconds != 0)
        st32(c, ld32(c, st + 0x174) * 20 + seconds + 0xC, 0);
    st32(c, st + 0x154, 0);
    st32(c, st + 0x158, 0);
    st32(c, st + 0x150, 0);
    st32(c, st + 0x14C, 0);
    st32(c, st + 0x15C, 0);
    st32(c, st + 0x188, ld32(c, st + 0x188) & ~0x2000u);
}
} // namespace fn_rwa_02C54_RwsStreamFlush

// ===== 02E4C_RwsStreamBlockOffset (was 02E4C_RwsStreamBlockOffset.cpp) =====
// rwa 0x2E4C uint32_t RwsStreamBlockOffset(RwsStream *st, Block *block, uint32_t channel): where a block's data
// starts in one channel: the channel's units per block (chan[0x20] / chan[0x1A]) times chan[0xC], for each whole
// block before it (block +4) plus the block's fill fraction (block +8) of one, divided by the channels sharing
// its rows (group +0xD, or 1 when group flag 4).
#include "rwa.h"
namespace fn_rwa_02E4C_RwsStreamBlockOffset {
using namespace rwa;

static constexpr uint32_t MulTo64 = 0x59F4;

IOP_DECOMP(rwa, 0x2E4C, RwsStreamBlockOffset)
{
    const uint32_t st = arg(c, 0), block = arg(c, 1), channel = arg(c, 2);
    const uint32_t f = frame(c, 0x28);
    const uint32_t index = ld32(c, block + 0x4);
    const uint32_t chan = ld32(c, ld32(c, st + 0x118) + 0x18) + channel * 40;
    const uint32_t fill = ld32(c, block + 0x8);
    const uint32_t perBlock = ld32(c, chan + 0xC) * divu(ld32(c, chan + 0x20), ld16(c, chan + 0x1A));
    uint32_t offset = index * perBlock;
    call(c, mod(c, MulTo64), fill, perBlock, f + 0x24, f + 0x20);
    const uint32_t group = ld32(c, chan + 0x14);
    offset += ld32(c, f + 0x24);
    const uint32_t ways = (ld8(c, group + 0x18) & 4) ? 1 : ld8(c, group + 0xD);
    ret(c, divu(offset, ways));
}
} // namespace fn_rwa_02E4C_RwsStreamBlockOffset

// ===== 02F10_CommandQueueInit (was 02F10_CommandQueueInit.cpp) =====
// rwa 0x2F10 CommandQueueInit(CommandQueue *q, entries, capacity): an empty ring over entries (capacity commands
// of 20 bytes) and its semaphore (1 of 1). Returns q, or 0 when the semaphore can't be made.
#include "rwa.h"
namespace fn_rwa_02F10_CommandQueueInit {
using namespace rwa;

static constexpr uint32_t SemaphoreCreate = 0x1A8B0;

IOP_DECOMP(rwa, 0x2F10, CommandQueueInit)
{
    const uint32_t q = arg(c, 0);
    frame(c, 0x18);
    st32(c, q + cmdq::entries, arg(c, 1));
    st16(c, q + cmdq::capacity, arg(c, 2));
    st16(c, q + cmdq::write, 0);
    st16(c, q + cmdq::read, 0);
    st16(c, q + cmdq::full, 0);
    ret(c, call(c, mod(c, SemaphoreCreate), q + cmdq::sema, 1, 1) != 0 ? q : 0);
}
} // namespace fn_rwa_02F10_CommandQueueInit

// ===== 02F6C_CommandQueueDestroy (was 02F6C_CommandQueueDestroy.cpp) =====
// rwa 0x2F6C CommandQueueDestroy(CommandQueue *q): deletes its semaphore (a tail call: DeleteSema's result).
#include "rwa.h"
namespace fn_rwa_02F6C_CommandQueueDestroy {
using namespace rwa;

IOP_DECOMP(rwa, 0x2F6C, CommandQueueDestroy)
{
    ret(c, call(c, mod(c, stub::DeleteSema), ld32(c, arg(c, 0) + cmdq::sema), arg(c, 1), arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_02F6C_CommandQueueDestroy

// ===== 02F7C_CommandQueuePush (was 02F7C_CommandQueuePush.cpp) =====
// rwa 0x2F7C CommandQueuePush(CommandQueue *q, w1, w2, w3, w0, w4): adds the command {w0, w1, w2, w3, w4} at the
// write position. Returns 1, or 0 when the ring is full.
#include "rwa.h"
namespace fn_rwa_02F7C_CommandQueuePush {
using namespace rwa;

IOP_DECOMP(rwa, 0x2F7C, CommandQueuePush)
{
    const uint32_t q = arg(c, 0);
    frame(c, 0x28);
    SemaphoreWait(c, q + cmdq::sema);
    uint32_t write = ld16(c, q + cmdq::write);
    if (write == ld16(c, q + cmdq::read) && ld16(c, q + cmdq::full) != 0)
    {
        SemaphoreSignal(c, q + cmdq::sema);
        ret(c, 0);
        return;
    }
    const uint32_t e = ld32(c, q + cmdq::entries) + write * cmdq::entrySize;
    st32(c, e + 0x4, arg(c, 1));
    st32(c, e + 0x8, arg(c, 2));
    st32(c, e + 0x10, arg(c, 5));
    st32(c, e + 0xC, arg(c, 3));
    st32(c, e + 0x0, arg(c, 4));
    write = ld16(c, q + cmdq::write) + 1;
    if (write == ld16(c, q + cmdq::capacity))
        write = 0;
    if (write == ld16(c, q + cmdq::read))
        st16(c, q + cmdq::full, 1);
    st16(c, q + cmdq::write, write);
    SemaphoreSignal(c, q + cmdq::sema);
    ret(c, 1);
}
} // namespace fn_rwa_02F7C_CommandQueuePush

// ===== 030D8_CommandQueuePop (was 030D8_CommandQueuePop.cpp) =====
// rwa 0x30D8 CommandQueuePop(CommandQueue *q, Command *out): takes the command at the read position into out.
// Returns 1, or 0 when the ring is empty.
#include "rwa.h"
namespace fn_rwa_030D8_CommandQueuePop {
using namespace rwa;

IOP_DECOMP(rwa, 0x30D8, CommandQueuePop)
{
    const uint32_t q = arg(c, 0), out = arg(c, 1);
    frame(c, 0x20);
    SemaphoreWait(c, q + cmdq::sema);
    const uint32_t read = ld16(c, q + cmdq::read);
    if (ld16(c, q + cmdq::write) == read && ld16(c, q + cmdq::full) == 0)
    {
        SemaphoreSignal(c, q + cmdq::sema);
        ret(c, 0);
        return;
    }
    const uint32_t e = ld32(c, q + cmdq::entries) + read * cmdq::entrySize;
    st32(c, out + 0x4, ld32(c, e + 0x4));
    st32(c, out + 0x0, ld32(c, e + 0x0));
    st32(c, out + 0x10, ld32(c, e + 0x10));
    st32(c, out + 0xC, ld32(c, e + 0xC));
    st32(c, out + 0x8, ld32(c, e + 0x8));
    uint32_t next = ld16(c, q + cmdq::read) + 1;
    st16(c, q + cmdq::full, 0);
    if (next == ld16(c, q + cmdq::capacity))
        next = 0;
    st16(c, q + cmdq::read, next);
    SemaphoreSignal(c, q + cmdq::sema);
    ret(c, 1);
}
} // namespace fn_rwa_030D8_CommandQueuePop

// ===== 03228_CommandQueueClear (was 03228_CommandQueueClear.cpp) =====
// rwa 0x3228 CommandQueueClear(CommandQueue *q): drops every queued command (read = write, not full). Returns
// nothing.
#include "rwa.h"
namespace fn_rwa_03228_CommandQueueClear {
using namespace rwa;

IOP_DECOMP(rwa, 0x3228, CommandQueueClear)
{
    const uint32_t q = arg(c, 0);
    frame(c, 0x18);
    SemaphoreWait(c, q + cmdq::sema);
    st16(c, q + cmdq::read, ld16(c, q + cmdq::write));
    st16(c, q + cmdq::full, 0);
    SemaphoreSignal(c, q + cmdq::sema);
}
} // namespace fn_rwa_03228_CommandQueueClear

// ===== 032B0_RwsPortCreate (was 032B0_RwsPortCreate.cpp) =====
// rwa 0x32B0 Port *RwsPortCreate(): creates the RWS stream port at 0x1F140 with its GUID (0x1D7D0), 5 inputs
// (0x1DCF4) and 5 outputs (0x1DD58). Returns it, or 0 when PortCreate fails.
#include "rwa.h"
namespace fn_rwa_032B0_RwsPortCreate {
using namespace rwa;

static constexpr uint32_t PortCreate = 0x7084, IdentitySetGuidName = 0x7044, PortSetEntries = 0x6E80;
static constexpr uint32_t g_rwsPort = 0x1F140, s_rwsPortGuid = 0x1D7D0, s_rwsPortInputs = 0x1DCF4,
                          s_rwsPortOutputs = 0x1DD58;

IOP_DECOMP(rwa, 0x32B0, RwsPortCreate)
{
    frame(c, 0x20);
    const uint32_t port = mod(c, g_rwsPort);
    if (call(c, mod(c, PortCreate), port) == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, IdentitySetGuidName), port, mod(c, s_rwsPortGuid), 0);
    call(c, mod(c, PortSetEntries), port, mod(c, s_rwsPortInputs), 5, mod(c, s_rwsPortOutputs), 5);
    ret(c, port);
}
} // namespace fn_rwa_032B0_RwsPortCreate

// ===== 03328_TimerInit (was 03328_TimerInit.cpp) =====
// rwa 0x3328 TimerInit(): works out g_ticksPerSecond and takes the time base. Returns 1.
#include "rwa.h"
namespace fn_rwa_03328_TimerInit {
using namespace rwa;

static constexpr uint32_t TimerReset = 0x3368;

IOP_DECOMP(rwa, 0x3328, TimerInit)
{
    const uint32_t clock = frame(c, 0x20) + 0x18;
    call(c, mod(c, stub::USec2SysClock), 1000000, clock);
    st32(c, mod(c, g_ticksPerSecond), ld32(c, clock));
    call(c, mod(c, TimerReset));
    ret(c, 1);
}
} // namespace fn_rwa_03328_TimerInit

// ===== 03360_TimerTicks (was 03360_TimerTicks.cpp) =====
// rwa 0x3360 TimerTicks(): jumps on to TimerElapsed (0x3374, which jumps on to 0x337C).
#include "rwa.h"
namespace fn_rwa_03360_TimerTicks {
using namespace rwa;

IOP_DECOMP(rwa, 0x3360, TimerTicks)
{
    ret(c, call(c, mod(c, 0x3374), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_03360_TimerTicks

// ===== 03368_TimerReset (was 03368_TimerReset.cpp) =====
// rwa 0x3368 TimerReset(): reads the system time into g_timeBase (a tail call: GetSystemTime's result).
#include "rwa.h"
namespace fn_rwa_03368_TimerReset {
using namespace rwa;

IOP_DECOMP(rwa, 0x3368, TimerReset)
{
    ret(c, call(c, mod(c, stub::GetSystemTime), mod(c, g_timeBase), arg(c, 1), arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_03368_TimerReset

// ===== 03374_TimerElapsed (was 03374_TimerElapsed.cpp) =====
// rwa 0x3374 TimerElapsed(): jumps on to TimerElapsedTicks (0x337C).
#include "rwa.h"
namespace fn_rwa_03374_TimerElapsed {
using namespace rwa;

IOP_DECOMP(rwa, 0x3374, TimerElapsed)
{
    ret(c, call(c, mod(c, 0x337C), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_03374_TimerElapsed

// ===== 0337C_TimerElapsedTicks (was 0337C_TimerElapsedTicks.cpp) =====
// rwa 0x337C TimerElapsedTicks(): system clock ticks (low word) since g_timeBase. Quirk kept: when the low word
// has wrapped below the base the result is one tick short (0xFFFFFFFF - (base - now)).
#include "rwa.h"
namespace fn_rwa_0337C_TimerElapsedTicks {
using namespace rwa;

IOP_DECOMP(rwa, 0x337C, TimerElapsedTicks)
{
    const uint32_t clock = frame(c, 0x20) + 0x18;
    call(c, mod(c, stub::GetSystemTime), clock);
    const uint32_t now = ld32(c, clock), base = ld32(c, mod(c, g_timeBase));
    st32(c, clock, now < base ? 0xFFFFFFFFu - (base - now) : now - base);
    ret(c, ld32(c, clock));
}
} // namespace fn_rwa_0337C_TimerElapsedTicks

// ===== 033D8_PtrListOpen (was 033D8_PtrListOpen.cpp) =====
// rwa 0x33D8 PtrListOpen(): makes g_ptrNodes, the FreeList of 12-byte PtrList nodes (32 per block). Returns 1, or 0
// on failure.
#include "rwa.h"
namespace fn_rwa_033D8_PtrListOpen {
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650;

IOP_DECOMP(rwa, 0x33D8, PtrListOpen)
{
    frame(c, 0x20);
    if (call(c, mod(c, FreeListCreate), 12, 32, 0, 0, mod(c, g_ptrNodes), 0x40804) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, mod(c, g_ptrNodesOpen), 1);
    ret(c, 1);
}
} // namespace fn_rwa_033D8_PtrListOpen

// ===== 03438_PtrListClose (was 03438_PtrListClose.cpp) =====
// rwa 0x3438 PtrListClose(): destroys g_ptrNodes. Returns nothing (v0 is FreeListDestroy's result).
#include "rwa.h"
namespace fn_rwa_03438_PtrListClose {
using namespace rwa;

static constexpr uint32_t FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x3438, PtrListClose)
{
    frame(c, 0x18);
    call(c, mod(c, FreeListDestroy), mod(c, g_ptrNodes));
    st32(c, mod(c, g_ptrNodesOpen), 0);
}
} // namespace fn_rwa_03438_PtrListClose

// ===== 03464_PtrListAdd (was 03464_PtrListAdd.cpp) =====
// rwa 0x3464 PtrListAdd(Link *list, value): a new node holding value at the front of list. Returns the node, 0
// when none can be allocated.
#include "rwa.h"
namespace fn_rwa_03464_PtrListAdd {
using namespace rwa;

static constexpr uint32_t FreeListAlloc = 0x3970;

IOP_DECOMP(rwa, 0x3464, PtrListAdd)
{
    const uint32_t l = arg(c, 0), value = arg(c, 1);
    frame(c, 0x20);
    const uint32_t node = call(c, mod(c, FreeListAlloc), mod(c, g_ptrNodes), 0x30804);
    if (node == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, node + 8, value);
    st32(c, node + link::next, ld32(c, l + link::next));
    st32(c, node + link::prev, l);
    st32(c, ld32(c, l + link::next) + link::prev, node);
    st32(c, l + link::next, node);
    ret(c, node);
}
} // namespace fn_rwa_03464_PtrListAdd

// ===== 034D8_PtrListClear (was 034D8_PtrListClear.cpp) =====
// rwa 0x34D8 PtrListClear(Link *list): unlinks and frees every node, from the back. Returns nothing.
#include "rwa.h"
namespace fn_rwa_034D8_PtrListClear {
using namespace rwa;

static constexpr uint32_t FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x34D8, PtrListClear)
{
    const uint32_t l = arg(c, 0);
    frame(c, 0x18);
    for (uint32_t node = ld32(c, l + link::prev); node != l; node = ld32(c, l + link::prev))
    {
        st32(c, ld32(c, node + link::next) + link::prev, ld32(c, node + link::prev));
        const uint32_t next = ld32(c, node + link::next), prev = ld32(c, node + link::prev);
        st32(c, prev + link::next, next);
        c.v0 = prev; // left in v0 for FreeListFree, which hands it back
        call(c, mod(c, FreeListFree), mod(c, g_ptrNodes), node);
    }
}
} // namespace fn_rwa_034D8_PtrListClear

// ===== 03534_FreeListOpen (was 03534_FreeListOpen.cpp) =====
// rwa 0x3534 FreeListOpen(): starts the FreeList system: an empty g_freeLists and g_freeListOfLists (in its own
// static space, 16 FreeLists per block), which is then taken back out of g_freeLists. Returns 1, or 0 on failure.
#include "rwa.h"
namespace fn_rwa_03534_FreeListOpen {
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650;

IOP_DECOMP(rwa, 0x3534, FreeListOpen)
{
    frame(c, 0x20);
    st32(c, mod(c, g_freeLists + link::next), mod(c, g_freeLists));
    st32(c, mod(c, g_freeLists + link::prev), mod(c, g_freeLists));
    st32(c, mod(c, g_freeListsOpen), 1);
    const uint32_t lists = call(c, mod(c, FreeListCreate), fl::size, 16, 0x40, 0, mod(c, g_freeListOfListsSpace),
                                0x40800);
    st32(c, mod(c, g_freeListOfLists), lists);
    if (lists == 0)
    {
        st32(c, mod(c, g_freeListsOpen), 0);
        ret(c, 0);
        return;
    }
    st32(c, ld32(c, lists + fl::link + link::prev) + link::next, ld32(c, lists + fl::link + link::next));
    const uint32_t again = ld32(c, mod(c, g_freeListOfLists));
    st32(c, ld32(c, again + fl::link + link::next) + link::prev, ld32(c, again + fl::link + link::prev));
    ret(c, 1);
}
} // namespace fn_rwa_03534_FreeListOpen

// ===== 035E4_FreeListClose (was 035E4_FreeListClose.cpp) =====
// rwa 0x35E4 FreeListClose(): destroys every FreeList still in g_freeLists, then g_freeListOfLists. Returns
// nothing. Quirk kept: g_freeListOfLists is unlinked from g_freeLists by FreeListDestroy although FreeListOpen
// already took it out, so its stale link pointers are written through.
#include "rwa.h"
namespace fn_rwa_035E4_FreeListClose {
using namespace rwa;

static constexpr uint32_t FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x35E4, FreeListClose)
{
    frame(c, 0x18);
    // v0 holds &g_freeLists (the loop's compare) at each call
    const uint32_t head = mod(c, g_freeLists);
    for (uint32_t lk = ld32(c, head); lk != head; lk = ld32(c, head))
    {
        c.v0 = head;
        call(c, mod(c, FreeListDestroy), lk - fl::link);
    }
    c.v0 = head;
    call(c, mod(c, FreeListDestroy), ld32(c, mod(c, g_freeListOfLists)));
    st32(c, mod(c, g_freeListOfLists), 0);
    st32(c, mod(c, g_freeListsOpen), 0);
}
} // namespace fn_rwa_035E4_FreeListClose

// ===== 03650_FreeListCreate (was 03650_FreeListCreate.cpp) =====
// rwa 0x3650 FreeListCreate(entrySize, entriesPerBlock, alignment, preallocBlocks, FreeList *space, hint): a
// FreeList of entries of entrySize bytes (rounded up to alignment, 1 when 0), with preallocBlocks blocks made at
// once. space, when given, holds the FreeList (flags 3); otherwise it comes from g_freeListOfLists, or MemAlloc
// before that exists (flags 2). Links it into g_freeLists and returns it; 0 when an allocation fails.
#include "rwa.h"
namespace fn_rwa_03650_FreeListCreate {
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC, FreeListDiscard = 0x380C, FreeListAlloc = 0x3970;

IOP_DECOMP(rwa, 0x3650, FreeListCreate)
{
    const uint32_t entrySize = arg(c, 0), perBlock = arg(c, 1);
    uint32_t alignment = arg(c, 2);
    uint32_t blocksLeft = arg(c, 3);
    uint32_t list = arg(c, 4);
    const uint32_t hint = arg(c, 5);
    frame(c, 0x30);
    if (alignment == 0)
        alignment = 1;
    if (list == 0)
    {
        const uint32_t lists = ld32(c, mod(c, g_freeListOfLists));
        if (lists != 0)
            list = call(c, mod(c, FreeListAlloc), lists, 0x30800);
        else
            list = call(c, mod(c, MemAlloc), fl::size, hint);
        if (list == 0)
        {
            ret(c, 0);
            return;
        }
        st32(c, list + fl::flags, 2);
    }
    else
        st32(c, list + fl::flags, 3);

    const uint32_t rounded = (entrySize + alignment - 1) & ~(alignment - 1);
    st32(c, list + fl::entrySize, rounded);
    st32(c, list + fl::perBlock, perBlock);
    st32(c, list + fl::alignment, alignment);
    const uint32_t heapSize = ((perBlock + 7) & ~7u) >> 3;
    st32(c, list + fl::heapSize, heapSize);
    st32(c, list + fl::blocks + link::next, list + fl::blocks);
    st32(c, list + fl::blocks + link::prev, list + fl::blocks);
    const uint32_t blockSize = alignment + (heapSize + 8) + perBlock * rounded;

    while (blocksLeft != 0)
    {
        const uint32_t block = call(c, mod(c, MemAlloc), blockSize, hint);
        if (block == 0)
        {
            call(c, mod(c, FreeListDiscard), list);
            ret(c, 0);
            return;
        }
        st32(c, block + link::prev, 0);
        st32(c, block + link::next, 0);
        st32(c, block + link::next, ld32(c, list + fl::blocks + link::next));
        st32(c, block + link::prev, list + fl::blocks);
        st32(c, ld32(c, list + fl::blocks + link::next) + link::prev, block);
        st32(c, list + fl::blocks + link::next, block);
        call(c, mod(c, stub::memset), block + 8, 0, heapSize);
        --blocksLeft;
    }

    const uint32_t lk = list + fl::link;
    st32(c, lk + link::next, ld32(c, mod(c, g_freeLists + link::next)));
    st32(c, lk + link::prev, mod(c, g_freeLists));
    st32(c, ld32(c, mod(c, g_freeLists + link::next)) + link::prev, lk);
    st32(c, mod(c, g_freeLists + link::next), lk);
    ret(c, list);
}
} // namespace fn_rwa_03650_FreeListCreate

// ===== 0380C_FreeListDiscard (was 0380C_FreeListDiscard.cpp) =====
// rwa 0x380C FreeListDiscard(FreeList *list): frees every block, then the FreeList itself unless it lives in the
// caller's space (back to g_freeListOfLists, or MemFree when that is 0 or is this list). Unlike FreeListDestroy it
// does not unlink the list from g_freeLists (FreeListCreate uses it before linking). Returns nothing.
#include "rwa.h"
namespace fn_rwa_0380C_FreeListDiscard {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74, FreeListFree = 0x3B40;

// shared with FreeListDestroy
static void freeBlocksAndList(Ctx &c, uint32_t list)
{
    for (uint32_t block = ld32(c, list + fl::blocks); block != list + fl::blocks;
         block = ld32(c, list + fl::blocks))
    {
        st32(c, ld32(c, block + link::prev) + link::next, ld32(c, block + link::next));
        st32(c, ld32(c, block + link::next) + link::prev, ld32(c, block + link::prev));
        call(c, mod(c, MemFree), block);
    }
    if ((ld32(c, list + fl::flags) & 1) != 0)
        return;
    const uint32_t lists = ld32(c, mod(c, g_freeListOfLists));
    if (lists == list || lists == 0)
        call(c, mod(c, MemFree), list);
    else
        call(c, mod(c, FreeListFree), lists, list);
}

IOP_DECOMP(rwa, 0x380C, FreeListDiscard)
{
    frame(c, 0x18);
    freeBlocksAndList(c, arg(c, 0));
}
} // namespace fn_rwa_0380C_FreeListDiscard

// ===== 038B0_FreeListDestroy (was 038B0_FreeListDestroy.cpp) =====
// rwa 0x38B0 FreeListDestroy(FreeList *list): unlinks it from g_freeLists, frees every block, then the FreeList
// itself unless it lives in the caller's space (back to g_freeListOfLists, or MemFree when that is 0 or is this
// list). Returns nothing.
#include "rwa.h"
namespace fn_rwa_038B0_FreeListDestroy {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74, FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x38B0, FreeListDestroy)
{
    const uint32_t list = arg(c, 0);
    frame(c, 0x18);
    const uint32_t lk = list + fl::link;
    st32(c, ld32(c, lk + link::prev) + link::next, ld32(c, lk + link::next));
    st32(c, ld32(c, lk + link::next) + link::prev, ld32(c, lk + link::prev));
    for (uint32_t block = ld32(c, list + fl::blocks); block != list + fl::blocks;
         block = ld32(c, list + fl::blocks))
    {
        st32(c, ld32(c, block + link::prev) + link::next, ld32(c, block + link::next));
        st32(c, ld32(c, block + link::next) + link::prev, ld32(c, block + link::prev));
        call(c, mod(c, MemFree), block);
    }
    if ((ld32(c, list + fl::flags) & 1) != 0)
        return;
    const uint32_t lists = ld32(c, mod(c, g_freeListOfLists));
    if (lists == list || lists == 0)
        call(c, mod(c, MemFree), list);
    else
        call(c, mod(c, FreeListFree), lists, list);
}
} // namespace fn_rwa_038B0_FreeListDestroy

// ===== 03970_FreeListAlloc (was 03970_FreeListAlloc.cpp) =====
// rwa 0x3970 FreeListAlloc(FreeList *list, hint): hands out a free entry: the first clear bit of the first block
// that has one (bits are taken from the top, 0x80 first), else a new block (MemAlloc(size, hint)) put at the front
// of the block list with its first entry taken. Returns the entry, 0 when the new block can't be allocated.
// Quirk kept: a fully used bitmap byte counts 8 entries off the block's total and a partly used one only the ones
// it tests, so a short last byte can run the count below zero and test bits past the block's last entry.
#include "rwa.h"
namespace fn_rwa_03970_FreeListAlloc {
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC;

// where entry slot of block starts
static uint32_t entryAddress(Ctx &c, uint32_t list, uint32_t block, uint32_t heapSize, uint32_t slot)
{
    const uint32_t alignment = ld32(c, list + fl::alignment);
    const uint32_t first = (block + heapSize + alignment + 7) & ~(alignment - 1);
    return first + ld32(c, list + fl::entrySize) * slot;
}

IOP_DECOMP(rwa, 0x3970, FreeListAlloc)
{
    const uint32_t list = arg(c, 0), hint = arg(c, 1);
    frame(c, 0x28);
    const uint32_t heapSize = ld32(c, list + fl::heapSize);
    const uint32_t head = list + fl::blocks;
    uint32_t found = 0;
    for (uint32_t block = ld32(c, head); block != head && found == 0; block = ld32(c, block + link::next))
    {
        int32_t left = static_cast<int32_t>(ld32(c, list + fl::perBlock));
        for (uint32_t byte = 0; byte < heapSize && found == 0; ++byte)
        {
            const uint32_t used = block + 8 + byte;
            const uint32_t bits = ld8(c, used);
            if (bits == 0xFF)
            {
                left -= 8;
                continue;
            }
            for (uint32_t bit = 0; bit < 8 && left != 0; ++bit, --left)
            {
                const uint32_t mask = (0x80u >> bit) & 0xFF;
                if ((bits & mask) == 0)
                {
                    st8(c, used, bits | mask);
                    found = entryAddress(c, list, block, heapSize, byte * 8 + bit);
                    break;
                }
            }
        }
    }
    if (found != 0)
    {
        ret(c, found);
        return;
    }

    const uint32_t size = ld32(c, list + fl::alignment) + (heapSize + 8) +
                          ld32(c, list + fl::perBlock) * ld32(c, list + fl::entrySize);
    const uint32_t block = call(c, mod(c, MemAlloc), size, hint);
    if (block == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, stub::memset), block + 8, 0, heapSize);
    st32(c, block + link::next, ld32(c, head + link::next));
    st32(c, block + link::prev, head);
    st32(c, ld32(c, head + link::next) + link::prev, block);
    st32(c, head + link::next, block);
    st8(c, block + 8, 0x80);
    ret(c, entryAddress(c, list, block, heapSize, 0));
}
} // namespace fn_rwa_03970_FreeListAlloc

// ===== 03B40_FreeListFree (was 03B40_FreeListFree.cpp) =====
// rwa 0x3B40 FreeListFree(FreeList *list, entry): finds the block holding entry, clears its bit and moves the block
// to the front of the list; when the list gives empty blocks back (flags bit 1), the block is now empty and it is
// not the only block, it is freed instead. Does nothing when no block holds entry. Returns nothing.
// Quirks kept: the slot is worked out from the end of the bitmap, not from the aligned first entry, so with an
// alignment padding the wrong bit can be cleared; an address one past a block's last entry counts as inside it.
#include "rwa.h"
namespace fn_rwa_03B40_FreeListFree {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x3B40, FreeListFree)
{
    const uint32_t list = arg(c, 0), entry = arg(c, 1);
    frame(c, 0x18);
    const uint32_t heapSize = ld32(c, list + fl::heapSize);
    const uint32_t head = list + fl::blocks;
    for (uint32_t block = ld32(c, head); block != head; block = ld32(c, block + link::next))
    {
        const uint32_t start = block + heapSize + 8;
        if (entry < start)
            continue;
        const uint32_t entrySize = ld32(c, list + fl::entrySize);
        if (start + ld32(c, list + fl::perBlock) * entrySize < entry)
            continue;

        const uint32_t slot = divu(entry - start, entrySize);
        const uint32_t used = block + 8 + (slot >> 3);
        st8(c, used, ld8(c, used) & (~(0x80u >> (slot & 7)) & 0xFF));

        st32(c, ld32(c, block + link::prev) + link::next, ld32(c, block + link::next));
        st32(c, ld32(c, block + link::next) + link::prev, ld32(c, block + link::prev));
        const uint32_t first = ld32(c, head + link::next);
        if (first != head && (ld32(c, list + fl::flags) & 2) != 0)
        {
            uint32_t total = 0;
            for (uint32_t i = 0; i < heapSize; ++i)
                total += ld8(c, block + 8 + i);
            if (total == 0)
            {
                call(c, mod(c, MemFree), block);
                return;
            }
        }
        st32(c, block + link::next, first);
        st32(c, block + link::prev, head);
        st32(c, ld32(c, head + link::next) + link::prev, block);
        st32(c, head + link::next, block);
        return;
    }
}
} // namespace fn_rwa_03B40_FreeListFree

// ===== 03CCC_ClassesOpen (was 03CCC_ClassesOpen.cpp) =====
// rwa 0x3CCC int ClassesOpen(void): opens the class system: the three pools (classes, port tables, port lists;
// 8 per block, aligned 64) and the root class (in its static space, GUID 0x1DE1C, one object per pool block). While
// the root is made, ClassCreate does not default to the root as parent. Returns 1, or 0 (pools made so far
// destroyed) when something can't be made.
#include "rwa.h"
namespace fn_rwa_03CCC_ClassesOpen {
using namespace rwa;

static constexpr uint32_t g_classPool = 0x1F278;     // FreeList (in place) of 0x5C-byte Classes
static constexpr uint32_t g_portTablePool = 0x1F254; // FreeList (in place) of 0x18-byte PortTables
static constexpr uint32_t g_portListPool = 0x1F230;  // FreeList (in place) of 8-byte Link heads (a class's own Ports)
static constexpr uint32_t FreeListCreate = 0x3650, FreeListDestroy = 0x38B0, ClassCreate = 0x3E98,
                          IdentityInitNamed = 0x44CC;
static constexpr uint32_t g_classesOpen = 0x1F1CC, g_classesOpening = 0x1F1D0, g_rootClassSpace = 0x1F1D4,
                          g_classesClosing = 0x1F29C, s_rootClassGuid = 0x1DE1C;

IOP_DECOMP(rwa, 0x3CCC, ClassesOpen)
{
    frame(c, 0x20);
    st32(c, mod(c, g_classesClosing), 0);
    st32(c, mod(c, g_classesOpening), 1);
    const uint32_t pools[3] = {mod(c, g_classPool), mod(c, g_portTablePool), mod(c, g_portListPool)};
    const uint32_t sizes[3] = {0x5C, 0x18, 8};
    int made = 0;
    for (; made < 3; ++made)
        if (call(c, mod(c, FreeListCreate), sizes[made], 8, 0x40, 0, pools[made], 0x40809) == 0)
            break;
    if (made == 3)
    {
        st32(c, mod(c, g_classesOpen), 1);
        const uint32_t root = call(c, mod(c, ClassCreate), 0, 0, mod(c, g_rootClassSpace), 0, 0, 0x40809);
        st32(c, mod(c, g_rootClass), root);
        if (root != 0)
        {
            call(c, mod(c, IdentityInitNamed), root, mod(c, s_rootClassGuid), 0);
            st16(c, ld32(c, mod(c, g_rootClass)) + rwclass::poolCount, 1);
            st32(c, mod(c, g_classesOpening), 0);
            return ret(c, 1);
        }
    }
    while (made > 0) // the pools made so far, newest first
        call(c, mod(c, FreeListDestroy), pools[--made]);
    st32(c, mod(c, g_classesOpening), 0);
    st32(c, mod(c, g_classesOpen), 0);
    ret(c, 0);
}
} // namespace fn_rwa_03CCC_ClassesOpen

// ===== 03E3C_ClassesClose (was 03E3C_ClassesClose.cpp) =====
// rwa 0x3E3C void ClassesClose(void): drops the whole class tree (from the root's static space) and destroys the
// three pools.
#include "rwa.h"
namespace fn_rwa_03E3C_ClassesClose {
using namespace rwa;

static constexpr uint32_t g_classPool = 0x1F278;     // FreeList (in place) of 0x5C-byte Classes
static constexpr uint32_t g_portTablePool = 0x1F254; // FreeList (in place) of 0x18-byte PortTables
static constexpr uint32_t g_portListPool = 0x1F230;  // FreeList (in place) of 8-byte Link heads (a class's own Ports)
static constexpr uint32_t FreeListDestroy = 0x38B0, ClassDrop = 0x426C;
static constexpr uint32_t g_classesOpen = 0x1F1CC, g_rootClassSpace = 0x1F1D4, g_classesClosing = 0x1F29C;

IOP_DECOMP(rwa, 0x3E3C, ClassesClose)
{
    frame(c, 0x18);
    st32(c, mod(c, g_classesClosing), 1);
    call(c, mod(c, ClassDrop), mod(c, g_rootClassSpace));
    call(c, mod(c, FreeListDestroy), mod(c, g_portListPool));
    call(c, mod(c, FreeListDestroy), mod(c, g_portTablePool));
    call(c, mod(c, FreeListDestroy), mod(c, g_classPool));
    st32(c, mod(c, g_classesOpen), 0);
}
} // namespace fn_rwa_03E3C_ClassesClose

// ===== 03E98_ClassCreate (was 03E98_ClassCreate.cpp) =====
// rwa 0x3E98 Class *ClassCreate(Class *parent, flags, Class *space, PortTable *portSpace, Link *portListSpace, hint): a new class under parent (the root when 0, except while the root itself is
// made): in space or from the class pool (flag 2); with flag 4 a PortTable (the caller's when given: flag 0x10),
// with flag 8 a list head for its own Ports (the caller's: flag 0x20). It is set up empty (ClassInit) and put first
// in the parent's children. Returns it, or 0 when memory runs out.
#include "rwa.h"
namespace fn_rwa_03E98_ClassCreate {
using namespace rwa;

static constexpr uint32_t g_classPool = 0x1F278;     // FreeList (in place) of 0x5C-byte Classes
static constexpr uint32_t g_portTablePool = 0x1F254; // FreeList (in place) of 0x18-byte PortTables
static constexpr uint32_t g_portListPool = 0x1F230;  // FreeList (in place) of 8-byte Link heads (a class's own Ports)
static constexpr uint32_t FreeListAlloc = 0x3970, ClassFree = 0x4084, ClassInit = 0x4134;
static constexpr uint32_t g_classesOpening = 0x1F1D0;

IOP_DECOMP(rwa, 0x3E98, ClassCreate)
{
    frame(c, 0x28);
    uint32_t parent = arg(c, 0), cls = arg(c, 2);
    const uint32_t flags = arg(c, 1), portSpace = arg(c, 3), listSpace = arg(c, 4);
    if (parent == 0 && ld32(c, mod(c, g_classesOpening)) == 0)
        parent = ld32(c, mod(c, g_rootClass));
    if (cls == 0)
    {
        cls = call(c, mod(c, FreeListAlloc), mod(c, g_classPool), 0x30809);
        if (cls == 0)
            return ret(c, 0);
        st32(c, cls + rwclass::flags, 2);
    }
    else
        st32(c, cls + rwclass::flags, 0);
    st32(c, cls + rwclass::memHint, arg(c, 5));
    if (flags & 4)
    {
        if (portSpace == 0)
        {
            st32(c, cls + rwclass::ports, call(c, mod(c, FreeListAlloc), mod(c, g_portTablePool), 0x30809));
            if (ld32(c, cls + rwclass::ports) == 0)
            {
                call(c, mod(c, ClassFree), cls);
                return ret(c, 0);
            }
        }
        else
        {
            st32(c, cls + rwclass::ports, portSpace);
            st32(c, cls + rwclass::flags, ld32(c, cls + rwclass::flags) | 0x10);
        }
        call(c, mod(c, stub::memset), ld32(c, cls + rwclass::ports), 0, 0x18);
        st32(c, cls + rwclass::flags, ld32(c, cls + rwclass::flags) | 4);
    }
    if (flags & 8)
    {
        if (listSpace == 0)
        {
            st32(c, cls + 0x50, call(c, mod(c, FreeListAlloc), mod(c, g_portListPool), 0x30809));
            if (ld32(c, cls + 0x50) == 0)
            {
                call(c, mod(c, ClassFree), cls);
                return ret(c, 0);
            }
        }
        else
        {
            st32(c, cls + 0x50, listSpace);
            st32(c, cls + rwclass::flags, ld32(c, cls + rwclass::flags) | 0x20);
        }
        call(c, mod(c, stub::memset), ld32(c, cls + 0x50), 0, 8);
        st32(c, cls + rwclass::flags, ld32(c, cls + rwclass::flags) | 8);
    }
    call(c, mod(c, ClassInit), cls);
    if (parent != 0)
    {
        const uint32_t head = parent + rwclass::children, l = cls + rwclass::childLink;
        st32(c, l + link::next, ld32(c, head + link::next));
        st32(c, l + link::prev, head);
        st32(c, ld32(c, head + link::next) + link::prev, l);
        st32(c, head + link::next, l);
    }
    ret(c, cls);
}
} // namespace fn_rwa_03E98_ClassCreate

// ===== 04084_ClassFree (was 04084_ClassFree.cpp) =====
// rwa 0x4084 void ClassFree(Class *cls): gives back what ClassCreate took: the port entries' names (ClassPortsRelease),
// the Identity, the port list head and the PortTable (unless the caller's), the class itself (when pooled).
#include "rwa.h"
namespace fn_rwa_04084_ClassFree {
using namespace rwa;

static constexpr uint32_t g_classPool = 0x1F278;     // FreeList (in place) of 0x5C-byte Classes
static constexpr uint32_t g_portTablePool = 0x1F254; // FreeList (in place) of 0x18-byte PortTables
static constexpr uint32_t g_portListPool = 0x1F230;  // FreeList (in place) of 8-byte Link heads (a class's own Ports)
static constexpr uint32_t FreeListFree = 0x3B40, ClassPortsRelease = 0x4CD4, IdentityRelease = 0x80E4;

IOP_DECOMP(rwa, 0x4084, ClassFree)
{
    frame(c, 0x18);
    const uint32_t cls = arg(c, 0);
    call(c, mod(c, ClassPortsRelease), cls);
    call(c, mod(c, IdentityRelease), cls);
    const uint32_t flags8 = ld32(c, cls + rwclass::flags);
    if ((flags8 & 8) && !(flags8 & 0x20))
        call(c, mod(c, FreeListFree), mod(c, g_portListPool), ld32(c, cls + 0x50));
    const uint32_t flags4 = ld32(c, cls + rwclass::flags);
    if ((flags4 & 4) && !(flags4 & 0x10))
        call(c, mod(c, FreeListFree), mod(c, g_portTablePool), ld32(c, cls + rwclass::ports));
    if (ld32(c, cls + rwclass::flags) & 2)
        call(c, mod(c, FreeListFree), mod(c, g_classPool), cls);
}
} // namespace fn_rwa_04084_ClassFree

// ===== 04134_ClassInit (was 04134_ClassInit.cpp) =====
// rwa 0x4134 Class *ClassInit(Class *cls): sets a class up empty: its port entries reset (both lists, when it has ports),
// no Identity, an empty PortTable and port list, no pool, data size 0 with the default alignment (the byte at
// 0x1E111, minus 1, as log2), 8 objects per pool block, no children, not linked, no functions.
#include "rwa.h"
namespace fn_rwa_04134_ClassInit {
using namespace rwa;

static constexpr uint32_t PortEntriesInit = 0x4DDC, IdentityInit = 0x81D4;
static constexpr uint32_t s_defaultAlign = 0x1E111; // signed byte: data alignment log2 + 1

IOP_DECOMP(rwa, 0x4134, ClassInit)
{
    frame(c, 0x18);
    const uint32_t cls = arg(c, 0);
    if (ld32(c, cls + rwclass::flags) & 4)
    {
        call(c, mod(c, PortEntriesInit), cls, 1);
        call(c, mod(c, PortEntriesInit), cls, 2);
    }
    call(c, mod(c, IdentityInit), cls);
    if (ld32(c, cls + rwclass::flags) & 4)
    {
        const uint32_t t = ld32(c, cls + rwclass::ports);
        st32(c, t + 0x4, t + 0x4); // Link head of the port bindings
        st32(c, t + 0x8, t + 0x4);
        st32(c, t + 0x0, 0);
        st32(c, t + 0x10, 0);
        st32(c, t + 0x14, 0);
        st16(c, t + 0xC, 0);
        st16(c, t + 0xE, 0);
    }
    if (ld32(c, cls + rwclass::flags) & 8)
    {
        const uint32_t l = ld32(c, cls + 0x50);
        st32(c, l + link::next, l);
        st32(c, l + link::prev, l);
    }
    st32(c, cls + rwclass::pool, 0);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0xF0000000);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) << 4 >> 4);
    const int32_t align = lds8(c, mod(c, s_defaultAlign));
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | static_cast<uint32_t>(align - 1) << 28);
    st16(c, cls + rwclass::poolCount, 8);
    st16(c, cls + rwclass::settingsSize, 0);
    st32(c, cls + 0x54, 0);
    st32(c, cls + rwclass::children + link::next, cls + rwclass::children);
    st32(c, cls + rwclass::children + link::prev, cls + rwclass::children);
    st32(c, cls + rwclass::childLink + link::prev, 0);
    st32(c, cls + rwclass::childLink + link::next, 0);
    st32(c, cls + 0x20, cls + 0x20);
    st32(c, cls + 0x24, cls + 0x20);
    for (uint32_t o = rwclass::init; o <= rwclass::defaults; o += 4) // init .. defaults: no functions
        st32(c, cls + o, 0);
}
} // namespace fn_rwa_04134_ClassInit

// ===== 0426C_ClassDrop (was 0426C_ClassDrop.cpp) =====
// rwa 0x426C int ClassDrop(Class *cls): drops a class and everything under it: its children first (0 at once when one
// can't be dropped), then its close function (+0x38), its port bindings and its own Ports, its pool (FreeList or
// block pool), its link in the parent (not for the root's static space), then ClassFree's work. Returns 1.
#include "rwa.h"
namespace fn_rwa_0426C_ClassDrop {
using namespace rwa;

static constexpr uint32_t g_classPool = 0x1F278;     // FreeList (in place) of 0x5C-byte Classes
static constexpr uint32_t g_portTablePool = 0x1F254; // FreeList (in place) of 0x18-byte PortTables
static constexpr uint32_t g_portListPool = 0x1F230;  // FreeList (in place) of 8-byte Link heads (a class's own Ports)
static constexpr uint32_t FreeListDestroy = 0x38B0, FreeListFree = 0x3B40, ClassPortsRelease = 0x4CD4,
                          PortFree = 0x680C, PortRelease = 0x6C60, IdentityRelease = 0x80E4, HeapDestroy = 0x8E14;
static constexpr uint32_t g_rootClassSpace = 0x1F1D4;

IOP_DECOMP(rwa, 0x426C, ClassDrop)
{
    frame(c, 0x20);
    const uint32_t cls = arg(c, 0), children = cls + rwclass::children;
    for (uint32_t l; (l = ld32(c, children + link::next)) != children;)
        if (call(c, mod(c, 0x426C), l - rwclass::childLink) == 0)
            return ret(c, 0);
    if (const uint32_t close = ld32(c, cls + 0x38))
    {
        c.v0 = close; // jalr v0
        call(c, close, cls);
    }
    if (ld32(c, cls + rwclass::flags) & 4)
    {
        const uint32_t t = ld32(c, cls + rwclass::ports);
        for (uint32_t b; (b = ld32(c, t + 0x4)) != t + 0x4;)
            call(c, mod(c, PortRelease), b - 0x14);
    }
    if (ld32(c, cls + rwclass::flags) & 8)
    {
        const uint32_t head = ld32(c, cls + 0x50);
        for (uint32_t p; (p = ld32(c, head + link::next)) != head;)
            call(c, mod(c, PortFree), p - 0x20);
    }
    if (const uint32_t pool = ld32(c, cls + rwclass::pool))
    {
        const uint32_t flags = ld32(c, cls + rwclass::flags);
        if (flags & 0x40)
            call(c, mod(c, FreeListDestroy), pool);
        else if (flags & 0x80)
            call(c, mod(c, HeapDestroy), pool);
        st32(c, cls + rwclass::pool, 0);
    }
    if (cls != mod(c, g_rootClassSpace))
    {
        const uint32_t l = cls + rwclass::childLink;
        st32(c, ld32(c, l + link::prev) + link::next, ld32(c, l + link::next));
        st32(c, ld32(c, l + link::next) + link::prev, ld32(c, l + link::prev));
    }
    call(c, mod(c, ClassPortsRelease), cls);
    call(c, mod(c, IdentityRelease), cls);
    const uint32_t flags8 = ld32(c, cls + rwclass::flags);
    if ((flags8 & 8) && !(flags8 & 0x20))
        call(c, mod(c, FreeListFree), mod(c, g_portListPool), ld32(c, cls + 0x50));
    const uint32_t flags4 = ld32(c, cls + rwclass::flags);
    if ((flags4 & 4) && !(flags4 & 0x10))
        call(c, mod(c, FreeListFree), mod(c, g_portTablePool), ld32(c, cls + rwclass::ports));
    if (ld32(c, cls + rwclass::flags) & 2)
        call(c, mod(c, FreeListFree), mod(c, g_classPool), cls);
    ret(c, 1);
}
} // namespace fn_rwa_0426C_ClassDrop

// ===== 04474_ClassSetDefaultPort (was 04474_ClassSetDefaultPort.cpp) =====
// rwa 0x4474 Class *ClassSetDefaultPort(Class *cls, Port *port): makes port the class's default (ports[0])
// when the port accepts the class (PortAccepts(port, cls, 1)). Returns cls, or 0.
#include "rwa.h"
namespace fn_rwa_04474_ClassSetDefaultPort {
using namespace rwa;

static constexpr uint32_t PortAccepts = 0x6CD8;

IOP_DECOMP(rwa, 0x4474, ClassSetDefaultPort)
{
    const uint32_t klass = arg(c, 0), port = arg(c, 1);
    frame(c, 0x20);
    if (call(c, mod(c, PortAccepts), port, klass, 1) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, ld32(c, klass + rwclass::ports), port);
    ret(c, klass);
}
} // namespace fn_rwa_04474_ClassSetDefaultPort

// ===== 044CC_IdentityInitNamed (was 044CC_IdentityInitNamed.cpp) =====
// rwa 0x44CC Identity *IdentityInitNamed(Identity *id, const Guid *guid, const char *name): sets the name, then
// the GUID. Returns id.
#include "rwa.h"
namespace fn_rwa_044CC_IdentityInitNamed {
using namespace rwa;

static constexpr uint32_t IdentitySetName = 0x8054, IdentitySetGuid = 0x809C;

IOP_DECOMP(rwa, 0x44CC, IdentityInitNamed)
{
    const uint32_t id = arg(c, 0), guid = arg(c, 1), name = arg(c, 2);
    frame(c, 0x20);
    call(c, mod(c, IdentitySetName), id, name);
    call(c, mod(c, IdentitySetGuid), id, guid);
    ret(c, id);
}
} // namespace fn_rwa_044CC_IdentityInitNamed

// ===== 04510_ClassGetDefaults (was 04510_ClassGetDefaults.cpp) =====
// rwa 0x4510 Class *ClassGetDefaults(Class *cls, void *settings): fills settings with the class's defaults.
// Returns cls, or 0 when the class has no defaults function.
#include "rwa.h"
namespace fn_rwa_04510_ClassGetDefaults {
using namespace rwa;

IOP_DECOMP(rwa, 0x4510, ClassGetDefaults)
{
    const uint32_t klass = arg(c, 0);
    frame(c, 0x18);
    const uint32_t defaults = ld32(c, klass + rwclass::defaults);
    if (defaults == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, defaults, 0, arg(c, 1));
    ret(c, klass);
}
} // namespace fn_rwa_04510_ClassGetDefaults

// ===== 04550_ClassPoolOpen (was 04550_ClassPoolOpen.cpp) =====
// rwa 0x4550 Class *ClassPoolOpen(Class *cls, uint32_t size, int useFreeList): makes the class's object pool:
// none (pool = 1, objects come from MemAlloc) when the class wants fewer than 2 per block, else a FreeList
// (flag 0x40) or a block pool (0x8C9C, flag 0x80) of poolCount objects of size, aligned to the class's data
// alignment. Returns cls, or 0 when the pool already existed or could not be made.
#include "rwa.h"
namespace fn_rwa_04550_ClassPoolOpen {
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650, BlockPoolCreate = 0x8C9C;

IOP_DECOMP(rwa, 0x4550, ClassPoolOpen)
{
    const uint32_t klass = arg(c, 0), size = arg(c, 1), useFreeList = arg(c, 2);
    frame(c, 0x20);
    if (ld32(c, klass + rwclass::pool) != 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t count = ld16(c, klass + rwclass::poolCount);
    if (count < 2)
        st32(c, klass + rwclass::pool, 1);
    else if (useFreeList != 0)
    {
        const uint32_t align = rwclass::dataAlign(ld32(c, klass + rwclass::layout));
        st32(c, klass + rwclass::pool, call(c, mod(c, FreeListCreate), size, count, align, 1, 0, 0x30809));
        st32(c, klass + rwclass::flags, ld32(c, klass + rwclass::flags) | 0x40);
    }
    else
    {
        const uint32_t align = rwclass::dataAlign(ld32(c, klass + rwclass::layout));
        st32(c, klass + rwclass::pool, call(c, mod(c, BlockPoolCreate), size, count, align, 1, 0));
        st32(c, klass + rwclass::flags, ld32(c, klass + rwclass::flags) | 0x80);
    }
    ret(c, ld32(c, klass + rwclass::pool) != 0 ? klass : 0);
}
} // namespace fn_rwa_04550_ClassPoolOpen

// ===== 04654_ClassAlloc (was 04654_ClassAlloc.cpp) =====
// rwa 0x4654 void *ClassAlloc(Class *cls, uint32_t size): memory for one object of cls: from its FreeList
// (flag 0x40), its block pool (flag 0x80), or MemAlloc(size) with the class's memory hint.
#include "rwa.h"
namespace fn_rwa_04654_ClassAlloc {
using namespace rwa;

static constexpr uint32_t FreeListAlloc = 0x3970, BlockPoolAlloc = 0x8EC8, MemAlloc = 0x5AFC;

IOP_DECOMP(rwa, 0x4654, ClassAlloc)
{
    const uint32_t klass = arg(c, 0), size = arg(c, 1);
    frame(c, 0x18);
    const uint32_t flags = ld32(c, klass + rwclass::flags);
    if (flags & 0x40)
        ret(c, call(c, mod(c, FreeListAlloc), ld32(c, klass + rwclass::pool), ld32(c, klass + rwclass::memHint)));
    else if (flags & 0x80)
        ret(c, call(c, mod(c, BlockPoolAlloc), ld32(c, klass + rwclass::pool), size));
    else
        ret(c, call(c, mod(c, MemAlloc), size, ld32(c, klass + rwclass::memHint)));
}
} // namespace fn_rwa_04654_ClassAlloc

// ===== 046C8_ObjectFree (was 046C8_ObjectFree.cpp) =====
// rwa 0x46C8 ObjectFree(Object *o, freeFn, param): gives an object's memory back. The allocation address is
// o itself, the word before it (flag 8) or the word after it (flag 0x10). Memory from the caller's allocator
// (flag 0x20) goes to freeFn(memory, param); other memory goes back to the class's pool. Quirk kept: with no
// class pool at all (pool 0) the memory only goes to freeFn, when there is one.
#include "rwa.h"
namespace fn_rwa_046C8_ObjectFree {
using namespace rwa;

static constexpr uint32_t ObjectSize = 0x60A8, FreeListFree = 0x3B40, BlockPoolFree = 0x8FA8, MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x46C8, ObjectFree)
{
    const uint32_t o = arg(c, 0), freeFn = arg(c, 1), param = arg(c, 2);
    const uint32_t f = frame(c, 0x30);
    const uint32_t klass = ld32(c, o + rwobj::cls);
    const uint32_t flags = ld32(c, o + rwobj::flags);
    uint32_t memory = o;
    if (flags & 8)
        memory = ld32(c, o - 4);
    else if (flags & 0x10)
        memory = ld32(c, o + call(c, mod(c, ObjectSize), klass, flags & 7, f + 0x2C));

    const uint32_t pool = ld32(c, klass + rwclass::pool);
    if (pool != 0 && (freeFn == 0 || (ld32(c, o + rwobj::flags) & 0x20) == 0))
    {
        const uint32_t cflags = ld32(c, klass + rwclass::flags);
        if (cflags & 0x40)
            call(c, mod(c, FreeListFree), pool, memory);
        else if (cflags & 0x80)
            call(c, mod(c, BlockPoolFree), pool, memory);
        else
            call(c, mod(c, MemFree), memory);
        return;
    }
    if (freeFn != 0)
        call(c, freeFn, memory, param);
}
} // namespace fn_rwa_046C8_ObjectFree

// ===== 047E4_ClassCollectForPort (was 047E4_ClassCollectForPort.cpp) =====
// rwa 0x47E4 int ClassCollectForPort(Class *root, Port *port, PtrList *list): adds to list every class in the
// tree under root (root itself included) that has ports and that port accepts (ClassWalk with
// ClassCollectCallback). Returns 0 when adding failed (the list was cleared), else 1.
#include "rwa.h"
namespace fn_rwa_047E4_ClassCollectForPort {
using namespace rwa;

static constexpr uint32_t ClassWalk = 0x48D4, ClassCollectCallback = 0x4A08;

IOP_DECOMP(rwa, 0x47E4, ClassCollectForPort)
{
    const uint32_t f = frame(c, 0x28);
    const uint32_t ctx = f + 0x20; // { port, list }
    st32(c, ctx, arg(c, 1));
    st32(c, ctx + 4, arg(c, 2));
    call(c, mod(c, ClassWalk), arg(c, 0), 0, mod(c, ClassCollectCallback), ctx, 1);
    ret(c, ld32(c, ctx + 4) != 0);
}
} // namespace fn_rwa_047E4_ClassCollectForPort

// ===== 04830_ClassAllowsChild (was 04830_ClassAllowsChild.cpp) =====
// rwa 0x4830 Class *ClassAllowsChild(Class *parent, Class *child): parent when child is one of the classes
// listed under it, else 0.
#include "rwa.h"
namespace fn_rwa_04830_ClassAllowsChild {
using namespace rwa;

IOP_DECOMP(rwa, 0x4830, ClassAllowsChild)
{
    const uint32_t parent = arg(c, 0), child = arg(c, 1);
    const uint32_t head = parent + rwclass::children;
    for (uint32_t lk = ld32(c, head); lk != head; lk = ld32(c, lk))
        if (lk - rwclass::childLink == child)
        {
            ret(c, parent);
            return;
        }
    ret(c, 0);
}
} // namespace fn_rwa_04830_ClassAllowsChild

// ===== 04868_ClassFindByGuid (was 04868_ClassFindByGuid.cpp) =====
// rwa 0x4868 Class *ClassFindByGuid(Class *root, const Guid *guid, Class **parent): the class with that GUID in
// the tree under root (root included), or 0; *parent (when given) = the class it is listed under.
#include "rwa.h"
namespace fn_rwa_04868_ClassFindByGuid {
using namespace rwa;

static constexpr uint32_t ClassWalk = 0x48D4, ClassMatchGuid = 0x4AA4;

IOP_DECOMP(rwa, 0x4868, ClassFindByGuid)
{
    const uint32_t root = arg(c, 0), guid = arg(c, 1), parentOut = arg(c, 2);
    const uint32_t f = frame(c, 0x40);
    const uint32_t key = f + 0x2C, parent = f + 0x3C;
    call(c, mod(c, stub::memcpy), key, guid, 0x10);
    call(c, mod(c, ClassWalk), root, parent, mod(c, ClassMatchGuid), key, 1);
    if (parentOut != 0)
        st32(c, parentOut, ld32(c, parent));
}
} // namespace fn_rwa_04868_ClassFindByGuid

// ===== 048D4_ClassWalk (was 048D4_ClassWalk.cpp) =====
// rwa 0x48D4 Class *ClassWalk(Class *root, Class **parent, callback, void *ctx, int withRoot): depth-first
// search of the class tree under root (g_rootClass when 0) for the first class where callback(parent, class,
// ctx) returns 1; root itself is tried first when withRoot is 1. Returns that class and sets *parent (when
// given) to the class it is listed under (root for root itself); 0 and *parent = 0 when none is found.
// Quirk kept: a match found in a deeper level returns without setting *parent here (the inner walk set it).
#include "rwa.h"
namespace fn_rwa_048D4_ClassWalk {
using namespace rwa;

IOP_DECOMP(rwa, 0x48D4, ClassWalk)
{
    uint32_t root = arg(c, 0);
    const uint32_t parentOut = arg(c, 1), callback = arg(c, 2), ctx = arg(c, 3), withRoot = arg(c, 4);
    frame(c, 0x38);
    if (root == 0)
        root = ld32(c, mod(c, g_rootClass));

    if (withRoot == 1 && call(c, callback, root, root, ctx) == 1)
    {
        if (parentOut != 0)
            st32(c, parentOut, root);
        ret(c, root);
        return;
    }
    const uint32_t head = root + rwclass::children;
    for (uint32_t lk = ld32(c, head); lk != head; lk = ld32(c, lk))
    {
        const uint32_t child = lk - rwclass::childLink;
        if (call(c, callback, root, child, ctx) == 1)
        {
            if (parentOut != 0)
                st32(c, parentOut, root);
            ret(c, child);
            return;
        }
        const uint32_t found = call(c, mod(c, 0x48D4), child, parentOut, callback, ctx, 0);
        if (found != 0)
        {
            ret(c, found);
            return;
        }
    }
    if (parentOut != 0)
        st32(c, parentOut, 0);
    ret(c, 0);
}
} // namespace fn_rwa_048D4_ClassWalk

// ===== 04A08_ClassCollectCallback (was 04A08_ClassCollectCallback.cpp) =====
// rwa 0x4A08 int ClassCollectCallback(Class *parent, Class *cls, Ctx *ctx {Port *port; PtrList *list}): the
// ClassWalk callback of ClassCollectForPort: adds cls to ctx->list when cls has ports (flag 4) and ctx->port
// accepts it; when adding fails the list is cleared and ctx->list set to 0. Always returns 0 (keep walking).
#include "rwa.h"
namespace fn_rwa_04A08_ClassCollectCallback {
using namespace rwa;

static constexpr uint32_t PortAccepts = 0x6CD8, PtrListAdd = 0x3464, PtrListClear = 0x34D8;

IOP_DECOMP(rwa, 0x4A08, ClassCollectCallback)
{
    const uint32_t klass = arg(c, 1), ctx = arg(c, 2);
    frame(c, 0x20);
    if ((ld32(c, klass + rwclass::flags) & 4) == 0 || ld32(c, ctx + 4) == 0)
    {
        ret(c, 0);
        return;
    }
    if (call(c, mod(c, PortAccepts), ld32(c, ctx), klass, 0) != 0 &&
        call(c, mod(c, PtrListAdd), ld32(c, ctx + 4), klass) == 0)
    {
        call(c, mod(c, PtrListClear), ld32(c, ctx + 4));
        st32(c, ctx + 4, 0);
    }
    ret(c, 0);
}
} // namespace fn_rwa_04A08_ClassCollectCallback

// ===== 04AA4_ClassMatchGuid (was 04AA4_ClassMatchGuid.cpp) =====
// rwa 0x4AA4 int ClassMatchGuid(Class *parent, Class *cls, const Guid *guid): the ClassWalk callback of
// ClassFindByGuid: 1 when cls has that GUID.
#include "rwa.h"
namespace fn_rwa_04AA4_ClassMatchGuid {
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x4AA4, ClassMatchGuid)
{
    frame(c, 0x18);
    ret(c, call(c, mod(c, GuidCompare), ld32(c, arg(c, 1) + rwclass::guid), arg(c, 2)) == 0);
}
} // namespace fn_rwa_04AA4_ClassMatchGuid

// ===== 04ACC_ClassSetPorts (was 04ACC_ClassSetPorts.cpp) =====
// rwa 0x4ACC Class *ClassSetPorts(Class *cls, Entry *inputs, u16 nIn, Entry *outputs, u16 nOut): gives the class
// its port entries. With neither array given, allocates room for nIn + nOut entries (the class owns them: flag 1
// cleared) without setting the counts. Else resolves every entry's TypeRef (0 when one names an unknown type),
// fills in missing functions and keeps the caller's arrays (flag 1). Returns cls, or 0.
#include "rwa.h"
namespace fn_rwa_04ACC_ClassSetPorts {
using namespace rwa;

// A port entry (24 bytes): Identity at +0, a TypeRef {type or GUID, isGuid} at +0xC, a function at +0x14
// (ReturnArg0 when none).
static constexpr uint32_t MemAlloc = 0x5AFC, TypeRefResolve = 0x7AB0, ReturnArg0 = 0x4EF4;
static constexpr uint32_t kEntrySize = 24;

IOP_DECOMP(rwa, 0x4ACC, ClassSetPorts)
{
    frame(c, 0x30);
    const uint32_t cls = arg(c, 0), inputs = arg(c, 1), nIn = arg(c, 2) & 0xFFFF, outputs = arg(c, 3);
    const uint32_t nOutAt = c.sp + 0x10; // the fifth argument, read as a u16 where the caller put it
    if (inputs == 0 && outputs == 0)
    {
        st32(c, cls + rwclass::flags, ld32(c, cls + rwclass::flags) & ~1u);
        st32(c, ld32(c, cls + rwclass::ports) + 0x10,
             call(c, mod(c, MemAlloc), (nIn + ld16(c, nOutAt)) * kEntrySize, 0x30809));
        const uint32_t t = ld32(c, cls + rwclass::ports), room = ld32(c, t + 0x10);
        if (room == 0)
            return ret(c, 0);
        st32(c, t + 0x14, room + nIn * kEntrySize);
        return ret(c, cls);
    }
    for (uint32_t k = 0; k < nIn; ++k)
    {
        const uint32_t e = inputs + k * kEntrySize;
        if (call(c, mod(c, TypeRefResolve), e + 0xC) == 0)
            return ret(c, 0);
        if (ld32(c, e + 0x14) == 0)
            st32(c, e + 0x14, mod(c, ReturnArg0));
    }
    st32(c, ld32(c, cls + rwclass::ports) + 0x10, inputs);
    st16(c, ld32(c, cls + rwclass::ports) + 0xC, arg(c, 2));
    const uint32_t nOut = ld16(c, nOutAt);
    for (uint32_t k = 0; k < nOut; ++k)
    {
        const uint32_t e = outputs + k * kEntrySize;
        if (call(c, mod(c, TypeRefResolve), e + 0xC) == 0)
            return ret(c, 0);
        if (ld32(c, e + 0x14) == 0)
            st32(c, e + 0x14, mod(c, ReturnArg0));
    }
    st32(c, cls + rwclass::flags, ld32(c, cls + rwclass::flags) | 1);
    st32(c, ld32(c, cls + rwclass::ports) + 0x14, outputs);
    st16(c, ld32(c, cls + rwclass::ports) + 0xE, ld16(c, nOutAt));
    ret(c, cls);
}
} // namespace fn_rwa_04ACC_ClassSetPorts

// ===== 04CD4_ClassPortsRelease (was 04CD4_ClassPortsRelease.cpp) =====
// rwa 0x4CD4 Class *ClassPortsRelease(Class *cls): for a class with ports: releases every entry's Identity
// (inputs, then outputs, last first), frees the entry memory when the class owns it (flag 1 clear) and forgets
// both arrays. Returns cls.
#include "rwa.h"
namespace fn_rwa_04CD4_ClassPortsRelease {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74, IdentityRelease = 0x80E4;
static constexpr uint32_t kEntrySize = 24;

IOP_DECOMP(rwa, 0x4CD4, ClassPortsRelease)
{
    frame(c, 0x20);
    const uint32_t cls = arg(c, 0);
    if ((ld32(c, cls + rwclass::flags) & 4) == 0)
        return ret(c, cls);
    for (uint32_t which = 0; which < 2; ++which) // inputs (+0x10, count +0xC), then outputs (+0x14, +0xE)
    {
        const uint32_t t = ld32(c, cls + rwclass::ports);
        const uint32_t entries = ld32(c, t + 0x10 + which * 4);
        for (uint32_t n = ld16(c, t + 0xC + which * 2); n > 0;)
        {
            --n;
            call(c, mod(c, IdentityRelease), entries + n * kEntrySize);
        }
    }
    if ((ld32(c, cls + rwclass::flags) & 1) == 0)
        call(c, mod(c, MemFree), ld32(c, ld32(c, cls + rwclass::ports) + 0x10));
    st32(c, ld32(c, cls + rwclass::ports) + 0x10, 0);
    st32(c, ld32(c, cls + rwclass::ports) + 0x14, 0);
    ret(c, cls);
}
} // namespace fn_rwa_04CD4_ClassPortsRelease

// ===== 04DDC_PortEntriesInit (was 04DDC_PortEntriesInit.cpp) =====
// rwa 0x4DDC void PortEntriesInit(Class *cls, int which): resets the class's input entries (which = 1) or output
// entries (anything else): each gets the first registered Type, no GUID reference, ReturnArg0 and an empty
// Identity.
#include "rwa.h"
namespace fn_rwa_04DDC_PortEntriesInit {
using namespace rwa;

static constexpr uint32_t ListGetAt = 0x7F30, IdentityInit = 0x81D4, ReturnArg0 = 0x4EF4;
static constexpr uint32_t kEntrySize = 24;

IOP_DECOMP(rwa, 0x4DDC, PortEntriesInit)
{
    frame(c, 0x28);
    const uint32_t cls = arg(c, 0);
    const uint32_t first = call(c, mod(c, ListGetAt), mod(c, g_types), 0);
    const uint32_t t = ld32(c, cls + rwclass::ports);
    const bool inputs = arg(c, 1) == 1;
    const uint32_t entries = ld32(c, t + (inputs ? 0x10 : 0x14)), n = ld16(c, t + (inputs ? 0xC : 0xE));
    for (uint32_t k = 0; k < n; ++k)
    {
        const uint32_t e = entries + k * kEntrySize;
        st32(c, e + 0xC, first);
        st32(c, e + 0x10, 0);
        st32(c, e + 0x14, mod(c, ReturnArg0));
        call(c, mod(c, IdentityInit), e);
    }
}
} // namespace fn_rwa_04DDC_PortEntriesInit

// ===== 04EF4_ReturnArg0 (was 04EF4_ReturnArg0.cpp) =====
// rwa 0x4EF4 void *ReturnArg0(void *x): the default port entry function: returns its argument.
#include "rwa.h"
namespace fn_rwa_04EF4_ReturnArg0 {
using namespace rwa;

IOP_DECOMP(rwa, 0x4EF4, ReturnArg0)
{
    ret(c, arg(c, 0));
}
} // namespace fn_rwa_04EF4_ReturnArg0

// ===== 04EFC_PlatformOpen (was 04EFC_PlatformOpen.cpp) =====
// rwa 0x4EFC int PlatformOpen(void): subsystem 0's open: unless the caller set up the platform (CoreOpen's second
// argument), PlatformInit with CoreOpen's memory functions and the platform hooks (0xA06C with a local 1, then
// 0xA074; undone with 0xA08C / 0xA084 when one fails). 1 when all is ready, else 0.
#include "rwa.h"
namespace fn_rwa_04EFC_PlatformOpen {
using namespace rwa;

static constexpr uint32_t g_coreMemFuncs = 0x1F2AC;    // CoreOpen's first argument (memory functions, or 0)
static constexpr uint32_t g_corePlatformOwn = 0x1F2B8; // CoreOpen's second: nonzero when the caller set up the platform
static constexpr uint32_t PlatformInit = 0x9F3C, PlatformHookA = 0xA06C, PlatformHookB = 0xA074,
                          PlatformUndoA = 0xA084, PlatformUndoB = 0xA08C;

IOP_DECOMP(rwa, 0x4EFC, PlatformOpen)
{
    const uint32_t f = frame(c, 0x20);
    if (ld32(c, mod(c, g_corePlatformOwn)) != 0)
        return ret(c, 1);
    if (call(c, mod(c, PlatformInit), ld32(c, mod(c, g_coreMemFuncs)), 0, 0x400) == 0)
        return ret(c, 0);
    st32(c, f + 0x1C, 1);
    if (call(c, mod(c, PlatformHookA), f + 0x1C) == 0)
    {
        call(c, mod(c, PlatformUndoA));
        return ret(c, 0);
    }
    if (call(c, mod(c, PlatformHookB)) != 0)
        return ret(c, 1);
    call(c, mod(c, PlatformUndoB));
    call(c, mod(c, PlatformUndoA));
    ret(c, 0);
}
} // namespace fn_rwa_04EFC_PlatformOpen

// ===== 04FA0_PlatformClose (was 04FA0_PlatformClose.cpp) =====
// rwa 0x4FA0 void PlatformClose(void): subsystem 0's close: undoes PlatformOpen's hooks (0xA07C, 0xA08C, 0xA084)
// unless the caller set up the platform.
#include "rwa.h"
namespace fn_rwa_04FA0_PlatformClose {
using namespace rwa;

static constexpr uint32_t g_coreMemFuncs = 0x1F2AC;    // CoreOpen's first argument (memory functions, or 0)
static constexpr uint32_t g_corePlatformOwn = 0x1F2B8; // CoreOpen's second: nonzero when the caller set up the platform
static constexpr uint32_t PlatformUndoC = 0xA07C, PlatformUndoA = 0xA084, PlatformUndoB = 0xA08C;

IOP_DECOMP(rwa, 0x4FA0, PlatformClose)
{
    frame(c, 0x18);
    if (ld32(c, mod(c, g_corePlatformOwn)) != 0)
        return;
    call(c, mod(c, PlatformUndoC));
    call(c, mod(c, PlatformUndoB));
    call(c, mod(c, PlatformUndoA));
}
} // namespace fn_rwa_04FA0_PlatformClose

// ===== 04FE4_SubsystemsOpen (was 04FE4_SubsystemsOpen.cpp) =====
// rwa 0x4FE4 int SubsystemsOpen(Pair *table, uint32_t n, int (*onOpen)(Pair *, i), void (*onFail)(Pair *, i)): runs the n {open, close} pairs' open functions in order, calling onOpen (when given) after each one
// that worked; when an open (or onOpen) gives 0, closes the ones opened so far in reverse, calling onFail (when
// given) after each, and returns 0. 1 when all opened.
#include "rwa.h"
namespace fn_rwa_04FE4_SubsystemsOpen {
using namespace rwa;

IOP_DECOMP(rwa, 0x4FE4, SubsystemsOpen)
{
    frame(c, 0x30);
    const uint32_t table = arg(c, 0), n = arg(c, 1), onOpen = arg(c, 2), onFail = arg(c, 3);
    uint32_t i = 0;
    while (i < n)
    {
        const uint32_t pair = table + i * 8;
        c.v0 = ld32(c, pair); // jalr v0
        uint32_t ok = call(c, c.v0);
        if (ok != 0)
        {
            if (onOpen != 0)
                ok = call(c, onOpen, pair, i);
            ++i;
        }
        if (ok == 0)
        {
            for (; i != 0; --i)
            {
                c.v0 = ld32(c, table + i * 8 - 4); // the close of pair i - 1 (jalr v0)
                call(c, c.v0);
                if (onFail != 0)
                    call(c, onFail, table + (i - 1) * 8, i - 1);
            }
            return ret(c, 0);
        }
    }
    ret(c, 1);
}
} // namespace fn_rwa_04FE4_SubsystemsOpen

// ===== 050DC_CoreOnOpen (was 050DC_CoreOnOpen.cpp) =====
// rwa 0x50DC int CoreOnOpen(Pair *, i): CoreOpen's onOpen for SubsystemsOpen: returns 1 (keep going).
#include "rwa.h"
namespace fn_rwa_050DC_CoreOnOpen {
using namespace rwa;

IOP_DECOMP(rwa, 0x50DC, CoreOnOpen)
{
    ret(c, 1);
}
} // namespace fn_rwa_050DC_CoreOnOpen

// ===== 050E4_CoreOnFail (was 050E4_CoreOnFail.cpp) =====
// rwa 0x50E4 void CoreOnFail(Pair *, i): CoreOpen's onFail for SubsystemsOpen: does nothing.
#include "rwa.h"
namespace fn_rwa_050E4_CoreOnFail {
using namespace rwa;

IOP_DECOMP(rwa, 0x50E4, CoreOnFail)
{
}
} // namespace fn_rwa_050E4_CoreOnFail

// ===== 050EC_CoreOpen (was 050EC_CoreOpen.cpp) =====
// rwa 0x50EC int CoreOpen(memoryFunctions, platformOwn): opens the core: minimum work size 16, keeps both
// arguments for PlatformOpen, opens the 11 subsystems (g_subsystems); when that worked marks the core open and
// not suspended. 1 then, else 0.
#include "rwa.h"
namespace fn_rwa_050EC_CoreOpen {
using namespace rwa;

static constexpr uint32_t g_coreMemFuncs = 0x1F2AC;    // CoreOpen's first argument (memory functions, or 0)
static constexpr uint32_t g_corePlatformOwn = 0x1F2B8; // CoreOpen's second: nonzero when the caller set up the platform
static constexpr uint32_t SubsystemsOpen = 0x4FE4, CoreOnOpen = 0x50DC, CoreOnFail = 0x50E4, SetMinWorkSize = 0x52A4;

IOP_DECOMP(rwa, 0x50EC, CoreOpen)
{
    frame(c, 0x20);
    call(c, mod(c, SetMinWorkSize), 0x10);
    st32(c, mod(c, g_corePlatformOwn), arg(c, 1));
    st32(c, mod(c, g_coreMemFuncs), arg(c, 0));
    if (call(c, mod(c, SubsystemsOpen), mod(c, g_subsystems), 11, mod(c, CoreOnOpen), mod(c, CoreOnFail)) != 1)
        return ret(c, 0);
    st32(c, mod(c, g_coreSuspended), 0);
    st32(c, mod(c, g_coreSuspends), 0);
    st32(c, mod(c, g_coreOpen), 1);
    ret(c, 1);
}
} // namespace fn_rwa_050EC_CoreOpen

// ===== 05180_CoreIsOpen (was 05180_CoreIsOpen.cpp) =====
// rwa 0x5180 CoreIsOpen(): g_coreOpen.
#include "rwa.h"
namespace fn_rwa_05180_CoreIsOpen {
using namespace rwa;

IOP_DECOMP(rwa, 0x5180, CoreIsOpen)
{
    ret(c, ld32(c, mod(c, g_coreOpen)));
}
} // namespace fn_rwa_05180_CoreIsOpen

// ===== 05190_CoreClose (was 05190_CoreClose.cpp) =====
// rwa 0x5190 CoreClose(): resumes the core if it is suspended, then closes the 11 subsystems in reverse order and
// marks the core closed. Returns nothing (v0 is the last close function's result).
#include "rwa.h"
namespace fn_rwa_05190_CoreClose {
using namespace rwa;

static constexpr uint32_t CoreResume = 0x5258;

IOP_DECOMP(rwa, 0x5190, CoreClose)
{
    frame(c, 0x18);
    st32(c, mod(c, g_coreClosing), 1);
    if (ld32(c, mod(c, g_coreSuspended)) == 1)
        call(c, mod(c, CoreResume));
    for (uint32_t i = 11; i != 0; --i)
    {
        const uint32_t close = ld32(c, mod(c, g_subsystems) + (i - 1) * 8 + 4);
        c.v0 = close; // jalr v0
        call(c, close);
    }
    st32(c, mod(c, g_coreOpen), 0);
    st32(c, mod(c, g_coreClosing), 0);
}
} // namespace fn_rwa_05190_CoreClose

// ===== 05214_SpuSuspend (was 05214_SpuSuspend.cpp) =====
// rwa 0x5214 SpuSuspend(): jumps on to 0x1A7D0 (saves the SPU2 state and stops its transfers).
#include "rwa.h"
namespace fn_rwa_05214_SpuSuspend {
using namespace rwa;

IOP_DECOMP(rwa, 0x5214, SpuSuspend)
{
    ret(c, call(c, mod(c, 0x1A7D0), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_05214_SpuSuspend

// ===== 0521C_SpuResume (was 0521C_SpuResume.cpp) =====
// rwa 0x521C SpuResume(): jumps on to 0x1A7F8 (restarts the transfers and puts the SPU2 state back).
#include "rwa.h"
namespace fn_rwa_0521C_SpuResume {
using namespace rwa;

IOP_DECOMP(rwa, 0x521C, SpuResume)
{
    ret(c, call(c, mod(c, 0x1A7F8), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_0521C_SpuResume
