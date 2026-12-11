// rwa 0x7B08 TypeDesc *TypesRegister(TypeDesc *descs, uint32_t count): makes a Type for each 32-byte desc
// { name, format (u16 at +4), value (+8), values (+0xC), guid (+0x10), parent guid (+0x14), space (+0x18),
// buffers (+0x1C) } and gives it the desc's GUID and name. Format 0x2000 holds one word (+8) as its second value
// under an optional parent; 0x4000 derives from the parent's format with both values from +0xC; 0x1000 copies its
// parent's values. When one fails, the Types made so far are destroyed and 0 is returned; else descs.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ListFindByGuid = 0x7E70, TypeCreate = 0x72F0, TypeCreateDerived = 0x7674,
                          FormatAlignment = 0x52D4, TypeDestroy = 0x772C, IdentitySetGuid = 0x809C,
                          IdentitySetName = 0x8054;

IOP_DECOMP(rwa, 0x7B08, TypesRegister)
{
    const uint32_t descs = arg(c, 0), count = arg(c, 1);
    const uint32_t f = frame(c, 0x40);
    const uint32_t types = mod(c, g_types);
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t d = descs + 32 * i;
        const uint32_t format = ld16(c, d + 4);
        uint32_t t;
        if (format == 0x2000)
        {
            const uint32_t parent = call(c, mod(c, ListFindByGuid), types, ld32(c, d + 0x14));
            st32(c, f + 0x38, ld32(c, d + 8));
            st32(c, f + 0x3C, 0);
            t = call(c, mod(c, TypeCreate), 0x2000, f + 0x3C, f + 0x38, ld32(c, d + 0x18), ld32(c, d + 0x1C));
            if (t != 0)
            {
                uint32_t bits = 0x2000;
                if (parent != 0)
                {
                    bits = (ld16(c, parent + type::format) | 0x4000) & 0xFFFF;
                    st32(c, t + type::parent, parent);
                }
                st16(c, t + type::format, ld16(c, t + type::format) | bits);
            }
        }
        else if (format == 0x4000)
        {
            const uint32_t parent = call(c, mod(c, ListFindByGuid), types, ld32(c, d + 0x14));
            const uint32_t size = call(c, mod(c, FormatAlignment), static_cast<uint32_t>(lds16(c, parent + type::format)));
            const uint32_t values = ld32(c, d + 0xC);
            t = call(c, mod(c, TypeCreateDerived), values, values + size, parent, ld32(c, d + 0x18), ld32(c, d + 0x1C));
        }
        else if (format == 0x1000)
        {
            const uint32_t parent = ld32(c, d + 0x14) != 0 ? call(c, mod(c, ListFindByGuid), types, ld32(c, d + 0x14)) : 0;
            if (parent != 0)
            {
                t = call(c, mod(c, TypeCreate), 0x1000, ld32(c, parent + type::valueA), ld32(c, parent + type::valueB),
                         ld32(c, d + 0x18), ld32(c, d + 0x1C));
                if (t != 0)
                {
                    st16(c, t + type::format, ld16(c, t + type::format) | 0);
                    st32(c, t + type::parent, parent);
                }
            }
            else
                t = call(c, mod(c, TypeCreate), 0x1000, 0, 0, ld32(c, d + 0x18), ld32(c, d + 0x1C));
        }
        else
        {
            const uint32_t values = ld32(c, d + 0xC);
            t = call(c, mod(c, TypeCreate), static_cast<uint32_t>(lds16(c, d + 4)), values, values + ld32(c, d + 8),
                     ld32(c, d + 0x18), ld32(c, d + 0x1C));
        }

        if (t == 0)
        {
            for (; i != 0; --i)
                call(c, mod(c, TypeDestroy), call(c, mod(c, ListFindByGuid), types, ld32(c, descs + 32 * (i - 1) + 0x10)), 1);
            ret(c, 0);
            return;
        }
        call(c, mod(c, IdentitySetGuid), t, ld32(c, d + 0x10));
        call(c, mod(c, IdentitySetName), t, ld32(c, d));
    }
    ret(c, descs);
}
