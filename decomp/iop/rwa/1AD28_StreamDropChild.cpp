// rwa 0x1AD28 StreamDropChild(Object *x, Stream *st): takes x off the list it is on (link at +0x44 / +0x48) and
// destroys it (a tail call to ObjectDestroy(x, st[0x54], st[0x58])).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ObjectDestroy = 0x6318;

IOP_DECOMP(rwa, 0x1AD28, StreamDropChild)
{
    const uint32_t x = arg(c, 0), st = arg(c, 1);
    st32(c, ld32(c, x + 0x48), ld32(c, x + 0x44));
    st32(c, ld32(c, x + 0x44) + 4, ld32(c, x + 0x48));
    call(c, mod(c, ObjectDestroy), x, ld32(c, st + 0x54), ld32(c, st + 0x58));
}
