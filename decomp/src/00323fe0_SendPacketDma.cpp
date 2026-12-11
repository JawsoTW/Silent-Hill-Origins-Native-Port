// 0x323FE0 SendPacketDma (dest, flags, packet, size, data, dataDest, dataSize): 0 unless 16 <= size <= 0x70; the packet's first word keeps its
// low byte, gets dataSize << 8 (when dataSize > 0, with +4 = dataDest and a first DMA entry {data, dataDest, dataSize, 0}
// on the stack, written back first (0x3242E0) when flags bit 2 is set) and +8 = dest, low byte = size; the packet
// entry {packet, the word at 0x72A020, size, 0x44} follows; the packet is written back (0x3242E0(packet, size)) and the
// entries are sent (flags bit 0: 0x3216F0, else 0x3216E0) with their count; returns that result
#include "decomp_d.h"

PS2X_DECOMP(0x323FE0, SendPacketDma, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t dest = arg(ctx, 0), flags = arg(ctx, 1), packet = arg(ctx, 2), size = arg(ctx, 3);
    const uint64_t size64 = reg64(ctx, 7), data = reg64(ctx, 8), dataSize = reg64(ctx, 10);
    const uint32_t dataDest = arg(ctx, 5);
    const uint32_t list = frame.at(0);
    if (!(sext(size - 0x10) < 0x61))
    {
        ret(ctx, 0);
        return;
    }
    uint32_t n = 0;
    // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(dataSize) > 0)
    {
        const uint32_t low = g.ld8(packet);
        g.st32(packet + 4, dataDest);
        n = 1;
        g.st32(list, static_cast<uint32_t>(data));
        g.st32(packet, low | (static_cast<uint32_t>(dataSize) << 8));
        g.st32(list + 4, dataDest);
        g.st32(list + 8, static_cast<uint32_t>(dataSize));
        g.st32(list + 0xC, 0);
        if (flags & 4)
        {
            setReg64(ctx, 4, data);
            setReg64(ctx, 5, dataSize);
            jal(rdram, ctx, runtime, 0x3242E0u);
        }
    }
    else
    {
        const uint32_t low = g.ld8(packet);
        g.st32(packet + 4, 0);
        g.st32(packet, low);
    }
    const uint32_t e = list + (n << 4);
    g.st32(e, packet);
    g.st32(e + 4, g.ld32(0x72A020u));
    g.st32(e + 8, size);
    g.st32(packet + 8, dest);
    g.st8(packet, static_cast<uint8_t>(size));
    g.st32(e + 0xC, 0x44);
    setReg64(ctx, 5, size64); // a1 = size (the whole register)
    jal(rdram, ctx, runtime, 0x3242E0u, {packet});
    ++n;
    jal(rdram, ctx, runtime, (flags & 1) ? 0x3216F0u : 0x3216E0u, {list, n});
    retVoid(ctx);
}
