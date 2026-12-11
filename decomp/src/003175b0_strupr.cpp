// 0x3175B0 strupr (s): newlib's strupr: every lower-case (ctype bit 2) char (newlib ctype table 0x6B11D1, indexed by the
// signed char) goes through toupper (0x31E708); returns s
#include "decomp_d.h"

PS2X_DECOMP(0x3175B0, strupr, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    for (uint32_t p = s; g.ld8(p) != 0; ++p)
    {
        const uint32_t c = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(p))));
        if ((g.ld8(c + 0x6B11D1u) & 2u) != 0)
            g.st8(p, static_cast<uint8_t>(jal(rdram, ctx, runtime, 0x31E708u, {c})));
    }
    ret(ctx, s);
}
