// rwa 0x81E8 GuidCopy(const GUID *src, GUID *dst, swap): copies the 16 bytes; with swap the three leading fields
// (a 32-bit and two 16-bit words) are byte-swapped on the way (through a stack copy). Returns src.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PutSwapped = 0x5930;

IOP_DECOMP(rwa, 0x81E8, GuidCopy)
{
    const uint32_t src = arg(c, 0), dst = arg(c, 1), swap = arg(c, 2);
    const uint32_t fp = frame(c, 0x38);
    if (swap == 0)
    {
        call(c, mod(c, stub::memcpy), dst, src, 16);
        ret(c, src);
        return;
    }
    const uint32_t cursor = fp + 0x24, temp = fp + 0x28;
    st32(c, cursor, temp);
    call(c, mod(c, PutSwapped), cursor, src, 4);
    call(c, mod(c, PutSwapped), cursor, src + 4, 2);
    call(c, mod(c, PutSwapped), cursor, src + 6, 2);
    call(c, mod(c, stub::memcpy), ld32(c, cursor), src + 8, 8);
    call(c, mod(c, stub::memcpy), dst, temp, 16);
    ret(c, src);
}
