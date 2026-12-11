// 0x300948 StartToSprChain (dec): unless +0x87C is set: for the current frame's (+0x820, 0x140 bytes each) block count (+0x6CC)
// writes a DMA chain at 0x728D40 (uncached): per block two REF tags of 0x30 quadwords (the addresses at +0x5A8 / +0x5B8
// + 4 * block), the last block's second one REFE; then with interrupts off starts the to-scratchpad channel (SADR the
// frame's +0x5A0, TADR the chain, QWC 0, CHCR 0x105), interrupts back on (tail jump to 0x326EE0) when they were
#include "decomp_d.h"

PS2X_DECOMP(0x300948, StartToSprChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const uint32_t busy = g.ld32(dec + 0x87C);
    if (busy != 0)
    {
        setReg(ctx, 2, busy);
        retVoid(ctx);
        return;
    }
    const uint32_t chain = 0x728D40u;
    uint64_t wasOn;
    {
        const Frame frame(ctx, 0x40);
        const uint32_t frameOff = g.ld32(dec + 0x820) * 0x140;
        const int32_t blocks = static_cast<int32_t>(g.ld32(frameOff + dec + 0x6CC));
        uint32_t tag = (chain & 0x0FFFFFFFu) | 0x20000000u;
        if (blocks <= 0)
        {
            setReg(ctx, 4, frameOff + dec);
            setReg(ctx, 5, 0x20000000u);
            setReg(ctx, 10, 0);
            setReg(ctx, 11, tag);
        }
        else
        {
            for (int32_t i = 0; i < blocks; ++i, tag += 0x20)
            {
                const uint32_t off = i * 4 + frameOff;
                const uint64_t last = i == blocks - 1 ? 0 : 3;
                const uint64_t a = g.ld32(dec + 0x5A8 + off) & 0x0FFFFFFFu, b = g.ld32(dec + 0x5B8 + off) & 0x0FFFFFFFu;
                g.st64(tag, (a << 32) | 0x30000000u | 0x30);        // REF 0x30
                g.st64(tag + 0x10, (b << 32) | (last << 28) | 0x30); // REF 0x30, the last REFE
                setReg(ctx, 4, dec + 0x5B8 + off);
                setReg64(ctx, 5, last << 28);
            }
            setReg(ctx, 6, 0x0FFFFFFFu);
            setReg(ctx, 7, 0x30);
            setReg(ctx, 8, 0);
            setReg(ctx, 9, 0x30000000u);
            setReg(ctx, 10, blocks);
            setReg(ctx, 11, tag);
        }
        jal(rdram, ctx, runtime, 0x326E90u);
        wasOn = reg64(ctx, 2);
        // sync
        const uint32_t entry = g.ld32(dec + 0x820) * 0x140 + dec + 0x5A0;
        const uint32_t sadr = g.ld32(entry);
        g.st32(0x1000D480u, sadr);  // D9_SADR
        g.st32(0x1000D430u, chain); // D9_TADR
        g.st32(0x1000D420u, 0);     // D9_QWC
        g.st32(0x1000D400u, 0x105); // D9_CHCR: chain, start
        setReg(ctx, 3, 0x1000D420u);
        setReg(ctx, 4, 0x1000D400u);
        setReg(ctx, 5, sadr);
        setReg(ctx, 6, entry);
        setReg(ctx, 7, 0x1000D480u);
        setReg(ctx, 8, 0x1000D430u);
        setReg(ctx, 9, 0x105);
        setReg(ctx, 10, chain);
    }
    if (wasOn != 0)
    {
        tailJump(ctx, 0x326EE0u);
        return;
    }
    retVoid(ctx);
}
