// rwa 0x4EF4 void *ReturnArg0(void *x): the default port entry function: returns its argument.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x4EF4, ReturnArg0)
{
    ret(c, arg(c, 0));
}
