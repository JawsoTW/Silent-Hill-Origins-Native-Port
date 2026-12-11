// rwa 0x8114 IdentityFreeName(Identity *id): frees the name if it is owned (and clears the bit). Returns id.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x8114, IdentityFreeName)
{
    const uint32_t id = arg(c, 0);
    frame(c, 0x18);
    const uint32_t name = ld32(c, id + identity::name);
    if (name != 0 && (ld32(c, id + identity::owns) & 2) != 0)
    {
        call(c, mod(c, MemFree), name);
        st32(c, id + identity::owns, ld32(c, id + identity::owns) & ~2u);
    }
    ret(c, id);
}
