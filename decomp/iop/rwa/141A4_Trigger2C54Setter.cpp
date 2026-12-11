// rwa 0x141A4 Object *Trigger2C54Setter(Object *o, index, const int *value): when *value is non-zero, calls
// fn_2C54(o + 0x74). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t fn_2C54 = 0x2C54;

IOP_DECOMP(rwa, 0x141A4, Trigger2C54Setter)
{
    const uint32_t o = arg(c, 0), value = arg(c, 2);
    frame(c, 0x18);
    if (ld32(c, value) != 0)
        call(c, mod(c, fn_2C54), o + 0x74);
    ret(c, o);
}
