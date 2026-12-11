// 0x2F6418 OpenFileInChannel (i, path): StartChannel (0x2F3988(i)), then 0x2F3A30(i, path, &found) and 0x2F3D08(i, &found, &entry, 0, t0 = 0) (a 0x2D0-byte
// stack frame); any error but 0x81010011 (found) from those is returned; 0x81010014 unless bit 5 of entry's flags is set;
// then r = 0x2F4300(i, entry +0x10, entry +4, &err) and returns err when that set one, else r
#include "decomp_d.h"

PS2X_DECOMP(0x2F6418, OpenFileInChannel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x2D0);
    const uint32_t i = arg(ctx, 0), path = arg(ctx, 1);
    const uint32_t entry = frame.at(0), found = frame.at(0x200), err = frame.at(0x280);
    uint32_t r = jal(rdram, ctx, runtime, 0x2F3988u, {i});
    g.st32(err, r);
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    r = jal(rdram, ctx, runtime, 0x2F3A30u, {i, path, found});
    g.st32(err, r);
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 8, 0);
    r = jal(rdram, ctx, runtime, 0x2F3D08u, {i, found, entry, 0u});
    g.st32(err, r);
    if (reg64(ctx, 2) != sext(0x81010011u))
    {
        retVoid(ctx);
        return;
    }
    if (!(g.ld16(entry) & 0x20))
    {
        ret(ctx, 0x81010014u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F4300u, {i, g.ld32(entry + 0x10), g.ld32(entry + 4), err});
    const uint32_t e = g.ld32(err);
    if (e != 0)
        setReg(ctx, 2, e);
    retVoid(ctx);
}
