// 0x1EC5C0 KindRecord_1EC5C0(obj): the static record for the kind word at obj+0: kinds 0-7 give 0x6A1D70,
// 0x6A1D80, 0x6A1D90, 0x6A1DA0, 0x6A1DB0, 0x6A1DC8, 0x6A1DD8 and 0x6A1DE8 (the game goes through the jump table at
// 0x6A1E20), anything else gives 0x6A1D60. Starts past two dead instructions of the 0x1EC5B8 entry.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EC5C0, KindRecord_1EC5C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    static constexpr uint32_t kRecords[8] = {0x6A1D70u, 0x6A1D80u, 0x6A1D90u, 0x6A1DA0u,
                                             0x6A1DB0u, 0x6A1DC8u, 0x6A1DD8u, 0x6A1DE8u};
    const uint32_t kind = g.ld32(arg(ctx, 0));
    setReg(ctx, 4, kind);
    if (kind >= 8u)
    {
        setReg(ctx, 3, 0u);
        return ret(ctx, 0x6A1D60u);
    }
    const uint32_t slot = 0x6A1E20u + kind * 4u;
    setReg(ctx, 3, slot);
    setReg(ctx, 4, g.ld32(slot)); // the case's address
    ret(ctx, kRecords[kind]);
}
