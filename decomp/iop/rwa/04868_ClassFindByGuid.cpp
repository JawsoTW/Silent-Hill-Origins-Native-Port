// rwa 0x4868 Class *ClassFindByGuid(Class *root, const Guid *guid, Class **parent): the class with that GUID in
// the tree under root (root included), or 0; *parent (when given) = the class it is listed under.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ClassWalk = 0x48D4, ClassMatchGuid = 0x4AA4;

IOP_DECOMP(rwa, 0x4868, ClassFindByGuid)
{
    const uint32_t root = arg(c, 0), guid = arg(c, 1), parentOut = arg(c, 2);
    const uint32_t f = frame(c, 0x40);
    const uint32_t key = f + 0x2C, parent = f + 0x3C;
    call(c, mod(c, stub::memcpy), key, guid, 0x10);
    call(c, mod(c, ClassWalk), root, parent, mod(c, ClassMatchGuid), key, 1);
    if (parentOut != 0)
        st32(c, parentOut, ld32(c, parent));
}
