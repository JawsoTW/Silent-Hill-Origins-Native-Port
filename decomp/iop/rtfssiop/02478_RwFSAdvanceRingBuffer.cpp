// rtfssiop 0x2478 RwFSAdvanceRingBuffer(ring, sectors): marks sectors as used up: frees their slots and moves the
// read position on, wrapping once at the ring size.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x2478, RwFSAdvanceRingBuffer)
{
    const uint32_t r = arg(c, 0), sectors = arg(c, 1);
    st32(c, r + ring::free, ld32(c, r + ring::free) + sectors);
    st32(c, r + ring::read, ld32(c, r + ring::read) + sectors);
    const uint32_t size = ld32(c, mod(c, g_ringSectors));
    const uint32_t read = ld32(c, r + ring::read);
    if (read >= size)
        st32(c, r + ring::read, read - size);
}
