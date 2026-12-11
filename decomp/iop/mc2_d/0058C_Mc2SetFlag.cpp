// mc2_d 0x058C Mc2SetFlag(): (port, slot, value): sets the port's "new card" mark.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x058C, Mc2SetFlag)
{
    st32(c, mod(c, g_flags) + ((arg(c, 0) - 2) << 2), arg(c, 2));
}
