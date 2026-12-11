// rwa 0x15CC8 AdmaHold(Object *o): sets p[0x248] bit 0x200 (the stream is held). v0 untouched.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x15CC8, AdmaHold)
{
    const uint32_t o = arg(c, 0);
    st32(c, o + 0x288, ld32(c, o + 0x288) | 0x200);
}
