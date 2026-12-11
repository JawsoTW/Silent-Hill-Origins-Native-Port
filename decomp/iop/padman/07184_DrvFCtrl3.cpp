// padman 0x7184 DrvFCtrl3(): driver F: the SIO2 command word: 0x240940.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7184, DrvFCtrl3)
{
    ret(c, 0x240940);
}
