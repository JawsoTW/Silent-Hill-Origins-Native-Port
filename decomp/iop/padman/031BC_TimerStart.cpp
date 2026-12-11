// padman 0x31BC TimerStart(): runs the main thread from a hardware timer instead of vblank: allocates a timer (two tries; "Timer
// alloc faild" when both fail), hooks VblankEnd to its interrupt, sets `compare` and starts it in `mode`; keeps the
// timer and its interrupt code at g_vblank+0x18/+0x1C.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x31BC, TimerStart)
{
    frame(c, 0x28);
    const uint32_t mode = arg(c, 0), compare = arg(c, 1);
    int32_t timer = static_cast<int32_t>(call(c, mod(c, stub::AllocHardTimer), 4, 0x20, 1));
    if (timer < 0)
    {
        timer = static_cast<int32_t>(call(c, mod(c, stub::AllocHardTimer), 4, 0x20, 1));
        if (timer < 0)
        {
            call(c, mod(c, stub::Kprintf), mod(c, 0x08100)); // "Timer alloc faild\n"
            return;
        }
    }
    const uint32_t t = static_cast<uint32_t>(timer);
    const uint32_t intr = call(c, mod(c, stub::GetHardTimerIntrCode), t);
    call(c, mod(c, stub::RegisterIntrHandler), intr, 1, mod(c, fn::VblankEnd), mod(c, g_vblank));
    call(c, mod(c, stub::SetTimerMode), t, 0);
    call(c, mod(c, stub::SetTimerCompare), t, compare);
    call(c, mod(c, stub::SetTimerCounter), t, 0);
    call(c, mod(c, stub::SetTimerMode), t, mode);
    call(c, mod(c, stub::EnableIntr), intr);
    st32(c, mod(c, g_vblank) + 0x18, t);
    st32(c, mod(c, g_vblank) + 0x1C, intr);
}
