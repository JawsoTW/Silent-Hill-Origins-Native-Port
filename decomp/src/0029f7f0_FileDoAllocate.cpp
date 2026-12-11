// 0x29F7F0 FileDoAllocate(file) (C++ library): _IO_file_doallocate(): runs the hook at 0x683030 when set; the buffer
// size is the file's block size (its stat, vtable +0x50 slot +0x8C, +0x48), or 0x400 when that is under 1 or there is
// no file number (+0x38 < 0) or the stat fails; allocates it (0x3151C8 malloc; -1 when that fails) and sets it as the
// buffer (0x29CB80(file, start, end, 1)); a character device (mode 0x2000) that is a terminal (0x321AC8) also gets
// line buffering (flag 0x200). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F7F0, FileDoAllocate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: the stat result is at its +0
    const uint32_t file = arg(ctx, 0);
    const uint32_t hook = g.ld32(0x683030u);
    if (hook != 0)
        call(rdram, ctx, runtime, hook);
    bool characterDevice = false;
    uint32_t size = 0x400u;
    if (static_cast<int32_t>(g.ld32(file + 0x38u)) >= 0)
    {
        const uint32_t st = stackFrame.at(0);
        call(rdram, ctx, runtime, g.ld32(g.ld32(file + 0x50u) + 0x8Cu), {file, st});
        if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
        {
            characterDevice = (g.ld32(st + 4u) & 0xF000u) == 0x2000u;
            const int64_t blockSize = static_cast<int64_t>(g.ld64(st + 0x48u));
            if (blockSize >= 1)
                size = static_cast<uint32_t>(blockSize);
        }
    }
    const uint32_t area = call(rdram, ctx, runtime, 0x3151C8u, {size});
    if (area == 0)
        return ret(ctx, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x29CB80u, {file, area, area + size, 1});
    if (characterDevice && call(rdram, ctx, runtime, 0x321AC8u, {g.ld32(file + 0x38u)}) != 0)
        g.st32(file, g.ld32(file) | 0x200u);
    return ret(ctx, 1);
}
