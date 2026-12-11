// rtfssiop 0x1D5C _TOCRead(count, sector, buffer): reads count sectors from the disc into buffer, asking again
// until sceCdRead accepts the request, then waits for it to finish. Returns sceCdSync's result.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x1D5C, TOCRead)
{
    const uint32_t count = arg(c, 0), sector = arg(c, 1), buffer = arg(c, 2);
    frame(c, 0x20);
    const uint32_t readMode = mod(c, 0x40A8); // sceCdRMode in .data
    while (call(c, mod(c, stub::sceCdRead), sector, count, buffer, readMode) == 0)
    {
    }
    ret(c, call(c, mod(c, stub::sceCdSync), 0));
}
