// padman 0x0A54 MainThread(): the main pad thread. Each round: every third round updates the multitap slots; then for every port and
// slot it takes the pad's exchange out of the queue, and for an open pad takes a pending request (3 = close, or the
// thread to start in +0x1B4) and wakes the pad's thread for its state (+0x1B0: flags 1, 2, 8, 0x10, 0x20, 0x40;
// state 3 closes it once its threads are gone) and waits until it has queued its command (0x80). Then lets the
// SIO2 thread run every queued exchange, tells the pads it is done (0x100) and waits for them (0x200), and sends
// the states to the EE. Never returns.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x0A54, MainThread)
{
    frame(c, 0x38);
    for (;;)
    {
        const uint32_t tick = ld32(c, mod(c, g_mtapTick)) + 1;
        st32(c, mod(c, g_mtapTick), tick);
        if (static_cast<int32_t>(tick) % 3 == 0)
            call(c, mod(c, stub::sio2_mtap_update_slots));
        for (uint32_t port = 0; port < 2; ++port)
        {
            const uint32_t mask = mod(c, g_openMask) + port * 4;
            for (uint32_t slot = 0; slot < 4; ++slot)
            {
                call(c, mod(c, fn::TdSetActive), port, slot, 0);
                if (((ld32(c, mask) >> slot) & 1) == 0)
                    continue;
                const uint32_t p = padAt(c, port, slot);
                st32(c, p + 0x1B8, call(c, mod(c, fn::TdMode), port, slot));
                const uint32_t request = ld16(c, p + 0x1B2);
                if (request != 0)
                {
                    if (request == 3)
                    {
                        st16(c, p + 0x1B0, request);
                        st16(c, p + 0x1B2, 0);
                        st16(c, p + 0x17E, 2);
                        call(c, mod(c, stub::SetEventFlag), ld32(c, p + 0x1A8), 0x1000);
                    }
                    else if (ld16(c, p + 0x1B0) == 1)
                    {
                        call(c, mod(c, stub::StartThread), ld32(c, p + 0x1B4), 0);
                        const uint32_t next = ld16(c, p + 0x1B2);
                        st16(c, p + 0x1B2, 0);
                        st16(c, p + 0x17E, 2);
                        st16(c, p + 0x1B0, next);
                    }
                    else
                    {
                        st16(c, p + 0x1B2, 0);
                        st16(c, p + 0x17E, 1);
                    }
                }
                uint32_t bit;
                switch (ld16(c, p + 0x1B0)) // jump table at 0x80C0
                {
                case 1:
                    call(c, mod(c, stub::SetEventFlag), ld32(c, p + 0x1A8), 1); // (+0x168 kept)
                    goto queued;
                case 2: bit = 2; break;
                case 3:
                    st16(c, p + 0x168, 0);
                    if (call(c, mod(c, fn::PadThreadsDone), p) != 1)
                        continue;
                    st16(c, p + 0x1B0, 0);
                    st16(c, p + 0x17E, 0);
                    st32(c, mask, ld32(c, mask) ^ (1u << slot));
                    call(c, mod(c, fn::PadDeleteThreads), p);
                    if (ld32(c, p + 0x1C0) != 0)
                        call(c, mod(c, stub::SetEventFlag), ld32(c, p + 0x1A8), 0x400);
                    else
                    {
                        call(c, mod(c, stub::DeleteEventFlag), ld32(c, p + 0x1A8));
                        st32(c, p + 0x1A8, 0);
                    }
                    continue;
                case 4: bit = 8; break;
                case 5: bit = 0x10; break;
                case 6: bit = 0x20; break;
                case 7: bit = 0x40; break;
                default: continue;
                }
                st16(c, p + 0x168, 0);
                call(c, mod(c, stub::SetEventFlag), ld32(c, p + 0x1A8), bit);
            queued:
                call(c, mod(c, stub::WaitEventFlag), ld32(c, p + 0x1A8), 0x80, 0x10, 0);
                call(c, mod(c, fn::TdSetActive), port, slot, 1);
            }
        }
        st32(c, mod(c, g_mainBusy), 0);
        call(c, mod(c, fn::WaitEvent), ld32(c, mod(c, g_mainEvent)), 4, 0x10, 0);
        if (ld32(c, mod(c, g_openMask)) != 0 || ld32(c, mod(c, g_openMask) + 4) != 0)
        {
            for (uint32_t port = 0; port < 2; ++port)
                for (uint32_t slot = 0; slot < 4; ++slot)
                {
                    const uint32_t p = padAt(c, port, slot);
                    if (call(c, mod(c, fn::TdActive), port, slot) != 1)
                        continue;
                    call(c, mod(c, stub::SetEventFlag), ld32(c, p + 0x1A8), 0x100);
                    call(c, mod(c, stub::WaitEventFlag), ld32(c, p + 0x1A8), 0x200, 0x10, 0);
                }
        }
        call(c, mod(c, fn::SendPadStates));
    }
}
