// 0x267630 LinkSkinToHierarchy(skin, table): only for skin type 2 (+0xC; else returns 2). Looks up the skin's id
// (+4) in table's entries (20 bytes each from table +0, count at +4, id at +8) and stores the found entry's +0x10
// at +0x10 of skin->target (+0), or 0 when the id is 0; nothing when the table is empty or the id is not found.
// Then skin +0x10 = 0x267C98() (with the registers as the game leaves them), and that object's +0x30 = skin +8.
// Returns that object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x267630, LinkSkinToHierarchy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t skin = arg(ctx, 0), table = arg(ctx, 1);
    if (g.ld32(skin + 0xC) != 2)
    {
        setReg(ctx, 3, g.ld32(skin + 0xC));
        return ret(ctx, 2);
    }
    const uint32_t id = g.ld32(skin + 4);
    const uint32_t target = g.ld32(skin);
    setReg(ctx, 7, id);
    setReg(ctx, 4, target);
    if (id == 0)
        g.st32(target + 0x10, 0);
    else
    {
        const uint32_t count = g.ld32(table + 4);
        setReg(ctx, 6, 0);
        setReg(ctx, 8, count);
        setReg(ctx, 2, count);
        if (count != 0)
        {
            const uint32_t entries = g.ld32(table);
            setReg(ctx, 3, entries);
            setReg(ctx, 5, entries);
            const uint32_t first = g.ld32(entries + 8);
            setReg(ctx, 2, first);
            if (id == first)
            {
                const uint32_t v = g.ld32(entries + 0x10);
                setReg(ctx, 2, v);
                g.st32(target + 0x10, v);
            }
            else
            {
                uint32_t i = 0;
                for (;;)
                {
                    ++i;
                    setReg(ctx, 6, i);
                    if (!(i < count))
                    {
                        setReg(ctx, 2, 0x14);
                        break;
                    }
                    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(i)) * 0x14;
                    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
                    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
                    const uint32_t entry = static_cast<uint32_t>(product) + entries;
                    setReg(ctx, 2, entry);
                    const uint32_t eid = g.ld32(entry + 8);
                    setReg(ctx, 3, eid);
                    if (id == eid)
                    {
                        setReg(ctx, 6, i + 1);
                        const uint32_t v = g.ld32(entry + 0x10);
                        setReg(ctx, 2, v);
                        g.st32(target + 0x10, v);
                        break;
                    }
                }
            }
        }
    }
    const uint32_t made = call(rdram, ctx, runtime, 0x267C98u);
    const uint32_t parent = g.ld32(skin + 8);
    setReg(ctx, 3, parent);
    g.st32(skin + 0x10, made);
    g.st32(made + 0x30, parent);
    ctx->pc = reg(ctx, 31);
}
