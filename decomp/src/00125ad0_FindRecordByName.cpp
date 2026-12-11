// 0x125AD0 FindRecordByName(obj, name, id): len = the length of name up to a '.' (strchr (0x3126DC)) or the end
// (strlen (0x312AE0)), at most 32; for i below GetRecord60Word58 (0x103430)(obj, id): the first record whose name
// (CallFindByKey16Ex_1657B0 (0x1657B0)(the word at 0x338668, GetRecord60Word28 (0x103448)(obj, i, id))) matches for
// len characters (strncmp (0x312DE0)) gets OrRecord60Half48 (0x103480)(obj, id, i, 1) and i is returned; else
// 0xFFFF (also for an empty name)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125AD0, FindRecordByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), nameWhole = reg64(ctx, 5), idWhole = reg64(ctx, 6);
    setReg64(ctx, 4, nameWhole);
    setReg(ctx, 5, '.');
    call(rdram, ctx, runtime, 0x3126DCu);
    uint64_t len = sext(reg(ctx, 2) - static_cast<uint32_t>(nameWhole));
    if (reg64(ctx, 2) == 0)
    {
        setReg64(ctx, 4, nameWhole);
        call(rdram, ctx, runtime, 0x312AE0u);
        len = reg64(ctx, 2);
    }
    if (len == 0)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    if (!(static_cast<int64_t>(len) < 0x21))
        len = 0x20;
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, idWhole);
    call(rdram, ctx, runtime, 0x103430u);
    const uint64_t n = reg64(ctx, 2);
    if (n == 0)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    for (uint64_t i = 0; i < n; ++i)
    {
        setReg64(ctx, 4, objWhole);
        setReg64(ctx, 5, i);
        setReg64(ctx, 6, idWhole);
        call(rdram, ctx, runtime, 0x103448u);
        setReg(ctx, 4, g.ld32(0x338668u));
        setReg64(ctx, 5, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1657B0u);
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg64(ctx, 5, nameWhole);
        setReg64(ctx, 6, len);
        call(rdram, ctx, runtime, 0x312DE0u);
        if (reg64(ctx, 2) == 0)
        {
            setReg64(ctx, 4, objWhole);
            setReg64(ctx, 5, idWhole);
            setReg64(ctx, 6, i);
            setReg(ctx, 7, 1);
            call(rdram, ctx, runtime, 0x103480u);
            setReg64(ctx, 2, i);
            retVoid(ctx);
            return;
        }
    }
    ret(ctx, 0xFFFFu);
}
