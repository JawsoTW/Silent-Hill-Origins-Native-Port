// padman 0x4AF0 TdMode(): the mode word of port, slot.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4AF0, TdMode)
{
    ret(c, ld32(c, tdAt(c, arg(c, 0), arg(c, 1)) + td::mode));
}
