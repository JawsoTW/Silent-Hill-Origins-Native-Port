// 0x327DA8 StartTimer (id): the timer record at (id >> 10) * 64: 0x80008002 when id is negative or its low 10 bits are not the record's
// +8; 0x80000010 when it is the one at 0x6885AC; 1 when it runs already (bit 0 of +0xC); else +0x10 = now (0x327C10,
// 64-bit), sets bit 0 and, when bit 1 is set, links it in (0x3278A8(record)) and sets the alarm (0x327718(now)); 0
#include "decomp_d.h"

PS2X_DECOMP(0x327DA8, StartTimer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t id = reg64(ctx, 4);
    const uint32_t rec = (static_cast<uint32_t>(id) >> 10) << 6;
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(id) < 0 || (id & 0x3FFu) != sext(g.ld32(rec + 8)))
    {
        ret(ctx, 0x80008002u);
        return;
    }
    if (sext(g.ld32(0x6885ACu)) == id)
    {
        ret(ctx, 0x80000010u);
        return;
    }
    if (g.ld32(rec + 0xC) & 1)
    {
        ret(ctx, 1);
        return;
    }
    jal(rdram, ctx, runtime, 0x327C10u);
    const uint64_t now = reg64(ctx, 2);
    const uint32_t flags = g.ld32(rec + 0xC);
    g.st64(rec + 0x10, now);
    g.st32(rec + 0xC, flags | 1);
    if ((flags | 1) & 2)
    {
        jal(rdram, ctx, runtime, 0x3278A8u, {rec});
        setReg64(ctx, 4, now);
        jal(rdram, ctx, runtime, 0x327718u);
    }
    ret(ctx, 0);
}
