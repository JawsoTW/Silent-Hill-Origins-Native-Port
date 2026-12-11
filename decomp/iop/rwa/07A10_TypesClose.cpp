// rwa 0x7A10 TypesClose(): destroys every Type (with what derives from it), resets g_types and destroys the record
// pool and the five value pools.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ListGetAt = 0x7F30, TypeDestroy = 0x772C, ListInit2 = 0x7DC0, FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x7A10, TypesClose)
{
    frame(c, 0x18);
    st32(c, mod(c, g_typesClosing), 1);
    for (uint32_t t; (t = call(c, mod(c, ListGetAt), mod(c, g_types), 0)) != 0;)
        call(c, mod(c, TypeDestroy), t, 1);
    call(c, mod(c, ListInit2), mod(c, g_types));
    call(c, mod(c, FreeListDestroy), mod(c, g_typePool));
    for (uint32_t i = 5; i != 0; --i)
    {
        c.v0 = mod(c, g_typeValuePools) + 8 * i; // the address the original indexes from (-8) stays in v0
        call(c, mod(c, FreeListDestroy), ld32(c, mod(c, g_typeValuePools) + 8 * (i - 1)));
    }
    st32(c, mod(c, g_typesOpen), 0);
}
