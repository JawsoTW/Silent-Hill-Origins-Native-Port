// rwa 0x756C TypeFreeValues(Type *t): gives both value buffers back to the value pool of their size (unless
// they are the caller's, flag 2).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FormatAlignment = 0x52D4, FreeListFree = 0x3B40;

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

IOP_DECOMP(rwa, 0x756C, TypeFreeValues)
{
    const uint32_t t = arg(c, 0);
    frame(c, 0x20);
    if (ld32(c, t + type::flags) & 2)
        return;
    if (const uint32_t a = ld32(c, t + type::valueA); a != 0)
        valueFree(c, t, a);
    if (const uint32_t b = ld32(c, t + type::valueB); b != 0)
        valueFree(c, t, b);
}
