// padman 0x2574 PadReadyThread(): the thread of a ready pad (its pad is the thread's option word): on each wake-up (flag 1) takes an
// actuator request and reads the pad. A good reply (0x5A, same id, not config mode) is kept at +0x148 and marks
// the pad valid (+0x17C = 2, or 6 for a pad with config mode) and ends a finished request; a reply that is not
// the pad's restarts the setup thread (+0x190, state 2). Failed reads count up (by TdError) and restart it at 10.
// Never returns.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x2574, PadReadyThread)
{
    const uint32_t f = frame(c, 0x78);
    call(c, mod(c, stub::ReferThreadStatus), 0, f + 0x10);
    const uint32_t p = ld32(c, f + 0x14); // the thread's option word
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    uint32_t errors = 0;
    for (;;)
    {
        call(c, mod(c, fn::WaitEvent), ld32(c, p + 0x1A8), 1, 0x10, 0);
        call(c, mod(c, fn::PadTakeActRequest), p);
        if (call(c, mod(c, fn::PadPoll), p) == 1)
        {
            errors = 0;
            const uint32_t id = ld8(c, p + 0x129);
            if (ld8(c, p + 0x12A) != 0x5A || id != ld8(c, p + 0xC1) || id == 0xF3)
            {
                st16(c, p + 0x168, 0);
                st16(c, p + 0x17C, 5);
            }
            else
            {
                for (uint32_t i = 0; i < 0x20; ++i)
                    st8(c, p + 0x148 + i, ld8(c, p + 0x128 + i));
                st16(c, p + 0x168, 1);
                st16(c, p + 0x17C, ld8(c, p + 0xC0) == 1 ? 2 : 6);
                if (ld16(c, p + 0x17E) == 2 && ld16(c, p + 0x1B2) == 0)
                    st16(c, p + 0x17E, 0);
                continue;
            }
        }
        else
        {
            st16(c, p + 0x168, 0);
            st16(c, p + 0x17C, 7);
            st32(c, p + 0x188, ld32(c, p + 0x188) + 1);
            errors += call(c, mod(c, fn::TdError), port, slot);
            if (static_cast<int32_t>(errors) < 10)
                continue;
            errors = 0;
        }
        st16(c, p + 0x1B0, 2);
        call(c, mod(c, stub::StartThread), ld32(c, p + 0x190), errors);
    }
}
