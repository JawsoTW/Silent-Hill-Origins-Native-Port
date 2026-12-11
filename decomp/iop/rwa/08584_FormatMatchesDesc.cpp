// rwa 0x8584 int FormatMatchesDesc(const FormatDesc *d, const WaveFormat *f): 1 when f has the description's
// channels and bits, a rate within [d->minRate (+8), d->maxRate (+0xC)], its data type and the same flag bit 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x8584, FormatMatchesDesc)
{
    const uint32_t d = arg(c, 0), f = arg(c, 1);
    frame(c, 0x20);
    uint32_t r = ld8(c, f + wfmt::channels) == ld8(c, d + 5);
    if (r)
        r = ld8(c, f + wfmt::bits) == ld8(c, d + 4);
    if (r)
        r = !(ld32(c, f + wfmt::sampleRate) < ld32(c, d + 8));
    if (r)
        r = !(ld32(c, d + 0xC) < ld32(c, f + wfmt::sampleRate));
    if (r)
        r = call(c, mod(c, GuidCompare), ld32(c, f + wfmt::dataType), ld32(c, d)) == 0;
    if (r)
        r = (ld8(c, f + wfmt::flags) & 1) == (ld8(c, d + 0x10) & 1);
    ret(c, r);
}
