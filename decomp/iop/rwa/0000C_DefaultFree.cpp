// rwa 0xC DefaultFree(block): the default free callback put in a new settings block: MemFree(block).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0xC, DefaultFree)
{
    ret(c, call(c, mod(c, MemFree), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
