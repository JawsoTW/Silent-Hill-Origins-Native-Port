// rwa 0x177E8 EeCallDone(const Command *cmd, status, EeCall *e): the done callback of a command the EE asked for:
// for a kind-1 command (a handle was made) the handle is written to the reply slot (*(e[0x58]))[0x8C] = e[0x40] and
// e[0x40] = e[0x58]; then, when e[0x30] (the reply command) is set, the reply is sent (EeRequest with e[0x24..0x40])
// and the waiting semaphore e[0] signalled (kernel mode 2). v0 is the last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t EeRequest = 0x10EA0;

IOP_DECOMP(rwa, 0x177E8, EeCallDone)
{
    const uint32_t cmd = arg(c, 0), e = arg(c, 2);
    frame(c, 0x28);
    if (ld32(c, cmd + 8) == 1)
    {
        if (const uint32_t slot = ld32(c, e + 0x58); slot != 0)
            st32(c, ld32(c, slot) + 0x8C, ld32(c, e + 0x40));
        st32(c, e + 0x40, ld32(c, e + 0x58));
    }
    if (ld32(c, e + 0x30) != 0)
        call(c, mod(c, EeRequest), ld32(c, e + 0x24), ld32(c, e + 0x28), ld32(c, e + 0x2C), ld32(c, e + 0x30),
             ld32(c, e + 0x34), ld32(c, e + 0x38), ld32(c, e + 0x3C), ld32(c, e + 0x40));
    if (ld32(c, mod(c, g_kernelMode)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, e + 0));
}
