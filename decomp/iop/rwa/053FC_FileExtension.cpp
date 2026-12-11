// rwa 0x53FC FileExtension(path): the text after the last '.' of path, or path itself when the only place a '.'
// could be is its first character. Quirk kept: for an empty path the search starts at the terminating zero and
// goes on backwards past the start of the string until it meets a '.'.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x53FC, FileExtension)
{
    const uint32_t path = arg(c, 0);
    uint32_t p = path;
    while (lds8(c, p) != 0)
        ++p;
    while (lds8(c, p) != '.')
    {
        --p;
        if (p == path)
        {
            ret(c, path);
            return;
        }
    }
    ret(c, p + 1);
}
