// rwa 0x1321C Object *SampleCmdSetRate(Object *o, a1, const uint32_t *rate): the "set rate" port entry. Keeps the
// rate (o[0x78]); while playing (state 6) the pitch is set at once, otherwise p[0x118] asks for it later.
// Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SamplePitchSet = 0x11E00;

IOP_DECOMP(rwa, 0x1321C, SampleCmdSetRate)
{
    const uint32_t o = arg(c, 0), rate = ld32(c, arg(c, 2));
    frame(c, 0x18);
    st32(c, o + 0x78, rate);
    if (ld32(c, o + 0x68) == 6)
        call(c, mod(c, SamplePitchSet), o, rate, o + 0x40, arg(c, 3));
    else
        st32(c, o + 0x40 + 0x118, 1);
    ret(c, o);
}
