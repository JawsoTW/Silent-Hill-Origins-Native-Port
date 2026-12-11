// 0x2E8E00 RwaRPCTransfer(src, dst, size, command, unused, arg1, arg2, arg3): queues a transfer for the IOP side,
// with the queue's semaphore (gp-0x6F84) held (WaitSema 0x321360 / SignalSema 0x321340). The command picks how:
//   7: one piece of up to 0x8000 bytes (the rest is dropped) to dst from the address at gp-0x7398; 8: one empty
//      piece; both go to the second
//      queue when its flag (gp-0x73A0) is already set, else they set the flag and use the first queue;
//   3, 5, 6, 25: one empty piece on the first queue; anything else: pieces of up to 0xFFC00 bytes of src to dst
//      on the first queue.
// First queue: 0x30-byte records at 0x70AC00 (index gp-0x7388 & 0x7F), each sent with 0x324118(0, record, 0x30,
// dst, src, piece). Second queue: 0x40-byte records at 0x70C400 (index gp-0x7380 & 0x7F) that also keep dst / src /
// piece (+0x30..+0x38); when it is full (gp-0x7380 >= gp-0x7384 + 0x80) the game prints the "queue FULL" message
// (0x313C28) and drops the oldest (gp-0x7384 + 1). Each record: command +0x10, arg1 +0x14, dst +0x18, src +0x1C,
// size +0x20, arg2 +0x24, arg3 +0x28, 1 at +0x2C for the last piece. The index counts up once per piece.
// Returns what SignalSema returns.
// 0xD0-byte frame: src / dst / command / arg1-3 +0..+0x14, t2 +0x20 (kept across the send), ra +0x30, fp +0x40,
// s7..s0 +0x50..+0xC0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E8E00, RwaRPCTransfer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = reg(ctx, 4), dst = reg(ctx, 5), size = reg(ctx, 6), command = reg(ctx, 7);
    const uint32_t arg1 = reg(ctx, 9), arg2 = reg(ctx, 10), arg3 = reg(ctx, 11);
    Frame f(ctx, 0xD0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    g.st32(sp, src);
    const int slotOf[9] = {0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st32(sp + 8u, command);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x30u, ra);
    g.st32(sp + 4u, dst);
    g.st32(sp + 0xCu, arg1);
    g.st32(sp + 0x10u, arg2);
    g.st32(sp + 0x14u, arg3);
    const uint32_t gp = reg(ctx, 28);
    setReg(ctx, 4, g.ld32(gp - 0x6F84u));
    call(rdram, ctx, runtime, 0x321360u);

    uint32_t left = 0, from = 0, to = 0, pieceMax = 0; // s1, s3, s4, s5
    int queue = 1;                                      // s6
    switch (command)
    {
    case 3: case 5: case 6: case 25:
        break;
    case 7:
        left = size < 0x8000u ? size : 0x8000u;
        pieceMax = 0x8000u;
        to = g.ld32(sp + 4u);
        from = g.ld32(gp - 0x7398u);
        if (g.ld32(gp - 0x73A0u) != 0)
            queue = 2;
        else
            g.st32(gp - 0x73A0u, 1);
        break;
    case 8:
        if (g.ld32(gp - 0x73A0u) != 0)
            queue = 2;
        else
            g.st32(gp - 0x73A0u, 1);
        break;
    default:
        pieceMax = 0xFFC00u;
        to = g.ld32(sp + 4u);
        from = g.ld32(sp);
        left = size;
        break;
    }
    if (queue == 2 && !(g.ld32(gp - 0x7380u) < g.ld32(gp - 0x7384u) + 0x80u))
    {
        setReg(ctx, 4, 0x6AFD20u); // "EE  RwaRPCTransfer : ERROR! DMA command queue FULL! Discarding o..."
        call(rdram, ctx, runtime, 0x313C28u);
        g.st32(gp - 0x7384u, g.ld32(gp - 0x7384u) + 1u);
    }
    const uint32_t counter = queue == 2 ? gp - 0x7380u : gp - 0x7388u; // s2
    setReg(ctx, 10, 2); // t2 (the game compares the queue with it)
    do
    {
        const uint32_t index = g.ld32(counter) & 0x7Fu;
        const uint32_t record = queue == 2 ? 0x70C400u + index * 0x40u : 0x70AC00u + index * 0x30u;
        const uint32_t piece = left < pieceMax ? left : pieceMax; // s0
        g.st32(record + 0x10u, g.ld32(sp + 8u));
        g.st32(record + 0x18u, g.ld32(sp + 4u));
        g.st32(record + 0x20u, size);
        g.st32(record + 0x1Cu, g.ld32(sp));
        g.st32(record + 0x24u, g.ld32(sp + 0x10u));
        g.st32(record + 0x28u, g.ld32(sp + 0x14u));
        g.st32(record + 0x14u, g.ld32(sp + 0xCu));
        g.st32(record + 0x2Cu, piece == left ? 1u : 0u);
        if (queue != 2)
        {
            uint64_t t2[2]; // sq / lq t2 around the call
            std::memcpy(t2, &ctx->r[10], sizeof t2);
            g.st64(sp + 0x20u, t2[0]);
            g.st64(sp + 0x28u, t2[1]);
            setReg(ctx, 4, 0);
            setReg(ctx, 5, record);
            setReg(ctx, 6, 0x30);
            setReg(ctx, 7, to);
            setReg(ctx, 8, from);
            setReg(ctx, 9, piece);
            call(rdram, ctx, runtime, 0x324118u);
            t2[0] = g.ld64(sp + 0x20u);
            t2[1] = g.ld64(sp + 0x28u);
            std::memcpy(&ctx->r[10], t2, sizeof t2);
        }
        else
        {
            g.st32(record + 0x30u, to);
            g.st32(record + 0x34u, from);
            g.st32(record + 0x38u, piece);
            setReg(ctx, 5, 0x70C434u); // a1 as the game leaves it (the base of the dst fields)
        }
        const uint32_t count = g.ld32(counter) + 1u;
        left -= piece;
        to += piece;
        from += piece;
        g.st32(counter, count);
    } while (left != 0);
    setReg(ctx, 4, g.ld32(gp - 0x6F84u));
    call(rdram, ctx, runtime, 0x321340u);
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
