// rwa 0x9A20 int PlayerReleaseBinding(Player *p): a tail call of PortRelease(p->binding at +0x40).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PortRelease = 0x6C60;

IOP_DECOMP(rwa, 0x9A20, PlayerReleaseBinding)
{
    call(c, mod(c, PortRelease), ld32(c, arg(c, 0) + 0x40), c.a[1], c.a[2], c.a[3]);
}
