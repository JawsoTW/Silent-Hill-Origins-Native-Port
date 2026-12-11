// padman 0x4928 PadSetDebug(): library entry: sets the debug print level. Returns 1.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4928, PadSetDebug)
{
    st32(c, mod(c, g_debug), arg(c, 0));
    ret(c, 1);
}
