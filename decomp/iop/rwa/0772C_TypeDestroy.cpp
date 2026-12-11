// rwa 0x772C TypeDestroy(Type *t, int recursive): with recursive 1, first destroys every Type derived from t
// (ListFindById finds them by their parent at +0x18). Then the record is freed (unless the caller's), taken out of
// g_types, its Identity released and its values freed (unless the caller's). Quirks kept: with recursive not 1
// and a derived Type present it spins for ever; the record goes back to the pool before it is unlinked.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ListFindById = 0x7EEC, FreeListFree = 0x3B40, ListRemove = 0x7E18,
                          IdentityRelease = 0x80E4, FormatAlignment = 0x52D4;

static void valueFree(Ctx &c, uint32_t t, uint32_t value)
{
    const uint32_t size = call(c, mod(c, FormatAlignment), static_cast<uint32_t>(lds16(c, t + type::format)));
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t pool = mod(c, g_typeValuePools) + 8 * i;
        if (size == ld32(c, pool + 4))
        {
            call(c, mod(c, FreeListFree), ld32(c, pool), value);
            return;
        }
    }
}

IOP_DECOMP(rwa, 0x772C, TypeDestroy)
{
    const uint32_t t = arg(c, 0), recursive = arg(c, 1);
    frame(c, 0x20);
    for (;;)
    {
        const uint32_t derived = call(c, mod(c, ListFindById), mod(c, g_types), t);
        if (derived == 0)
            break;
        if (recursive == 1)
            call(c, mod(c, 0x772C), derived, recursive);
    }
    if ((ld32(c, t + type::flags) & 1) == 0)
        call(c, mod(c, FreeListFree), mod(c, g_typePool), t);
    call(c, mod(c, ListRemove), mod(c, g_types), t);
    call(c, mod(c, IdentityRelease), t);
    if (ld32(c, t + type::flags) & 2)
        return;
    if (const uint32_t a = ld32(c, t + type::valueA); a != 0)
        valueFree(c, t, a);
    if (const uint32_t b = ld32(c, t + type::valueB); b != 0)
        valueFree(c, t, b);
}
