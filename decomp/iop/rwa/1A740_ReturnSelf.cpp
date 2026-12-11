// rwa 0x1A740 ReturnSelf(object): returns object. Used as a do-nothing entry in handler tables.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1A740, ReturnSelf)
{
    ret(c, arg(c, 0));
}
