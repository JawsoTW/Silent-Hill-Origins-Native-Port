// rwa 0x8174 IdentityFreeGuid(Identity *id): gives an owned GUID back to g_guidPool (and clears the bit). Returns
// id.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x8174, IdentityFreeGuid)
{
    const uint32_t id = arg(c, 0);
    frame(c, 0x18);
    const uint32_t guid = ld32(c, id + identity::guid);
    if (guid != 0 && (ld32(c, id + identity::owns) & 1) != 0)
    {
        call(c, mod(c, FreeListFree), mod(c, g_guidPool), guid);
        st32(c, id + identity::owns, ld32(c, id + identity::owns) & ~1u);
    }
    ret(c, id);
}
