// mc2_d 0x0000 Mc2Start(): (argc, argv): the module entry. argc < 0 is the unload: Mc2Shutdown, then each card thread
// is deleted (terminated first when it is still running) and the semaphore deleted; returns 1. Else creates the
// two card threads (Mc2CardThread, priority 0x68, 0x800 bytes of stack; 1 when one can't be made) and the
// semaphore (count 1, max 0x40), and runs Mc2Init: 2 (resident, removable) when it worked, else 1.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0000, Mc2Start)
{
    const uint32_t f = frame(c, 0x58);
    saveRa(c, 0x50); // next to the semaphore parameters given to CreateSema
    const uint32_t cards = mod(c, g_cards);
    if (static_cast<int32_t>(arg(c, 0)) < 0)
    {
        call(c, mod(c, fn::Mc2Shutdown));
        for (uint32_t i = 0; i < 2; ++i)
        {
            const uint32_t t = cards + i * card::size + card::thread;
            if (call(c, mod(c, stub::DeleteThread), ld32(c, t)) != 0)
            {
                call(c, mod(c, stub::TerminateThread), ld32(c, t));
                call(c, mod(c, stub::DeleteThread), ld32(c, t));
            }
            st32(c, t, 0);
        }
        call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_sema)));
        return ret(c, 1);
    }
    const uint32_t th = f + 0x10; // {attr, option, entry, stack size, priority}
    for (uint32_t i = 0; i < 2; ++i)
    {
        st32(c, th + 0x00, 0x2000000);
        st32(c, th + 0x08, mod(c, fn::Mc2CardThread));
        st32(c, th + 0x10, 0x68);
        st32(c, th + 0x0C, 0x800);
        const uint32_t id = call(c, mod(c, stub::CreateThread), th);
        st32(c, cards + i * card::size + card::thread, id);
        if (id == 0)
            return ret(c, 1);
    }
    const uint32_t sema = f + 0x28; // {attr, option, initial, max}
    st32(c, sema + 0x8, 1);
    st32(c, sema + 0x0, 0);
    st32(c, sema + 0xC, 0x40);
    st32(c, mod(c, g_sema), call(c, mod(c, stub::CreateSema), sema));
    ret(c, call(c, mod(c, fn::Mc2Init)) != 0 ? 2 : 1);
}
