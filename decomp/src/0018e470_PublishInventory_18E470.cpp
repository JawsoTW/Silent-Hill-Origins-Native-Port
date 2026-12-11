// 0x18E470 PublishInventory_18E470(inv): publishes the inventory's six lists (+0xC .. +0x5C, 16 bytes each: count,
// head +4; nodes {value, next +4}) to the menu tree. For each list it walks FindOrCreate_6B4144's root by the names
// at 0x338AE4, 0x338AE8 and the list's own name (0x338AEC + 4 * i) with FindOrAddByName(.., 1); when that node is
// there it is emptied (DeleteListItems), given the count (Call1F5080Mode2Ref(node, 0x699478, count)) and each value
// in order (Call1F50E8Mode8(node, index, value, 0x6C)). Then the root's 0x338AE4 node gets four texts
// (Call1F5080Mode7_1F4C58(node, the name at 0x338B04 + 4 * k, inv+0x6C+4k's +0x28, or 0x6993E0 without one)).
// Returns what the last call leaves.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18E470, PublishInventory_18E470, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inv = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    g.st32(frame.at(0), inv + 0x5C);
    const auto findOrAdd = [&](uint32_t parent, uint32_t nameAt) {
        return call(rdram, ctx, runtime, 0x1F4F58u, {parent, g.ld32(nameAt), 1}); // FindOrAddByName
    };
    const auto root = [&]() { return call(rdram, ctx, runtime, 0x1F48D0u); }; // FindOrCreate_6B4144

    for (uint32_t i = 0; i < 6; ++i)
    {
        const uint32_t list = inv + 0xC + 0x10 * i;
        uint32_t node = findOrAdd(root(), 0x338AE4u);
        node = node != 0 ? findOrAdd(node, 0x338AE8u) : 0;
        node = node != 0 ? findOrAdd(node, 0x338AECu + 4 * i) : 0;
        if (node == 0 || list == 0)
            continue;
        call(rdram, ctx, runtime, 0x1F4B28u, {node}); // DeleteListItems
        call(rdram, ctx, runtime, 0x1F4BE0u, {node, 0x699478u, g.ld32(list)}); // Call1F5080Mode2Ref
        uint32_t index = 0;
        for (uint32_t item = g.ld32(list + 4); item != 0; item = g.ld32(item + 4), ++index)
            call(rdram, ctx, runtime, 0x1F4CF8u, {node, index, g.ld32(item), 0x6C}); // Call1F50E8Mode8
    }

    const uint32_t node = findOrAdd(root(), 0x338AE4u);
    uint32_t last = 0;
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t text = g.ld32(inv + 0x6C + 4 * k);
        last = call(rdram, ctx, runtime, 0x1F4C58u, {node, g.ld32(0x338B04u + 4 * k), text != 0 ? text + 0x28 : 0x6993E0u});
    }
    ret(ctx, last);
}
