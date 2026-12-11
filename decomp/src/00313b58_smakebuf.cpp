// 0x313B58 smakebuf (fp): newlib's __smakebuf as this game has it (never allocates): unbuffered streams (flag 2) just get the
// 1-byte buffer fp + 0x43 (size 1) and return 1. Else fstat_r (0x31F5B8) on fp's file (a 0x90-byte frame, stat at
// its bottom): a regular file (mode 0x8000) whose seek function (+0x28) is 0x314118 gets +0x4C = 0x400 and flag 0x400,
// anything else (or a failed fstat / negative file number) flag 0x800; then the same 1-byte buffer and flag 2.
// Returns the new flags
#include "decomp_d.h"

PS2X_DECOMP(0x313B58, smakebuf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    if ((g.ld16(fp + 0xC) & 2u) != 0)
    {
        g.st32(fp + 0x14, 1);
        g.st32(fp + 0x10, fp + 0x43);
        g.st32(fp, fp + 0x43);
        ret(ctx, 1);
        return;
    }
    const Frame frame(ctx, 0x90);
    const uint32_t sp = frame.at(0);
    const uint32_t file = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(fp + 0xE))));
    bool regular = false;
    if (static_cast<int32_t>(file) >= 0)
    {
        jal(rdram, ctx, runtime, 0x31F5B8u, {g.ld32(fp + 0x54), file, sp});
        if (static_cast<int64_t>(reg64(ctx, 2)) >= 0 && (g.ld32(sp + 4) & 0xF000u) == 0x8000u && g.ld32(fp + 0x28) == 0x314118u)
            regular = true;
    }
    if (regular)
    {
        g.st32(fp + 0x4C, 0x400);
        g.st16(fp + 0xC, static_cast<uint16_t>(g.ld16(fp + 0xC) | 0x400u));
    }
    else
        g.st16(fp + 0xC, static_cast<uint16_t>(g.ld16(fp + 0xC) | 0x800u));
    const uint32_t flags = g.ld16(fp + 0xC) | 2u;
    g.st32(fp + 0x10, fp + 0x43);
    g.st32(fp + 0x14, 1);
    g.st16(fp + 0xC, static_cast<uint16_t>(flags));
    g.st32(fp, fp + 0x43);
    ret(ctx, flags);
}
