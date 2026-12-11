// rwa 0x1601C int AdmaQueueRequest(Object *o): asks the source for its next request (CallbackCall on the binding
// at o + 0x50) and stores it at the write index p[0xAC] of the word table; when there was one, the queued count
// p[0xB8] and the write index (wrapping at p[0x84]) go up and it returns 1, else 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t CallbackCall = 0x9BF0;

IOP_DECOMP(rwa, 0x1601C, AdmaQueueRequest)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x20);
    const uint32_t p = o + 0x40;
    const uint32_t r = call(c, mod(c, CallbackCall), o + 0x50);
    st32(c, ld32(c, p + 0x94) + ld32(c, p + 0xAC) * 4, r);
    if (ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xAC) * 4) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, p + 0xB8, ld32(c, p + 0xB8) + 1);
    st32(c, p + 0xAC, ld32(c, p + 0xAC) + 1);
    if (ld32(c, p + 0xAC) == ld32(c, p + 0x84))
        st32(c, p + 0xAC, 0);
    ret(c, 1);
}
