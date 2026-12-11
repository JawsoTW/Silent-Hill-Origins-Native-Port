// 0x324650 GetEntry64 (table, i): entry i (0x40 bytes each) of the array at table->+0x1C when 0 <= i < table->+0x20; else returns what
// 0x324620 gives (the error path; registers passed through)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x324650, GetEntry64, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), i = arg(ctx, 1);
    // PS2RECOMP-QUIRK: bltz on i tests only its low 32 bits here; the real EE tests the whole 64-bit register
    if (static_cast<int32_t>(i) >= 0 &&
        static_cast<int64_t>(reg64(ctx, 5)) < static_cast<int64_t>(sext(g.ld32(table + 0x20))))
    {
        ret(ctx, g.ld32(table + 0x1C) + (i << 6));
        return;
    }
    (static_cast<void>(jal(rdram, ctx, runtime, 0x324620u)), retVoid(ctx));
}
