// rwa 0x3B4 RwsStreamFree(Stream *st): frees what the stream holds, once (flag 0x1000 at st[0x188] marks it done; a
// second call does nothing, v0 untouched): closes an open reader (flag 4), frees the two buffers unless the caller
// brought them (flags 1 / 2), gives the current block st[0x118] back to the allocator (st[0x108](block,
// st[0x10C])), deletes the semaphore (when its id is > 0) and destroys the command queue (its v0).
#include "rwa.h"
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
