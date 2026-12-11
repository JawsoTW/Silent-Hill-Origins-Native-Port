// padman 0x4A18 TdSetActive(): marks the exchange of port, slot active or idle and returns the old value.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4A18, TdSetActive)
{
    const uint32_t t = tdAt(c, arg(c, 0), arg(c, 1));
    const uint32_t old = ld32(c, t + td::active);
    st32(c, t + td::active, arg(c, 2));
    ret(c, old);
}
