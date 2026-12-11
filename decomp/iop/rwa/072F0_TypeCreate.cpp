// rwa 0x72F0 Type *TypeCreate(format, const void *a, const void *b, Type *space, void *buffers): a new Type of
// that format at the head of g_types, its two values copied from a and b (FormatAlignment(format) bytes each,
// when given). The record is space (flag 1) or from g_typePool; the value buffers are in the caller's buffers
// (flag 2: a first, b right after it) or from the value pool of that size.
// Quirks kept: a failed FreeListAlloc of the record still writes its flags (at address 0x1C); a failed value
// allocation frees the values (and for b the record too) but goes on as if it had worked.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FormatAlignment = 0x52D4, FreeListAlloc = 0x3970, TypeFreeRecord = 0x7534,
                          TypeFreeValues = 0x756C, IdentityInit = 0x81D4, ListAddHead = 0x7DD4;

// a value buffer from the value pool whose size is FormatAlignment(format), or 0
static uint32_t valueAlloc(Ctx &c, uint32_t format)
{
    const uint32_t size = call(c, mod(c, FormatAlignment), format);
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t pool = mod(c, g_typeValuePools) + 8 * i;
        if (size == ld32(c, pool + 4))
            return call(c, mod(c, FreeListAlloc), ld32(c, pool), 0x30803);
    }
    return 0;
}

IOP_DECOMP(rwa, 0x72F0, TypeCreate)
{
    const uint32_t format = arg(c, 0), a = arg(c, 1), b = arg(c, 2), buffers = arg(c, 4);
    uint32_t t = arg(c, 3);
    frame(c, 0x30);
    const uint32_t size = call(c, mod(c, FormatAlignment), format);
    if (t == 0)
    {
        t = call(c, mod(c, FreeListAlloc), mod(c, g_typePool), 0x30803);
        st32(c, t + type::flags, 0);
    }
    else
        st32(c, t + type::flags, 1);
    if (t == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, t + type::valueA, 0);
    st32(c, t + type::valueB, 0);

    if (buffers != 0)
    {
        st32(c, t + type::flags, ld32(c, t + type::flags) | 2);
        if (a != 0)
        {
            st32(c, t + type::valueA, buffers);
            if (b != 0)
                st32(c, t + type::valueB, buffers + call(c, mod(c, FormatAlignment), format));
        }
        else if (b != 0)
            st32(c, t + type::valueB, buffers);
    }
    else
    {
        if (a != 0)
        {
            st32(c, t + type::valueA, valueAlloc(c, format));
            if (ld32(c, t + type::valueA) == 0)
                call(c, mod(c, TypeFreeValues), t);
        }
        if (b != 0)
        {
            st32(c, t + type::valueB, valueAlloc(c, format));
            if (ld32(c, t + type::valueB) == 0)
            {
                call(c, mod(c, TypeFreeRecord), t);
                call(c, mod(c, TypeFreeValues), t);
            }
        }
    }

    if (a != 0)
        call(c, mod(c, stub::memcpy), ld32(c, t + type::valueA), a, size);
    if (b != 0)
        call(c, mod(c, stub::memcpy), ld32(c, t + type::valueB), b, size);
    call(c, mod(c, IdentityInit), t);
    st16(c, t + type::format, format);
    st32(c, t + type::parent, 0);
    call(c, mod(c, ListAddHead), mod(c, g_types), t);
    ret(c, t);
}
