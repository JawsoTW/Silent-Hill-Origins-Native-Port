// mc2_d 0x18F0 SecrDevIdHandler(): (port, slot): the card's number for secrman: (port & 1) * 8 + slot.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x18F0, SecrDevIdHandler)
{
    ret(c, ((arg(c, 0) & 1) << 3) + arg(c, 1));
}
