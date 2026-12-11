// rwa 0x18B54 Object *ReturnSelf_18B54(Object *o): returns o (the demultiplexer's resume).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x18B54, ReturnSelf_18B54)
{
    ret(c, arg(c, 0));
}
