// rwa 0x14150 Object *FinishGetter13D28(Object *o, index, Request *r): PlayerFinishGetter(o, 0, r), then the
// callback record r->out (r+4) gets fn 0x13D28 and argument o: { o, 0x13D28, o }. Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerFinishGetter = 0x9B54, fn_13D28 = 0x13D28;

IOP_DECOMP(rwa, 0x14150, FinishGetter13D28)
{
    const uint32_t o = arg(c, 0), r = arg(c, 2);
    frame(c, 0x20);
    call(c, mod(c, PlayerFinishGetter), o, 0, r);
    st32(c, ld32(c, r + 4) + 4, mod(c, fn_13D28));
    st32(c, ld32(c, r + 4) + 8, o);
    ret(c, o);
}
