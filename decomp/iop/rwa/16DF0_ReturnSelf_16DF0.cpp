// rwa 0x16DF0 Object *ReturnSelf_16DF0(Object *o): returns o (a port entry of the EE link that does nothing).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x16DF0, ReturnSelf_16DF0)
{
    ret(c, arg(c, 0));
}
