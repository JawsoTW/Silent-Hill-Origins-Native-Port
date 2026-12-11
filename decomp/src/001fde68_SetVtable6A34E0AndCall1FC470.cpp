// 0x1FDE68 SetVtable6A34E0AndCall1FC470(obj): sets the vtable at +0x30 to 0x6A34E0 and tail-calls 0x1FC470(obj)
// (a base-class constructor/destructor step). The game's code starts 8 bytes after the bounds in funcs2.json.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FDE68, SetVtable6A34E0AndCall1FC470, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    setReg(ctx, 3, arg(ctx, 0));
    g.st32(arg(ctx, 0) + 0x30u, 0x6A34E0u);
    call(rdram, ctx, runtime, 0x1FC470u, {});
    retVoid(ctx);
}
