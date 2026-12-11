// sdrdrv 0x10B0 ExportNop(): returns at once (v0 untouched). Exports 1-3 of the "sdrdrv" library point here (the
// usual reserved slots).
#include "sdrdrv.h"
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x10B0, ExportNop)
{
}
