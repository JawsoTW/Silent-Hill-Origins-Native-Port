// rwa 0x1AC40 Jump1AD5C(a0, a1, a2, a3): jumps straight to fn_1AD5C (same arguments, its result).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1AC40, Jump1AD5C)
{
    call(c, mod(c, 0x1AD5C), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3));
}
