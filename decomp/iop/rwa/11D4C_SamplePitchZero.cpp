// rwa 0x11D4C void SamplePitchZero(Obj *o): SamplePitchSet(o, 0), which pauses the voices (tail call).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SamplePitchSet = 0x11E00;

IOP_DECOMP(rwa, 0x11D4C, SamplePitchZero)
{
    ret(c, call(c, mod(c, SamplePitchSet), arg(c, 0), 0, arg(c, 2), arg(c, 3)));
}
