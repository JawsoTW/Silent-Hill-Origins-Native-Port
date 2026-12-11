// rwa 0x1B75C StreamSetMode(Stream *st, const StreamDesc *d, mode): mode 2 first takes d[8] as +0x3C (with
// interrupts off). Every child gets mode as input 0: ChildFindDemux(st, ChildSetInput0, mode) for the ones before
// the match, then the match and its chain (+0x50; the match is used without a 0 check). v0 is left as the last
// call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ChildFindDemux = 0x1AC48, ChildSetInput0 = 0x1B748, BindingSetInput2 = 0x9CCC;

IOP_DECOMP(rwa, 0x1B75C, StreamSetMode)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1), mode = arg(c, 2);
    const uint32_t fr = frame(c, 0x28);
    if (mode == 2)
    {
        call(c, mod(c, stub::CpuSuspendIntr), fr + 0x24);
        st32(c, st + 0x3C, ld32(c, d + 8));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x24));
    }
    uint32_t x = call(c, mod(c, ChildFindDemux), st, mod(c, ChildSetInput0), mode);
    do
    {
        const uint32_t next = ld32(c, x + 0x50);
        call(c, mod(c, BindingSetInput2), x, ld32(c, x + 0x40), 0, mode);
        x = next;
    } while (x != 0);
}
