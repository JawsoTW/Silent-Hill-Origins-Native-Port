// rwa 0x1B6E0 Object *StreamChildAt(Stream *st, const StreamDesc *d, uint32_t index): child index of st's list at
// +0x20 (d[8] children): walked from the front when index is in the first half, else from the back.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1B6E0, StreamChildAt)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1), index = arg(c, 2);
    const uint32_t n = ld32(c, d + 8);
    uint32_t link;
    if (index < n >> 1)
    {
        link = ld32(c, st + 0x20);
        for (uint32_t i = 0; i != index; ++i)
            link = ld32(c, link);
    }
    else
    {
        link = ld32(c, st + 0x24);
        for (uint32_t i = n - 1; i != index; --i)
            link = ld32(c, link + 4);
    }
    ret(c, link - 0x44);
}
