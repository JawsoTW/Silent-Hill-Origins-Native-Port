// rwa 0x64E8 int ObjectResume(Object *o, int childrenOnly): calls the class's resume method of o (unless
// childrenOnly) and of each of its direct children, passing childrenOnly on. Returns o, or 0 when any of them
// returned 0.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x64E8, ObjectResume)
{
    const uint32_t o = arg(c, 0), childrenOnly = arg(c, 1);
    frame(c, 0x20);
    uint32_t result = o;
    if (childrenOnly == 0)
    {
        const uint32_t m = ld32(c, ld32(c, o + rwobj::cls) + rwclass::resume);
        if (m != 0 && call(c, m, o, childrenOnly) == 0)
            result = 0;
    }
    const uint32_t head = o + rwobj::children;
    for (uint32_t lk = ld32(c, head); lk != head;)
    {
        const uint32_t child = lk - rwobj::childLink;
        lk = ld32(c, lk);
        const uint32_t m = ld32(c, ld32(c, child + rwobj::cls) + rwclass::resume);
        if (m != 0 && call(c, m, child, childrenOnly) == 0)
            result = 0;
    }
    ret(c, result);
}
