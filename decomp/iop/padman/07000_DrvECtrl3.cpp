// padman 0x7000 DrvECtrl3(): driver E: the SIO2 command word: 0x340D40.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7000, DrvECtrl3)
{
    ret(c, 0x340D40);
}
