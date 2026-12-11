// rwa 0x9F34 SysCallocEntry: the calloc hook RW is given; a tail jump to SysCalloc (0xA204), a0-a3 passed through.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9F34, SysCallocEntry)
{
    call(c, mod(c, 0xA204), c.a[0], c.a[1], c.a[2], c.a[3]);
}
