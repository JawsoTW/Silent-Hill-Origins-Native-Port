// 0x251E88 ReadNamedEntries(stream, table): table = {?, count (+4), ..., entries (+0x10)}, entries of 0x24 bytes
// {link, name[0x20]}. For each entry reads the 32-byte name (0x249EA8(stream, name, 0x20)) and a word
// (0x249EF8(stream, &word, 4)) and sets link = entries + (word / 0x24) * 0x24. Returns table, or NULL when a read
// fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x251E88, ReadNamedEntries251E88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), table = arg(ctx, 1);
    const uint32_t entries = g.ld32(table + 0x10u);
    const uint32_t word = stackFrame.at(0);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(table + 4u)); ++i) {
        const uint32_t entry = entries + static_cast<uint32_t>(i) * 0x24u;
        if (call(rdram, ctx, runtime, 0x249EA8u, {stream, entry + 4u, 0x20}) == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x249EF8u, {stream, word, 4}) == 0)
            return ret(ctx, 0);
        const uint32_t index = g.ld32(word) / 0x24u; // divu, then mult (lo/hi end as the mult left them)
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(index)) * 0x24;
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
        g.st32(entry, static_cast<uint32_t>(product) + entries);
    }
    return ret(ctx, table);
}
