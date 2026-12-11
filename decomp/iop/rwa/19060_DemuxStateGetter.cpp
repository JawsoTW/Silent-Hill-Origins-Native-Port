// rwa 0x19060 Object *DemuxStateGetter(Object *o, index, int *out): *out = the play state (PlayerGetState).
// Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerGetState = 0x9A38;

IOP_DECOMP(rwa, 0x19060, DemuxStateGetter)
{
    const uint32_t o = arg(c, 0), a1 = arg(c, 1), out = arg(c, 2);
    frame(c, 0x20);
    st32(c, out, call(c, mod(c, PlayerGetState), o, a1, out));
    ret(c, o);
}
