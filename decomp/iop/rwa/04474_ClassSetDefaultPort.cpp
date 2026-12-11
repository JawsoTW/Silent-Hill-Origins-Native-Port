// rwa 0x4474 Class *ClassSetDefaultPort(Class *cls, Port *port): makes port the class's default (ports[0])
// when the port accepts the class (PortAccepts(port, cls, 1)). Returns cls, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PortAccepts = 0x6CD8;

IOP_DECOMP(rwa, 0x4474, ClassSetDefaultPort)
{
    const uint32_t klass = arg(c, 0), port = arg(c, 1);
    frame(c, 0x20);
    if (call(c, mod(c, PortAccepts), port, klass, 1) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, ld32(c, klass + rwclass::ports), port);
    ret(c, klass);
}
