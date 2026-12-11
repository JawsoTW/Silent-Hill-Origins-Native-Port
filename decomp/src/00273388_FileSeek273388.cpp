// 0x273388 FileSeek273388(file, offset, whence) (C library file seek on the PS2 I/O layer): when the file has a
// pending buffer (+0x30) it is marked for refill (+0x40 = 4, +0x38 = 3). Then the device's seek function (the device
// record at file+0x50, function at +0x28+0x10) gets (a result block in the stack frame, file, offset, mode): whence 0
// (SEEK_SET) = mode 1 with the block at sp+0x20, 1 (SEEK_CUR) = mode 2 at sp+0, 2 (SEEK_END) = mode 3 at sp+0x10.
// Returns 0, or -1 for any other whence.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x273388, FileSeek273388, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31)); // the game's save of ra (callees see the frame)
    const uint32_t file = arg(ctx, 0);
    const uint64_t offset = reg64(ctx, 5);
    const int32_t whence = static_cast<int32_t>(arg(ctx, 2));
    const uint32_t device = g.ld32(file + 0x50u) + 0x28u;
    setReg64(ctx, 7, offset);
    setReg(ctx, 5, device);
    if (g.ld32(file + 0x30u) != 0)
    {
        g.st32(file + 0x40u, 4);
        g.st32(file + 0x38u, 3);
        setReg(ctx, 3, 3);
    }
    uint32_t block, mode;
    switch (whence)
    {
    case 0: block = 0x20u; mode = 1; break;
    case 1: block = 0x00u; mode = 2; break;
    case 2: block = 0x10u; mode = 3; break;
    default:
        setReg(ctx, 2, whence < 2 ? 1 : 2);
        return ret(ctx, 0xFFFFFFFFu);
    }
    setReg64(ctx, 6, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(offset))));
    call(rdram, ctx, runtime, g.ld32(device + 0x10u), {frame.at(block), file, static_cast<uint32_t>(offset), mode});
    return ret(ctx, 0);
}
