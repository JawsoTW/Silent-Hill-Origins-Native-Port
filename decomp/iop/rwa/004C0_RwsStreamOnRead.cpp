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
