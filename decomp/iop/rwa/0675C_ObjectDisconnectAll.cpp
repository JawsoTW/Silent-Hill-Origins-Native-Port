// rwa 0x675C ObjectDisconnectAll(Object *o, int kind): ObjectDisconnectPort on every input (kind 1) or every
// output of o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ObjectDisconnectPort = 0x65A8;

IOP_DECOMP(rwa, 0x675C, ObjectDisconnectAll)
{
    const uint32_t o = arg(c, 0), kind = arg(c, 1);
    frame(c, 0x28);
    const uint32_t ports = ld32(c, ld32(c, o + rwobj::cls) + rwclass::ports);
    const uint32_t count = kind == 1 ? ld16(c, ports + 0xC) : ld16(c, ports + 0xE);
    for (uint32_t i = 0; i < count; ++i)
        call(c, mod(c, ObjectDisconnectPort), o, i, kind);
}
