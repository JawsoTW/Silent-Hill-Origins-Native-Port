// rwa 0xCFDC ChannelTick(index, a1): the channel tick, per DMA channel (not while the channel is held, flag 2).
// With no queue running, a pending request (0x44) is started (ChannelRun), else a1 is kept in 0x68 and the channel
// semaphore signalled. An idle running queue starts the pending request or is dropped. A stuck queue (state 4 or 5)
// is kicked again; when that leaves it stuck at 4 the same as for no queue happens. A running queue (3) is checked
// under the wait semaphore: the first tick only sets flag 1; on the next, a running block whose transfer reports
// done (sceSdVoiceTransStatus 1) goes back to queued and the queue becomes stuck (5) so the next tick restarts it.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ChannelRun = 0xD230, DmaQueueKick = 0xC634;

IOP_DECOMP(rwa, 0xCFDC, ChannelTick)
{
    const uint32_t ch = mod(c, g_channels) + arg(c, 0) * chan::size, a1 = arg(c, 1);
    frame(c, 0x20);
    auto keep = [&]() {
        st32(c, ch + 0x68, a1);
        if (ld32(c, mod(c, g_transferState)) == 2)
            call(c, mod(c, stub::SignalSema), ld32(c, ch + chan::sema));
    };
    if ((ld32(c, ch + chan::flags) & 2) != 0)
        return;
    const uint32_t q = ld32(c, ch + 0x40);
    if (q == 0)
    {
        if (ld32(c, ch + 0x44) != 0)
            call(c, mod(c, ChannelRun), ch, a1);
        else
            keep();
        return;
    }
    const uint32_t state = ld32(c, q + dmaq::state);
    if (state == 1)
    {
        if (ld32(c, ch + 0x44) != 0)
            call(c, mod(c, ChannelRun), ch, a1);
        else
            st32(c, ch + 0x40, 0);
        return;
    }
    if (state == 5 || state == 4)
    {
        if (call(c, mod(c, DmaQueueKick), q) != 0 && ld32(c, ld32(c, ch + 0x40) + dmaq::state) == 4)
            keep();
        return;
    }
    if (state != 3)
        return;
    if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, ch + chan::waitSema))) == KE_SEMA_ZERO &&
        ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::WaitSema), ld32(c, ch + chan::waitSema));
    if ((ld32(c, ch + chan::flags) & 1) == 0)
        st32(c, ch + chan::flags, ld32(c, ch + chan::flags) | 1);
    else
    {
        const uint32_t b = ld32(c, ld32(c, ch + 0x40) + dmaq::prev) - dmaq::bNode;
        if (ld32(c, b + dmaq::bState) == 4 &&
            call(c, mod(c, stub::sceSdVoiceTransStatus), static_cast<uint32_t>(lds16(c, ch + chan::index)), 0) == 1)
        {
            st32(c, b + dmaq::bState, 3);
            st32(c, ld32(c, ch + 0x40) + dmaq::state, 5);
            st32(c, ch + chan::flags, ld32(c, ch + chan::flags) & ~1u);
        }
    }
    if (ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, ch + chan::waitSema));
}
