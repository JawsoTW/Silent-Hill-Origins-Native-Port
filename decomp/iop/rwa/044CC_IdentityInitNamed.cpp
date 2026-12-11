// rwa 0x44CC Identity *IdentityInitNamed(Identity *id, const Guid *guid, const char *name): sets the name, then
// the GUID. Returns id.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IdentitySetName = 0x8054, IdentitySetGuid = 0x809C;

IOP_DECOMP(rwa, 0x44CC, IdentityInitNamed)
{
    const uint32_t id = arg(c, 0), guid = arg(c, 1), name = arg(c, 2);
    frame(c, 0x20);
    call(c, mod(c, IdentitySetName), id, name);
    call(c, mod(c, IdentitySetGuid), id, guid);
    ret(c, id);
}
