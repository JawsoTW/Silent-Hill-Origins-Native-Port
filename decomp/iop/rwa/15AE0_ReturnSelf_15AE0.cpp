// rwa 0x15AE0 Object *ReturnSelf_15AE0(Object *o): returns o (an AutoDMA port entry that does nothing).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x15AE0, ReturnSelf_15AE0)
{
    ret(c, arg(c, 0));
}
