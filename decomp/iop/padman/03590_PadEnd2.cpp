// padman 0x3590 PadEnd2(): the second export of padEnd: just calls PadEnd.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x3590, PadEnd2)
{
    frame(c, 0x18);
    call(c, mod(c, fn::PadEnd));
}
