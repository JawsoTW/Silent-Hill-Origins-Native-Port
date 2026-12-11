// rwa 0x15AF8 Object *AdmaVolumeSetter(Object *o, index, const int v[3]): AdmaSetChannelVolume(o, v). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t AdmaSetChannelVolume = 0x157DC;

IOP_DECOMP(rwa, 0x15AF8, AdmaVolumeSetter)
{
    const uint32_t o = arg(c, 0), v = arg(c, 2);
    frame(c, 0x18);
    call(c, mod(c, AdmaSetChannelVolume), o, v);
    ret(c, o);
}
