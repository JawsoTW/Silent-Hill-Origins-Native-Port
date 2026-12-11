// rwa 0x9F24 SysAllocEntry: the alloc hook RW is given; a tail jump to SysAlloc (0xA094), a0-a3 passed through.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9F24, SysAllocEntry)
{
    call(c, mod(c, 0xA094), c.a[0], c.a[1], c.a[2], c.a[3]);
}
