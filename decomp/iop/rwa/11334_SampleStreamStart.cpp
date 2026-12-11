// rwa 0x11334 int SampleStreamStart(Obj *o): starts streaming the next sample block of an object (fields from
// s = o + 0x40). Takes the block from the object's callback (CallbackCall on o + 0x50, kept at s+0x98; 0 means none:
// returns 0), picks the position to come back to (s+0x114: the current slot s+0xF8 when the block's flag bit 3 is
// set, else s+0x88), copies the block's 16-byte header into the slot table (s+0xAC + slot * 16), and fills the
// stream source at s+0xB0: IOP data from the block, SPU2 address s+0x68 + slot * s+0x90, its size, done event
// SampleStreamDone(s). The loop-end flag (bit 0 of byte -0xF) is set at the end of each of the s+0x8C pieces of
// s+0x94 bytes. Queued at priority 1. Returns 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t CallbackCall = 0x9BF0, StreamAdd = 0xDBC8, SampleStreamDone = 0x115EC;

IOP_DECOMP(rwa, 0x11334, SampleStreamStart)
{
    const uint32_t o = arg(c, 0), s = o + 0x40;
    frame(c, 0x18);
    st32(c, s + 0x98, call(c, mod(c, CallbackCall), o + 0x50));
    if (ld32(c, s + 0x98) == 0)
        return ret(c, 0);
    const uint32_t block = ld32(c, s + 0x98);
    st32(c, s + 0x114, (ld32(c, block) & 8) ? ld32(c, s + 0xF8) : ld32(c, s + 0x88));
    call(c, mod(c, stub::memcpy), ld32(c, s + 0xAC) + (ld32(c, s + 0xF8) << 4), ld32(c, ld32(c, s + 0x98) + 0xC), 0x10);
    const uint32_t src = s + 0xB0;
    for (uint32_t k = 0; k < 2; ++k)
        st32(c, src + stream::sRequests + k * 4, 0);
    st32(c, src + stream::sState, 1);
    st32(c, src + stream::sStarted + event::kind, event::kNone);
    st32(c, src + stream::sStarted + event::fn, 0);
    st32(c, src + stream::sStarted + event::arg, 0);
    st32(c, src + stream::sDone + event::kind, event::kCall);
    st32(c, src + stream::sDone + event::fn, mod(c, SampleStreamDone));
    st32(c, src + stream::sDone + event::arg, s);
    st32(c, src + 0xC, 1);
    st32(c, src + 0x10, ld32(c, ld32(c, s + 0x98) + 4));
    st32(c, src + stream::sCut, 0);
    st32(c, src + 0x14, ld32(c, s + 0x68) + ld32(c, s + 0xF8) * ld32(c, s + 0x90));
    st32(c, src + stream::sBytes, ld32(c, ld32(c, s + 0x98) + 8));
    for (uint32_t k = 0; k < ld32(c, s + 0x8C); ++k)
    {
        const uint32_t end = ld32(c, ld32(c, s + 0x98) + 4) + ld32(c, s + 0x94) * (k + 1);
        st8(c, end - 0xF, ld8(c, end - 0xF) | 1);
    }
    call(c, mod(c, StreamAdd), src, 1);
    ret(c, 1);
}
