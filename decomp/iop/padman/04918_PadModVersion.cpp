// padman 0x4918 PadModVersion(): library entry: the module version (u16 at g_version).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4918, PadModVersion)
{
    ret(c, ld16(c, mod(c, g_version)));
}
