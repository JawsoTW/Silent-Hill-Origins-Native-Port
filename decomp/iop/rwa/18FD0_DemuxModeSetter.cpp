// rwa 0x18FD0 Object *DemuxModeSetter(Object *o, index, const int *mode): the "mode" input: a copy of *mode goes
// to PlayerSetMode(o, 0, &copy). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerSetMode = 0x9A74;

IOP_DECOMP(rwa, 0x18FD0, DemuxModeSetter)
{
    const uint32_t o = arg(c, 0), mode = arg(c, 2);
    const uint32_t fr = frame(c, 0x20);
    st32(c, fr + 0x1C, ld32(c, mode));
    call(c, mod(c, PlayerSetMode), o, 0, fr + 0x1C);
    ret(c, o);
}
