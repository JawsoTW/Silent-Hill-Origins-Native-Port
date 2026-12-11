// rwa 0x1D558 StreamPosReset(StreamPos *p): p = { 0, 1, 0, 0, 0x10000, 0 }. v0 is left as it was.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1D558, StreamPosReset)
{
    const uint32_t p = arg(c, 0);
    st32(c, p + 0, 0);
    st32(c, p + 4, 1);
    st32(c, p + 8, 0);
    st32(c, p + 0xC, 0);
    st32(c, p + 0x10, 0x10000);
    st32(c, p + 0x14, 0);
}
