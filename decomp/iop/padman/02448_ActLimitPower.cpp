// padman 0x2448 ActLimitPower(): keeps the total actuator power under 0x3D: adds the power of each actuator `data` turns on (by the
// pad's alignment) to what the other pads use, and turns off (0 in data) any that would go over (printing a note
// when debugging). Returns 1.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x2448, ActLimitPower)
{
    frame(c, 0x38);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), data = arg(c, 2);
    int32_t sum = static_cast<int32_t>(call(c, mod(c, fn::ActPowerOthers), port, slot));
    const uint32_t p = padAt(c, port, slot);
    for (uint32_t i = 0; i < 6; ++i)
    {
        const uint32_t a = ld8(c, p + 0x176 + i);
        if (a == 0xFF || ld8(c, data + a) == 0)
            continue;
        const int32_t t = sum + static_cast<int32_t>(ld8(c, p + a * 4 + 0xCB));
        if (t < 0x3D)
        {
            sum = t;
            continue;
        }
        if (ld32(c, mod(c, g_debug)) != 0)
            call(c, mod(c, stub::Kprintf), mod(c, 0x080DC), port, slot); // actuator power note
        st8(c, data + a, 0);
    }
    ret(c, 1);
}
