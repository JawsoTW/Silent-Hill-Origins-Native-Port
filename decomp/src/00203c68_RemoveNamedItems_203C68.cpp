// 0x203C68 RemoveNamedItems(obj, name): goes through obj's item list (+0xC: {+0 count, +4 first, +8 last}, nodes
// {+0 item, +4 next, +8 prev}). An item whose first virtual (+0x10 / +0x14) answers 0 and whose second (+0x18 /
// +0x1C) gives something with a name (+0xC) that the compare at 0x7310B8 says differs from name (non-zero) is
// taken out: the first node holding it is unlinked and freed (count - 1), and the item gets its deleting
// destructor (+8 / +0xC, flags 3). The virtuals are called on the item moved by the vtable's 16-bit offset.
// Returns what the game leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x203C68, RemoveNamedItems, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{20, 0x20}, {16, 0x60}, {17, 0x50}, {18, 0x40}, {19, 0x30}, {21, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    if (name == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t list = obj + 0xCu;
    uint32_t v0 = list;
    // a virtual call: vtable +off holds the 16-bit this adjustment, +off+4 the function
    const auto virt = [&](uint32_t item, uint32_t off, std::initializer_list<uint32_t> more) {
        const uint32_t vt = g.ld32(item);
        const uint32_t self = item + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + off)));
        const uint32_t fn = g.ld32(vt + off + 4u);
        setReg(ctx, 3, vt);
        if (more.size() == 0)
            return call(rdram, ctx, runtime, fn, {self});
        return call(rdram, ctx, runtime, fn, {self, *more.begin()});
    };

    for (uint32_t node = g.ld32(list + 4u); node != 0;)
    {
        const uint32_t item = g.ld32(node);
        v0 = virt(item, 0x10u, {});
        if (v0 != 0)
        {
            node = g.ld32(node + 4u);
            continue;
        }
        v0 = virt(item, 0x18u, {});
        const uint32_t itemName = g.ld32(v0 + 0xCu);
        setReg(ctx, 5, itemName);
        if (itemName == 0)
        {
            node = g.ld32(node + 4u);
            continue;
        }
        v0 = call(rdram, ctx, runtime, g.ld32(0x7310B8u), {name, itemName});
        if (v0 == 0)
        {
            node = g.ld32(node + 4u);
            continue;
        }

        const uint32_t next = g.ld32(node + 4u);
        uint32_t found = g.ld32(list + 4u);
        if (found != 0)
        {
            const uint32_t want = g.ld32(node);
            setReg(ctx, 3, want);
            for (;;)
            {
                v0 = g.ld32(found);
                if (v0 == want)
                    break;
                found = g.ld32(found + 4u);
                if (found == 0)
                    break;
            }
        }
        if (found != 0)
        {
            const uint32_t prev = g.ld32(found + 8u), after = g.ld32(found + 4u);
            if (prev == 0)
                g.st32(list + 4u, after);
            else
                g.st32(prev + 4u, after);
            const uint32_t after2 = g.ld32(found + 4u), prev2 = g.ld32(found + 8u);
            if (after2 == 0)
                g.st32(list + 8u, prev2);
            else
                g.st32(after2 + 8u, prev2);
            call(rdram, ctx, runtime, 0x2022E0u, {found}); // OperatorDelete
            v0 = g.ld32(list) - 1u;
            g.st32(list, v0);
        }
        if (item != 0)
        {
            setReg(ctx, 5, 3u);
            v0 = virt(item, 8u, {3u}); // deleting destructor
        }
        node = next;
    }
    ret(ctx, v0);
}
