// rwa 0x48D4 Class *ClassWalk(Class *root, Class **parent, callback, void *ctx, int withRoot): depth-first
// search of the class tree under root (g_rootClass when 0) for the first class where callback(parent, class,
// ctx) returns 1; root itself is tried first when withRoot is 1. Returns that class and sets *parent (when
// given) to the class it is listed under (root for root itself); 0 and *parent = 0 when none is found.
// Quirk kept: a match found in a deeper level returns without setting *parent here (the inner walk set it).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x48D4, ClassWalk)
{
    uint32_t root = arg(c, 0);
    const uint32_t parentOut = arg(c, 1), callback = arg(c, 2), ctx = arg(c, 3), withRoot = arg(c, 4);
    frame(c, 0x38);
    if (root == 0)
        root = ld32(c, mod(c, g_rootClass));

    if (withRoot == 1 && call(c, callback, root, root, ctx) == 1)
    {
        if (parentOut != 0)
            st32(c, parentOut, root);
        ret(c, root);
        return;
    }
    const uint32_t head = root + rwclass::children;
    for (uint32_t lk = ld32(c, head); lk != head; lk = ld32(c, lk))
    {
        const uint32_t child = lk - rwclass::childLink;
        if (call(c, callback, root, child, ctx) == 1)
        {
            if (parentOut != 0)
                st32(c, parentOut, root);
            ret(c, child);
            return;
        }
        const uint32_t found = call(c, mod(c, 0x48D4), child, parentOut, callback, ctx, 0);
        if (found != 0)
        {
            ret(c, found);
            return;
        }
    }
    if (parentOut != 0)
        st32(c, parentOut, 0);
    ret(c, 0);
}
