// rwa 0x1B51C ChildSetInput2(Object *x, value): input 2 of x's binding (+0x40) = value (a tail call to
// BindingSetInput).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BindingSetInput = 0x9C90;

IOP_DECOMP(rwa, 0x1B51C, ChildSetInput2)
{
    const uint32_t x = arg(c, 0), value = arg(c, 1);
    call(c, mod(c, BindingSetInput), x, ld32(c, x + 0x40), 2, value);
}
