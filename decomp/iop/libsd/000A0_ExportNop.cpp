// libsd 0x00A0 ExportNop(): returns at once (v0 untouched). Exports 1 and 3 of "libsd" (reserved slots) point here.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x00A0, ExportNop)
{
}
