// rwa 0x99F4 void *PlayerDefaults(a0, PlayerSettings *s): the default settings: both loop counts -1, ?, 1, no
// finish callback, no allocator. Returns a0.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x99F4, PlayerDefaults)
{
    const uint32_t s = arg(c, 1);
    st32(c, s + 0x00, 0xFFFFFFFFu);
    st32(c, s + 0x04, 0xFFFFFFFFu);
    st32(c, s + 0x10, 0);
    st32(c, s + 0x08, 0);
    st32(c, s + 0x0C, 1);
    st32(c, s + 0x14, 0);
    st32(c, s + 0x18, 0);
    ret(c, arg(c, 0));
}
