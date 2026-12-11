// rwa 0x1A868 AtomicLoadMinus(const int *word, amount): reads *word with interrupts held off and returns it minus
// amount.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1A868, AtomicLoadMinus)
{
    const uint32_t word = arg(c, 0), amount = arg(c, 1);
    const uint32_t oldState = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), oldState);
    const uint32_t restore = ld32(c, oldState);
    const uint32_t value = ld32(c, word);
    call(c, mod(c, stub::CpuResumeIntr), restore);
    ret(c, value - amount);
}
