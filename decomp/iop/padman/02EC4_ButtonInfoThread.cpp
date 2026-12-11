// padman 0x2EC4 ButtonInfoThread(): the thread for a button-info request (state 6, flag 0x20): enters config mode, sends the button mask
// and the 12 button-info entries, exits config mode, marks the pressure info as set (+0x106 = 1) and ends with the
// pad ready again.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x2EC4, ButtonInfoThread)
{
    const uint32_t f = frame(c, 0x70);
    call(c, mod(c, stub::ReferThreadStatus), 0, f + 0x10);
    const uint32_t p = ld32(c, f + 0x14); // the thread's option word
    // waits for the next step (flag 0x20) and runs it until it works; from the 10th failure on, the request
    // ends (+0x17E = 1, state 1) and the thread exits
    auto retry = [&](auto step)
    {
        uint32_t tries = 0;
        for (;;)
        {
            call(c, mod(c, fn::WaitEvent), ld32(c, p + 0x1A8), 0x20, 0x10, 0);
            const bool ok = step() == 1;
            ++tries;
            if (ok)
                return;
            if (static_cast<int32_t>(tries) >= 10)
            {
                st16(c, p + 0x17E, 1);
                st16(c, p + 0x1B0, 1);
                call(c, mod(c, stub::ExitThread));
            }
        }
    };
    st16(c, p + 0x168, 0);
    st16(c, p + 0x17C, 5);
    retry([&] { return call(c, mod(c, fn::PadEnterConfig), ld8(c, p + 0xC1), p); });
    retry([&] { return call(c, mod(c, fn::PadSetButtonMask), p); });
    for (uint32_t i = 0; i < 12; ++i)
        retry([&] { return call(c, mod(c, fn::PadSetButtonInfo), i, p); });
    retry([&] { return call(c, mod(c, fn::PadExitConfig), p); });
    st16(c, p + 0x106, 1);
    st16(c, p + 0x1B0, 1);
    call(c, mod(c, stub::ExitThread));
}
