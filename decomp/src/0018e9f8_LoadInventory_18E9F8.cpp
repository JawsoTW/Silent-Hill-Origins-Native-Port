// 0x18E9F8 LoadInventory_18E9F8(inv): reloads the inventory from the shared variable group (FindOrCreate_6B4144):
// after ClearLists_18E088, each of the six lists (inv+0xC, +0x1C .. +0x5C, 16 bytes apart) is loaded
// (LoadEntries_18DF60) from the variable named at 0x338AEC.. 0x338B00 under 0x338AE4 / 0x338AE8. Then it deselects,
// selects the item named by 0x338B04 (when that names one), and looks up the items named by 0x338B08 / 0x338B0C /
// 0x338B10 into +0x70 / +0x74 / +0x78 (FindItemByName40or50; 0 for no name). Finally +0xD4 / +0xD8 become the
// first items of the +0x1C list whose hash (+0x4C, IdHash) and name (+0x28, any case) match the names at 0x338B14 /
// 0x338B18. Returns what the last lookup leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18E9F8, LoadInventory_18E9F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inv = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t text = frame.at(0);
    const auto named = [&](uint32_t parent, uint32_t name) { return call(rdram, ctx, runtime, 0x1F4F58u, {parent, g.ld32(name), 1}); }; // FindOrAddByName
    const auto root = [&]() { return named(call(rdram, ctx, runtime, 0x1F48D0u, {}), 0x338AE4u); }; // FindOrCreate_6B4144

    call(rdram, ctx, runtime, 0x18E088u, {inv}); // ClearLists_18E088
    for (uint32_t k = 0; k < 6; ++k)
    {
        const uint32_t top = root();
        const uint32_t section = top != 0 ? named(top, 0x338AE8u) : 0u;
        const uint32_t list = section != 0 ? named(section, 0x338AECu + 4 * k) : 0u;
        call(rdram, ctx, runtime, 0x18DF60u, {inv, inv + 0xC + 0x10 * k, list}); // LoadEntries_18DF60
    }
    g.st32(text, 0);
    const uint32_t top = root();
    call(rdram, ctx, runtime, 0x18F520u, {inv, 0}); // SelectItem_18F520
    // the text of a named variable, or 0 when missing or empty
    const auto readName = [&](uint32_t name) {
        g.st32(text, 0);
        call(rdram, ctx, runtime, 0x1F4DF8u, {top, g.ld32(name), text}); // Call1F5340Kind7b
        const uint32_t s = g.ld32(text);
        return s != 0 && g.ld8(s) != 0 ? s : 0u;
    };
    const auto findItem = [&](uint32_t s) { return call(rdram, ctx, runtime, 0x18DAC0u, {inv, s}); }; // FindItemByName40or50
    if (const uint32_t s = readName(0x338B04u); s != 0)
        call(rdram, ctx, runtime, 0x18F520u, {inv, findItem(s)});
    else
        g.st32(inv + 0x6C, 0);
    for (uint32_t k = 0; k < 3; ++k)
    {
        const uint32_t s = readName(0x338B08u + 4 * k);
        g.st32(inv + 0x70 + 4 * k, s != 0 ? findItem(s) : 0u);
    }

    uint32_t v0 = 0;
    for (uint32_t k = 0; k < 2; ++k)
    {
        const uint32_t name = g.ld32(0x338B14u + 4 * k);
        v0 = 0x340000u;
        const uint32_t hash = name != 0 ? (v0 = call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu})) : 0u; // IdHash
        uint32_t found = 0;
        for (uint32_t node = g.ld32(inv + 0x1C + 4); node != 0; node = g.ld32(node + 4))
        {
            const uint32_t item = g.ld32(node);
            if ((v0 = g.ld32(item + 0x4C)) != hash)
                continue;
            if ((v0 = call(rdram, ctx, runtime, 0x1971A0u, {name, item + 0x28})) != 0) // StrEqualNoCase
            {
                found = g.ld32(node);
                break;
            }
        }
        g.st32(inv + 0xD4 + 4 * k, found);
    }
    ret(ctx, v0);
}
