// rwa 0xCE24 ChannelsSetMode(mode): with interrupts off, mode 1 or 2 resets the interrupt setup (0xF050) and sets it
// again (0xEF68 with table 0x1E698 and 2 entries for mode 1, 0x1E6B0 and 4 for mode 2) and re-registers the channel
// tick; other modes change nothing.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IntrReset = 0xF050, IntrSetup = 0xEF68, TickAdd = 0xF33C;
static constexpr uint32_t s_intrTable1 = 0x1E698, s_intrTable2 = 0x1E6B0;

IOP_DECOMP(rwa, 0xCE24, ChannelsSetMode)
{
    const uint32_t mode = arg(c, 0);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    if (mode != 1 && mode != 2)
    {
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        return;
    }
    call(c, mod(c, IntrReset), 0);
    if (mode == 1)
        call(c, mod(c, IntrSetup), 0, mod(c, s_intrTable1), 2);
    else
        call(c, mod(c, IntrSetup), 0, mod(c, s_intrTable2), 4);
    call(c, mod(c, TickAdd), 0, mod(c, g_channelTick));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
