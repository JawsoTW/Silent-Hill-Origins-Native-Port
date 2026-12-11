// padman 0x4AA4 TdSetMode(): stores the mode word of port, slot (from the SIO2 status) and returns the old value.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4AA4, TdSetMode)
{
    const uint32_t t = tdAt(c, arg(c, 0), arg(c, 1));
    const uint32_t old = ld32(c, t + td::mode);
    st32(c, t + td::mode, arg(c, 2));
    ret(c, old);
}
