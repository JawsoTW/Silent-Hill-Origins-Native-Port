// 0x323F18 SetHandleEntry(h, a, b): h's 12-byte entry (h >= 0: table at *0x72A02C; h < 0, bit 31 dropped: table at
// *0x72A024; see 0x323F90 ClearHandleEntry) = {a +0, b +4, the caller's gp +8}. Returns the table's address.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x323F18, SetHandleEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t h = static_cast<int32_t>(arg(ctx, 0));
    const uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    const uint32_t table = h >= 0 ? 0x72A02Cu : 0x72A024u;
    const uint32_t off = (h >= 0 ? static_cast<uint32_t>(h) : static_cast<uint32_t>(h) & 0x7FFFFFFFu) * 0xCu;
    const uint32_t e = off + g.ld32(table);
    g.st32(e + 4, b);
    g.st32(e, a);
    const uint32_t base = g.ld32(table); // read again, as the original
    g.st32(off + base + 8, reg(ctx, 28));
    ret(ctx, base);
}
