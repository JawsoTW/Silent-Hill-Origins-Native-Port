// rwa 0x7F9C GuidCompare(const GUID *a, const GUID *b): 0 when they are the same pointer or the 16 bytes match,
// else memcmp's result.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x7F9C, GuidCompare)
{
    const uint32_t a = arg(c, 0), b = arg(c, 1);
    frame(c, 0x18);
    if (a == b)
    {
        ret(c, 0);
        return;
    }
    ret(c, call(c, mod(c, stub::memcmp), a, b, 16));
}
