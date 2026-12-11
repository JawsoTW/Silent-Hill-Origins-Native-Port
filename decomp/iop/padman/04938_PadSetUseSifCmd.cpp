// padman 0x4938 PadSetUseSifCmd(): library entry: 1 = send the pad states with an end interrupt and a SIF command. Returns 1.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4938, PadSetUseSifCmd)
{
    st32(c, mod(c, g_useSifCmd), arg(c, 0));
    ret(c, 1);
}
