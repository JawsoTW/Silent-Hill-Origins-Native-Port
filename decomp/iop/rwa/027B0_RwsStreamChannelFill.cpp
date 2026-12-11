// rwa 0x27B0 uint32_t RwsStreamChannelFill(RwsStream *st): how far into its current block the stream's file has got,
// as a 32-bit fraction plus one: for each channel whose file position (st[0x13C][0xC][i]) is past the previous
// channel's, its position within the channel's block size (chan[0x20]) scaled to 2^32; the largest is returned,
// with 1 (nothing into the block) given as -1.
#include "rwa.h"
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
