// rwa 0x5214 SpuSuspend(): jumps on to 0x1A7D0 (saves the SPU2 state and stops its transfers).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x5214, SpuSuspend)
{
    ret(c, call(c, mod(c, 0x1A7D0), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
