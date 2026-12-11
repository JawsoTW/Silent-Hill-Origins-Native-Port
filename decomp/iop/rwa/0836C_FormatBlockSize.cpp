// rwa 0x836C uint32_t FormatBlockSize(const WaveFormat *f): the bytes in one block of the format's data type:
// PCM bits/8; fixed 16, 4 or 8 for three types; for the two ADPCM-like types 0x24 in mono, else 4; for the
// MPEG-like type 144 * samples-per-frame (ext word, default 0x1F400) / rate (default 48000); 0 for anything else.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x836C, FormatBlockSize)
{
    const uint32_t f = arg(c, 0);
    frame(c, 0x18);
    auto is = [&](uint32_t guid) { return call(c, mod(c, GuidCompare), ld32(c, f + wfmt::dataType), mod(c, guid)) == 0; };
    if (is(s_guidPcm))
        ret(c, ld8(c, f + wfmt::bits) >> 3);
    else if (is(s_guid16))
        ret(c, 16);
    else if (is(s_guid4))
        ret(c, 4);
    else if (is(s_guid8))
        ret(c, 8);
    else if (is(s_guidAdpcmA) || is(s_guidAdpcmB))
        ret(c, ld8(c, f + wfmt::channels) == 1 ? 0x24 : 4);
    else if (is(s_guidMpeg))
    {
        const uint32_t ext = ld32(c, f + wfmt::ext);
        const uint32_t frameSamples = ext != 0 ? ld32(c, ext) : 0x1F400;
        const uint32_t rate = ld32(c, f + wfmt::sampleRate) != 0 ? ld32(c, f + wfmt::sampleRate) : 48000;
        ret(c, divu(frameSamples * 144, rate));
    }
    else
        ret(c, 0);
}
