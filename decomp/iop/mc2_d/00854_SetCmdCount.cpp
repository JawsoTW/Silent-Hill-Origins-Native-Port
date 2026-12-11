// mc2_d 0x0854 SetCmdCount(): (n): the transfer has n commands: both DMA counts, and register word n = 0 ends the list.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0854, SetCmdCount)
{
    const uint32_t n = arg(c, 0), t = mod(c, g_td);
    st32(c, t + td::inDma + 8, n);
    st32(c, t + td::outDma + 8, n);
    st32(c, t + td::regdata + n * 4, 0);
    ret(c, t + td::inDma + 8); // v0 still holds the address it stored through
}
