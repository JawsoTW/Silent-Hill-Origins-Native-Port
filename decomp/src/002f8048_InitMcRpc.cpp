// 0x2F8048 InitMcRpc () (the memory card client): 1 at once when 0x686660 is 1; else 0x727B80 = 0, 0x324390(0) and the servers
// 0x80001300 (into 0x7256C0), 0x8000131C (0x725710) and 0x8000131E / 0x8000131F (0x725738, 0x725760) are bound (0x3249D8;
// a busy wait between tries until +0x24 is set; a failure prints 0x6B0220 (0x2F87C8) and returns 0); the first server's
// version (0x2F7FF0) must be 0x31x (else two messages 0x6B0238 / 0x6B0260 by 0x323AF0 and 0); a semaphore (0x321320,
// max 0x7F, name 0x6B0290) goes to 0x727B80 (0 returned when that fails); the 16 words at 0x727B40 are cleared,
// 0x2F87C8(0x6B02A0, 0x727AC0), 0x2F82E8(0x727AC0), 0x686660 = 1 and 1 returned
#include "decomp_d.h"

PS2X_DECOMP(0x2F8048, InitMcRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    if (g.ld32(0x686660u) == 1)
    {
        ret(ctx, 1);
        return;
    }
    g.st32(0x727B80u, 0);
    jal(rdram, ctx, runtime, 0x324390u, {0});
    auto bind = [&](uint32_t cd, uint32_t server) {
        for (;;)
        {
            jal(rdram, ctx, runtime, 0x3249D8u, {cd, server, 0});
            // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
            if (static_cast<int32_t>(reg(ctx, 2)) < 0)
            {
                jal(rdram, ctx, runtime, 0x2F87C8u, {0x6B0220u});
                ret(ctx, 0);
                return false;
            }
            if (g.ld32(cd + 0x24) != 0)
                return true;
            for (volatile uint32_t spin = 0x10000; spin != 0xFFFFFFFFu; spin = spin - 1)
            {
            } // the game's busy wait before it tries again
        }
    };
    if (!bind(0x7256C0u, 0x80001300u))
        return;
    const uint32_t version = jal(rdram, ctx, runtime, 0x2F7FF0u);
    if ((static_cast<int32_t>(version) >> 4) != 0x31)
    {
        jal(rdram, ctx, runtime, 0x323AF0u, {0x6B0238u});
        setReg(ctx, 8, version & 0xFF);
        jal(rdram, ctx, runtime, 0x323AF0u, {0x6B0260u, 3, 0x10, static_cast<uint32_t>(static_cast<int32_t>(version) >> 8)});
        ret(ctx, 0);
        return;
    }
    if (!bind(0x725710u, 0x8000131Cu))
        return;
    for (uint32_t i = 0; i < 2; ++i)
        if (!bind(0x725738u + i * 0x28, 0x8000131Eu + i))
            return;
    g.st32(frame.at(8), 1);
    g.st32(frame.at(4), 0x7F);
    g.st32(frame.at(0x14), 0x6B0290u);
    const uint32_t sema = jal(rdram, ctx, runtime, 0x321320u, {frame.at(0), 0x7F});
    g.st32(0x727B80u, sema);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    for (int i = 15; i >= 0; --i)
        g.st32(0x727B40u + i * 4, 0);
    jal(rdram, ctx, runtime, 0x2F87C8u, {0x6B02A0u, 0x727AC0u});
    jal(rdram, ctx, runtime, 0x2F82E8u, {0x727AC0u});
    g.st32(0x686660u, 1);
    ret(ctx, 1);
}
