// 0x1D72B8 LoadSounds_1D72B8(): registers the eleven sound slots 0x6F8860.. (8 bytes apart) with their names from
// 0x6A14E8.. through 0x1FE690(slot, name, bank); slots 4 and 7 use the bank 0x6A1558, the others none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D72B8, LoadSounds_1D72B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    static const uint32_t kNames[11] = {0x6A14E8u, 0x6A1500u, 0x6A1518u, 0x6A1530u, 0x6A1548u, 0x6A1568u,
                                        0x6A1580u, 0x6A1598u, 0x6A15A8u, 0x6A15C0u, 0x6A15D8u};
    const uint32_t kBank = 0x6A1558u;
    for (uint32_t k = 0; k < 11; ++k)
        call(rdram, ctx, runtime, 0x1FE690u, {0x6F8860u + k * 8u, kNames[k], (k == 4 || k == 7) ? kBank : 0u});
    retVoid(ctx);
}
