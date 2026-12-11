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
