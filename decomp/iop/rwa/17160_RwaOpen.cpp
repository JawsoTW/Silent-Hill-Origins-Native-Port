// rwa 0x17160 int RwaOpen(void): opens the RenderWare Audio core (1 at once when it is already open): the core
// (fn_50EC(0, 0), kept in g_1DDC0; failing returns 0), the ports and classes (StreamPortCreate, fn_13344,
// fn_18388, PlayerPortCreate, Port27870Create, EeLinkClassCreate, fn_11FB8, AdmaClassCreate, fn_190F0), the
// semaphores 0x27AE8 (open), 0x27A78 (commands, with the empty command list 0x27A70) and 0x27AD8 (audio), and the
// audio thread 0x27ADC (AudioThread, priority 0x73, 16 KB stack), which it starts holding 0x27AE8. On a failure
// what was made is deleted again (the command semaphore taken first) and the core closed; returns 0. Returns 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t CoreIsOpen = 0x5180, CoreOpen = 0x50EC, CoreClose = 0x5190;
static constexpr uint32_t SemaphoreCreate = 0x1A8B0, ThreadCreate = 0x1A96C, ThreadStart = 0x1A9DC;
static constexpr uint32_t AudioThread = 0x1744C;
static constexpr uint32_t g_core = 0x1DDC0, g_openSema = 0x27AE8, g_commands = 0x27A70, g_commandSema = 0x27A78;
static constexpr uint32_t g_audioSema = 0x27AD8, g_audioThread = 0x27ADC;
static constexpr uint32_t makers[] = {0x9DF8, 0x13344, 0x18388, 0x16234, 0x162B0, 0x16870, 0x11FB8, 0x14AF0, 0x190F0};

IOP_DECOMP(rwa, 0x17160, RwaOpen)
{
    frame(c, 0x18);
    if (call(c, mod(c, CoreIsOpen)) != 0)
    {
        ret(c, 1);
        return;
    }
    st32(c, mod(c, g_core), call(c, mod(c, CoreOpen), 0, 0));
    if (ld32(c, mod(c, g_core)) == 0)
    {
        ret(c, 0);
        return;
    }
    for (uint32_t m : makers)
        call(c, mod(c, m));
    auto fail = [&](int stage) {
        if (stage >= 3)
            call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_audioSema)));
        if (stage >= 2)
        {
            SemaphoreWait(c, mod(c, g_commandSema));
            call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_commandSema)));
        }
        if (stage >= 1)
            call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_openSema)));
        call(c, mod(c, CoreClose));
        ret(c, 0);
    };
    if (call(c, mod(c, SemaphoreCreate), mod(c, g_openSema), 1, 1) == 0)
        return fail(0);
    st32(c, mod(c, g_commands) + link::next, mod(c, g_commands));
    st32(c, mod(c, g_commands) + link::prev, mod(c, g_commands));
    call(c, mod(c, SemaphoreCreate), mod(c, g_commandSema), 1, 1);
    if (static_cast<int32_t>(ld32(c, mod(c, g_commandSema))) <= 0)
        return fail(1);
    if (call(c, mod(c, SemaphoreCreate), mod(c, g_audioSema), 1, 1) == 0)
        return fail(2);
    if (call(c, mod(c, ThreadCreate), mod(c, g_audioThread), mod(c, AudioThread), 0x73, 0x4000) == 0)
        return fail(3);
    SemaphoreWait(c, mod(c, g_openSema));
    call(c, mod(c, ThreadStart), mod(c, g_audioThread), 0);
    ret(c, 1);
}
