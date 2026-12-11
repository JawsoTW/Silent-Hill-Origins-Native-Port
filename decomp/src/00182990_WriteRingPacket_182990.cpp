// 0x182990 WriteRingPacket_182990(unused, packet): puts a packet (+8 data, +0xC size; its first word is skipped:
// data + 4, size - 4, stored back) into the ring at 0x6BFAF8. GetRingSpace gives two free parts (p1/n1, p2/n2);
// when they hold less than the packet it returns 0. Otherwise the packet is copied into p1, and the part that does
// not fit into p2 (MemCopy1D7F70), the ring is moved on by the size (AdvanceRing_1816C8) and it returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x182990, WriteRingPacket_182990, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x30}, {18, 0x20}, {16, 0x40}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t packetReg = reg64(ctx, 5);
    const uint32_t packet = arg(ctx, 1);
    constexpr uint32_t kRing = 0x6BFAF8u;
    const auto finish = [&](uint32_t result) {
        setReg(ctx, 2, result);
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
        retVoid(ctx);
    };
    setReg64(ctx, 17, packetReg);
    setReg(ctx, 18, 0x6C0000u);
    setReg(ctx, 4, kRing);
    setReg(ctx, 5, sp);
    setReg(ctx, 6, sp | 4u);
    setReg(ctx, 7, sp | 8u);
    setReg(ctx, 8, sp | 0xCu);
    call(rdram, ctx, runtime, 0x181618u, {}); // GetRingSpace(ring, &p1, &n1, &p2, &n2)
    const uint32_t n1 = g.ld32(sp + 4u), n2 = g.ld32(sp + 0xCu);
    setReg(ctx, 7, n1);
    const uint32_t size = g.ld32(packet + 0xCu) - 4u, data = g.ld32(packet + 8u) + 4u;
    setReg(ctx, 3, g.ld32(packet + 0xCu));
    setReg(ctx, 4, g.ld32(packet + 8u));
    setReg(ctx, 6, size);
    setReg(ctx, 5, data);
    g.st32(packet + 0xCu, size);
    const bool tooSmall = static_cast<int32_t>(n1 + n2) < static_cast<int32_t>(size);
    setReg(ctx, 2, tooSmall ? 1u : 0u);
    g.st32(packet + 8u, data);
    if (tooSmall)
        return finish(0);
    const uint32_t rest = size - n1;
    setReg(ctx, 16, rest);
    setReg(ctx, 4, g.ld32(sp));
    if (static_cast<int32_t>(rest) > 0)
    {
        setReg(ctx, 6, size - rest);
        call(rdram, ctx, runtime, 0x1D7F70u, {}); // MemCopy1D7F70(p1, data, n1)
        setReg(ctx, 6, rest);
        setReg(ctx, 2, g.ld32(packet + 8u));
        setReg(ctx, 4, g.ld32(sp + 8u));
        setReg(ctx, 5, g.ld32(packet + 8u) + (g.ld32(packet + 0xCu) - rest));
        call(rdram, ctx, runtime, 0x1D7F70u, {}); // MemCopy1D7F70(p2, data + size - rest, rest)
    }
    else
        call(rdram, ctx, runtime, 0x1D7F70u, {}); // MemCopy1D7F70(p1, data, size)
    setReg(ctx, 5, g.ld32(packet + 0xCu));
    setReg(ctx, 4, kRing);
    call(rdram, ctx, runtime, 0x1816C8u, {}); // AdvanceRing_1816C8(ring, size)
    finish(1);
}
