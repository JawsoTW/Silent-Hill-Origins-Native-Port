// rwa 0xD4DC int ChannelIsFree(index): 1 when the DMA channel is not held (flag 0x10), else 0.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xD4DC, ChannelIsFree)
{
    const uint32_t ch = mod(c, g_channels) + arg(c, 0) * chan::size;
    ret(c, (ld32(c, ch + chan::flags) & 0x10) == 0 ? 1 : 0);
}
