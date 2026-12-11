// rwa 0xE304 int BufferRingStart(Ring *ring): adds the ring's filler to a channel (a play ring prefers channel 0, a
// record ring channel 1; the other one is taken when only it is free) and turns the ring on (+4 = 1). Returns 1, or
// 0 when FillerAdd fails.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ChannelIsFree = 0xD4DC, FillerAdd = 0xDDFC;

IOP_DECOMP(rwa, 0xE304, BufferRingStart)
{
    const uint32_t ring = arg(c, 0);
    frame(c, 0x20);
    uint32_t index = ld8(c, ring) == 0 ? 1 : 0;
    const uint32_t other = index == 0 ? 1 : 0;
    if (call(c, mod(c, ChannelIsFree), index) == 0 && call(c, mod(c, ChannelIsFree), other) != 0)
        index = other;
    if (call(c, mod(c, FillerAdd), index, ring + 0x14) != 0)
    {
        st32(c, ring + 4, 1);
        ret(c, 1);
    }
    else
        ret(c, 0);
}
