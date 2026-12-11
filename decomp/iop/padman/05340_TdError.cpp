// padman 0x5340 TdError(): the result of the last exchange of port, slot (0 = fine), or -1 for a port above 1.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5340, TdError)
{
    const uint32_t port = arg(c, 0);
    if (port >= 2)
        return ret(c, static_cast<uint32_t>(-1));
    ret(c, ld32(c, tdAt(c, port, arg(c, 1)) + td::result));
}
