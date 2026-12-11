// rwa 0x9E74 int StrICmp(const char *a, const char *b): compares without case (sysclib _tolower on each char). On
// the first difference it lowers both chars again and returns their difference; returns 0 when either string ends.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9E74, StrICmp)
{
    uint32_t a = arg(c, 0), b = arg(c, 1);
    frame(c, 0x20);
    for (;;)
    {
        const int8_t la = static_cast<int8_t>(call(c, mod(c, stub::_tolower), lds8(c, a)));
        const int8_t lb = static_cast<int8_t>(call(c, mod(c, stub::_tolower), lds8(c, b)));
        if (la != lb)
        {
            const int8_t xa = static_cast<int8_t>(call(c, mod(c, stub::_tolower), lds8(c, a)));
            const int8_t xb = static_cast<int8_t>(call(c, mod(c, stub::_tolower), lds8(c, b)));
            ret(c, static_cast<uint32_t>(xa - xb));
            return;
        }
        const bool aEnd = lds8(c, a) == 0;
        ++a;
        if (aEnd)
            break;
        const bool bEnd = lds8(c, b) == 0;
        ++b;
        if (bEnd)
            break;
    }
    ret(c, 0);
}
