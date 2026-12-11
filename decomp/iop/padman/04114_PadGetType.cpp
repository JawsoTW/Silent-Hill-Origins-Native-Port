// padman 0x4114 PadGetType(): the pad's type byte (+0xC0: 1 = plain, 2 = has config mode).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4114, PadGetType)
{
    ret(c, ld8(c, padAt(c, arg(c, 0), arg(c, 1)) + 0xC0));
}
