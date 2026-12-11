// rwa 0x18BA8 Block *DemuxNextBlock(Object *o, uint32_t ch): the next block of channel ch, or 0. Not in state 3:
// the channel's read index i (p[0x74][ch]) picks a request slot; an empty slot is filled from the source
// (CallbackCall on o + 0x50; none: the stream ran dry, p[0x68] = 1, returns 0) and marked unread by every channel
// (flags -1). When channel ch hasn't read slot i yet (flag bit ch) the block (p[0x7C], (ch * n + i) * 20) gets the
// request's header word, its +0xC, the channel's format word (+0x20 of its 40-byte entry at p[0x50]) and data
// address (that entry's +0x24 + the request's data), and the index moves on (wrapping at n). Returns the block.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t CallbackCall = 0x9BF0;

IOP_DECOMP(rwa, 0x18BA8, DemuxNextBlock)
{
    const uint32_t o = arg(c, 0), ch = arg(c, 1);
    frame(c, 0x20);
    const uint32_t p = o + 0x40;
    if (ld32(c, o + 0x68) == 3)
    {
        ret(c, 0);
        return;
    }
    const uint32_t index = ld32(c, p + 0x74) + ch * 4;
    if (ld32(c, ld32(c, p + 0x70) + ld32(c, index) * 4) == 0)
    {
        const uint32_t r = call(c, mod(c, CallbackCall), o + 0x50);
        st32(c, ld32(c, p + 0x70) + ld32(c, index) * 4, r);
        const uint32_t i = ld32(c, index);
        if (ld32(c, ld32(c, p + 0x70) + i * 4) == 0)
        {
            st32(c, p + 0x68, 1);
            ret(c, 0);
            return;
        }
        st32(c, ld32(c, p + 0x6C) + i * 4, 0xFFFFFFFFu);
        st32(c, p + 0x68, 0);
    }
    const uint32_t i = ld32(c, index);
    if (((1u << (ch & 31)) & ld32(c, ld32(c, p + 0x6C) + i * 4)) == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t entry = ch * 40;
    const uint32_t b = ld32(c, p + 0x7C) + (i + ch * ld32(c, p + 0x64)) * 20;
    st32(c, b + 0, ld32(c, ld32(c, ld32(c, p + 0x70) + i * 4)));
    st32(c, b + 0xC, ld32(c, ld32(c, ld32(c, p + 0x70) + ld32(c, index) * 4) + 0xC));
    st32(c, b + 8, ld32(c, entry + ld32(c, p + 0x50) + 0x20));
    {
        const uint32_t fmt = entry + ld32(c, p + 0x50);
        const uint32_t r = ld32(c, ld32(c, p + 0x70) + ld32(c, index) * 4);
        st32(c, b + 4, ld32(c, fmt + 0x24) + ld32(c, r + 4));
    }
    st32(c, index, ld32(c, index) + 1);
    if (ld32(c, index) >= ld32(c, p + 0x64))
        st32(c, index, 0);
    ret(c, b);
}
