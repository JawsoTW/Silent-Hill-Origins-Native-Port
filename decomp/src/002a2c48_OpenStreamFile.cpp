// 0x2A2C48 OpenStreamFile (fp, name, mode): opens name for the stream fp (newlib fopen's second half). Returns 0 if fp already has a file
// (+0x38 >= 0). Mode "r" / "w" / "a" (else errno EINVAL, 0): open flags 0 / 1|0x600 / 1|0x208, stream flags 8 / 4 / 0x1004;
// a '+' (or "b+") makes them 2|... and keeps only the append flag. open is 0x3219E0 (name, flags, 0666); on success fp gets
// the file and its flags (+0 & ~0x100D | the new ones); an append stream seeks to the end through its seek method
// ([fp+0x50] +0x44: fp, 0, SEEK_END, 3), failing unless errno is ESPIPE (0x1D); then 0x29C620 (fp) and returns fp
#include "decomp_d.h"

PS2X_DECOMP(0x2A2C48, OpenStreamFile, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0), name = arg(ctx, 1);
    uint32_t mode = arg(ctx, 2);
    if (static_cast<int32_t>(g.ld32(fp + 0x38)) >= 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, name); // a0 = the name from here on (the errno call sees it)
    setReg(ctx, 8, 0);    // t0
    uint32_t openFlags, extra = 0, streamFlags;
    switch (static_cast<int8_t>(g.ld8(mode)))
    {
    case 'r': openFlags = 0; streamFlags = 8; break;
    case 'w': openFlags = 1; extra = 0x600; streamFlags = 4; break;
    case 'a': openFlags = 1; extra = 0x208; streamFlags = 0x1004; break;
    default:
        setReg(ctx, 5, 1);        // a1
        setReg(ctx, 6, mode + 1); // a2
        g.st32(jal(rdram, ctx, runtime, 0x312268u), 22); // errno = EINVAL
        ret(ctx, 0);
        return;
    }
    ++mode;
    const int8_t next = static_cast<int8_t>(g.ld8(mode));
    if (next == '+' || (next == 'b' && static_cast<int8_t>(g.ld8(mode + 1)) == '+'))
    {
        openFlags = 2; // read and write
        streamFlags &= 0x1000;
    }
    openFlags |= extra;
    const int32_t file = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x3219E0u, {name, openFlags, 0x1B6}));
    if (file < 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(fp + 0x38, static_cast<uint32_t>(file));
    g.st32(fp, (g.ld32(fp) & 0xFFFFEFF3u) | streamFlags);
    if ((streamFlags & 0x1000) != 0) // append: start at the end
    {
        const uint32_t seek = g.ld32(g.ld32(fp + 0x50) + 0x44);
        if (jal(rdram, ctx, runtime, seek, {fp, 0, 2, 3}) == 0xFFFFFFFFu &&
            g.ld32(jal(rdram, ctx, runtime, 0x312268u)) != 0x1D) // only ESPIPE is all right
        {
            ret(ctx, 0);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x29C620u, {fp});
    ret(ctx, fp);
}
