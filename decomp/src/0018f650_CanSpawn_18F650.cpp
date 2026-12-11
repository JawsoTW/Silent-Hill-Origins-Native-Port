// 0x18F650 CanSpawn_18F650(table, item): for an item of kind 1 (+0x50) with mode 1 (+0x54) it copies the name (the
// hook 0x7310BC gives its length; func_202490 (0x202490)(length + 1, 2), TerminateThenHook731098 (0x206E68)) with
// its last four characters cut, looks it up (func_18D858 (0x18D858)(table, table+0x4C, name, 0, 0, 0)), deletes
// the copy (OperatorDelete (0x2022E0)) and gives v0 = 1 when the entry's count +0x64 is below its limit +0x60 and
// the item's +0x58 is positive. For kind 3 (unless +0x60 is 999999) it formats the name with 0x6994A8 (the hook
// 0x73108C into a length + 5 block), looks it up in table+0x2C and gives v0 = 1 when the item's +0x64 is below its
// +0x60 and the entry's +0x58 is positive. Every other case gives 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18F650, CanSpawn_18F650, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), item = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const auto length = [&]() {
        const uint32_t hook = g.ld32(0x7310BCu);
        setReg(ctx, 2, hook);
        return call(rdram, ctx, runtime, hook, {item});
    };
    const uint32_t kind = g.ld32(item + 0x50);
    if (kind == 1)
    {
        if (g.ld32(item + 0x54) != 1)
            return ret(ctx, 0);
        uint32_t name = 0;
        if (item != 0 && g.ld8(item) != 0)
        {
            setReg(ctx, 3, 0x730000u);
            const uint32_t size = length() + 1;
            name = call(rdram, ctx, runtime, 0x202490u, {size, 2});
            call(rdram, ctx, runtime, 0x206E68u, {name, item, size});
            g.st8(name + size - 5, 0);
        }
        uint32_t entry = 0;
        if (name != 0)
        {
            entry = call(rdram, ctx, runtime, 0x18D858u, {table, table + 0x4C, name, 0, 0, 0});
            call(rdram, ctx, runtime, 0x2022E0u, {name});
        }
        const bool room = entry != 0 && static_cast<int32_t>(g.ld32(entry + 0x64)) <
                                            static_cast<int32_t>(g.ld32(entry + 0x60));
        const uint32_t positive = item != 0 && static_cast<int32_t>(g.ld32(item + 0x58)) > 0 ? 1 : 0;
        return ret(ctx, room ? positive : 0);
    }
    if (kind != 3 || g.ld32(item + 0x60) == 999999)
        return ret(ctx, 0);
    uint32_t name = 0;
    if (item != 0 && g.ld8(item) != 0)
    {
        setReg(ctx, 3, 0x73108Cu);
        const uint32_t size = length() + 5;
        name = call(rdram, ctx, runtime, 0x202490u, {size, 2});
        const uint32_t format = g.ld32(0x73108Cu);
        setReg(ctx, 2, format);
        call(rdram, ctx, runtime, format, {name, 0x6994A8u, item});
    }
    uint32_t entry = 0;
    if (name != 0)
    {
        entry = call(rdram, ctx, runtime, 0x18D858u, {table, table + 0x2C, name, 0, 0, 0});
        call(rdram, ctx, runtime, 0x2022E0u, {name});
    }
    const bool room = item != 0 && static_cast<int32_t>(g.ld32(item + 0x64)) <
                                       static_cast<int32_t>(g.ld32(item + 0x60));
    const uint32_t positive = entry != 0 && static_cast<int32_t>(g.ld32(entry + 0x58)) > 0 ? 1 : 0;
    ret(ctx, room ? positive : 0);
}
