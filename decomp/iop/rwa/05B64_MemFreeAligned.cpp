// rwa 0x5B64 MemFreeAligned(block): frees a MemAllocAligned block through the real pointer stored before it (a
// tail call to MemFree).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x5B64, MemFreeAligned)
{
    ret(c, call(c, mod(c, MemFree), ld32(c, arg(c, 0) - 4), arg(c, 1), arg(c, 2), arg(c, 3)));
}
