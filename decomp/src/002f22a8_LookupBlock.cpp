// 0x2F22A8 LookupBlock (i, offset, err): the block entry for offset in channel i: the 0x100-entry page offset >> 16 (signed) is loaded into the
// channel's page (0x71B748 + i * 0x898) when it is not the current one (+0x804): 0x2F67B0(i, page, the page's sector from
// the 0x686340 table +0x50, 1), 0 with *err = 0x8101006F when that fails; then entry (offset / 256 - page * 256) of it:
// returned with *err = 0, or 0 with *err = 0x81019001 when negative
#include "decomp_d.h"

PS2X_DECOMP(0x2F22A8, LookupBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t i = arg(ctx, 0), offset = arg(ctx, 1), err = arg(ctx, 2);
    const uint32_t header = i * 0x184u + 0x686340u, chan = i * 0x898u, pages = 0x71B748u;
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    const int32_t rounded = static_cast<int32_t>(offset) < 0 ? static_cast<int32_t>(offset + 0xFFFF) : static_cast<int32_t>(offset);
    const int32_t page = rounded >> 16;
    const int32_t block = (static_cast<int32_t>(offset) > -1 ? static_cast<int32_t>(offset) : static_cast<int32_t>(offset + 0xFF)) >> 8;
    const int32_t entry = block - static_cast<int32_t>(static_cast<uint32_t>(page) << 8);
    const uint32_t currentAt = chan + pages + 0x804;
    if (static_cast<int32_t>(g.ld32(currentAt)) != page)
    {
        jal(rdram, ctx, runtime, 0x2F67B0u, {i, chan + pages, g.ld32(header + 0x50 + (static_cast<uint32_t>(page) << 2)), 1u});
        if (reg64(ctx, 2) == 0)
        {
            g.st32(err, 0x8101006Fu);
            ret(ctx, 0);
            return;
        }
        g.st32(currentAt, static_cast<uint32_t>(page));
    }
    const uint32_t v = g.ld32((static_cast<uint32_t>(entry) << 2) + chan + pages);
    if (static_cast<int32_t>(v) >= 0)
    {
        g.st32(err, 0);
        ret(ctx, v);
        return;
    }
    g.st32(err, 0x81019001u);
    ret(ctx, 0);
}
