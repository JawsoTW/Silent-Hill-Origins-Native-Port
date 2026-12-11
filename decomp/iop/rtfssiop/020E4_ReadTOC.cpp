// rtfssiop 0x20E4 _ReadTOC(): reads the disc's primary volume descriptor (sector 16), finds the root directory
// in it (sector at byte 0x9E, size at byte 0xA6) and reads the whole directory tree into the TOC.
// Returns what _GetDirDetails returned.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t TOCRead = 0x1D5C, makeInt = 0x1D00, GetDirDetails = 0x1E0C;

IOP_DECOMP(rtfssiop, 0x20E4, ReadTOC)
{
    frame(c, 0x18);
    call(c, mod(c, TOCRead), 1, 16, mod(c, g_sectorBuffer));
    const uint32_t rootSector = call(c, mod(c, makeInt), 0x9E);
    const uint32_t rootBytes = call(c, mod(c, makeInt), 0xA6);
    const int32_t rootSectors = static_cast<int32_t>(rootBytes + 0x7FF) / 0x800; // rounds up for sizes >= 0
    const uint32_t result = call(c, mod(c, GetDirDetails), rootSector, rootSectors);
    st32(c, mod(c, g_tocRead), 1);
    ret(c, result); // v0 is still GetDirDetails' result
}
