// rwa 0x9F2C SysReallocEntry: the realloc hook RW is given; a tail jump to SysRealloc (0xA118), a0-a3 passed through.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9F2C, SysReallocEntry)
{
    call(c, mod(c, 0xA118), c.a[0], c.a[1], c.a[2], c.a[3]);
}
