// 0x328760 InitTlb(): sets up the TLB from the table at 0x688BE8 {fixed count, wired count, extra count, wired total
// +0xC, the three entry lists +0x10 / +0x14 / +0x18, 16 bytes each {page mask, hi, lo0, lo1}}. It prints the index
// ranges (0x323B70, format 0x6B2AA8), clears Wired, writes the fixed entries then the wired ones from index 0 on
// (PutTlbEntry 0x328710(index, entry...)), sets Wired to their count (also kept at +0xC), then the extra entries; each
// list that would pass entry 48 prints an error (0x6B2AE0 / 0x6B2AF8 / 0x6B2B10) and exits (0x327310(1)). The rest up
// to 48 are filled with unused entries (hi 0xE0000000 + index * 0x2000, the rest 0). Returns the last index * 0x2000.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x328760, InitTlb, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    constexpr uint32_t kTable = 0x688BE8u;
    constexpr uint32_t kEntries = 48;
    auto setWired = [&](uint32_t n) {
        ctx->cop0_wired = n & 0x3Fu; // mtc0 Wired; sync.p
        ctx->cop0_random = 47;
    };
    {
        const uint32_t fixed = g.ld32(kTable), wired = g.ld32(kTable + 4u), extra = g.ld32(kTable + 8u);
        const uint32_t wiredEnd = fixed + wired;
        call(rdram, ctx, runtime, 0x323B70u, {0x6B2AA8u, fixed - 1, fixed, wiredEnd - 1, wiredEnd, wiredEnd + extra - 1});
    }
    setWired(0);
    uint32_t index = 0;
    // writes one list of entries from index on, up to end (an error and exit when end is past 48)
    auto putList = [&](uint32_t end, uint32_t error, uint32_t listSlot) {
        if (!(static_cast<int32_t>(end) < static_cast<int32_t>(kEntries + 1)))
        {
            call(rdram, ctx, runtime, 0x323B70u, {error});
            call(rdram, ctx, runtime, 0x327310u, {1u}); // exit(1)
        }
        uint32_t entry = g.ld32(kTable + listSlot);
        for (; static_cast<int32_t>(index) < static_cast<int32_t>(end); ++index, entry += 0x10u)
            call(rdram, ctx, runtime, 0x328710u,
                 {index, g.ld32(entry), g.ld32(entry + 4u), g.ld32(entry + 8u), g.ld32(entry + 0xCu)});
    };
    putList(g.ld32(kTable), 0x6B2AE0u, 0x10u);
    putList(index + g.ld32(kTable + 4u), 0x6B2AF8u, 0x14u);
    g.st32(kTable + 0xCu, index);
    setWired(index);
    if (static_cast<int32_t>(g.ld32(kTable + 8u)) > 0)
        putList(index + g.ld32(kTable + 8u), 0x6B2B10u, 0x18u);
    const uint32_t last = index << 13;
    uint32_t hi = 0xE0000000u + last;
    for (uint32_t i = index; static_cast<int32_t>(i) < static_cast<int32_t>(kEntries); ++i, hi += 0x2000u)
        call(rdram, ctx, runtime, 0x328710u, {i, 0u, hi, 0u, 0u});
    ret(ctx, last);
}
