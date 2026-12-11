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
