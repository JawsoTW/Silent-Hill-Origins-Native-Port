// rwa 0x1EE0 uint32_t RwsStreamTakeBlock(RwsStream *st, Block **block): under the stream's semaphore, hands out the
// next filled block for playing: from the second buffer (position st[0x178], blocks st[0x16C], data st[0x168])
// while it is in use (flag 0x10000), else from the read buffer (position st[0x158], blocks st[0x148], data
// st[0x144]). A block is ready when it holds data (state 2) and, unless flag 0x2000 is set, is not already taken
// (state 4). The block is marked taken, the position moves on (the read buffer's carries the fill position
// st[0x15C] with it when they were equal), st[0xFC] counts one less, and the data address is returned; 0 when
// nothing is ready.
#include "rwa.h"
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
