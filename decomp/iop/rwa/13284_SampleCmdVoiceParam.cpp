// rwa 0x13284 Object *SampleCmdVoiceParam(Object *o, a1, const VoiceParam *v): the "voice level" port entry:
// SampleVoiceParam(o, v). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SampleVoiceParam = 0x12EA8;

IOP_DECOMP(rwa, 0x13284, SampleCmdVoiceParam)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, SampleVoiceParam), o, arg(c, 2), arg(c, 2), arg(c, 3));
    ret(c, o);
}
