// rwa 0x9A60 Object *PlayerStateGetter(Object *o, index, int *out): the "state" output of a player:
// *out = the play state (data +0x28). Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9A60, PlayerStateGetter)
{
    const uint32_t o = arg(c, 0);
    st32(c, arg(c, 2), ld32(c, ld32(c, o + rwobj::data) + 0x28));
    ret(c, o);
}
