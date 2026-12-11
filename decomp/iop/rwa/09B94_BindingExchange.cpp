// rwa 0x9B94 BindingExchange(Object *a, value, Object *b, value2): passes value2 to b's output 1 (through b's
// binding at +0x40), then value to a's input 1 (through a's binding), using one stack word for both.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BindingCallOutput = 0x9C30, BindingCallInput = 0x9C0C;

IOP_DECOMP(rwa, 0x9B94, BindingExchange)
{
    const uint32_t a = arg(c, 0), value = arg(c, 1), b = arg(c, 2);
    const uint32_t f = frame(c, 0x28);
    st32(c, f + 0x20, arg(c, 3));
    call(c, mod(c, BindingCallOutput), b, ld32(c, b + 0x40), 1, f + 0x20);
    st32(c, f + 0x20, value);
    call(c, mod(c, BindingCallInput), a, ld32(c, a + 0x40), 1, f + 0x20);
}
