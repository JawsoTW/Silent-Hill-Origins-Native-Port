// 0x2F4A30 StatFileInChannel (i, path, out): StartChannel (0x2F3988(i)), then 0x2F3A30(i, path, &found) and 0x2F3D08(i, &found, &entry, 0, t0 = 0) (a
// 0x300-byte stack frame): errors from the first two are returned; 0x81010011 (found) from the last means 0; with out set and
// no error, the entry's name (+0x40) is copied to out+0x18 (strcpy 0x3129C8), its doublewords +8 and +0x18 to out+0 and
// out+8, its flags halfword (+0) to out+0x14 and its word +4 to out+0x10
#include "decomp_d.h"

PS2X_DECOMP(0x2F4A30, StatFileInChannel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x300);
    const uint32_t i = arg(ctx, 0), path = arg(ctx, 1), out = arg(ctx, 2);
    const uint32_t entry = frame.at(0), found = frame.at(0x220);
    jal(rdram, ctx, runtime, 0x2F3988u, {i});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F3A30u, {i, path, found});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 8, 0);
    jal(rdram, ctx, runtime, 0x2F3D08u, {i, found, entry, 0u});
    uint64_t r = reg64(ctx, 2);
    if (r == sext(0x81010011u))
        r = 0;
    if (out != 0 && r == 0)
    {
        jal(rdram, ctx, runtime, 0x3129C8u, {out + 0x18, entry + 0x40});
        const uint32_t size = g.ld32(entry + 4);
        const uint16_t flags = g.ld16(entry);
        g.stu64(out, g.ldu64(entry + 8));
        g.stu64(out + 8, g.ldu64(entry + 0x18));
        g.st16(out + 0x14, flags);
        g.st32(out + 0x10, size);
    }
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
