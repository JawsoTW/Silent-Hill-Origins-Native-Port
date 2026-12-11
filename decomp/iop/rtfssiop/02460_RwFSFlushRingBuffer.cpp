// rtfssiop 0x2460 RwFSFlushRingBuffer(ring): empties a ring buffer: both positions to 0, every slot free.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x2460, RwFSFlushRingBuffer)
{
    const uint32_t r = arg(c, 0);
    st32(c, r + ring::read, 0);
    st32(c, r + ring::write, 0);
    st32(c, r + ring::free, ld32(c, mod(c, g_ringSectors)));
}
