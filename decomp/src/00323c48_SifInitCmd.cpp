// 0x323C48 SifInitCmd (): once (0x687550), with interrupts off: the SIF command state at 0x72A018 (+0 the 0x729F40 send buffer and
// +4 the 0x729FC0 receive buffer, both uncached, +0xC the 32 12-byte system handlers at 0x72A040 (cleared, the first
// three set: 0x323C10, 0x323BF0 with the state as data), +0x10 count 0x20, +0x1C the 32 user handlers at 0x72A1C0
// (cleared)); interrupts on, FlushCache(0) (0x3215A0), clears D_STAT's SIF0 flag (0x1000E010 bit 5), starts the SIF0
// channel (0x321700) when it is not running (0x1000C000 bit 8), AddDmacHandler(5, 0x324198, 0) (0x321030, id at
// 0x72A014) and EnableDmac(5) (0x321E90); then SIF register 0x80000000 (0x321730, at +8): when 0 waits for register 4
// to show 0x20000, keeps register 2 at +8 and sets SIF registers 0x80000000 (it) and 0x80000001 (the state) (0x321720);
// ends with a tail jump to 0x324118 (0x80000000 or 0x80000002, 0x72A000, 0x14, 0, 0, 0; 0x72A010 = 0x729F40)
#include "decomp_d.h"

PS2X_DECOMP(0x323C48, SifInitCmd, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t tail = 0x326EE0u;
    {
        const Frame frame(ctx, 0x60);
        jal(rdram, ctx, runtime, 0x326E90u);
        const uint32_t done = g.ld32(0x687550u);
        setReg(ctx, 2, done);
        if (done == 0)
        {
            const uint32_t cmd = 0x72A018u, sys = 0x72A040u, usr = 0x72A1C0u;
            g.st32(0x687550u, 1);
            g.st32(cmd, 0x729F40u | 0x20000000u);
            g.st32(cmd + 0x1C, usr);
            g.st32(cmd + 4, 0x729FC0u | 0x20000000u);
            g.st32(cmd + 0x10, 0x20);
            g.st32(cmd + 8, 0);
            g.st32(cmd + 0xC, sys);
            g.st32(cmd + 0x14, 0);
            g.st32(cmd + 0x18, 0);
            for (uint32_t h = sys; h < sys + 0x180; h += 0xC)
            {
                g.st32(h, 0);
                g.st32(h + 4, 0);
            }
            for (uint32_t i = 0; i < 0x20; ++i)
                g.st32(usr + i * 4, 0);
            g.st32(sys, 0x323C10u);
            g.st32(sys + 0xC, 0x323BF0u);
            g.st32(sys + 0x10, cmd);
            g.st32(sys + 4, cmd);
            setReg(ctx, 4, sys);
            setReg(ctx, 5, 0x729FC0u | 0x20000000u);
            setReg(ctx, 6, 0x729F40u | 0x20000000u);
            setReg(ctx, 7, 0x20);
            setReg(ctx, 8, sys);
            setReg(ctx, 9, 0x730000u);
            setReg(ctx, 10, 0x680000u);
            jal(rdram, ctx, runtime, 0x326EE0u);
            jal(rdram, ctx, runtime, 0x3215A0u, {0});
            if ((g.ld32(0x1000E010u) & 0x20u) != 0)
                g.st32(0x1000E010u, 0x20);
            if ((g.ld32(0x1000C000u) & 0x100u) == 0)
                jal(rdram, ctx, runtime, 0x321700u);
            jal(rdram, ctx, runtime, 0x321030u, {5, 0x324198u, 0});
            g.st32(0x72A014u, reg(ctx, 2));
            jal(rdram, ctx, runtime, 0x321E90u, {5});
            jal(rdram, ctx, runtime, 0x321730u, {0x80000000u});
            const uint64_t reg0 = reg64(ctx, 2);
            g.st32(cmd + 8, static_cast<uint32_t>(reg0));
            uint32_t first = 0x80000000u;
            if (reg0 == 0)
            {
                do
                    jal(rdram, ctx, runtime, 0x321730u, {4});
                while ((reg64(ctx, 2) & 0x20000u) == 0);
                jal(rdram, ctx, runtime, 0x321730u, {2});
                const uint64_t reg2 = reg64(ctx, 2);
                g.st32(cmd + 8, static_cast<uint32_t>(reg2));
                setReg64(ctx, 5, reg2);
                jal(rdram, ctx, runtime, 0x321720u, {0x80000000u});
                jal(rdram, ctx, runtime, 0x321720u, {0x80000001u, cmd});
                g.st32(0x72A010u, 0x729F40u);
                g.st32(0x72A00Cu, 0);
                first = 0x80000002u;
            }
            else
                g.st32(0x72A010u, 0x729F40u);
            setReg(ctx, 2, 0x729F40u);
            tail = 0x324118u;
            setReg(ctx, 4, first);
            setReg(ctx, 5, 0x72A000u);
            setReg(ctx, 6, 0x14);
            setReg(ctx, 7, 0);
            setReg(ctx, 8, 0);
            setReg(ctx, 9, 0);
        }
    }
    tailJump(ctx, tail);
}
