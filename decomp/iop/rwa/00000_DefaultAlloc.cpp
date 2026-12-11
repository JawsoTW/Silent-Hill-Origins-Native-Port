// rwa 0x0 DefaultAlloc(size): the default allocation callback put in a new settings block: MemAlloc(size,
// 0x3080E).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC;

IOP_DECOMP(rwa, 0x0, DefaultAlloc)
{
    c.v0 = 0x30000; // what the original leaves in v0 (lui v0, 3) on its way to the tail call
    ret(c, call(c, mod(c, MemAlloc), arg(c, 0), 0x3080E, arg(c, 2), arg(c, 3)));
}
