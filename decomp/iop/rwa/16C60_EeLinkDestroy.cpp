// rwa 0x16C60 EeLinkDestroy(Object *o): tail call fn_1AC40(o + 0x30, o + 0x1E30); returns its result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t LinkClose = 0x1AC40;

IOP_DECOMP(rwa, 0x16C60, EeLinkDestroy)
{
    const uint32_t o = arg(c, 0);
    call(c, mod(c, LinkClose), o + 0x30, o + 0x30 + 0x1E00);
}
