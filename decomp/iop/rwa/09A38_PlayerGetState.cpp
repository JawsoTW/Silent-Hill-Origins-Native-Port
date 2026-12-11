// rwa 0x9A38 int PlayerGetState(Object *o): the play state, read through PlayerStateGetter.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerStateGetter = 0x9A60;

IOP_DECOMP(rwa, 0x9A38, PlayerGetState)
{
    const uint32_t f = frame(c, 0x20);
    call(c, mod(c, PlayerStateGetter), arg(c, 0), 0, f + 0x1C);
    ret(c, ld32(c, f + 0x1C));
}
