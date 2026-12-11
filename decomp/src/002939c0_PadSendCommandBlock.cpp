// 0x2939C0 PadSendCommandBlock(port, slot) (pad library): sends the slot's command block (+4 of the entry 0x707690 +
// port * 0x70 + slot * 0x1C) to the pad module by SIF DMA: fails while the previous transfer (+0xC) is still running
// (0x3216C0 gives 0 or more); else bumps the block's counter (+0), writes it back (0x321B90, 0x20 bytes) and queues
// it (0x3216E0, one 0x20-byte transfer to the entry's +8 area, the half picked by the counter's low bit), keeping
// the transfer id in +0xC and returning 1. A failed send prints a message (0x6ACF38, 0x323AF0) when 0x67E724 is set
// and returns 0.
// (0791: from the seventh worker's held_1006, now with the game's register saves in the frame.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2939C0, PadSendCommandBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x150); // the transfer description is at its +0
    static const int kSave[4] = {16, 17, 18, 19};
    static const uint32_t kAt[4] = {0x100, 0x110, 0x120, 0x130};
    for (int i = 0; i < 4; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x140), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 4; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x140)));
        ctx->pc = reg(ctx, 31);
    };
    const uint64_t port64 = reg64(ctx, 4), slot64 = reg64(ctx, 5);
    const uint32_t port = static_cast<uint32_t>(port64), slot = static_cast<uint32_t>(slot64);
    const uint32_t entry = 0x707690u + slot * 0x1Cu + port * 0x70u;
    const uint32_t block = g.ld32(entry + 4u);
    setReg64(ctx, 18, port64);
    setReg64(ctx, 16, slot64);
    setReg64(ctx, 19, sext(0x700000u));
    setReg64(ctx, 17, sext(block));
    auto fail = [&]() {
        if (g.ld32(0x67E724u) != 0)
            call(rdram, ctx, runtime, 0x323AF0u, {0x6ACF38u});
        return finish(0);
    };
    const uint32_t previous = g.ld32(entry + 0xCu);
    if (previous != 0)
    {
        setReg64(ctx, 2, sext(entry)); // a syscall stub: in the kit v0 stays what the game had there
        call(rdram, ctx, runtime, 0x3216C0u, {previous, entry});
        if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
            return fail();
    }
    const uint32_t counter = g.ld32(block) + 1u;
    const uint32_t destination = g.ld32(entry + 8u) + ((counter & 1u) << 5);
    setReg64(ctx, 19, sext(0x707690u));
    setReg64(ctx, 18, sext(slot * 0x1Cu + port * 0x70u));
    setReg64(ctx, 16, sext(destination));
    g.st32(block, counter);
    setReg64(ctx, 2, (counter & 1u) << 5);
    call(rdram, ctx, runtime, 0x321B90u, {block, block + 0x1Fu, counter, slot * 0x1Cu});
    const uint32_t transfer = frame.at(0); // {source, destination, size, mode}
    g.st32(transfer + 4u, destination);
    g.st32(transfer, block);
    g.st32(transfer + 8u, 0x20);
    g.st32(transfer + 0xCu, 0);
    setReg64(ctx, 2, 0x20u); // (as above)
    call(rdram, ctx, runtime, 0x3216E0u, {transfer, 1u});
    const uint64_t id = reg64(ctx, 2);
    if (id == 0)
        return fail();
    g.st32(entry + 0xCu, static_cast<uint32_t>(id));
    return finish(1);
}
