// rtfssiop 0x214C RwFSSearchTOC(path, file): looks path up in the TOC (each entry's directory + name). When found,
// copies its first sector and byte size into file and returns 1; returns 0 when it is not there.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x214C, RwFSSearchTOC)
{
    const uint32_t path = arg(c, 0), f = arg(c, 1);
    const uint32_t fullName = frame(c, 0x128) + 0x28; // char fullName[256]
    uint32_t entry = mod(c, g_toc);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_tocCount))); i++, entry += 0x1C)
    {
        call(c, mod(c, stub::strcpy), fullName, ld32(c, entry + toc::dir));
        call(c, mod(c, stub::strcat), fullName, entry + toc::name);
        if (call(c, mod(c, stub::strcmp), fullName, path) == 0)
        {
            st32(c, f + file::sector, ld32(c, entry + toc::sector));
            st32(c, f + file::bytes, ld32(c, entry + toc::size));
            ret(c, 1);
            return;
        }
    }
    ret(c, 0);
}
