// rwa 0x1B748 ChildSetInput0(Object *x, value): input 0 of x's binding (+0x40) = value (a tail call to
// BindingSetInput2).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BindingSetInput2 = 0x9CCC;

IOP_DECOMP(rwa, 0x1B748, ChildSetInput0)
{
    const uint32_t x = arg(c, 0), value = arg(c, 1);
    call(c, mod(c, BindingSetInput2), x, ld32(c, x + 0x40), 0, value);
}
