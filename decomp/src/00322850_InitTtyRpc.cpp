// 0x322850 InitTtyRpc (): 0x3215A0(0), then the TTY channel record at 0x729C10: +0 = 0x328480(0x210, record, 0x322470) (0 when negative);
// +4/+8/+0xC = 0, +0x14 = 0x20729D80, +0x10 = the uncached request 0x20729C40 (half +4 = 0x210, bytes +6 = 'E', +7 = 'H',
// +8 = 0, half +2 = 0), +0x18 = 0x3223C8(0x100); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x322850, InitTtyRpc, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rec = 0x729C10u;
    jal(rdram, ctx, runtime, 0x3215A0u, {0u});
    const uint32_t id = jal(rdram, ctx, runtime, 0x328480u, {0x210u, rec, 0x322470u});
    g.st32(rec, id);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(g.ld32(rec)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t req = 0x729C40u | 0x20000000u;
    g.st32(rec + 0xC, 0);
    g.st32(rec + 4, 0);
    g.st32(rec + 8, 0);
    g.st32(rec + 0x14, 0x729D80u | 0x20000000u);
    g.st32(rec + 0x10, req);
    g.st16(req + 4, 0x210);
    g.st8(req + 6, 0x45);
    g.st8(req + 7, 0x48);
    g.st32(req + 8, 0);
    g.st16(req + 2, 0);
    g.st32(rec + 0x18, jal(rdram, ctx, runtime, 0x3223C8u, {0x100u}));
    ret(ctx, 1);
}
