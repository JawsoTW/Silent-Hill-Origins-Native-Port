// rwa 0x16F04 CommandsRun(void): runs every command queued for the audio thread (list g_commands 0x27A70, taken
// from the tail under the semaphore g_commandSema 0x27A78). A command { link, kind (+8), args (+0xC), done (+0x10),
// result (+0x14) }: kind 1 makes a handle (HandleCreate with the class found by GUID args[0], args[1], args[2], the
// port found by GUID args[3], args[4]; *result = it, status 2 when that failed), kind 2 releases the handle
// g_27AD4 (HandleRelease(h, 0)); then the done callback { fn, arg } is called as fn(command, status, arg), status 1
// for success. v0 is the last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ClassFindByGuid = 0x4868, PortFind = 0x7264, HandleCreate = 0x552C, HandleRelease = 0x57C8;
static constexpr uint32_t g_commands = 0x27A70, g_commandSema = 0x27A78, g_27AD4 = 0x27AD4;

// the next command from the tail of the list (0 when it is empty), under the semaphore
static uint32_t TakeCommand(Ctx &c)
{
    uint32_t cmd = 0;
    SemaphoreWait(c, mod(c, g_commandSema));
    const uint32_t head = mod(c, g_commands);
    if (ld32(c, head + link::next) != head)
    {
        cmd = ld32(c, head + link::prev);
        st32(c, ld32(c, cmd + link::prev) + link::next, ld32(c, cmd + link::next));
        st32(c, ld32(c, cmd + link::next) + link::prev, ld32(c, cmd + link::prev));
    }
    SemaphoreSignal(c, mod(c, g_commandSema));
    return cmd;
}

IOP_DECOMP(rwa, 0x16F04, CommandsRun)
{
    frame(c, 0x30);
    for (uint32_t cmd = TakeCommand(c); cmd != 0; cmd = TakeCommand(c))
    {
        uint32_t status = 1;
        const uint32_t kind = ld32(c, cmd + 8);
        if (kind == 2)
            call(c, mod(c, HandleRelease), ld32(c, mod(c, g_27AD4)), 0);
        else if (kind == 1)
        {
            const uint32_t a = ld32(c, cmd + 0xC);
            const uint32_t cls = call(c, mod(c, ClassFindByGuid), 0, ld32(c, a + 0), 0);
            const uint32_t port = call(c, mod(c, PortFind), ld32(c, a + 0xC));
            st32(c, ld32(c, cmd + 0x14),
                 call(c, mod(c, HandleCreate), cls, ld32(c, a + 4), ld32(c, a + 8), port, ld32(c, a + 0x10)));
            if (ld32(c, ld32(c, cmd + 0x14)) == 0)
                status = 2;
        }
        const uint32_t done = ld32(c, cmd + 0x10);
        if (done != 0)
        {
            c.v0 = ld32(c, done + 0);
            if (c.v0 != 0)
                call(c, c.v0, cmd, status, ld32(c, done + 4));
        }
    }
}
