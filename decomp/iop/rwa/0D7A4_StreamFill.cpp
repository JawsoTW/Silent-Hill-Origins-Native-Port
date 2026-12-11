// rwa 0xD7A4 int StreamFill(index, DmaQueue *q, a2, uint32_t budget, a4): the channel callback ChannelStreamFn
// uses. First every filler of the channel adds blocks (its callback is called until it leaves the done flag at 1;
// each block it returns is queued and counts its bytes + 0x80 against the budget). Then, while at least 0x40 bytes
// (rounded down to 0x40, after a 0x80 overhead) of budget are left, the oldest source of the first non-empty list is
// cut: the next request of the channel's ring gets the next piece (the started event on the first piece, the done
// event and the source leaving its list on the last) and is queued. Returns 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t DmaQueuePush = 0xC600;

IOP_DECOMP(rwa, 0xD7A4, StreamFill)
{
    const uint32_t index = arg(c, 0), q = arg(c, 1), a2 = arg(c, 2), budget = arg(c, 3);
    const uint32_t f = frame(c, 0x48);
    const uint32_t s = mod(c, stream::g_state) + index * stream::stateSize + 0x1C;
    const uint32_t fillers = s + 0x1C4;
    uint32_t used = 0;
    for (uint32_t filler = ld32(c, fillers); filler != fillers; filler = ld32(c, filler))
    {
        const uint32_t done = f + 0x44;
        st32(c, done, 1);
        do
        {
            c.v0 = ld32(c, filler + 8); // jalr v0
            const uint32_t b = call(c, c.v0, index, a2, ld32(c, filler + 0xC), done);
            if (b != 0)
            {
                call(c, mod(c, DmaQueuePush), q, b, 0);
                used += ld32(c, b + dmaq::bBytes) + 0x80;
            }
        } while (ld32(c, done) != 1);
    }
    st32(c, f + 0x3C, index * 4);
    uint32_t room = (budget - used - 0x80) & ~0x3Fu;
    while (static_cast<int32_t>(room) > 0)
    {
        uint32_t src = 0;
        for (uint32_t i = 0; i < 3; ++i)
        {
            const uint32_t list = mod(c, stream::g_lists) + i * 8;
            if (ld32(c, list) != list)
            {
                src = ld32(c, list + 4);
                break;
            }
        }
        if (src == 0)
            break;
        call(c, mod(c, stub::CpuSuspendIntr), f + 0x40);
        bool last = false;
        const uint32_t offset = ld32(c, src + stream::sCut);
        uint32_t piece = ld32(c, src + stream::sBytes) - offset;
        if (room < piece)
            piece = room;
        st32(c, src + stream::sCut, ld32(c, src + stream::sCut) + piece);
        if (ld32(c, src + stream::sCut) == ld32(c, src + stream::sBytes))
        {
            last = true;
            st32(c, ld32(c, src + 4), ld32(c, src));     // prev->next = next
            st32(c, ld32(c, src) + 4, ld32(c, src + 4)); // next->prev = prev
        }
        const uint32_t r = ld32(c, s);
        st32(c, s, r + 56);
        if (ld32(c, s) == s + 0x1C4)
            st32(c, s, s + 4);
        st32(c, src + ld32(c, f + 0x3C) + stream::sRequests, r);
        st32(c, r + dmaq::bState, 1);
        st32(c, r + dmaq::bStarted + event::arg, src);
        st32(c, r + dmaq::bDone + event::arg, src);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x40));
        st32(c, r + dmaq::bBytes, piece);
        st32(c, r + dmaq::bKind, ld32(c, src + 0xC));
        st32(c, r + dmaq::bIop, ld32(c, src + 0x10) + offset);
        st32(c, r + dmaq::bSpu, ld32(c, src + 0x14) + offset);
        const uint32_t seq = ld32(c, src + stream::sPieces);
        st32(c, src + stream::sPieces, seq + 1);
        st32(c, r + 0x1C, seq);
        if (offset == 0)
        {
            st32(c, src + stream::sState, 3);
            st32(c, r + dmaq::bStarted + event::kind, event::kCall);
        }
        else
            st32(c, r + dmaq::bStarted + event::kind, event::kNone);
        st32(c, r + dmaq::bDone + event::kind, last ? event::kCall : event::kNone);
        call(c, mod(c, DmaQueuePush), q, r, 0);
        used += piece + 0x80;
        room = (budget - used - 0x80) & ~0x3Fu;
    }
    ret(c, 0);
}
