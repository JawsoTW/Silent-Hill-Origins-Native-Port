// rwa 0x114BC SampleStreamStop(Obj *o): takes the object's stream source (s = o + 0x40, source at s+0xB0) off its
// list when a block is out (s+0x98). When it was already being moved (StreamRemove returned 0), its done event is
// turned into a wakeup of this thread and the thread sleeps until the transfer ends. v0 is whatever the last call
// left.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t StreamRemove = 0xDD54;

IOP_DECOMP(rwa, 0x114BC, SampleStreamStop)
{
    const uint32_t s = arg(c, 0) + 0x40;
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    uint32_t removed = 1;
    if (ld32(c, s + 0x98) != 0)
    {
        removed = call(c, mod(c, StreamRemove), s + 0xB0);
        if (removed == 0)
        {
            st32(c, s + 0xB0 + stream::sDone + event::kind, event::kWakeup);
            st32(c, s + 0xB0 + stream::sDone + event::fn, call(c, mod(c, stub::GetThreadId)));
        }
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    if (removed == 0)
        call(c, mod(c, stub::SleepThread));
}
