// rwa 0x809C IdentitySetGuid(Identity *id, const GUID *guid): frees an owned GUID and points at guid (not owned).
// Returns id.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IdentityFreeGuid = 0x8174;

IOP_DECOMP(rwa, 0x809C, IdentitySetGuid)
{
    const uint32_t id = arg(c, 0), guid = arg(c, 1);
    frame(c, 0x20);
    call(c, mod(c, IdentityFreeGuid), id);
    st32(c, id + identity::guid, guid);
    st32(c, id + identity::owns, ld32(c, id + identity::owns) & ~1u);
    ret(c, id);
}
