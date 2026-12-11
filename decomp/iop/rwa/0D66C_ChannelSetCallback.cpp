// rwa 0xD66C ChannelSetCallback(index, fn, argument): the callback ChannelStreamFn uses to fill the channel's
// queues. Leaf; v0 untouched.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xD66C, ChannelSetCallback)
{
    const uint32_t ch = mod(c, g_channels) + arg(c, 0) * chan::size;
    st32(c, ch + 0x38, arg(c, 1));
    st32(c, ch + 0x3C, arg(c, 2));
}
