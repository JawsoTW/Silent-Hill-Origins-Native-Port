// rwa 0x2C54 void RwsStreamFlush(RwsStream *st): when the stream has started (flag 0x8000), drops everything in
// flight: the command queue is cleared (CommandQueueClear), the reader's pending I/O cancelled (ReaderCancel),
// flags 0x28 cleared; then, under the semaphore with flag 0x2000 set, the blocks being read (flag 8) from
// st[0x150] on are given back as empty. Every ready block is then taken and returned (RwsStreamTakeBlock,
// RwsStreamReturnBlock); with the second buffer in use (flag 0x10000) all read blocks are made empty, and the
// second buffer's current block loses its data. All positions go back to 0 and flag 0x2000 is cleared.
#include "rwa.h"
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
