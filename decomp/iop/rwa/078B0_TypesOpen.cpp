// rwa 0x78B0 int TypesOpen(): empties g_types, makes the five value pools (in place, 8 values per block),
// the Type record pool, and registers the 14 built-in types. Returns 1, or 0 with everything destroyed again.
// Quirk kept: when a value pool can't be made, the ones before it are destroyed and the loop starts over at the
// second pool, so the first is never made again.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ListInit = 0x7DAC, FreeListCreate = 0x3650, FreeListDestroy = 0x38B0,
                          RegisterBuiltinTypes = 0x7D84;

IOP_DECOMP(rwa, 0x78B0, TypesOpen)
{
    frame(c, 0x28);
    call(c, mod(c, ListInit), mod(c, g_types));
    const uint32_t pools = mod(c, g_typeValuePools);
    uint32_t i;
    for (i = 0; i < 5; ++i)
    {
        const uint32_t pool = pools + 8 * i;
        if (call(c, mod(c, FreeListCreate), ld32(c, pool + 4), 8, 0x40, 0, ld32(c, pool), 0x40803) == 0)
        {
            for (; i != 0; --i)
                call(c, mod(c, FreeListDestroy), ld32(c, pools + 8 * (i - 1)));
        }
    }
    st32(c, mod(c, g_typesClosing), 0);
    st32(c, mod(c, g_typesOpen), 1);
    if (call(c, mod(c, FreeListCreate), 0x28, 0x10, 0x40, 0, mod(c, g_typePool), 0x40803) != 0)
    {
        if (call(c, mod(c, RegisterBuiltinTypes)) == 1)
        {
            ret(c, 1);
            return;
        }
        call(c, mod(c, FreeListDestroy), mod(c, g_typePool));
    }
    for (; i != 0; --i)
        call(c, mod(c, FreeListDestroy), ld32(c, pools + 8 * (i - 1)));
    st32(c, mod(c, g_typesOpen), 0);
    ret(c, 0);
}
