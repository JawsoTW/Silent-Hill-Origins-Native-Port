// 0x18AC48 FindOrAddNamed_18AC48(unused, owner, name, create): looks name up in owner's list (count +0x24, head
// +0x28, tail +0x2C; node {entry, next, prev}) by IdHash (0x197100)(name, -1) against entry+0x20 and
// StrEqualNoCase (0x1971A0). When it is missing and create is set, allocates a 0x34-byte entry (0x2023C0 (0x34, 2)),
// clears it, copies the name in (TerminateThenHook731098 (0x206E68)(entry, name, 0x20)), keeps its hash, sets +0x30 =
// 0x26 and appends it in a new 12-byte node (0x202160). v0 = the entry (0 when none).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18AC48, FindOrAddNamed_18AC48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 1);
    const uint64_t name = reg64(ctx, 6), create = reg64(ctx, 7);
    const Frame frame(ctx, 0x70);
    auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    auto hashOf = [&]() {
        setReg64(ctx, 4, name);
        setReg(ctx, 5, 0xFFFFFFFFu);
        call(rdram, ctx, runtime, 0x197100u);
        return reg64(ctx, 2);
    };
    uint32_t found = 0;
    if (owner != 0 && name != 0)
    {
        const uint64_t hash = hashOf();
        for (uint32_t node = g.ld32(owner + 0x28); node != 0; node = g.ld32(node + 4))
        {
            const uint32_t entry = g.ld32(node);
            if (hash != sx(g.ld32(entry + 0x20)))
                continue;
            setReg64(ctx, 4, name);
            setReg(ctx, 5, entry);
            if (call(rdram, ctx, runtime, 0x1971A0u) != 0)
            {
                found = entry;
                break;
            }
        }
    }
    if (create == 0 || found != 0 || name == 0 || owner == 0)
        return ret(ctx, found);
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x34, 2});
    g.st32(entry + 0x30, 0x26);
    for (uint32_t off : {0x20u, 0x24u, 0x28u, 0x2Cu})
        g.st32(entry + off, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {entry, 0, 0x20});
    setReg(ctx, 4, entry);
    setReg64(ctx, 5, name);
    setReg(ctx, 6, 0x20);
    call(rdram, ctx, runtime, 0x206E68u);
    g.st32(entry + 0x20, static_cast<uint32_t>(hashOf()));
    const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xC});
    const uint32_t list = owner + 0x24;
    g.st32(node, entry);
    const uint32_t tail = g.ld32(list + 8);
    g.st32(node + 4, 0);
    g.st32(node + 8, tail);
    if (g.ld32(list + 8) != 0)
        g.st32(g.ld32(list + 8) + 4, node);
    if (g.ld32(list + 4) == 0)
        g.st32(list + 4, node);
    g.st32(list + 8, node);
    g.st32(owner + 0x24, g.ld32(owner + 0x24) + 1);
    ret(ctx, entry);
}
