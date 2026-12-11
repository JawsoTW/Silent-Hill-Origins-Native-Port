// rwa 0x13CB4 StreamPlayerBlockDone(RingEntry *e, Object *o): a block of the ring finished playing. When the entry
// is marked as the stream's last (flag 8) the mark is taken off and the player is set to mode 1 (stop,
// PlayerSetMode). Then the stream frees the block's data (fn_21D8 with e[4]) and the entry leaves the ring
// (RingPop, its v0).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerSetMode = 0x9A74, StreamBlockFree = 0x21D8, RingPop = 0x9DC4;

IOP_DECOMP(rwa, 0x13CB4, StreamPlayerBlockDone)
{
    const uint32_t e = arg(c, 0), o = arg(c, 1);
    const uint32_t f = frame(c, 0x28);
    if (ld32(c, e) & 8)
    {
        st32(c, e, ld32(c, e) & ~8u);
        st32(c, f + 0x24, 1);
        call(c, mod(c, PlayerSetMode), o, 0, f + 0x24);
    }
    call(c, mod(c, StreamBlockFree), o + 0x74, ld32(c, e + 4));
    ret(c, call(c, mod(c, RingPop), o + 0x210, e));
}
