// rwa 0x11D54 void SamplePitchRestore(Obj *o): SamplePitchSet(o, o's sample rate at o+0x78) (tail call).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SamplePitchSet = 0x11E00;

IOP_DECOMP(rwa, 0x11D54, SamplePitchRestore)
{
    const uint32_t o = arg(c, 0);
    ret(c, call(c, mod(c, SamplePitchSet), o, ld32(c, o + 0x78), arg(c, 2), arg(c, 3)));
}
