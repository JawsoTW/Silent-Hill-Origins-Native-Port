// 0x1F6858 RunDestructorList(): __do_global_dtors: while the pointer at 0x5BEB20 points to a non-zero entry, the
// pointer steps on by 4 and that entry is called. Returns the pointer as last read (+4 once anything ran).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F6858, RunDestructorList, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 4, 0x5C0000u);
    uint32_t p = ld32(rdram, 0x5BEB20u);
    if (ld32(rdram, p) == 0)
    {
        setReg(ctx, 3, 0);
        ret(ctx, p);
        return;
    }
    uint32_t fn;
    do
    {
        p = ld32(rdram, 0x5BEB20u) + 4u;
        fn = ld32(rdram, p - 4u);
        st32(rdram, 0x5BEB20u, p);
        setReg(ctx, 2, p);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn);
        p = ld32(rdram, 0x5BEB20u);
        fn = ld32(rdram, p);
    } while (fn != 0);
    setReg(ctx, 3, fn);
    ret(ctx, p + 4u);
}
