// 0x2DC470 InitSoundSystem (a, b): 0x2DC6C8(0x10), keeps a and b (gp-0x7448, gp-0x7438) and runs the 15 start-up steps of the table at
// 0x6842F0 (start, stop pairs), each followed by 0x2DC7A8(step, i); when one fails, the steps done so far are stopped in
// reverse order (each with 0x2DC7F8(step, i)) and 0 is returned; on success marks it ready (gp-0x7450 = 1, clears
// gp-0x743C and gp-0x7440) and returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2DC470, InitSoundSystem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const uint32_t table = 0x6842F0u, gp = 0x6BB070u;
    setReg(ctx, 4, 0x10);
    jal(rdram, ctx, runtime, 0x2DC6C8u);
    g.st32(gp - 0x7448, a);
    g.st32(gp - 0x7438, b);
    uint32_t done = 0;
    bool ok = true;
    while (done < 15)
    {
        const uint32_t step = table + done * 8;
        jal(rdram, ctx, runtime, g.ld32(step));
        if (reg64(ctx, 2) == 0)
        {
            ok = false;
            break;
        }
        setReg(ctx, 4, step);
        setReg(ctx, 5, done);
        jal(rdram, ctx, runtime, 0x2DC7A8u);
        done++;
        if (reg64(ctx, 2) == 0)
        {
            ok = false;
            break;
        }
    }
    if (!ok)
    {
        while (done != 0)
        {
            const uint32_t i = done - 1;
            jal(rdram, ctx, runtime, g.ld32(table + done * 8 - 4));
            setReg(ctx, 4, table + i * 8);
            setReg(ctx, 5, i);
            jal(rdram, ctx, runtime, 0x2DC7F8u);
            done = i;
        }
        ret(ctx, 0);
        return;
    }
    g.st32(gp - 0x7450, 1);
    g.st32(gp - 0x743C, 0);
    g.st32(gp - 0x7440, 0);
    ret(ctx, 1);
}
