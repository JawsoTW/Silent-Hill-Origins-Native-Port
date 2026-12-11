// rwa 0x11764 int SampleStreamHeld(Obj *o): returns the object's hold flag (o+0x140). Leaf.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x11764, SampleStreamHeld)
{
    ret(c, ld32(c, arg(c, 0) + 0x140));
}
