// padman 0x2C54 MainModeThread(): the thread for a main-mode request (state 4, flag 8): enters config mode, sets the main mode
// (+0x16A, +0x16B), exits config mode, then ends with the pad ready again.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x2C54, MainModeThread)
{
    const uint32_t f = frame(c, 0x68);
    call(c, mod(c, stub::ReferThreadStatus), 0, f + 0x10);
    const uint32_t p = ld32(c, f + 0x14); // the thread's option word
    // waits for the next step (flag 0x8) and runs it until it works; from the 10th failure on, the request
    // ends (+0x17E = 1, state 1) and the thread exits
    auto retry = [&](auto step)
    {
        uint32_t tries = 0;
        for (;;)
        {
            call(c, mod(c, fn::WaitEvent), ld32(c, p + 0x1A8), 0x8, 0x10, 0);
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
    retry([&] { return call(c, mod(c, fn::PadSetMainMode), p); });
    retry([&] { return call(c, mod(c, fn::PadExitConfig), p); });
    st16(c, p + 0x1B0, 1);
    call(c, mod(c, stub::ExitThread));
}
