// 0x164248 Remove_164248(mgr, ent): removes a used entry (ent+0 set): clears every reference to it among mgr's 96
// slots (0x6C bytes from +0x3C0C; the pointer at +0x60 of a used slot), deletes ent+0x3C, destroys ent+0x20
// (DtorVcallOf24CB50 (0x1ED508)(it, 3)), then by its kind (the byte at ent+0x24's +4 + 4 * the byte ent+0x28):
// kind 3 destroys or flags the object +0x38 (Destroy_15CB28 (0x15CB28)(it, 3) unless 0x338664 is clear and its +0x38
// is set, then SetFlag34 (0x15CDD8) and it stays); other kinds destroy +0xC (Destroy_1081F0 (0x1081F0)(it, 3)),
// detach the model +4 (FindThenApply_17BA68 (0x17BA68)(the word 0x33870C, model), func_2557E0 (0x2557E0)) and, for
// kind 2, delete +0x38. A removed entry is cleared and counted off (mgr+0x6490). Either way the chained entry +0x60
// goes too (recursively).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x164248, Remove_164248, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mgr = arg(ctx, 0), ent = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    if (g.ld32(ent) == 0)
        return ret(ctx, 0u);
    for (uint32_t slot = mgr + 0x3C0C; static_cast<int32_t>(slot) < static_cast<int32_t>(mgr + 0x648C); slot += 0x6C)
        if (g.ld32(slot) != 0 && g.ld32(slot + 0x60) == ent)
            g.st32(slot + 0x60, 0);
    if (const uint32_t buffer = g.ld32(ent + 0x3C); buffer != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {buffer});
        g.st32(ent + 0x3C, 0);
    }
    const uint32_t resource = g.ld32(ent + 0x20);
    const uint32_t kinds = g.ld32(ent + 0x24), which = g.ld8(ent + 0x28);
    if (resource != 0)
    {
        call(rdram, ctx, runtime, 0x1ED508u, {resource, 3});
        g.st32(ent + 0x20, 0);
    }
    const uint32_t kind = kinds + 4 + which * 4;
    setReg(ctx, 4, 3);
    if (g.ld8(kind) == 3)
    {
        const uint32_t object = g.ld32(ent + 0x38);
        if (object != 0)
        {
            if (g.ld32(0x338664u) == 0 && g.ld32(object + 0x38) == 0)
            {
                call(rdram, ctx, runtime, 0x15CDD8u, {object});
                if (const uint32_t next = g.ld32(ent + 0x60); next != 0)
                    call(rdram, ctx, runtime, 0x164248u, {mgr, next});
                return retVoid(ctx);
            }
            call(rdram, ctx, runtime, 0x15CB28u, {object, 3});
            g.st32(ent + 0x38, 0);
        }
    }
    else
    {
        const uint32_t part = g.ld32(ent + 0xC);
        const uint32_t model = g.ld32(ent + 4);
        if (part != 0)
        {
            call(rdram, ctx, runtime, 0x1081F0u, {part, 3});
            g.st32(ent + 0xC, 0);
        }
        if (model != 0)
        {
            call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), model});
            call(rdram, ctx, runtime, 0x2557E0u, {model});
        }
        if (g.ld8(kind) == 2)
            call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(ent + 0x38)});
    }
    g.st32(ent, 0);
    const uint32_t left = g.ld32(mgr + 0x6490) - 1;
    g.st32(mgr + 0x6490, left);
    if (const uint32_t next = g.ld32(ent + 0x60); next != 0)
    {
        call(rdram, ctx, runtime, 0x164248u, {mgr, next});
        return retVoid(ctx);
    }
    ret(ctx, left);
}
