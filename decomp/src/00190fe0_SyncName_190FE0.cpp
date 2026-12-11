// 0x190FE0 SyncName_190FE0(obj): name = the player's (word 0x33870C)->+0xC->+0x54; when it differs from obj's name
// at +0x7C (StrEqualNoCase (0x1971A0)(name, obj + 0x7C) is 0): func_191080 (0x191080)(obj, obj + 0x7C) when obj
// had a name, func_18F060 (0x18F060)(obj), copies the name in (func_206E68 (0x206E68)(obj + 0x7C, name, 0x20)),
// func_18EEE0 (0x18EEE0)(obj, obj + 0x7C) and returns 1; returns 0 when the names are equal
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190FE0, SyncName_190FE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), ownName = obj + 0x7C;
    const uint32_t name = g.ld32(g.ld32(g.ld32(0x33870Cu) + 0xC) + 0x54);
    call(rdram, ctx, runtime, 0x1971A0u, {name, ownName});
    if (reg64(ctx, 2) != 0)
        return ret(ctx, 0);
    if (static_cast<int8_t>(g.ld8(ownName)) != 0)
    {
        setReg64(ctx, 4, objWhole);
        setReg(ctx, 5, ownName);
        call(rdram, ctx, runtime, 0x191080u);
    }
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x18F060u);
    call(rdram, ctx, runtime, 0x206E68u, {ownName, name, 0x20});
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, ownName);
    call(rdram, ctx, runtime, 0x18EEE0u);
    ret(ctx, 1);
}
