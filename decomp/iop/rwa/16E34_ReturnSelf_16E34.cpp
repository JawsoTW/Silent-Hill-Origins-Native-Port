// rwa 0x16E34 Object *ReturnSelf_16E34(Object *o): returns o (a port entry of the EE link that does nothing).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x16E34, ReturnSelf_16E34)
{
    ret(c, arg(c, 0));
}
