// rwa 0x97FC Object *PlayerInit(Object *o, parent, const PlayerSettings *s): sets up the play state shared by
// the stream players (in o's data block): loop counts from s (+4 and +0, negative meaning 1), counters zeroed,
// mode 1, state 2, the finish callback (s+0x10), and a binding (PortConnect with s's allocator, +0x14/+0x18) of
// the player port (GUID at 0x1D9C0) to o's class. Returns o. (Names here are ours: what the callers do with it.)
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PortFind = 0x7264, PortConnect = 0x6940;
static constexpr uint32_t s_playerPortGuid = 0x1D9C0;

IOP_DECOMP(rwa, 0x97FC, PlayerInit)
{
    const uint32_t o = arg(c, 0), s = arg(c, 2);
    frame(c, 0x20);
    const uint32_t d = ld32(c, o + rwobj::data);
    st32(c, d + 0x1C, static_cast<int32_t>(ld32(c, s + 4)) < 0 ? 1 : ld32(c, s + 4));
    st32(c, d + 0x0C, static_cast<int32_t>(ld32(c, s + 0)) < 0 ? 1 : ld32(c, s + 0));
    st32(c, d + 0x10, 0);
    st32(c, d + 0x14, 0);
    st32(c, d + 0x18, 0);
    st32(c, d + 0x24, 0);
    st32(c, d + 0x2C, ld32(c, s + 0x10));
    st32(c, d + 0x20, 1);
    st32(c, d + 0x28, 2);
    const uint32_t port = call(c, mod(c, PortFind), mod(c, s_playerPortGuid));
    st32(c, d, call(c, mod(c, PortConnect), port, ld32(c, o + rwobj::cls), ld32(c, s + 0x14), ld32(c, s + 0x18)));
    ret(c, o);
}
