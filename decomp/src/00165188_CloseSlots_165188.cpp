// 0x165188 CloseSlots_165188(obj, key): with the flag 0x338664 set meanwhile, goes through the 96 slots of 0x6C bytes
// at obj+0x3C0C while obj+0x6490 is set: a used slot (+0) whose owner +0x64 matches key (any when key is 0, or when
// the slot has none) gets its callback (+0x4C, called with the slot and +0x5C) and is closed (func_164248
// (0x164248)(obj, slot)). Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165188, CloseSlots_165188, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t key = reg64(ctx, 5); // compared as the whole register
    const Frame frame(ctx, 0x90);
    g.st32(0x338664u, 1);
    if (g.ld32(obj + 0x6490) != 0)
    {
        for (uint32_t slot = obj + 0x3C0C; slot < obj + 0x648C; slot += 0x6C)
        {
            if (g.ld32(slot) != 0)
            {
                const int64_t owner = static_cast<int32_t>(g.ld32(slot + 0x64));
                if (key == 0 || owner == 0 || static_cast<uint64_t>(owner) == key)
                {
                    if (const uint32_t callback = g.ld32(slot + 0x4C); callback != 0)
                    {
                        setReg(ctx, 4, slot);
                        setReg(ctx, 5, g.ld32(slot + 0x5C));
                        call(rdram, ctx, runtime, callback);
                    }
                    call(rdram, ctx, runtime, 0x164248u, {obj, slot});
                }
            }
            if (slot + 0x6C >= obj + 0x648C || g.ld32(obj + 0x6490) == 0)
                break;
        }
    }
    g.st32(0x338664u, 0);
    ret(ctx, 0u);
}
