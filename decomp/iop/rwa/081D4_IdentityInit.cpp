// rwa 0x81D4 IdentityInit(Identity *id): no GUID, no name, owns nothing. Returns id.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x81D4, IdentityInit)
{
    const uint32_t id = arg(c, 0);
    st32(c, id + identity::owns, 0);
    st32(c, id + identity::name, 0);
    st32(c, id + identity::guid, 0);
    ret(c, id);
}
