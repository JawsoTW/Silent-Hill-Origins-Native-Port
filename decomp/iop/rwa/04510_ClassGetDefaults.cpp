// rwa 0x4510 Class *ClassGetDefaults(Class *cls, void *settings): fills settings with the class's defaults.
// Returns cls, or 0 when the class has no defaults function.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x4510, ClassGetDefaults)
{
    const uint32_t klass = arg(c, 0);
    frame(c, 0x18);
    const uint32_t defaults = ld32(c, klass + rwclass::defaults);
    if (defaults == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, defaults, 0, arg(c, 1));
    ret(c, klass);
}
