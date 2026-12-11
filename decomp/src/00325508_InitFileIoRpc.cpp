// 0x325508 InitFileIoRpc () (the file I/O client): 0x324390(0), the words 0x72D240 / 0x72D244 = 0, 0x326E90() (0x326EE0() afterwards when it
// was set), SIF command handlers 0x80000011 (0x325070, data 0x72D200) and 0x80000013 (0x3254C0, data 0x72D240) added
// (0x323F18); binds server 0x80000001 into 0x72D1C0 (0x3249D8; -22 when that fails) until it answers (+0x24 set; a busy
// wait of 0x100001 rounds between tries); 0x324E10(), the 32 open-file entries at 0x72CFC0 cleared (+4) under the
// semaphore at 0x6875E8 (0x321360 / 0x321340); call 0xFF (0x324F10, buffers 0x72C740 / 0x72CB80 in 0x72BA80, answer 8 bytes
// at 0x72C700; 0xFFFEFFFF when it fails): its first word goes to 0x72D1E8, 0x6875E0 = (the second word is 2), 0x6875DC
// = 1, returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x325508, InitFileIoRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t cd = 0x72D1C0u, reply = 0x72C700u;
    jal(rdram, ctx, runtime, 0x324390u, {0});
    g.st32(0x72D240u, 0);
    g.st32(0x72D244u, 0);
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasSet = reg64(ctx, 2);
    jal(rdram, ctx, runtime, 0x323F18u, {0x80000011u, 0x325070u, 0x72D200u});
    jal(rdram, ctx, runtime, 0x323F18u, {0x80000013u, 0x3254C0u, 0x72D240u});
    if (wasSet != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x3249D8u, {cd, 0x80000001u, 0});
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(reg(ctx, 2)) < 0)
        {
            ret(ctx, 0xFFFFFFEAu);
            return;
        }
        if (g.ld32(cd + 0x24) != 0)
            break;
        for (volatile uint32_t spin = 0x100000; spin != 0xFFFFFFFFu; spin = spin - 1)
        {
        } // the game's busy wait before it tries again
    }
    jal(rdram, ctx, runtime, 0x324E10u);
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x6875E8u)});
    for (uint32_t entry = 0x72CFC0u; entry < 0x72D1C0u; entry += 0x10)
        g.st32(entry + 4, 0);
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x6875E8u)});
    g.st32(0x72BA80u, 0x72C740u);
    g.st32(0x72BA84u, 0x72CB80u);
    g.st32(frame.at(0), 0);
    g.st32(frame.at(8), 0);
    setReg(ctx, 8, 8);
    setReg(ctx, 9, reply);
    setReg(ctx, 10, 8);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324F10u, {cd, 0xFF, 0, 0x72BA80u});
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0xFFFEFFFFu);
        return;
    }
    g.st32(0x72D1E8u, g.ld32(reply | 0x20000000u)); // the answer, read uncached
    g.st32(frame.at(0x10), g.ld32((reply + 4) | 0x20000000u));
    g.st32(0x6875DCu, 1);
    g.st32(0x6875E0u, g.ld32(frame.at(0x10)) == 2 ? 1u : 0u);
    ret(ctx, 0);
}
