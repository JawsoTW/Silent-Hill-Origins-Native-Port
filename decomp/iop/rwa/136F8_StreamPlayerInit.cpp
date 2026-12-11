// rwa 0x136F8 Object *StreamPlayerInit(Object *o, parent, const StreamPlayerSettings *s, a3, arg4): the stream
// player class's init. Builds RwsStreamCreate settings on the stack from s[0x1C..0x54] (the same words, in the same
// order) with the start callback StreamPlayerStarted and o as its argument; makes an empty block ring at o+0x210;
// takes o off the list it is on (link at +0x14); then the play state (PlayerInit), the stream at o+0x74
// (RwsStreamCreate) and a binding of the port with GUID 0x1D7D0 to o's class (s[0x14], s[0x18]) at o+0x70.
// Returns o, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t RingInit = 0x9D44, PlayerInit = 0x97FC, RwsStreamCreate = 0x6C, PortFind = 0x7264,
                          PortConnect = 0x6940, StreamPlayerStarted = 0x13910;
static constexpr uint32_t s_streamPortGuid = 0x1D7D0;

IOP_DECOMP(rwa, 0x136F8, StreamPlayerInit)
{
    const uint32_t o = arg(c, 0), parent = arg(c, 1), s = arg(c, 2), a3 = arg(c, 3), arg4 = arg(c, 4);
    const uint32_t f = frame(c, 0x78);
    const uint32_t b = f + 0x34; // the RwsStreamCreate settings
    static const uint8_t order[][2] = {{0x00, 0x1C}, {0x18, 0x34}, {0x1C, 0x38}, {0x08, 0x24}, {0x10, 0x2C},
                                       {0x14, 0x30}, {0x0C, 0x28}, {0x04, 0x20}, {0x38, 0x54}, {0x34, 0x50},
                                       {0x30, 0x4C}, {0x20, 0x3C}};
    for (const auto &w : order)
        st32(c, b + w[0], ld32(c, s + w[1]));
    st32(c, b + 0x3C, mod(c, StreamPlayerStarted));
    st32(c, b + 0x40, o);
    st32(c, b + 0x24, ld32(c, s + 0x40));
    st32(c, b + 0x2C, ld32(c, s + 0x48));
    st32(c, b + 0x28, ld32(c, s + 0x44));
    call(c, mod(c, RingInit), o + 0x210, 0, 0);
    if (ld32(c, o + 0x14) != 0)
    {
        st32(c, ld32(c, o + 0x18), ld32(c, o + 0x14));
        st32(c, ld32(c, o + 0x14) + 4, ld32(c, o + 0x18));
        st32(c, o + 0x18, 0);
        st32(c, o + 0x14, 0);
    }
    if (call(c, mod(c, PlayerInit), o, parent, s, a3, arg4) == 0 || call(c, mod(c, RwsStreamCreate), o + 0x74, b) == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t port = call(c, mod(c, PortFind), mod(c, s_streamPortGuid));
    st32(c, o + 0x70, call(c, mod(c, PortConnect), port, ld32(c, o + 0), ld32(c, s + 0x14), ld32(c, s + 0x18)));
    ret(c, o);
}
