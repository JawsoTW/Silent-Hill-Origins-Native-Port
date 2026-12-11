// rwa 0x1A820 AtomicStore(int *word, value): *word = value with interrupts held off. Returns word.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1A820, AtomicStore)
{
    const uint32_t word = arg(c, 0), value = arg(c, 1);
    const uint32_t oldState = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), oldState);
    st32(c, word, value);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, oldState));
    ret(c, word);
}
