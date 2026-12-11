// 0x312048 CloseStream (s): frees its buffer (0x2DC200(s->+0x10)) unless s->+0xC says it is not owned, then 0x321170(s->+0) and
// 0x321130(s->+0) (delete the thread / semaphore it holds); returns what the last gave
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x312048, CloseStream, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    if (g.ld32(s + 0xC) == 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {g.ld32(s + 0x10)});
    jal(rdram, ctx, runtime, 0x321170u, {g.ld32(s)});
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321130u, {g.ld32(s)})), retVoid(ctx));
}
