// 0x163568 AddColourSet_163568(bank, key, name, colours, count): clears bank+0x6AF4 and looks up the key's file type
// (FindByKey16 0x2018F0, type to the stack, bank+0x6AF8); only a "rwID_RWS" one (strcmp hook 0x7310B0) goes on.
// Copies `name` to bank+0x6494, finds the 16-byte key among bank's slots (bank+8, count byte at +0x1008) or adds it
// (AddSlot16 0x1653C8), and builds a set on the stack: the slot, `count` (low byte) colours of 3 bytes taken from
// `colours` (4 bytes each: r, g, b at 0 / 1 / 2, or zeros without a list). An equal set already kept
// (FindSameEntry2C 0x162E78) is reused, else the set goes into the first free 0x2C-byte entry at bank+0x100C (count
// +0x648C, grown when none is free). The entry goes to bank+0x64D4, bank+0x6AF4 = 1. Returns bank+0x6494.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x163568, AddColourSet_163568, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bank = arg(ctx, 0), key = arg(ctx, 1), name = arg(ctx, 2), colours = arg(ctx, 3);
    const uint32_t count = arg(ctx, 4) & 0xFF;
    const Frame frame(ctx, 0xB0);
    const uint32_t set = frame.at(0), type = frame.at(0x30);
    const uint32_t result = bank + 0x6494;
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = int64_t(int32_t(a)) * int32_t(b);
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return uint32_t(product);
    };

    g.st32(bank + 0x6AF4, 0);
    if (call(rdram, ctx, runtime, 0x2018F0u, {key, type, 0, bank + 0x6AF8}) == 0)
        return ret(ctx, result);
    if (call(rdram, ctx, runtime, g.ld32(0x7310B0u), {0x693DD0u, g.ld32(type)}) != 0) // not "rwID_RWS"
        return ret(ctx, result);
    call(rdram, ctx, runtime, 0x3129C8u, {result, name}); // strcpy

    // the key's slot: an equal one, else a new one
    uint32_t slot = 0, slotIndex = 0;
    const uint32_t slots = g.ld8(bank + 0x1008);
    for (uint32_t i = 0; i < slots; ++i)
    {
        const uint32_t at = bank + 8 + (i << 4);
        if (g.ld32(at) == g.ld32(key) && g.ld32(at + 4) == g.ld32(key + 4) && g.ld32(at + 8) == g.ld32(key + 8) &&
            g.ld32(at + 0xC) == g.ld32(key + 0xC))
        {
            slot = at;
            slotIndex = i;
            break;
        }
    }
    if (slot == 0)
    {
        const uint32_t at = bank + (call(rdram, ctx, runtime, 0x1653C8u, {bank}) << 4);
        for (uint32_t w = 0; w < 4; ++w)
            g.st32(at + 8 + 4 * w, g.ld32(key + 4 * w));
        slot = at + 8;
        setReg(ctx, 6, at); // left in a2 / a3 for FindSameEntry2C
        setReg(ctx, 7, at + 8);
    }
    else
    {
        setReg(ctx, 6, slotIndex << 4);
        setReg(ctx, 7, slot);
        setReg(ctx, 8, g.ld32(key));
    }
    g.st32(set, slot);

    // the colours; the count byte (set+0x24) is read back from the stack for each store, as the game does
    g.st8(set + 0x24, 0);
    g.st32(set + 0x28, 0);
    for (uint32_t i = 0; i < count; i = (i + 1) & 0xFF)
    {
        g.st8(set + 5 + 4 * g.ld8(set + 0x24), colours != 0 ? g.ld8(colours + 4 * i + 1) : 0);
        g.st8(set + 4 + 4 * g.ld8(set + 0x24), colours != 0 ? g.ld8(colours + 4 * i) : 0);
        g.st8(set + 6 + 4 * g.ld8(set + 0x24), colours != 0 ? g.ld8(colours + 4 * i + 2) : 0);
        g.st8(set + 0x24, uint8_t(g.ld8(set + 0x24) + 1));
    }

    if (count != 0)
    {
        setReg(ctx, 6, set + 6);
        setReg(ctx, 7, set + 4);
        setReg(ctx, 8, set + 5);
    }
    const uint32_t same = call(rdram, ctx, runtime, 0x162E78u, {bank, set});
    if (same != 0)
    {
        g.st32(result + 0x40, same);
        g.st32(bank + 0x6AF4, 1);
        return ret(ctx, result);
    }

    // a free entry (+0x100C of 0), else a new one at the end
    const uint32_t used = g.ld32(bank + 0x648C);
    int32_t index = -1;
    if (used != 0)
    {
        if (g.ld32(bank + 0x100C) == 0)
            index = 0;
        else
            for (uint32_t i = 1; i < used; ++i)
            {
                if (g.ld32(bank + 0x100C + mult(i, 0x2C)) == 0)
                {
                    index = int32_t(i);
                    break;
                }
            }
    }
    if (index == -1)
    {
        index = int32_t(used);
        g.st32(bank + 0x648C, used + 1);
    }
    const uint32_t entry = bank + 0x100C + mult(uint32_t(index), 0x2C);
    g.st32(result + 0x40, entry);
    g.st32(entry + 0x28, g.ld32(set + 0x28));
    g.st8(entry + 0x24, g.ld8(set + 0x24));
    g.st32(entry, g.ld32(set));
    for (uint32_t j = 0; j < g.ld8(set + 0x24); ++j)
    {
        g.st8(entry + 4 + 4 * j, g.ld8(set + 4 + 4 * j));
        g.st8(entry + 7 + 4 * j, g.ld8(set + 7 + 4 * j));
        g.st8(entry + 6 + 4 * j, g.ld8(set + 6 + 4 * j));
        g.st8(entry + 5 + 4 * j, g.ld8(set + 5 + 4 * j));
    }
    g.st32(bank + 0x6AF4, 1);
    ret(ctx, result);
}
