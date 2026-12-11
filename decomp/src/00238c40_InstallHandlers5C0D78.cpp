// 0x238C40 InstallHandlers5C0D78(table, n): 0x238160(table, n, 0x5C0D78, 28): fills the n-entry function table with
// the default handler, then sets the entries listed by the 28 {index, handler} pairs at 0x5C0D78. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238C40, InstallHandlers5C0D78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x238160u, {arg(ctx, 0), arg(ctx, 1), 0x5C0D78u, 0x1Cu});
    ret(ctx, 1);
}
