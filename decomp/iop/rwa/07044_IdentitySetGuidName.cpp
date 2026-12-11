// rwa 0x7044 Identity *IdentitySetGuidName(Identity *id, const Guid *guid, const char *name): sets the GUID,
// then the name. Returns id.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IdentitySetGuid = 0x809C, IdentitySetName = 0x8054;

IOP_DECOMP(rwa, 0x7044, IdentitySetGuidName)
{
    const uint32_t id = arg(c, 0), guid = arg(c, 1), name = arg(c, 2);
    frame(c, 0x20);
    call(c, mod(c, IdentitySetGuid), id, guid);
    call(c, mod(c, IdentitySetName), id, name);
    ret(c, id);
}
