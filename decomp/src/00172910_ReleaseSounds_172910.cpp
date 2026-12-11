// 0x172910 ReleaseSounds_172910(obj): the same code as ReleaseSounds_1727F0 (0x1727F0): stops the sound handle
// +0x5C, then for each of the 5 names at 0x3386D8 asks the table entry 0x3386D0 (FindOrCreate_6B4144 0x1F48D0,
// FindOrAddByName (0x1F4F58)(.., 0x3386D0, 0), Call1F5340Kind1 (0x1F4D20)(.., name, &flag)) and when the flag comes
// back set stops the matching handle obj+0x64 + k*8. A handle is stopped with {handle, 0} to NotifyAndRelease
// (0x1FF460) unless it is the null one (0x701A70) or empty.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x172910, ReleaseSounds_172910, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t pair = frame.at(0), flag = frame.at(0x10);
    if (const uint32_t handle = g.ld32(obj + 0x5C); handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(pair, handle);
        g.st32(pair + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    }
    for (uint32_t k = 0; k < 5; ++k)
    {
        g.st32(flag, 0);
        const uint32_t key = g.ld32(0x3386D0u), name = g.ld32(0x3386D8u + k * 4);
        if (const uint32_t table = call(rdram, ctx, runtime, 0x1F48D0u); table != 0)
            if (const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {table, key, 0}); entry != 0)
                call(rdram, ctx, runtime, 0x1F4D20u, {entry, name, flag});
        const uint32_t none = g.ld32(0x701A70u);
        setReg(ctx, 2, none);
        if (g.ld32(flag) == 0)
            continue;
        const uint32_t handle = g.ld32(obj + 0x64 + k * 8);
        if (handle == none)
            continue;
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) == 0)
            continue;
        g.st32(pair, handle);
        g.st32(pair + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    }
    retVoid(ctx);
}
