// 0x2A2FB8 StreamRefill (s): the next byte of a read stream, refilling the buffer when it is used up: not readable (flag 4 clear)
// sets errno (0x312268) to 9 and gives -1; with a byte left (+4 < +8) returns it; else makes a buffer when there is none
// (0x29CC08), flushes line-buffered output (0x29D2F0 when flags 0x202), drops pending output (0x29C708), resets the
// pointers to the buffer (+0x1C) and reads into it with the vtable (+0x50) +0x6C call; on 0 it marks end of file (0x10),
// on failure an error (0x20), both giving -1; on success it moves the end (+8) and the file position (+0x40, unless
// -1) and returns the first byte
#include "decomp_d.h"

PS2X_DECOMP(0x2A2FB8, StreamRefill, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    const uint32_t flags = g.ld32(s);
    if ((flags & 4) != 0)
    {
        jal(rdram, ctx, runtime, 0x312268u);
        g.st32(static_cast<uint32_t>(reg64(ctx, 2)), 9);
        ret(ctx, -1);
        return;
    }
    const uint32_t cur = g.ld32(s + 4);
    setReg(ctx, 4, cur);
    if (cur < g.ld32(s + 8))
    {
        ret(ctx, g.ld8(cur));
        return;
    }
    uint32_t mode = flags & 0x202;
    if (g.ld32(s + 0x1C) == 0)
    {
        setReg64(ctx, 4, s64);
        jal(rdram, ctx, runtime, 0x29CC08u);
        mode = g.ld32(s) & 0x202;
    }
    if (mode != 0)
        jal(rdram, ctx, runtime, 0x29D2F0u);
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x29C708u);
    const uint32_t base = g.ld32(s + 0x1C), vt = g.ld32(s + 0x50), end = g.ld32(s + 0x20);
    const uint32_t read = g.ld32(vt + 0x6C);
    setReg64(ctx, 4, s64);
    setReg(ctx, 5, base);
    setReg(ctx, 6, end - base);
    setReg(ctx, 7, vt);
    g.st32(s + 4, base);
    g.st32(s + 0xC, base);
    g.st32(s + 8, base);
    g.st32(s + 0x18, base);
    g.st32(s + 0x14, base);
    g.st32(s + 0x10, base);
    jal(rdram, ctx, runtime, read);
    uint64_t got = reg64(ctx, 2);
    // the read call returns an int, so only its low 32 bits are tested
    if (static_cast<int32_t>(static_cast<uint32_t>(got)) <= 0)
    {
        g.st32(s, g.ld32(s) | (got != 0 ? 0x20u : 0x10u));
        got = 0;
    }
    g.st32(s + 8, g.ld32(s + 8) + static_cast<uint32_t>(got));
    if (got == 0)
    {
        ret(ctx, -1);
        return;
    }
    const uint64_t pos = g.ld64(s + 0x40);
    if (pos != 0xFFFFFFFFFFFFFFFFull)
        g.st64(s + 0x40, pos + got);
    ret(ctx, g.ld8(g.ld32(s + 4)));
}
