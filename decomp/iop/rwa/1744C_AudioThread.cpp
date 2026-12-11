// rwa 0x1744C int AudioThread(void): the audio thread. Holding the audio semaphore (0x27AD8) it repeats, while
// g_running (0x1EF80) is set: suspend the core (CoreSuspend), let go of the semaphore for a frame (DelayThread
// 16700 us), take it again, run the queued commands (CommandsRun), then with interrupts held off update both cores'
// keys (SpuSetKeys 0x1600 with 0x27530 / 0x27534, fn_11B94, SpuSetKeys 0x1500 with 0x27538 / 0x2753C), wait for
// the SPU2 to report the voices that ended (g_endxPending = 1, wait on g_endxSema), forget this frame's key-ons,
// fn_11B08, and resume the core. When stopped it does the commands / keys / wait part once more, closes the core,
// deletes the command semaphore (taken first) and signals the audio and open semaphores. Returns 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t CoreSuspend = 0x5224, CoreResume = 0x5258, CoreClose = 0x5190, CommandsRun = 0x16F04;
static constexpr uint32_t SpuSetKeys = 0xA7CC, fn_11B94 = 0x11B94, fn_11B08 = 0x11B08;
static constexpr uint32_t g_audioSema = 0x27AD8, g_commandSema = 0x27A78, g_openSema = 0x27AE8;
static constexpr uint32_t g_intrState = 0x27A64, g_endxSema = 0x27A68, g_endxPending = 0x27A6C;
static constexpr uint32_t g_keyed0 = 0x27540, g_keyed1 = 0x27544, g_running = 0x1EF80;

// commands, keys, and the wait for the SPU2's end report
static void Frame(Ctx &c)
{
    call(c, mod(c, CommandsRun));
    call(c, mod(c, stub::CpuSuspendIntr), mod(c, g_intrState));
    call(c, mod(c, SpuSetKeys), 0x1600, mod(c, 0x27530), mod(c, 0x27534));
    call(c, mod(c, fn_11B94));
    call(c, mod(c, SpuSetKeys), 0x1500, mod(c, 0x27538), mod(c, 0x2753C));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, mod(c, g_intrState)));
    st32(c, mod(c, g_endxPending), 1);
    SemaphoreWait(c, mod(c, g_endxSema));
    st32(c, mod(c, g_keyed0), 0);
    st32(c, mod(c, g_keyed1), 0);
    call(c, mod(c, fn_11B08));
}

IOP_DECOMP(rwa, 0x1744C, AudioThread)
{
    frame(c, 0x18);
    SemaphoreWait(c, mod(c, g_audioSema));
    do
    {
        call(c, mod(c, CoreSuspend));
        SemaphoreSignal(c, mod(c, g_audioSema));
        call(c, mod(c, stub::DelayThread), 0x413C);
        SemaphoreWait(c, mod(c, g_audioSema));
        Frame(c);
        call(c, mod(c, CoreResume));
    } while (ld32(c, mod(c, g_running)) != 0);
    Frame(c);
    call(c, mod(c, CoreClose));
    SemaphoreWait(c, mod(c, g_commandSema));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_commandSema)));
    SemaphoreSignal(c, mod(c, g_audioSema));
    SemaphoreSignal(c, mod(c, g_openSema));
    ret(c, 0);
}
