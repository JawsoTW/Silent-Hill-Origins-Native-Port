// 0x1FDFC0 CreateFromEntry(owner, name, a, b, c, d): entry = 0x1FD040(owner, name); loads the entry's contents
// first when it has none (+0xC), as LoadEntryContents does (current entry word 0x5C0110 set meanwhile; contents =
// 0x206030(owner, 0); 0x204868(contents, source +8) when there is a source). Returns 0x203A40(contents, a, name,
// b, c, d).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FDFC0, CreateFromEntry, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), name = arg(ctx, 1), a = arg(ctx, 2), b = arg(ctx, 3);
    const uint32_t c = arg(ctx, 4), d = arg(ctx, 5);
    constexpr uint32_t kCurrentEntry = 0x5C0110u;
    const uint32_t entry = call(rdram, ctx, runtime, 0x1FD040u, {});
    if (g.ld32(entry + 0xCu) == 0)
    {
        g.st32(kCurrentEntry, entry);
        const uint32_t contents = call(rdram, ctx, runtime, 0x206030u, {owner, 0u});
        const uint32_t source = g.ld32(entry + 0x8u);
        g.st32(entry + 0xCu, contents);
        if (source != 0)
            call(rdram, ctx, runtime, 0x204868u, {contents, source});
        g.st32(kCurrentEntry, 0);
    }
    call(rdram, ctx, runtime, 0x203A40u, {g.ld32(entry + 0xCu), a, name, b, c, d});
    retVoid(ctx);
}
