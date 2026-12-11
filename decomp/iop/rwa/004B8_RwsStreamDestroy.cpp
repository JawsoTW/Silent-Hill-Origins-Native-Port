// rwa 0x4B8 RwsStreamDestroy(Stream *st): a tail jump to RwsStreamFree.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t RwsStreamFree = 0x3B4;

IOP_DECOMP(rwa, 0x4B8, RwsStreamDestroy)
{
    ret(c, call(c, mod(c, RwsStreamFree), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
