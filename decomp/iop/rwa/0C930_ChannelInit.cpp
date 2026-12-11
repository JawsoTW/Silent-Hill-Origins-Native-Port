// rwa 0xC930 int ChannelInit(Channel *ch, const uint32_t config[2], index): resets the channel's fields, sets up its
// two DMA queues (each with an idle event calling 0xCEE4), creates its two semaphores (0x1A8B0) and its stream
// (0x1A96C with ChannelStreamFn 0xD514 and config, started by 0x1A9DC). Every failure undoes what was made so far.
// Quirk kept: returns 1 in every case, failures included.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t DmaQueueInit = 0xC53C, SemaCreate = 0x1A8B0, StreamCreate = 0x1A96C, StreamStart = 0x1A9DC,
                          StreamDelete = 0x1AA1C, ChannelQueueIdle = 0xCEE4, ChannelStreamFn = 0xD514;

IOP_DECOMP(rwa, 0xC930, ChannelInit)
{
    const uint32_t ch = arg(c, 0), config = arg(c, 1), index = arg(c, 2);
    frame(c, 0x28);
    st32(c, ch + 0x48, 0x18C0);
    st32(c, ch + 0x40, 0);
    st32(c, ch + 0x44, 0);
    st32(c, ch + 0x38, 0);
    st32(c, ch + 0x3C, 0);
    st32(c, ch + chan::flags, 8);
    st32(c, ch + chan::index, index);
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t q = ch + chan::queues + i * chan::queueSize;
        call(c, mod(c, DmaQueueInit), q, ld32(c, ch + chan::index));
        st32(c, q + dmaq::idle + event::kind, event::kCall);
        st32(c, q + dmaq::idle + event::fn, mod(c, ChannelQueueIdle));
        st32(c, q + dmaq::idle + event::arg, 0);
    }
    if (call(c, mod(c, SemaCreate), ch + chan::sema, 0, 1) == 0)
    {
        ret(c, 1);
        return;
    }
    if (call(c, mod(c, SemaCreate), ch + chan::waitSema, 1, 1) != 0)
    {
        if (call(c, mod(c, StreamCreate), ch + chan::stream, mod(c, ChannelStreamFn), ld32(c, config),
                 ld32(c, config + 4)) != 0)
        {
            if (call(c, mod(c, StreamStart), ch + chan::stream, ch) != 0)
            {
                ret(c, 1);
                return;
            }
            call(c, mod(c, StreamDelete), ch + chan::stream);
        }
        call(c, mod(c, stub::DeleteSema), ld32(c, ch + chan::waitSema));
    }
    call(c, mod(c, stub::DeleteSema), ld32(c, ch + chan::sema));
    ret(c, 1);
}
