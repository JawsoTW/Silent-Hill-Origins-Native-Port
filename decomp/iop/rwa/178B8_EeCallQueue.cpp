// rwa 0x178B8 EeCallQueue(EeCall *e, uint32_t *out, a2, a3, a4, a5, a6, const void *reply): queues a "make a
// handle" command for the audio thread on behalf of the EE. Takes e's semaphore (e[0], given back by EeCallDone),
// clears *out, keeps the arguments (e + 0x44: a2..a6) and the reply (32 bytes at e + 0x24, or no reply: e[0x30] = 0),
// and puts the command at e + 4 { kind 1, args e + 0x44, done record e + 0x1C, result out } at the head of the
// command list under its semaphore. v0 is the last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_commands = 0x27A70, g_commandSema = 0x27A78;

IOP_DECOMP(rwa, 0x178B8, EeCallQueue)
{
    const uint32_t e = arg(c, 0), out = arg(c, 1), a2 = arg(c, 2), a3 = arg(c, 3);
    const uint32_t a4 = arg(c, 4), a5 = arg(c, 5), a6 = arg(c, 6), reply = arg(c, 7);
    frame(c, 0x28);
    SemaphoreWait(c, e);
    st32(c, out, 0);
    st32(c, e + 0x44, a2);
    st32(c, e + 0x48, a3);
    st32(c, e + 0x4C, a4);
    st32(c, e + 0x50, a5);
    st32(c, e + 0x54, a6);
    if (reply != 0)
        call(c, mod(c, stub::memcpy), e + 0x24, reply, 0x20);
    else
        st32(c, e + 0x30, 0);
    st32(c, e + 0xC, 1);
    st32(c, e + 0x18, out);
    st32(c, e + 0x14, e + 0x1C);
    st32(c, e + 0x10, e + 0x44);
    SemaphoreWait(c, mod(c, g_commandSema));
    const uint32_t head = mod(c, g_commands), cmd = e + 4;
    st32(c, cmd + link::next, ld32(c, head + link::next));
    st32(c, cmd + link::prev, head);
    st32(c, ld32(c, head + link::next) + link::prev, cmd);
    st32(c, head + link::next, cmd);
    SemaphoreSignal(c, mod(c, g_commandSema));
}
