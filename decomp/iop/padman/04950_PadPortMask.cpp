// padman 0x4950 PadPortMask(): 1 when bit (16 + n) is set in *word (the SIO2 status word: that port's "no device" bit).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4950, PadPortMask)
{
    ret(c, (ld32(c, arg(c, 1)) & (0x10000u << arg(c, 0))) != 0 ? 1 : 0);
}
