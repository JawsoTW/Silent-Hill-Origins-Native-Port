// rwa 0x4AA4 int ClassMatchGuid(Class *parent, Class *cls, const Guid *guid): the ClassWalk callback of
// ClassFindByGuid: 1 when cls has that GUID.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x4AA4, ClassMatchGuid)
{
    frame(c, 0x18);
    ret(c, call(c, mod(c, GuidCompare), ld32(c, arg(c, 1) + rwclass::guid), arg(c, 2)) == 0);
}
