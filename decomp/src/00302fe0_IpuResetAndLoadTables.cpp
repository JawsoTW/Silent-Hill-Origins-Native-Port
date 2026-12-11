// 0x302FE0 IpuResetAndLoadTables (): stops DMA to the IPU (0x302F68(1)), resets the IPU (IPU_CTRL RST) and BCLR; feeds the FIFO
// (0x10007010) the two default quantiser matrices from 0x686890 (the second as the 0x40 quadword four times) for SETIQ
// intra / non-intra, 0x6868E0's two quadwords for SETVQ, then SETTH 0, another reset and BCLR, waiting for the IPU after
// each
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)

PS2X_DECOMP(0x302FE0, IpuResetAndLoadTables, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    jal(rdram, ctx, runtime, 0x302F68u, {1});
    uint32_t ctrl = 0;
    auto wait = [&]() {
        while (static_cast<int32_t>(ctrl = g.ld32(0x10002010u)) < 0)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
    };
    auto command = [&](uint32_t cmd) {
        g.st32(0x10002000u, cmd);
        wait();
    };
    const uint32_t fifo = 0x10007010u, iq = 0x686890u, vq = 0x6868E0u;
    g.st32(0x10002010u, 0x40000000u); // IPU_CTRL RST
    wait();
    command(0); // BCLR
    for (uint32_t off : {0x00u, 0x10u, 0x20u, 0x30u, 0x40u, 0x40u, 0x40u, 0x40u})
    {
        const Quad q = lq(g, iq + off);
        sq(g, fifo, q);
    }
    command(0x50000000u); // SETIQ intra
    command(0x58000000u); // SETIQ non-intra
    sq(g, fifo, lq(g, vq));
    sq(g, fifo, lq(g, vq + 0x10));
    command(0x60000000u); // SETVQ
    command(0x90000000u); // SETTH 0
    g.st32(0x10002010u, 0x40000000u);
    wait();
    command(0);
    setReg(ctx, 2, ctrl);
    retVoid(ctx);
}
