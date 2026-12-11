// rwa 0x5180 CoreIsOpen(): g_coreOpen.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x5180, CoreIsOpen)
{
    ret(c, ld32(c, mod(c, g_coreOpen)));
}
