// 0x29F1D8 IoFileOpen29F1D8(fp, filename, mode, prot) (C library, _IO_file_open): NULL when the file already has a
// descriptor (+0x38 >= 0). The stream mode bits (1 read, 2 write, 3 both, 8 append, 0x10 truncate, 0x20, 0x40, 0x80
// dropped) become open() flags (0x3219E0); a failed open gives NULL. The descriptor goes in +0x38 and the
// read/write/append flags (0x100C) into the flags word; append mode then seeks to the end (0x29E808(fp, 0, 2, 3),
// NULL if that fails). The file is linked in (0x29C620) and fp returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F1D8, IoFileOpen29F1D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    const uint32_t fp = arg(ctx, 0), filename = arg(ctx, 1);
    uint32_t mode = arg(ctx, 2);
    setReg64(ctx, 6, reg64(ctx, 7)); // a2 = prot (the branch's delay slot)
    if (static_cast<int32_t>(g.ld32(fp + 0x38u)) >= 0)
        return ret(ctx, 0);
    if ((mode & 8u) != 0)
        mode |= 2u;
    uint32_t flags, readWrite;
    if ((mode & 3u) == 3u)
        flags = 2, readWrite = 0;
    else if ((mode & 2u) != 0)
        flags = 1, readWrite = 4;
    else if ((mode & 1u) != 0)
        flags = 0, readWrite = 8;
    else
        flags = 0, readWrite = 0xC;
    if ((mode & 0x80u) != 0)
        mode &= ~0x80u;
    if ((mode & 0x10u) != 0 || mode == 2u)
        flags |= 0x400u;
    if ((mode & 8u) != 0)
    {
        flags |= 8u;
        readWrite |= 0x1000u;
    }
    if ((mode & 0x20u) == 0 && (mode ^ 1u) != 0)
        flags |= 0x200u;
    if ((mode & 0x40u) != 0)
        flags |= 0x800u;
    const uint32_t fd = call(rdram, ctx, runtime, 0x3219E0u, {filename, flags});
    if (static_cast<int32_t>(fd) < 0)
    {
        setReg(ctx, 4, fd);
        return ret(ctx, 0);
    }
    g.st32(fp + 0x38u, fd);
    g.st32(fp, (g.ld32(fp) & ~0x100Cu) | (readWrite & 0x100Cu));
    setReg(ctx, 4, mode & 0xCu);
    if ((mode & 0xCu) != 0)
    {
        if (call(rdram, ctx, runtime, 0x29E808u, {fp, 0, 2, 3}) == 0xFFFFFFFFu)
            return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x29C620u, {fp});
    return ret(ctx, fp);
}
