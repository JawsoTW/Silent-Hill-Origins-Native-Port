// padman 0x22DC ActPowerOthers(): the actuator power the other open pads use now: for every open pad (except port, slot) that has an id,
// sums the power (+0xCB of the actuator's info) of each aligned actuator whose value is not 0.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x22DC, ActPowerOthers)
{
    frame(c, 0x38);
    const uint32_t myPort = arg(c, 0), mySlot = arg(c, 1);
    uint32_t sum = 0;
    for (int32_t port = 0; port < static_cast<int32_t>(call(c, mod(c, fn::PadPortMax))); ++port)
    {
        const uint32_t mask = mod(c, g_openMask) + port * 4;
        for (int32_t slot = 0; slot < static_cast<int32_t>(call(c, mod(c, fn::PadSlotMax), port)); ++slot)
        {
            if (static_cast<uint32_t>(port) == myPort && static_cast<uint32_t>(slot) == mySlot)
                continue;
            if (((ld32(c, mask) >> slot) & 1) == 0)
                continue;
            const uint32_t p = padAt(c, port, slot);
            if (ld8(c, p + 0xC1) == 0)
                continue;
            const int32_t n = static_cast<int32_t>(ld16(c, p + 0x174));
            for (int32_t i = 0; i < n; ++i)
            {
                const uint32_t a = ld8(c, p + 0x176 + i);
                if (a != 0xFF && ld8(c, p + 0x16C + a) != 0)
                    sum += ld8(c, p + a * 4 + 0xCB);
            }
        }
    }
    ret(c, sum);
}
