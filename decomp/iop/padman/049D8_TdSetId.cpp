// padman 0x49D8 TdSetId(): stores the pad id of port, slot (v0 is left as port * 0x1A0).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x49D8, TdSetId)
{
    const uint32_t port = arg(c, 0), slot = arg(c, 1);
    st32(c, tdAt(c, port, slot) + td::id, arg(c, 2));
    ret(c, port * 0x1A0);
}
