// rwa 0x12E64 SampleSetRate(Object *o, uint32_t rate): keeps the sample rate (o[0x78]); while playing (state 6)
// the pitch is set at once (SamplePitchSet, its v0), otherwise p[0x118] asks for it later (v0 untouched).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SamplePitchSet = 0x11E00;

IOP_DECOMP(rwa, 0x12E64, SampleSetRate)
{
    const uint32_t o = arg(c, 0), rate = arg(c, 1);
    frame(c, 0x18);
    st32(c, o + 0x78, rate);
    if (ld32(c, o + 0x68) == 6)
        ret(c, call(c, mod(c, SamplePitchSet), o, rate, ld32(c, o + 0x68), o + 0x40));
    else
        st32(c, o + 0x40 + 0x118, 1);
}
