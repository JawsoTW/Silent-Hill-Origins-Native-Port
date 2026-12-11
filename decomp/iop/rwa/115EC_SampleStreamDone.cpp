// rwa 0x115EC SampleStreamDone(a0, a1, State *s): the done event of a sample stream: a stream that was moving
// (s+0x108 is 1) is now through (2). Leaf, v0 untouched.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x115EC, SampleStreamDone)
{
    const uint32_t s = arg(c, 2);
    if (ld32(c, s + 0x108) == 1)
        st32(c, s + 0x108, 2);
}
