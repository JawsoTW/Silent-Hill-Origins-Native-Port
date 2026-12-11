// rwa 0x84E0 FormatFromDesc(const FormatDesc *d, WaveFormat *f, int clear): copies a format description's data
// type, bits, channels and flag bits 1 and 4 into f (zeroing f first when clear). Returns nothing.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x84E0, FormatFromDesc)
{
    const uint32_t d = arg(c, 0), f = arg(c, 1);
    if (arg(c, 2) != 0)
    {
        st32(c, f + 0x0, 0);
        st32(c, f + 0x4, 0);
        st32(c, f + 0x8, 0);
        st8(c, f + 0xC, 0);
        st8(c, f + 0xD, 0);
        st8(c, f + 0x18, 0);
        st8(c, f + 0x19, 0);
        st32(c, f + 0x10, 0);
        st32(c, f + 0x14, 0);
    }
    st8(c, f + wfmt::bits, ld8(c, d + 4));
    st32(c, f + wfmt::dataType, ld32(c, d));
    st8(c, f + wfmt::channels, ld8(c, d + 5));
    st8(c, f + wfmt::flags, 0);
    if (ld8(c, d + 0x10) & 1)
        st8(c, f + wfmt::flags, ld8(c, f + wfmt::flags) | 1);
    if (ld8(c, d + 0x10) & 4)
        st8(c, f + wfmt::flags, ld8(c, f + wfmt::flags) | 4);
}
