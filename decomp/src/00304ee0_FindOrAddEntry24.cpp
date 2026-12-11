// 0x304EE0 FindOrAddEntry24 (tab, key, kind, x, y): e = 0x304EA0(the same arguments) (a lookup); found: kind 1 sets e->+4 = 1 and
// e->+0x20 = y; returns e. Not found: appends entry tab->+0 (count, 0x24 bytes each at tab->+0xC) =
// {key, kind, x, +0xC 0, +0x10 0, tab, +0x18 0, -1, y} and returns it
#include "decomp_d.h"

PS2X_DECOMP(0x304EE0, FindOrAddEntry24, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0), key = arg(ctx, 1), kind = arg(ctx, 2), x = arg(ctx, 3), y = arg(ctx, 4);
    const uint32_t e = jal(rdram, ctx, runtime, 0x304EA0u);
    if (e != 0)
    {
        if (kind == 1)
        {
            g.st32(e + 4, kind);
            g.st32(e + 0x20, y);
        }
        ret(ctx, e);
        return;
    }
    const uint32_t n = g.ld32(tab);
    g.st32(tab, n + 1);
    const uint32_t ne = g.ld32(tab + 0xC) + n * 0x24;
    g.st32(ne, key);
    g.st32(ne + 4, kind);
    g.st32(ne + 8, x);
    g.st32(ne + 0x14, tab);
    g.st32(ne + 0x1C, 0xFFFFFFFFu);
    g.st32(ne + 0x20, y);
    g.st32(ne + 0x10, 0);
    g.st32(ne + 0xC, 0);
    g.st32(ne + 0x18, 0);
    ret(ctx, ne);
}
