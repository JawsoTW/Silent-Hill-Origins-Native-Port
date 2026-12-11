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
