// rwa 0xE508 int SpuSlotClear(uint32_t slot): queues a 1 KB copy of the play buffer (kept zeroed) into SPU2 slot
// `slot` (3 and up), using that slot's own source (stream::g_slotSources + (slot - 3) * 0x48), at priority 1.
// Returns StreamAdd's 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t StreamAdd = 0xDBC8, g_slotSources = 0x218E8, g_playBuffer = 0x1E6E8;

IOP_DECOMP(rwa, 0xE508, SpuSlotClear)
{
    const uint32_t slot = arg(c, 0);
    const uint32_t src = mod(c, g_slotSources) + (slot - 3) * 0x48;
    for (uint32_t i = 0; i < 2; ++i)
        st32(c, src + stream::sRequests + i * 4, 0);
    st32(c, src + stream::sState, 1);
    st32(c, src + stream::sCut, 0);
    st32(c, src + 0xC, 1);
    st32(c, src + 0x10, ld32(c, mod(c, g_playBuffer)));
    st32(c, src + 0x14, slot >= 7 ? ((slot - 7) << 10) + 0x800 : slot >= 3 ? ((slot - 3) << 10) + 0x4000 : 0x4000);
    st32(c, src + stream::sBytes, 0x400);
    st32(c, src + stream::sStarted + event::kind, event::kNone);
    st32(c, src + stream::sDone + event::kind, event::kNone);
    ret(c, call(c, mod(c, StreamAdd), src, 1, src, arg(c, 3))); // tail call
}
