// rwa 0x8054 IdentitySetName(Identity *id, const char *name): frees an owned name and points at name (not owned).
// Returns id.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IdentityFreeName = 0x8114;

IOP_DECOMP(rwa, 0x8054, IdentitySetName)
{
    const uint32_t id = arg(c, 0), name = arg(c, 1);
    frame(c, 0x20);
    call(c, mod(c, IdentityFreeName), id);
    st32(c, id + identity::name, name);
    st32(c, id + identity::owns, ld32(c, id + identity::owns) & ~2u);
    ret(c, id);
}
