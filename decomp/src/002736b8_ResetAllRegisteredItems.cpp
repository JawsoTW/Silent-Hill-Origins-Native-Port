// 0x2736B8 ResetAllRegisteredItems(): for each entry on the list at 0x7053C8 (next +0) and each index below its
// count (+4, signed), gets the item from the entry's lookup (+0x14)(entry, index) and, if there is one whose state
// (+0x38) is not 1, calls its virtual slot 0x3C (jump table +0x50) with (item, 0). v0 is left as the game leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2736B8, ResetAllRegisteredItems, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kList = 0x7053C8u;
    setReg(ctx, 2, 0x700000u);
    for (uint32_t entry = g.ld32(kList); entry != 0; entry = g.ld32(entry))
    {
        setReg(ctx, 2, g.ld32(entry + 4u));
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(entry + 4u)); ++i)
        {
            const uint32_t lookup = g.ld32(entry + 0x14u);
            setReg(ctx, 4, entry);
            setReg(ctx, 5, static_cast<uint32_t>(i));
            call(rdram, ctx, runtime, lookup);
            const uint64_t item = reg64(ctx, 2);
            setReg64(ctx, 4, item);
            if (item != 0 && g.ld32(static_cast<uint32_t>(item) + 0x38u) != 1)
            {
                const uint32_t jumpTable = g.ld32(static_cast<uint32_t>(item) + 0x50u);
                setReg(ctx, 3, jumpTable);
                setReg64(ctx, 5, 0);
                call(rdram, ctx, runtime, g.ld32(jumpTable + 0x3Cu));
            }
            setReg(ctx, 2, i + 1 < static_cast<int32_t>(g.ld32(entry + 4u)) ? 1u : 0u);
        }
    }
    ctx->pc = reg(ctx, 31);
}
