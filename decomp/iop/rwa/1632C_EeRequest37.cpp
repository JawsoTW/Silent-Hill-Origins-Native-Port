// rwa 0x1632C EeRequest37(a0, a1, a2): sends the EE command 0x37 (EeRequest(0, 0, 0, 0x37, 0, a2, a1, a0 + 0xB0))
// and returns its result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t EeRequest = 0x10EA0;

IOP_DECOMP(rwa, 0x1632C, EeRequest37)
{
    const uint32_t a0 = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2);
    frame(c, 0x28);
    call(c, mod(c, EeRequest), 0, 0, 0, 0x37, 0, a2, a1, a0 + 0xB0);
}
