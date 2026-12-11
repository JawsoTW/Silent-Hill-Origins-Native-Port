// rwa 0x9C54 uint32_t BindingGetOutput(Object *o, const Binding *b, index): asks the binding's output handler index
// for its value (into a stack word) and returns it.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9C54, BindingGetOutput)
{
    const uint32_t f = frame(c, 0x20);
    const uint32_t e = ld32(c, arg(c, 1) + 8) + 8 * arg(c, 2);
    c.v0 = ld32(c, e); // jalr v0
    call(c, ld32(c, e), arg(c, 0), ld16(c, e + 4), f + 0x1C);
    ret(c, ld32(c, f + 0x1C));
}
