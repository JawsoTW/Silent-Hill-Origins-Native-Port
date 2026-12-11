// rwa 0x6428 int ObjectSuspend(Object *o, int childrenOnly): calls the class's suspend method of o (unless
// childrenOnly) and of each of its direct children, passing childrenOnly on. Returns o, or 0 when any of them
// returned 0.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x6428, ObjectSuspend)
{
    const uint32_t o = arg(c, 0), childrenOnly = arg(c, 1);
    frame(c, 0x20);
    uint32_t result = o;
    if (childrenOnly == 0)
    {
        const uint32_t m = ld32(c, ld32(c, o + rwobj::cls) + rwclass::suspend);
        if (m != 0 && call(c, m, o, childrenOnly) == 0)
            result = 0;
    }
    const uint32_t head = o + rwobj::children;
    for (uint32_t lk = ld32(c, head); lk != head;)
    {
        const uint32_t child = lk - rwobj::childLink;
        lk = ld32(c, lk);
        const uint32_t m = ld32(c, ld32(c, child + rwobj::cls) + rwclass::suspend);
        if (m != 0 && call(c, m, child, childrenOnly) == 0)
            result = 0;
    }
    ret(c, result);
}
