// rwa 0x828C NameCompare(const char *a, const char *b, n): compares up to n characters ignoring case; returns the
// difference of the first characters that differ (after folding), 0 when all n match. It does not stop at a
// terminating zero.
// Quirks kept: the two sides fold differently. A character of a is folded (bit 5 cleared) when it is 'A'..'z'
// (so '`' becomes '@'); a character of b when it is 'a'..'z' or below 'B' (so digits, punctuation, spaces and
// bytes 0x80 and up lose bit 5 too, and "0" never matches "0"). n = 0 compares 2^32 characters.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x828C, NameCompare)
{
    uint32_t a = arg(c, 0), b = arg(c, 1), n = arg(c, 2);
    do
    {
        int32_t ca = lds8(c, a);
        if (ca >= 'A' && ca < '{')
            ca = static_cast<int8_t>(ca & ~0x20);
        int32_t cb = lds8(c, b);
        if (cb < 'B' || (cb >= 'a' && cb < '{'))
            cb = static_cast<int8_t>(cb & ~0x20);
        if (ca != cb)
        {
            ret(c, static_cast<uint32_t>(ca - cb));
            return;
        }
        ++a;
        ++b;
    } while (--n != 0);
    ret(c, 0);
}
