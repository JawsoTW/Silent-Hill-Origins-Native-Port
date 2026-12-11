// rwa 0x1B004 int StreamStatus(Stream *st): the stream's state as the EE sees it: state 6 gives 9, states 2-4
// give 2, others 0. In state 5 it combines StreamChildrenState s with the source's output 3 v (the object at +0x14,
// its binding +0x70) by the mode +0x38: 1: 3 when both are 3, else 8; 2: s; 3: 5 when s is 5 and v is 5 or 3,
// else 4; other modes 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t StreamChildrenState = 0x1AE48, BindingGetOutput2 = 0x9D08;

IOP_DECOMP(rwa, 0x1B004, StreamStatus)
{
    const uint32_t st = arg(c, 0);
    frame(c, 0x20);
    const uint32_t state = ld32(c, st + 8);
    if (state != 5)
    {
        ret(c, state == 6 ? 9 : state == 2 || state == 3 || state == 4 ? 2 : 0);
        return;
    }
    const uint32_t s = call(c, mod(c, StreamChildrenState), st);
    uint32_t v = 0;
    const uint32_t now = ld32(c, st + 8);
    if (now == 5 || now == 4 || now == 3)
    {
        const uint32_t src = ld32(c, st + 0x14);
        v = call(c, mod(c, BindingGetOutput2), src, ld32(c, src + 0x70), 3);
    }
    switch (ld32(c, st + 0x38))
    {
    case 1:
        ret(c, v == 3 && s == 3 ? 3 : 8);
        return;
    case 2:
        ret(c, s);
        return;
    case 3:
        ret(c, (v == 5 || v == 3) && s == 5 ? 5 : 4);
        return;
    default:
        ret(c, 0);
    }
}
