// rwa 0x80E4 IdentityRelease(Identity *id): frees whatever GUID and name it owns. Returns id.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IdentityFreeName = 0x8114, IdentityFreeGuid = 0x8174;

IOP_DECOMP(rwa, 0x80E4, IdentityRelease)
{
    const uint32_t id = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, IdentityFreeGuid), id);
    call(c, mod(c, IdentityFreeName), id);
    ret(c, id);
}
