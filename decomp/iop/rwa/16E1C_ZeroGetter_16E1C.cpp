// rwa 0x16E1C Object *ZeroGetter_16E1C(Object *o, index, uint32_t *out): *out = 0. Returns o (an EE link output).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x16E1C, ZeroGetter_16E1C)
{
    const uint32_t o = arg(c, 0);
    st32(c, arg(c, 2), 0);
    ret(c, o);
}
