// rwa 0x9C30 BindingCallOutput(Object *o, const Binding *b, index, void *value): a tail call of the binding's output
// handler index: entry = b's outputs (b+8) + 8 * index; entry.fn(o, entry.classIndex (u16 at +4), value).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9C30, BindingCallOutput)
{
    const uint32_t e = ld32(c, arg(c, 1) + 8) + 8 * arg(c, 2);
    c.v0 = ld32(c, e); // jr v0
    call(c, ld32(c, e), arg(c, 0), ld16(c, e + 4), arg(c, 3), arg(c, 3));
}
