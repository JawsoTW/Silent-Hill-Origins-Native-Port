// padman 0x5250 TdSetCtrl1(): stores the port control word 1 of port, slot. Returns 1, or 0 for a port above 1.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5250, TdSetCtrl1)
{
    const uint32_t port = arg(c, 0);
    if (port >= 2)
        return ret(c, 0);
    st32(c, tdAt(c, port, arg(c, 1)) + td::ctrl1, arg(c, 2));
    ret(c, 1);
}
