// rwa 0x132B0 Object *SampleCmdGetPosition(Object *o, a1, uint32_t **out): the "position" port entry. While
// playing (state 6) the played position is updated first (SampleLoopPosition); *out = &p[0x9C]. Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SampleLoopPosition = 0x11920;

IOP_DECOMP(rwa, 0x132B0, SampleCmdGetPosition)
{
    const uint32_t o = arg(c, 0), out = arg(c, 2), p = o + 0x40;
    frame(c, 0x20);
    if (ld32(c, o + 0x68) == 6)
        call(c, mod(c, SampleLoopPosition), o, arg(c, 1), out, arg(c, 3));
    st32(c, out, p + 0x9C);
    ret(c, o);
}
