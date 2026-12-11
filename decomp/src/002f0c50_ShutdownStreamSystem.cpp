// 0x2F0C50 ShutdownStreamSystem (): 0x81018001 when not running (0x686338); else stops a pending request (0x2F1B70(0, 0) when 0x70F104 is set), ends
// the stream thread (0x70F620: TerminateThread 0x321170, the message 0x6B00B8 when that fails, DeleteThread 0x321130),
// deletes the semaphores at 0x70F624, 0x70F628, 0x70F62C (0x321330; those not negative), closes the slots (0x2F71A8),
// clears 0x686338 and returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F0C50, ShutdownStreamSystem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ids = 0x70F620u;
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    if (g.ld32(0x70F104u) != 0)
        jal(rdram, ctx, runtime, 0x2F1B70u, {0u, 0u});
    const uint32_t thread = g.ld32(ids);
    if (static_cast<int32_t>(thread) >= 0)
    {
        jal(rdram, ctx, runtime, 0x321170u, {thread});
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(reg(ctx, 2)) < 0)
            jal(rdram, ctx, runtime, 0x323AF0u, {0x6B00B8u});
        jal(rdram, ctx, runtime, 0x321130u, {g.ld32(ids)});
    }
    for (uint32_t off : {4u, 8u, 0xCu})
    {
        const uint32_t sema = g.ld32(ids + off);
        if (static_cast<int32_t>(sema) >= 0)
            jal(rdram, ctx, runtime, 0x321330u, {sema});
    }
    jal(rdram, ctx, runtime, 0x2F71A8u);
    g.st32(0x686338u, 0);
    ret(ctx, 0);
}
