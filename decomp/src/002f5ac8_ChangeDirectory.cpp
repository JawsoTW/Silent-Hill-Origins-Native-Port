// 0x2F5AC8 ChangeDirectory (i, path, out): resolves path in channel i (0x2F3A30(i, path, &found), a 0x2E0-byte stack frame; its error is returned);
// "/" (0x6B0158, strcmp 0x31287C) becomes the channel's current directory (+0x808 of the 0x71B748 table) as is; else
// StartChannel (0x2F3988(i)) and 0x2F3D08(i, &found, &entry, 0, t0 = 0) must find it (0x81010011, else that result) as a
// directory (bit 5 of its flags, else 0x81010014), then the current directory = found + "/" (strcpy 0x3129C8, strcat
// 0x3125AC); found is copied to out when out is set; 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F5AC8, ChangeDirectory, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x2E0);
    const uint32_t i = arg(ctx, 0), path = arg(ctx, 1), out = arg(ctx, 2);
    const uint32_t entry = frame.at(0), found = frame.at(0x200), slash = 0x6B0158u;
    jal(rdram, ctx, runtime, 0x2F3A30u, {i, path, found});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x31287Cu, {found, slash});
    if (reg64(ctx, 2) == 0)
        jal(rdram, ctx, runtime, 0x3129C8u, {i * 0x898u + 0x71BF50u, found});
    else
    {
        jal(rdram, ctx, runtime, 0x2F3988u, {i});
        if (reg64(ctx, 2) != 0)
        {
            retVoid(ctx);
            return;
        }
        setReg(ctx, 8, 0);
        jal(rdram, ctx, runtime, 0x2F3D08u, {i, found, entry, 0u});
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
        const uint32_t current = i * 0x898u + 0x71BF50u;
        jal(rdram, ctx, runtime, 0x3129C8u, {current, found});
        jal(rdram, ctx, runtime, 0x3125ACu, {current, slash});
    }
    if (out != 0)
        jal(rdram, ctx, runtime, 0x3129C8u, {out, found});
    ret(ctx, 0);
}
