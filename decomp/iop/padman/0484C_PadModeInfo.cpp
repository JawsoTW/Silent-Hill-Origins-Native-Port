// padman 0x484C PadModeInfo(): library entry: the word at +0xF4..+0xF7 (built from bytes) of an open pad that has at least two modes
// and actuator info of at least 2, else 0.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x484C, PadModeInfo)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1));
    if (ld16(c, p + 0x1B0) != 1 || ld8(c, p + 0xC0) < 2 || ld8(c, p + 0xC2) < 2)
        return ret(c, 0);
    ret(c, ld8(c, p + 0xF4) + (ld8(c, p + 0xF5) << 8) + (ld8(c, p + 0xF6) << 16) + (ld8(c, p + 0xF7) << 24));
}
