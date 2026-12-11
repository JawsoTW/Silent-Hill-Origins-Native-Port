// mc2_d 0x0568 Mc2GetFlag(): (port, slot): 2 when the card in the port is marked new, else 0.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0568, Mc2GetFlag)
{
    ret(c, (ld32(c, mod(c, g_flags) + ((arg(c, 0) - 2) << 2)) != 0) << 1);
}
