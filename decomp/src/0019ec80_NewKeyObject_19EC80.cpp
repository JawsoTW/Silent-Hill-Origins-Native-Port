// 0x19EC80 NewKeyObject_19EC80(?, header, ?, stream, size): a 0x40-byte key object (func_2023C0 (0x2023C0)(0x40, 2),
// InitKeyObj_5C0168 (0x2015C8)) with vtable +0x3C = 0x69A5B8 and a size-byte data block (func_202490
// (0x202490)(size, 2)) at +0x18 whose first 12 bytes are header->+0 / +4 / +0xC and the rest read from the stream
// (func_24D518 (0x24D518)(stream, block + 12, size - 12)); returns the object
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19EC80, NewKeyObject_19EC80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t header = arg(ctx, 1);
    const uint64_t stream = reg64(ctx, 7), size = reg64(ctx, 8);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t keyWhole = reg64(ctx, 2);
    const uint32_t key = static_cast<uint32_t>(keyWhole);
    setReg64(ctx, 4, keyWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(key + 0x3C, 0x69A5B8u);
    setReg64(ctx, 4, size);
    setReg(ctx, 5, 2);
    call(rdram, ctx, runtime, 0x202490u);
    const uint32_t block = reg(ctx, 2);
    const uint32_t third = g.ld32(header + 0xC);
    g.st32(block + 4, g.ld32(header + 4));
    g.st32(block + 8, third);
    g.st32(block, g.ld32(header));
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, block + 0xC);
    setReg(ctx, 6, static_cast<uint32_t>(size) - 0xC);
    setReg(ctx, 7, third);
    call(rdram, ctx, runtime, 0x24D518u);
    g.st32(key + 0x18, block);
    setReg64(ctx, 2, keyWhole);
    retVoid(ctx);
}
