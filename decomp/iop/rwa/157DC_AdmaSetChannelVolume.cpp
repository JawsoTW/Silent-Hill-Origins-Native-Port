// rwa 0x157DC AdmaSetChannelVolume(Object *o, const int v[3]): stores v[2] as entry v[1] of channel v[0] in the
// volume table o[0x7C] (4 words per channel), then sets the core's input volume for that side (odd channel: BVOLR,
// even: BVOLL) to the channel's dry level (entry v[1] & 1) or, with none, its wet level (entry + 2), as
// level / 512 - 1 (0 stays 0), and its MMIX sound data input bits (odd: dry 0x40 / wet 0x10, even: 0x80 / 0x20)
// from which of the two levels are set. v0 is the last sceSdSetParam's result.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x157DC, AdmaSetChannelVolume)
{
    const uint32_t o = arg(c, 0), v = arg(c, 1);
    frame(c, 0x30);
    const uint32_t channel = ld32(c, v + 0), entry = ld32(c, v + 4), value = ld32(c, v + 8);
    st32(c, ld32(c, o + 0x7C) + (channel * 4 + entry) * 4, value);
    const uint32_t at = ld32(c, o + 0x7C) + (channel * 4 + (entry & 1)) * 4;
    const uint32_t dry = ld32(c, at), wet = ld32(c, at + 8);
    const bool hasDry = dry != 0, hasWet = wet != 0;
    const uint32_t level = hasDry ? dry : wet;
    uint32_t volume = level >> 9;
    if (volume != 0)
        volume -= 1;
    const uint32_t core = ld32(c, o + 0x40 + 0x40);
    const uint32_t mmixParam = core | 0x800;
    uint32_t mmix = call(c, mod(c, stub::sceSdGetParam), mmixParam & 0xFFFF) & 0xFFFF;
    if (channel & 1)
    {
        mmix = (mmix & 0xFFAF) | (hasWet ? 0x10 : 0) | (hasDry ? 0x40 : 0);
        call(c, mod(c, stub::sceSdSetParam), (core | 0x1080) & 0xFFFF, volume & 0xFFFF);
    }
    else
    {
        mmix = (mmix & 0xFF5F) | (hasWet ? 0x20 : 0) | (hasDry ? 0x80 : 0);
        call(c, mod(c, stub::sceSdSetParam), (core | 0xF80) & 0xFFFF, volume & 0xFFFF);
    }
    call(c, mod(c, stub::sceSdSetParam), mmixParam & 0xFFFF, mmix);
}
