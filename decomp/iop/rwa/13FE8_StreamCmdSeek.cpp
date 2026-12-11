// rwa 0x13FE8 Object *StreamCmdSeek(Object *o, a1, const SeekRequest *r): the "seek" port entry:
// StreamPlayerSeek(o, r). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t StreamPlayerSeek = 0x13E40;

IOP_DECOMP(rwa, 0x13FE8, StreamCmdSeek)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, StreamPlayerSeek), o, arg(c, 2), arg(c, 2), arg(c, 3));
    ret(c, o);
}
