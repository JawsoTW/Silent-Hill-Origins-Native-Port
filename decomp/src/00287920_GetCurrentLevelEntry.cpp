// 0x287920 GetCurrentLevelEntry(): the entry for the current count of the table at 0x7063B0: word +0x590 + 4 *
// (word +0x610) (see TakePendingLevel 0x287818).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x287920, GetCurrentLevelEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kBase = 0x7063B0u;
    const uint32_t entry = kBase + (g.ld32(kBase + 0x610u) << 2);
    setReg(ctx, 3, entry);
    return ret(ctx, g.ld32(entry + 0x590u));
}
