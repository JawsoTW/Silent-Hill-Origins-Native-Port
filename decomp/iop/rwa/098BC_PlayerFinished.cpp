// rwa 0x98BC PlayerFinished(Object *o): a play pass ended. Unless the state is 1, the state follows the mode
// (mode 1 -> 3, 2 -> 6, 3 -> 4, others unchanged) and the pass count goes up; then the finish callback
// { fn, arg } is called as fn(o, arg) when there is one.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x98BC, PlayerFinished)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x18);
    const uint32_t d = ld32(c, o + rwobj::data);
    if (ld32(c, d + 0x28) != 1)
    {
        switch (ld32(c, d + 0x20))
        {
        case 3: st32(c, d + 0x28, 4); break;
        case 2: st32(c, d + 0x28, 6); break;
        case 1: st32(c, d + 0x28, 3); break;
        default: break;
        }
        st32(c, d + 0x24, ld32(c, d + 0x24) + 1);
    }
    const uint32_t cb = ld32(c, d + 0x2C);
    if (cb != 0)
    {
        c.v0 = ld32(c, cb); // jalr v0
        call(c, c.v0, o, ld32(c, cb + 4));
    }
}
