// rwa 0xD230 int ChannelRun(Channel *ch, a1): makes the pending queue (0x44) the running one (0x40), marks the
// channel busy (flag 4), kicks it, keeps a1 in 0x68 and signals the channel semaphore when a transfer is waited
// for. Returns 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t DmaQueueKick = 0xC634;

IOP_DECOMP(rwa, 0xD230, ChannelRun)
{
    const uint32_t ch = arg(c, 0), a1 = arg(c, 1);
    frame(c, 0x20);
    st32(c, ch + chan::flags, ld32(c, ch + chan::flags) | 4);
    st32(c, ch + 0x40, ld32(c, ch + 0x44));
    st32(c, ch + 0x44, 0);
    call(c, mod(c, DmaQueueKick), ld32(c, ch + 0x40));
    st32(c, ch + 0x68, a1);
    if (ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, ch + chan::sema));
    ret(c, 1);
}
