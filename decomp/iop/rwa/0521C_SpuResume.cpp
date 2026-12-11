// rwa 0x521C SpuResume(): jumps on to 0x1A7F8 (restarts the transfers and puts the SPU2 state back).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x521C, SpuResume)
{
    ret(c, call(c, mod(c, 0x1A7F8), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
