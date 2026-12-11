// 0x18B700 SyncName_18B700(obj): name = the player's (word 0x33870C)->+0xC->+0x54, or the default 0x698E28 when
// there is none; when it differs from obj's name at +8 (StrEqualNoCase (0x1971A0)(name, obj + 8) is 0):
// func_18A4E8 (0x18A4E8)(obj) when obj had a name, func_18A8A8 (0x18A8A8)(obj), copies the name in (func_206E68
// (0x206E68)(obj + 8, name, 0x20)), func_18A6C8 (0x18A6C8)(obj, obj + 8) and returns 1; 0 when they are equal
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18B700, SyncName_18B700, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), ownName = obj + 8;
    uint32_t name = g.ld32(g.ld32(g.ld32(0x33870Cu) + 0xC) + 0x54);
    if (name == 0)
        name = 0x698E28u;
    call(rdram, ctx, runtime, 0x1971A0u, {name, ownName});
    if (reg64(ctx, 2) != 0)
        return ret(ctx, 0);
    if (static_cast<int8_t>(g.ld8(ownName)) != 0)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x18A4E8u);
    }
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x18A8A8u);
    call(rdram, ctx, runtime, 0x206E68u, {ownName, name, 0x20});
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, ownName);
    call(rdram, ctx, runtime, 0x18A6C8u);
    ret(ctx, 1);
}
