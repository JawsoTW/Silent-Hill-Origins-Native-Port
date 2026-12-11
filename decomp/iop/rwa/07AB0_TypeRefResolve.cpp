// rwa 0x7AB0 TypeRef *TypeRefResolve(TypeRef *r { void *typeOrGuid; int isGuid; }): turns a GUID reference into
// the registered Type. Returns r, or 0 when no Type has that GUID.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ListFindByGuid = 0x7E70;

IOP_DECOMP(rwa, 0x7AB0, TypeRefResolve)
{
    const uint32_t r = arg(c, 0);
    frame(c, 0x18);
    if (ld32(c, r + 4) == 1)
    {
        const uint32_t t = call(c, mod(c, ListFindByGuid), mod(c, g_types), ld32(c, r));
        if (t == 0)
        {
            ret(c, 0);
            return;
        }
        st32(c, r, t);
        st32(c, r + 4, 0);
    }
    ret(c, r);
}
