// rwa 0x4830 Class *ClassAllowsChild(Class *parent, Class *child): parent when child is one of the classes
// listed under it, else 0.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x4830, ClassAllowsChild)
{
    const uint32_t parent = arg(c, 0), child = arg(c, 1);
    const uint32_t head = parent + rwclass::children;
    for (uint32_t lk = ld32(c, head); lk != head; lk = ld32(c, lk))
        if (lk - rwclass::childLink == child)
        {
            ret(c, parent);
            return;
        }
    ret(c, 0);
}
