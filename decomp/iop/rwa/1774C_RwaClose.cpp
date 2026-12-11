// rwa 0x1774C RwaClose(void): when the core is open: stops the audio thread's loop (g_running = 0), takes the open
// semaphore (held until the thread lets it go), terminates the thread and deletes the open and audio semaphores.
// v0 is the last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t CoreIsOpen = 0x5180, ThreadTerminate = 0x1AA1C;
static constexpr uint32_t g_running = 0x1EF80, g_openSema = 0x27AE8, g_audioThread = 0x27ADC, g_audioSema = 0x27AD8;

IOP_DECOMP(rwa, 0x1774C, RwaClose)
{
    frame(c, 0x18);
    if (call(c, mod(c, CoreIsOpen)) == 0)
        return;
    st32(c, mod(c, g_running), 0);
    SemaphoreWait(c, mod(c, g_openSema));
    call(c, mod(c, ThreadTerminate), mod(c, g_audioThread));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_openSema)));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_audioSema)));
}
