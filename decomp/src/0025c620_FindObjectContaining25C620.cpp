// 0x25C620 FindObjectContaining(address): walks the list at 0x730FCC + *0x6B3FE0 (links 8 bytes into each
// entry {object, size, link}). An object with flag bit 0 at byte +3 is a match when object <= address <
// object + size; any other object is asked through 0x25CBC8(object, 0x25B880, &query{address, found = 0}) and
// matches when found is set. Returns the first matching object, or NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25C620, FindObjectContaining25C620, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t address = reg64(ctx, 4);
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint32_t head = g.ld32(0x6B3FE0u) + 0x730FCCu;
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link)) {
        const uint32_t object = g.ld32(link - 8u);
        if (g.ld8(object + 3u) & 1u) {
            if (address < sx(object))
                continue;
            if (address < sx(object + g.ld32(link - 4u)))
                return ret(ctx, object);
            continue;
        }
        const uint32_t query = stackFrame.at(0);
        g.st32(query, static_cast<uint32_t>(address));
        g.st32(query + 4u, 0);
        call(rdram, ctx, runtime, 0x25CBC8u, {object, 0x25B880u, query});
        if (g.ld32(query + 4u) != 0)
            return ret(ctx, g.ld32(link - 8u));
    }
    return ret(ctx, 0);
}
