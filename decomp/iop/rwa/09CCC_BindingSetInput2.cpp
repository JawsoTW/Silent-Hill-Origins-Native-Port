// rwa 0x9CCC BindingSetInput2(Object *o, const Binding *b, index, value): gives value to the binding's input handler
// index (by address: value is stored in the caller's a3 home slot, sp+0xC at entry). Returns what the handler
// returns. The same code as BindingSetInput.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9CCC, BindingSetInput2)
{
    const uint32_t home = c.sp + 0xC;
    st32(c, home, arg(c, 3));
    frame(c, 0x18);
    const uint32_t e = ld32(c, arg(c, 1) + 4) + 8 * arg(c, 2);
    c.v0 = ld32(c, e); // jalr v0
    call(c, ld32(c, e), arg(c, 0), ld16(c, e + 4), home);
}
