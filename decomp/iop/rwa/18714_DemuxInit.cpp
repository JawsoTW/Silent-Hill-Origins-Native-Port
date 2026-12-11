// rwa 0x18714 Object *DemuxInit(Object *o, parent, const DemuxSettings *s, a3, arg4): the play state (PlayerInit),
// a binding of the stream port (GUID 0x1D9C0) to o's class at o + 0x70, then at p = o + 0x40: the allocator s[0x1C]
// (+0x34), the stream's 0x2C-byte format copy s[8] (+0x38; its +0x14 = channels), n = s[0xC] request slots (+0x64)
// and one allocation (from the allocator, 24n + channels * (20n + 24) bytes; failing returns 0) cut into: request
// flags (+0x6C, n words), requests (+0x70, n), per-channel read indexes (+0x74) and counts (+0x78), per-channel
// blocks (+0x7C, n each, 20 bytes), per-channel done records (+0x80, { DemuxBlockDone, &cookie }) and cookies (+0x84,
// { p, channel }). Each block's +0x10 points at its channel's done record. Then the run-dry flag is cleared and the
// pass starts (PlayerFinished). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerInit = 0x97FC, PlayerFinished = 0x98BC, PortFind = 0x7264, PortConnect = 0x6940;
static constexpr uint32_t DemuxBlockDone = 0x18EB4;

IOP_DECOMP(rwa, 0x18714, DemuxInit)
{
    const uint32_t o = arg(c, 0), parent = arg(c, 1), s = arg(c, 2), a3 = arg(c, 3), arg4 = arg(c, 4);
    frame(c, 0x30);
    const uint32_t p = o + 0x40;
    if (call(c, mod(c, PlayerInit), o, parent, s, a3, arg4) == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t port = call(c, mod(c, PortFind), mod(c, s_streamGuid));
    st32(c, o + 0x70, call(c, mod(c, PortConnect), port, ld32(c, o + 0), 0, 0));
    const uint32_t channels = ld32(c, ld32(c, s + 8) + 0x14);
    st32(c, p + 0x34, ld32(c, s + 0x1C));
    call(c, mod(c, stub::memcpy), p + 0x38, ld32(c, s + 8), 0x2C);
    st32(c, p + 0x64, ld32(c, s + 0xC));
    const uint32_t n = ld32(c, p + 0x64);
    const uint32_t alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 0);
    st32(c, p + 0x6C, call(c, c.v0, 24 * n + channels * (20 * n + 24), ld32(c, alloc + 8)));
    if (ld32(c, p + 0x6C) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, p + 0x70, ld32(c, p + 0x6C) + ld32(c, p + 0x64) * 4);
    st32(c, p + 0x74, ld32(c, p + 0x70) + ld32(c, p + 0x64) * 4);
    st32(c, p + 0x78, ld32(c, p + 0x74) + channels * 4);
    st32(c, p + 0x7C, ld32(c, p + 0x78) + channels * 4);
    st32(c, p + 0x80, ld32(c, p + 0x7C) + ld32(c, p + 0x64) * channels * 20);
    st32(c, p + 0x84, ld32(c, p + 0x80) + channels * 8);
    for (uint32_t i = 0; i < ld32(c, p + 0x64); ++i)
    {
        st32(c, ld32(c, p + 0x70) + i * 4, 0);
        st32(c, ld32(c, p + 0x6C) + i * 4, 0);
    }
    for (uint32_t ch = 0; ch < ld32(c, ld32(c, s + 8) + 0x14); ++ch)
    {
        st32(c, ld32(c, p + 0x74) + ch * 4, 0);
        st32(c, ld32(c, p + 0x78) + ch * 4, 0);
        st32(c, ld32(c, p + 0x84) + ch * 8, p);
        st32(c, ld32(c, p + 0x84) + ch * 8 + 4, ch);
        st32(c, ld32(c, p + 0x80) + ch * 8, mod(c, DemuxBlockDone));
        st32(c, ld32(c, p + 0x80) + ch * 8 + 4, ld32(c, p + 0x84) + ch * 8);
        for (uint32_t j = 0; j < ld32(c, p + 0x64); ++j)
        {
            const uint32_t done = ld32(c, p + 0x80) + ch * 8;
            st32(c, ld32(c, p + 0x7C) + (j + ch * ld32(c, p + 0x64)) * 20 + 0x10, done);
        }
    }
    st32(c, p + 0x68, 0);
    call(c, mod(c, PlayerFinished), o);
    ret(c, o);
}
