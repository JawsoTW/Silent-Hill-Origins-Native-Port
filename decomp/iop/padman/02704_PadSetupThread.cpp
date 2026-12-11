// padman 0x2704 PadSetupThread(): the setup thread of a pad (its pad is the thread's option word), one step per wake-up (flag 2): clears
// what is known, reads the id until it changes, enters config mode (or, after 10 tries, takes the pad as a plain
// one) and queries model, actuators, combinations and modes, sets the main mode and the actuator alignment, the
// button mask on a pressure pad, exits config mode and reads the id again; then marks the pad ready (+0x1B0 = 1)
// and ends. A step that fails 10 times in a row ends the thread with the pad back at state 1.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x2704, PadSetupThread)
{
    const uint32_t f = frame(c, 0x70);
    call(c, mod(c, stub::ReferThreadStatus), 0, f + 0x10);
    const uint32_t p = ld32(c, f + 0x14); // the thread's option word
    // waits for the next step and runs it until it works; from the 10th failure on, onFail() and ExitThread
    auto retry = [&](auto step, auto onFail)
    {
        uint32_t tries = 0;
        for (;;)
        {
            call(c, mod(c, fn::WaitEvent), ld32(c, p + 0x1A8), 2, 0x10, 0);
            const bool ok = step() == 1;
            ++tries;
            if (ok)
                return;
            if (static_cast<int32_t>(tries) >= 10)
            {
                onFail();
                call(c, mod(c, stub::ExitThread));
            }
        }
    };
    auto dropId = [&] { st8(c, p + 0xC1, 0); st16(c, p + 0x1B0, 1); };
    auto requestDone = [&] { st16(c, p + 0x17E, 1); st16(c, p + 0x1B0, 1); };

    static const uint16_t cleared[] = {0xC1, 0xC0, 0xC2, 0xC3, 0xC5, 0xC6};
    for (uint32_t b : cleared)
        st8(c, p + b, 0);
    st16(c, p + 0x168, 0);
    st16(c, p + 0x174, 0);
    st32(c, p + 0x188, 0);
    for (uint32_t i = 0; i < 4; ++i)
    {
        st8(c, p + 0xF0 + i, 0);
        st8(c, p + 0xF4 + i, 0);
    }
    st8(c, p + 0x176, 0);
    st8(c, p + 0x177, 1);
    for (uint32_t i = 2; i < 6; ++i)
        st8(c, p + 0x176 + i, 0xFF);
    for (int32_t i = 5; i >= 0; --i)
        st8(c, p + 0x16C + i, 0);
    st8(c, p + 0xC1, 0);

    // the id, until it reads as something new
    uint32_t id = 0xFF;
    for (;;)
    {
        call(c, mod(c, fn::WaitEvent), ld32(c, p + 0x1A8), 2, 0x10, 0);
        if (call(c, mod(c, fn::PadReadId), p) == 1 && ld8(c, p + 0xC1) != id)
        {
            id = ld8(c, p + 0xC1);
            st8(c, p + 0xC1, 0);
            st16(c, p + 0x17C, 5);
            break;
        }
        st16(c, p + 0x17C, 0);
        st8(c, p + 0xC7, 1);
    }
    if (ld8(c, p + 0xC7) != 0)
        for (int32_t i = 5; i >= 0; --i)
            st8(c, p + 0x176 + i, 0xFF);

    // config mode; a pad that never answers is a plain one
    for (uint32_t tries = 0;;)
    {
        call(c, mod(c, fn::WaitEvent), ld32(c, p + 0x1A8), 2, 0x10, 0);
        const bool ok = call(c, mod(c, fn::PadEnterConfig), id, p) == 1;
        ++tries;
        if (ok)
        {
            st8(c, p + 0xC0, 2);
            break;
        }
        if (static_cast<int32_t>(tries) >= 10)
        {
            st8(c, p + 0xC0, 1);
            st8(c, p + 0xC1, id);
            st16(c, p + 0x1B0, 1);
            call(c, mod(c, stub::ExitThread));
            break;
        }
    }

    retry([&] { return call(c, mod(c, fn::PadQueryModel), p); }, dropId);
    if (ld8(c, p + 0xC7) == 1)
    {
        if (ld8(c, p + 0xC4) != 0)
        {
            st8(c, p + 0x16A, 0);
            st8(c, p + 0x16B, 0);
            retry([&] { return call(c, mod(c, fn::PadSetMainMode), p); }, requestDone);
            st8(c, p + 0xC1, 0);
            st16(c, p + 0x1B0, 1);
            st8(c, p + 0xC7, 0);
            call(c, mod(c, stub::ExitThread));
        }
    }
    // per actuator, combination and mode: its info
    const struct { uint32_t count, query; } lists[] = {
        {0xC5, fn::PadQueryAct}, {0xC6, fn::PadQueryComb}, {0xC3, fn::PadQueryMode}};
    for (const auto &l : lists)
    {
        if (ld8(c, p + l.count) == 0)
            continue;
        uint32_t i = 0;
        do
            retry([&] { return call(c, mod(c, l.query), i & 0xFF, p); }, dropId);
        while ((++i & 0xFF) < ld8(c, p + l.count));
    }
    retry([&] { return call(c, mod(c, fn::PadSetActAlign), p); }, requestDone);
    if ((ld32(c, p + 0xC0) & 0x200FF) == 0x20002) // config mode and model bit 1 (+0xC2): a pressure pad
        retry([&] { return call(c, mod(c, fn::PadQueryButtonMask), p); }, dropId);
    retry([&] { return call(c, mod(c, fn::PadExitConfig), p); }, dropId);
    retry([&] { return call(c, mod(c, fn::PadReadId), p); }, dropId);

    const uint32_t done = ld8(c, p + 0xC1);
    st16(c, p + 0x17C, 5);
    st8(c, p + 0xC1, 0);
    st16(c, p + 0x1B0, 1);
    st8(c, p + 0xC7, 0);
    st8(c, p + 0xC1, done);
    call(c, mod(c, stub::ExitThread));
}
