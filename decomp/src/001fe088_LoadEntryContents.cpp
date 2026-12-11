// 0x1FE088 LoadEntryContents(owner, name): entry = 0x1FD040(owner, name); if the entry has no contents yet (+0xC),
// it is made the current entry (word 0x5C0110) while 0x19C668(name) (only for a name), contents = 0x206030(owner, 0)
// (stored at +0xC) and, when the entry has a source at +8, 0x204868(contents, source) run. Ends with
// 0x1FE140(entry), whose result is returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FE088, LoadEntryContents, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t owner = arg(ctx, 0), name = arg(ctx, 1);
    constexpr uint32_t kCurrentEntry = 0x5C0110u;
    const uint32_t entry = call(rdram, ctx, runtime, 0x1FD040u, {});
    if (g.ld32(entry + 0xCu) == 0)
    {
        g.st32(kCurrentEntry, entry);
        if (name != 0)
            call(rdram, ctx, runtime, 0x19C668u, {name});
        const uint32_t contents = call(rdram, ctx, runtime, 0x206030u, {owner, 0u});
        const uint32_t source = g.ld32(entry + 0x8u);
        g.st32(entry + 0xCu, contents);
        setReg(ctx, 5, source); // a1 = source, still there for 0x1FE140 when it is 0
        if (source != 0)
            call(rdram, ctx, runtime, 0x204868u, {contents, source});
        g.st32(kCurrentEntry, 0);
    }
    call(rdram, ctx, runtime, 0x1FE140u, {entry});
    retVoid(ctx);
}
