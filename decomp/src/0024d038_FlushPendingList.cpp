// 0x24D038 FlushPendingList(): for the two list heads at engine globals + 0x10 and + 0x18 (plus the offset at
// 0x6B4198): appends the second list to the first (the first's last entry, head +4, gets the second's first entry),
// releases every entry from the first's first entry up to the second head with 0x24CD58 (each entry's next is read
// before the call), then empties both lists and clears the word 8 bytes before the first head. Returns 1.
// The offset is read again for the clean-up only when an entry was released; otherwise the game uses the copy it
// read gp-relative (gp - 0x6ED8) next to the loop test. In the game both are very likely the same word (it would
// need gp = 0x6BB070); the test keeps them apart, so the C reads each where the game does.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x24D038, FlushPendingList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kOffset = 0x6B4198u;
    const uint32_t base = rw_engine::kGlobals + 0x10u;

    const uint32_t offset = g.ld32(kOffset);
    const uint32_t first = offset + base, second = offset + base + 8u;
    g.st32(g.ld32(first + 4u), g.ld32(second));
    // a1 / a3 as the game leaves them (the release callee is fake in the test and sees them)
    setReg(ctx, 5, first);
    setReg(ctx, 7, base + 8u);

    const uint32_t loopOffset = g.ld32(kOffset);
    const uint32_t stop = loopOffset + base + 8u;
    uint32_t entry = g.ld32(loopOffset + base);
    const uint32_t gpOffset = g.ld32(reg(ctx, 28) - 0x6ED8u);
    setReg(ctx, 6, gpOffset);
    uint32_t endOffset = gpOffset;
    if (entry != stop)
    {
        do
        {
            const uint32_t next = g.ld32(entry);
            call(rdram, ctx, runtime, 0x24CD58u, {entry});
            entry = next;
        } while (entry != stop);
        endOffset = g.ld32(kOffset);
    }
    const uint32_t head1 = endOffset + base, head2 = endOffset + base + 8u;
    g.st32(head1 + 4u, head1);
    g.st32(head1, head1);
    g.st32(head2 + 4u, head2);
    g.st32(head2, head2);
    g.st32(base + endOffset - 8u, 0);
    ret(ctx, 1);
}
