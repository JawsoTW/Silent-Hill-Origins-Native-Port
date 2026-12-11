// rwa 0x16E00 Object *ReturnSelf_16E00(Object *o): returns o (a port entry of the EE link that does nothing).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x16E00, ReturnSelf_16E00)
{
    ret(c, arg(c, 0));
}
