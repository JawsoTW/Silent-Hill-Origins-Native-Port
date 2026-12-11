// 0x2F1358 PostRequest8Named (file, name): as PostRequest3 with request 8, after checking strlen(name) (0x312AE0) is below 0x80 (else 0x8101005B);
// the name is copied to 0x70F51C (strcpy 0x3129C8) before the thread is signalled
#include "decomp_d.h"

PS2X_DECOMP(0x2F1358, PostRequest8Named, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1);
    if (g.ld32(0x686338u) == 0)
    {
        ret(ctx, 0x81018001u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7F78u);
    const uint32_t h = reg(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0x81018002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x312AE0u, {name});
    if (!(reg64(ctx, 2) < 0x80))
    {
        ret(ctx, 0x8101005Bu);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F62Cu)});
    if (g.ld32(0x70F104u) != 0)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
        ret(ctx, 0x81010010u);
        return;
    }
    g.st32(0x70F100u, h);
    g.st32(0x70F104u, 8);
    jal(rdram, ctx, runtime, 0x3129C8u, {0x70F100u + 0x41C, name});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F624u)});
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x70F62Cu)});
    ret(ctx, 0);
}
