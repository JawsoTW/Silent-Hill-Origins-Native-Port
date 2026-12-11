// rwa 0x1AE48 int StreamChildrenState(Stream *st): what the children (list at +0x20; output 0 of each one's
// binding +0x40, BindingGetOutput2) add up to. States 2-4 give 2, state 6 and others 0. In state 5, by the mode
// +0x38: 1 (play): 3 when every child says 3, else 8; 2: 7 as soon as one says 7, else 3 when all say 3, else 6;
// 3: 5 when every child says 5, else 4; other modes 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BindingGetOutput2 = 0x9D08;

IOP_DECOMP(rwa, 0x1AE48, StreamChildrenState)
{
    const uint32_t st = arg(c, 0);
    frame(c, 0x28);
    const uint32_t state = ld32(c, st + 8);
    if (state != 5)
    {
        ret(c, state == 2 || state == 3 || state == 4 ? 2 : 0);
        return;
    }
    const uint32_t head = st + 0x20;
    auto out = [&](uint32_t link) { return call(c, mod(c, BindingGetOutput2), link - 0x44, ld32(c, link - 4), 0); };
    switch (ld32(c, st + 0x38))
    {
    case 1:
        for (uint32_t link = ld32(c, head); link != head; link = ld32(c, link))
            if (out(link) != 3)
            {
                ret(c, 8);
                return;
            }
        ret(c, 3);
        return;
    case 2:
    {
        uint32_t result = 6, all3 = 1;
        for (uint32_t link = ld32(c, head); link != head; link = ld32(c, link))
        {
            const uint32_t v = out(link);
            if (v == 7)
            {
                result = 7;
                break;
            }
            if (v != 3)
                all3 = 0;
        }
        ret(c, result == 6 && all3 == 1 ? 3 : result);
        return;
    }
    case 3:
        for (uint32_t link = ld32(c, head); link != head; link = ld32(c, link))
            if (out(link) != 5)
            {
                ret(c, 4);
                return;
            }
        ret(c, 5);
        return;
    default:
        ret(c, 0);
    }
}
