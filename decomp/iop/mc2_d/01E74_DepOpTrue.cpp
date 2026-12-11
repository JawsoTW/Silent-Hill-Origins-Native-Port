// mc2_d 0x1E74 DepOpTrue(): a dep function that returns 1.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1E74, DepOpTrue)
{
    ret(c, 1);
}
