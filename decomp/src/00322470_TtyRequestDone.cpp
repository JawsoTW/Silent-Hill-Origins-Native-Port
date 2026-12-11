// 0x322470 TtyRequestDone (cmd, n, rec): the TTY server's answer for command cmd on request record rec: 3 (read) takes the answer (0x328568(rec->+0,
// rec->+0x10, rec->+4 & 0xFFFF)) into the buffer (+0x10 and +4 moved on; on failure the message 0x6B2558 (0x323B70) and
// +0xC = 0); 1 and 2 (write) with n bytes send them (0x328530(rec->+0, buffer +0x14 + +8, n), messages 0x6B2518 when they
// pass 0x140 bytes and 0x6B2540 when it fails) and +8 grows; with no bytes the line at +0x14 (from byte 12 to its length
// halfword) goes out a byte at a time (0x3223F0 on rec->+0x18) and +8 = 0; 4 (close) prints 0x6B2570 when bytes are left
// and clears +0xC. The values it returns are what the game leaves in v0
#include "decomp_d.h"

PS2X_DECOMP(0x322470, TtyRequestDone, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t cmd = reg64(ctx, 4), n = reg64(ctx, 5);
    const uint32_t rec = arg(ctx, 2);
    if (cmd == 3)
    {
        jal(rdram, ctx, runtime, 0x328568u, {g.ld32(rec), g.ld32(rec + 0x10), g.ld32(rec + 4) & 0xFFFF});
        const uint64_t got = reg64(ctx, 2);
        // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(got) < 0)
        {
            setReg64(ctx, 5, got);
            jal(rdram, ctx, runtime, 0x323B70u, {0x6B2558u});
            g.st32(rec + 0xC, 0);
            retVoid(ctx);
            return;
        }
        const uint32_t to = g.ld32(rec + 0x10) + static_cast<uint32_t>(got);
        const uint32_t left = g.ld32(rec + 4) - static_cast<uint32_t>(got);
        g.st32(rec + 0x10, to);
        g.st32(rec + 4, left);
        ret(ctx, to);
        return;
    }
    if (!(static_cast<int64_t>(cmd) < 4))
    {
        if (cmd != 4)
        {
            ret(ctx, 4);
            return;
        }
        const uint32_t left = g.ld32(rec + 4);
        if (left != 0)
            jal(rdram, ctx, runtime, 0x323B70u, {0x6B2570u, left});
        else
            setReg(ctx, 2, 0);
        g.st32(rec + 0xC, 0);
        retVoid(ctx);
        return;
    }
    // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(cmd) <= 0)
    {
        ret(ctx, 4); // v0 is still the 4 the game loaded in a delay slot
        return;
    }
    if (n != 0)
    {
        if (!(g.ld32(rec + 8) + static_cast<uint32_t>(n) < 0x141))
        {
            setReg64(ctx, 5, n);
            jal(rdram, ctx, runtime, 0x323B70u, {0x6B2518u});
        }
        jal(rdram, ctx, runtime, 0x328530u, {g.ld32(rec), g.ld32(rec + 0x14) + g.ld32(rec + 8), static_cast<uint32_t>(n) & 0xFFFF});
        const uint64_t sent = reg64(ctx, 2);
        // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(sent) < 0)
            jal(rdram, ctx, runtime, 0x323B70u, {0x6B2540u});
        const uint32_t total = g.ld32(rec + 8) + static_cast<uint32_t>(sent);
        g.st32(rec + 8, total);
        ret(ctx, total);
        return;
    }
    const uint32_t line = g.ld32(rec + 0x14);
    uint32_t from = line;
    for (int32_t k = 12; k < static_cast<int32_t>(g.ld16(line)); from = g.ld32(rec + 0x14))
    {
        const uint8_t ch = g.ld8(from + static_cast<uint32_t>(k));
        ++k;
        g.st8(g.ld32(g.ld32(rec + 0x18) + 0xC), ch);
        jal(rdram, ctx, runtime, 0x3223F0u, {g.ld32(rec + 0x18)});
    }
    g.st32(rec + 8, 0);
    ret(ctx, 0);
}
