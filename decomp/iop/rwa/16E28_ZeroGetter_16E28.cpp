// rwa 0x16E28 Object *ZeroGetter_16E28(Object *o, index, uint32_t *out): *out = 0. Returns o (an EE link output).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x16E28, ZeroGetter_16E28)
{
    const uint32_t o = arg(c, 0);
    st32(c, arg(c, 2), 0);
    ret(c, o);
}
