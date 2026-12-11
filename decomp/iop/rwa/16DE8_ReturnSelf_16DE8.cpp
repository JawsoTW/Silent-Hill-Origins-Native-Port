// rwa 0x16DE8 Object *ReturnSelf_16DE8(Object *o): returns o (a port entry of the EE link that does nothing).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x16DE8, ReturnSelf_16DE8)
{
    ret(c, arg(c, 0));
}
