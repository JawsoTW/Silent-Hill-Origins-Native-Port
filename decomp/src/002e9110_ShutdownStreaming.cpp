// 0x2E9110 ShutdownStreaming (): clears gp-0x7398, 0x323F90(1), clears gp-0x6F90; when the state at gp-0x726C is 2, 0x321340(sema) and (if still
// 2) 0x321360(sema) with sema = the word at gp-0x6F88; then 0x312048(0x708BC0), 0x321330 on both semaphores (gp-0x6F88,
// gp-0x6F84) and clears gp-0x73A8
#include "decomp_d.h"

PS2X_DECOMP(0x2E9110, ShutdownStreaming, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x7398, 0);
    jal(rdram, ctx, runtime, 0x323F90u, {1u});
    g.st32(gp - 0x6F90, 0);
    const uint32_t state = g.ld32(gp - 0x726C);
    if (state == 2)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(gp - 0x6F88)});
        if (g.ld32(gp - 0x726C) == state)
            jal(rdram, ctx, runtime, 0x321360u, {g.ld32(gp - 0x6F88)});
    }
    jal(rdram, ctx, runtime, 0x312048u, {0x708BC0u});
    jal(rdram, ctx, runtime, 0x321330u, {g.ld32(gp - 0x6F88)});
    jal(rdram, ctx, runtime, 0x321330u, {g.ld32(gp - 0x6F84)});
    g.st32(gp - 0x73A8, 0);
    retVoid(ctx);
}
