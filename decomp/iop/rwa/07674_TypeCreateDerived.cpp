// rwa 0x7674 Type *TypeCreateDerived(const void *a, const void *b, Type *parent, Type *space, void *buffers):
// a Type of the parent's format marked derived (0x4000) with parent at +0x18. A missing a or b takes the
// parent's value. Quirks kept: the lookup was meant to walk up the parent chain but never moves, so it spins
// for ever when the parent has no such value but has a parent of its own; and once it has looked, the space
// argument is replaced by the parent's parent.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t TypeCreate = 0x72F0;

IOP_DECOMP(rwa, 0x7674, TypeCreateDerived)
{
    uint32_t a = arg(c, 0), b = arg(c, 1), space = arg(c, 3);
    const uint32_t parent = arg(c, 2), buffers = arg(c, 4);
    frame(c, 0x20);
    const uint32_t format = static_cast<uint32_t>(lds16(c, parent + type::format));
    if (a == 0)
        while (space != 0)
        {
            a = ld32(c, parent + type::valueA);
            space = ld32(c, parent + type::parent);
            if (a != 0)
                break;
        }
    if (b == 0)
        while (space != 0)
        {
            b = ld32(c, parent + type::valueB);
            space = ld32(c, parent + type::parent);
            if (b != 0)
                break;
        }
    const uint32_t t = call(c, mod(c, TypeCreate), format, a, b, space, buffers);
    if (t == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, t + type::parent, parent);
    st16(c, t + type::format, ld16(c, t + type::format) | 0x4000);
    ret(c, t);
}
