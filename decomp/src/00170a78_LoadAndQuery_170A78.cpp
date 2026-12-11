// 0x170A78 LoadAndQuery_170A78(mode): mode 0 just returns 1. Otherwise a word on the stack is cleared, the table
// GetTable68EA90 (0x139120)(0) is taken, and when FindOrCreate_6B4144 (0x1F48D0)() gives a set that has the entry
// 0x6952C8 (func_1F4F58 (0x1F4F58)(set, 0x6952C8, 0)), Call1F5340Kind2 (0x1F4D48)(entry, table, &word) runs. Modes 1
// and 2 then return Global338974_17F600 (0x17F600)(), all others 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x170A78, LoadAndQuery_170A78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t mode = static_cast<int64_t>(reg64(ctx, 4));
    const Frame frame(ctx, 0x60);
    if (mode == 0)
        return ret(ctx, 1u);
    const uint32_t word = frame.at(0);
    g.st32(word, 0);
    call(rdram, ctx, runtime, 0x139120u, {0});
    const uint64_t table = reg64(ctx, 2);
    call(rdram, ctx, runtime, 0x1F48D0u);
    if (const uint64_t set = reg64(ctx, 2); set != 0)
    {
        setReg64(ctx, 4, set);
        setReg(ctx, 5, 0x6952C8u);
        setReg(ctx, 6, 0);
        call(rdram, ctx, runtime, 0x1F4F58u);
        if (const uint64_t entry = reg64(ctx, 2); entry != 0)
        {
            setReg64(ctx, 4, entry);
            setReg64(ctx, 5, table);
            setReg(ctx, 6, word);
            call(rdram, ctx, runtime, 0x1F4D48u);
        }
    }
    if (mode == 1 || mode == 2)
    {
        call(rdram, ctx, runtime, 0x17F600u);
        return retVoid(ctx);
    }
    ret(ctx, 1u);
}
