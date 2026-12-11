// 0x324198 SifCmdInterrupt (): the SIF0 DMA handler: when a command packet arrived (its size byte at the receive buffer +0x72A018 ->
// +0, then cleared) copies it to the stack in quadwords, re-arms the channel (0x321710), and calls the handler of its
// command id (+8): system ids (bit 31) from the table at +0xC (count +0x10), user ids from +0x14 (count +0x18), each
// entry (function, data, gp) called as function(packet, data) with its gp; then ei; returns 0
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)

PS2X_DECOMP(0x324198, SifCmdInterrupt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cmd = 0x72A018u;
    const Frame frame(ctx, 0xA0);
    const uint32_t packet = frame.at(0);
    const uint32_t buffer = g.ld32(cmd);
    const uint32_t size = g.ld8(buffer);
    if (size == 0)
    {
        ret(ctx, 0);
        return;
    }
    const int32_t rounded = static_cast<int32_t>(size + 0xF) > -1 ? size + 0xF : size + 0x1E;
    const int32_t quads = rounded >> 4;
    g.st8(buffer, 0);
    for (int32_t i = 0; i < quads; ++i)
    {
        const Quad q = lq(g, buffer + i * 0x10);
        sq(g, packet + i * 0x10, q);
    }
    setReg(ctx, 4, 0);
    setReg(ctx, 5, quads);
    setReg(ctx, 6, buffer + quads * 0x10);
    setReg(ctx, 7, buffer);
    jal(rdram, ctx, runtime, 0x321710u);
    const int32_t id = static_cast<int32_t>(g.ld32(packet + 8));
    uint32_t entry = 0;
    if (id < 0)
    {
        const int32_t index = id & 0x7FFFFFFF;
        if (index < static_cast<int32_t>(g.ld32(cmd + 0x10)))
            entry = index * 0xC + g.ld32(cmd + 0xC);
    }
    else if (id < static_cast<int32_t>(g.ld32(cmd + 0x18)))
        entry = id * 0xC + g.ld32(cmd + 0x14);
    if (entry != 0)
    {
        const uint32_t handler = g.ld32(entry);
        if (handler != 0)
        {
            const uint64_t savedGp = reg64(ctx, 28);
            setReg(ctx, 28, g.ld32(entry + 8));
            setReg(ctx, 6, handler);
            jal(rdram, ctx, runtime, handler, {packet, g.ld32(entry + 4)});
            setReg64(ctx, 28, savedGp);
        }
    }
    ctx->cop0_status |= 0x10000u; // sync; ei
    // a packet over 0x70 bytes (SIF packets are at most 0x70) runs over the saved s0 / s1 at sp + 0x70 / + 0x80, which
    // the game then restores as they are (more than 0x90 would reach ra)
    if (quads > 7)
        setReg64(ctx, 16, g.ld64(packet + 0x70));
    if (quads > 8)
        setReg64(ctx, 17, g.ld64(packet + 0x80));
    ret(ctx, 0);
}
