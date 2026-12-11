// rtfssiop 0x1DBC _catString(dest, first, last): appends the bytes g_sectorBuffer[first..last] (inclusive) to
// the C string at dest, then ends it with a 0. Nothing is appended when last < first.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x1DBC, catString)
{
    uint32_t dest = arg(c, 0);
    int32_t index = static_cast<int32_t>(arg(c, 1));
    const int32_t last = static_cast<int32_t>(arg(c, 2));
    while (ld8(c, dest) != 0)
        dest++;
    while (index <= last)
    {
        st8(c, dest, ld8(c, mod(c, g_sectorBuffer) + index));
        index++;
        dest++;
    }
    st8(c, dest, 0);
}
