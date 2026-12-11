// rwa 0xD514 int ChannelStreamFn(Channel *ch): the DMA channel's thread. Each round it waits for the channel
// semaphore (when transfers are waited for); while the channel is open (flag 8), not held (0x10) and has no
// pending queue, it lets the channel callback (0x38, if any: index, queue, 0x68, 0x48, argument 0x3C) fill the
// queue that is not running and, when that queue got work, makes it the pending one. Once the channel is closed it
// signals the wait semaphore and returns 0.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xD514, ChannelStreamFn)
{
    const uint32_t ch = arg(c, 0);
    const uint32_t f = frame(c, 0x30);
    auto open = [&]() { return (ld32(c, ch + chan::flags) & 8) != 0; };
    do
    {
        if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, ch + chan::sema))) == KE_SEMA_ZERO &&
            ld32(c, mod(c, g_transferState)) == 2)
            call(c, mod(c, stub::WaitSema), ld32(c, ch + chan::sema));
        if (ld32(c, ch + 0x44) != 0 && open())
            continue;
        if (!open() || (ld32(c, ch + chan::flags) & 0x10) != 0)
            continue;
        const uint32_t q = ld32(c, ch + 0x40) == ch ? ch + chan::queueSize : ch;
        const uint32_t fn = ld32(c, ch + 0x38);
        if (fn != 0)
        {
            c.v0 = ld32(c, ch + 0x3C);
            call(c, fn, ld32(c, ch + chan::index), q, ld32(c, ch + 0x68), ld32(c, ch + 0x48), ld32(c, ch + 0x3C));
        }
        if (ld32(c, q + dmaq::state) != 1)
        {
            call(c, mod(c, stub::CpuSuspendIntr), f + 0x2C);
            st32(c, ch + 0x44, q);
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x2C));
        }
    } while (open());
    if (ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, ch + chan::waitSema));
    ret(c, 0);
}
