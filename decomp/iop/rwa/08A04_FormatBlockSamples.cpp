// rwa 0x8A04 uint32_t FormatBlockSamples(const WaveFormat *f): the samples in one block of the format's data
// type: PCM 1, then 0x1C, 1, 0x600, 0xE for four fixed types; the ADPCM-like types 0x40 in mono, else the mono
// count over the number of mono blocks in one block; the MPEG-like types 0x480. Quirk kept: the last test is
// inverted, so the third MPEG-like type gives 0 and every unknown type 0x180.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C, FormatBlockSize = 0x836C;

IOP_DECOMP(rwa, 0x8A04, FormatBlockSamples)
{
    const uint32_t f = arg(c, 0);
    const uint32_t fr = frame(c, 0x38);
    auto is = [&](uint32_t guid) { return call(c, mod(c, GuidCompare), ld32(c, f + wfmt::dataType), mod(c, guid)) == 0; };
    if (is(s_guidPcm))
        ret(c, 1);
    else if (is(s_guid16))
        ret(c, 0x1C);
    else if (is(s_guid4))
        ret(c, 1);
    else if (is(s_guid600))
        ret(c, 0x600);
    else if (is(s_guid8))
        ret(c, 0xE);
    else if (is(s_guidAdpcmA) || is(s_guidAdpcmB))
    {
        if (ld8(c, f + wfmt::channels) == 1)
        {
            ret(c, 0x40);
            return;
        }
        const uint32_t mono = fr + 0x1C;
        call(c, mod(c, stub::memcpy), mono, f, 0x1C);
        st8(c, mono + wfmt::channels, 1);
        const uint32_t monoBlock = call(c, mod(c, FormatBlockSize), mono);
        const uint32_t blocks = divu(monoBlock, call(c, mod(c, FormatBlockSize), f));
        ret(c, divu(call(c, mod(c, 0x8A04), mono), blocks));
    }
    else if (is(s_guidMpeg) || is(s_guidMpeg2))
        ret(c, 0x480);
    else if (is(s_guidMpeg3))
        ret(c, 0);
    else
        ret(c, 0x180);
}
