// sio2man 0x05EC Sio2CreateThread(): creates the SIO2 thread (Sio2BasicThread, 2 KB stack, g_threadPriority).
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x05EC, Sio2CreateThread)
{
    const uint32_t params = frame(c, 0x30) + 0x10; // iop_thread_t: attr, option (left unset), thread, stack, priority
    saveRa(c, 0x28);
    st32(c, params + 0x0, 0x02000000);             // TH_C
    st32(c, params + 0x8, mod(c, fn::Sio2BasicThread));
    st32(c, params + 0xC, 0x800);
    st32(c, params + 0x10, ld32(c, mod(c, g_threadPriority)));
    call(c, mod(c, stub::CreateThread), params);
}
