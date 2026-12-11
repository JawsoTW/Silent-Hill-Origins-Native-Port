// rwa 0xA728 SpuClose(SpuDevice *d): stops the voice thread (its run flag) and the tick, deletes the voice
// semaphore, waits for a pending transfer (its semaphore at zero while the transfer state is 2), deletes the device
// semaphore and frees the device's buffer.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t TickRemove = 0xF2E8, MemFree = 0x5B74;
static constexpr uint32_t s_tick = 0x1FF8C;

IOP_DECOMP(rwa, 0xA728, SpuClose)
{
    const uint32_t d = arg(c, 0);
    frame(c, 0x18);
    st32(c, mod(c, g_voiceThreadRun), 0);
    call(c, mod(c, TickRemove), mod(c, s_tick));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_voiceSema)));
    if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, d + 0xB64))) == KE_SEMA_ZERO &&
        ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::WaitSema), ld32(c, d + 0xB64));
    call(c, mod(c, stub::DeleteSema), ld32(c, d + 0xB64));
    if (ld32(c, d + 0x684) != 0)
        call(c, mod(c, MemFree), ld32(c, d + 0x684));
    st32(c, d + 0x684, 0);
}
