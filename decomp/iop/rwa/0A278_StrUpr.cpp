// rwa 0xA278 char *StrUpr(char *s): meant to turn a-z into A-Z in place and return s. Quirk kept: the pointer never
// moves on, so only the first char is changed and any non-empty string loops for ever.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xA278, StrUpr)
{
    const uint32_t s = arg(c, 0);
    for (int8_t ch = lds8(c, s); ch != 0; ch = lds8(c, s))
        if (ch >= 'a' && ch <= 'z')
            st8(c, s, ch - 0x20);
    ret(c, s);
}
